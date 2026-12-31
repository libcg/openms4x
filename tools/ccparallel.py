"""Compile c166cc --units and --image one source file per process.

The compiler itself stays a single-process tool.  Each C file is compiled in a
shadow tree where the other .c files are renamed to *.bind.h, so address
bindings still see them, and where hand-written assembly is reduced to its
label-binding lines so those files are scanned but not assembled.  One extra
process compiles the real assembly with every .c file left as a binding.
Unit records are joined in the compiler's file order.  Images start from the
assembly image and take bytes written by each C file.

Results are cached under link/cache/files, keyed by the compiler binary, the
command flags, SW_VERSION, and the contents of the source tree.
CC_FILE_JOBS sets the process count (default: online processors).
CC_FILE_JOBS=1 runs the compiler once on the original tree.
CC_FILE_CACHE=0 disables the cache.
"""
import hashlib
import os
import re
import shutil
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CACHE = os.path.join(ROOT, 'link', 'cache', 'files')


def jobs_count():
    raw = os.environ.get('CC_FILE_JOBS')
    if raw:
        try:
            return max(1, int(raw))
        except ValueError:
            pass
    return max(1, os.cpu_count() or 1)


def cache_enabled():
    return os.environ.get('CC_FILE_CACHE', '1') != '0'


def _list_jobs(src):
    jobs = []
    for sub, suf, kind in (('', '.c', 'c'), ('boot', '.c', 'c'), ('asm', '.s', 's'), ('boot/asm', '.s', 's')):
        d = os.path.join(src, sub) if sub else src
        if not os.path.isdir(d):
            continue
        for name in sorted(os.listdir(d)):
            if name.endswith(suf):
                rel = os.path.join(sub, name) if sub else name
                jobs.append((rel, kind))
    return jobs


def _is_bind_label(line):
    s = line.rstrip()
    if not s or not (s[0].isalpha() or s[0] == '_'):
        return False
    return ':' in s and '0x' in s and (';' in s)


def _stub_text(text):
    out = []
    for line in text.splitlines(True):
        st = line.lstrip()
        if st.startswith('#') or _is_bind_label(line) or (st[:1].isalpha() or st[:1] == '_') and ':' in st.split(';', 1)[0]:
            out.append(line if line.endswith('\n') else line + '\n')
    return ''.join(out)


def _link_tree(src, dst, keep_rel, keep_kind):
    for dirpath, dirnames, filenames in os.walk(src, followlinks=True):
        rel = os.path.relpath(dirpath, src)
        outdir = dst if rel == '.' else os.path.join(dst, rel)
        os.makedirs(outdir, exist_ok=True)
        for name in filenames:
            sp = os.path.join(dirpath, name)
            r = name if rel == '.' else os.path.normpath(os.path.join(rel, name))
            is_c = name.endswith('.c')
            if is_c and keep_kind == 'c' and r != keep_rel:
                os.symlink(os.path.abspath(sp), os.path.join(outdir, name + '.bind.h'))
            elif is_c and keep_kind == 'asm':
                os.symlink(os.path.abspath(sp), os.path.join(outdir, name + '.bind.h'))
            else:
                os.symlink(os.path.abspath(sp), os.path.join(outdir, name))


def _stub_asm(dst):
    for sub in ('asm', 'boot/asm'):
        d = os.path.join(dst, sub)
        if not os.path.isdir(d):
            continue
        for name in os.listdir(d):
            if not name.endswith('.s'):
                continue
            p = os.path.join(d, name)
            real = os.path.realpath(p)
            with open(real, errors='replace') as f:
                text = f.read()
            os.unlink(p)
            with open(p, 'w') as f:
                f.write(_stub_text(text))


def _records(text):
    parts = text.split('BEGIN\n')
    return ['BEGIN\n' + p for p in parts[1:]]


def _file_of(rec):
    for ln in rec.splitlines():
        if ln.startswith('file '):
            return ln[5:]
    return ''


def _shadow_arg(src_dir, work):
    """Return (cwd, argument, rewrite) so the compiler sees a shadow tree and file paths match src_dir."""
    if os.path.isabs(src_dir):
        rel = src_dir.lstrip(os.sep)
        return work, rel, (rel, src_dir)
    return work, src_dir, None


def _rewrite(data, rewrite):
    if not rewrite or not data:
        return data
    rel, absolute = rewrite
    if isinstance(data, str):
        return data.replace(rel, absolute)
    return data.replace(rel.encode(), absolute.encode())


def _run_shadow(cc, src_abs, src_dir, keep_rel, keep_kind, stub, mode, image_out, extra, env):
    work = tempfile.mkdtemp(prefix='ccfile_')
    try:
        cwd, arg, rewrite = _shadow_arg(src_dir, work)
        dst = os.path.join(work, arg)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        _link_tree(src_abs, dst, keep_rel, keep_kind)
        if stub:
            _stub_asm(dst)
        if mode == 'units':
            cmd = [cc] + extra + ['--units', arg]
            p = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True)
            img = None
        else:
            out = os.path.join(work, 'out.bin')
            cmd = [cc] + extra + ['--image', out, arg]
            p = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True)
            img = open(out, 'rb').read() if os.path.exists(out) else b''
        stdout = _rewrite(p.stdout, rewrite)
        stderr = _rewrite(p.stderr, rewrite)
        return p.returncode, stdout, stderr, img
    finally:
        shutil.rmtree(work, ignore_errors=True)


def _tree_hash(src_abs):
    h = hashlib.sha256()
    for dirpath, dirnames, filenames in os.walk(src_abs, followlinks=True):
        dirnames.sort()
        for name in sorted(filenames):
            p = os.path.join(dirpath, name)
            rel = os.path.relpath(p, src_abs)
            h.update(rel.encode())
            h.update(b'\0')
            try:
                with open(p, 'rb') as f:
                    h.update(f.read())
            except OSError:
                h.update(b'<missing>')
            h.update(b'\0')
    return h.hexdigest()


def _file_hash(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for chunk in iter(lambda: f.read(1 << 16), b''):
            h.update(chunk)
    return h.hexdigest()


def _extra_key(extra):
    h = hashlib.sha256()
    skip_next = False
    i = 0
    while i < len(extra):
        a = extra[i]
        h.update(a.encode())
        h.update(b'\0')
        if a == '--file-flags' and i + 1 < len(extra):
            fp = extra[i + 1]
            try:
                with open(fp, 'rb') as f:
                    h.update(f.read())
            except OSError:
                pass
            i += 2
            continue
        i += 1
    return h.hexdigest()


def _cache_path(key):
    return os.path.join(CACHE, key)


def _cache_get(key):
    if not cache_enabled():
        return None
    p = _cache_path(key)
    if not os.path.isfile(p):
        return None
    try:
        import pickle
        with open(p, 'rb') as f:
            return pickle.load(f)
    except Exception:
        return None


def _cache_put(key, value):
    if not cache_enabled():
        return
    import pickle
    os.makedirs(CACHE, exist_ok=True)
    fd, tmp = tempfile.mkstemp(prefix='tmp', dir=CACHE)
    try:
        with os.fdopen(fd, 'wb') as f:
            pickle.dump(value, f, protocol=4)
        os.replace(tmp, _cache_path(key))
    except Exception:
        try:
            os.unlink(tmp)
        except OSError:
            pass


def _key(cc, mode, src_abs, src_dir, extra, env, tag):
    h = hashlib.sha256()
    h.update(mode.encode())
    h.update(tag.encode())
    h.update(_file_hash(cc).encode())
    h.update(_extra_key(extra).encode())
    h.update(str(env.get('SW_VERSION', '')).encode())
    h.update(src_dir.encode())
    h.update(_tree_hash(src_abs).encode())
    return h.hexdigest()


def _serial(cc, args, cwd, env):
    return subprocess.run([cc] + args, cwd=cwd, env=env, capture_output=True)


def compile_units(cc, src_dir, extra=None, cwd=None, env=None):
    """Like c166cc --units. Returns CompletedProcess-like (returncode, stdout bytes, stderr bytes)."""
    extra = list(extra or [])
    cwd = cwd or ROOT
    env = env or os.environ.copy()
    src_abs = src_dir if os.path.isabs(src_dir) else os.path.join(cwd, src_dir)
    jobs = jobs_count()
    cjobs = [j for j in _list_jobs(src_abs) if j[1] == 'c'] if os.path.isdir(src_abs) else []
    key = _key(cc, 'units', src_abs, src_dir, extra, env, 'all') if os.path.isdir(src_abs) else None
    if key:
        hit = _cache_get(key)
        if hit is not None:
            return hit
    if jobs <= 1 or len(cjobs) <= 1:
        p = _serial(cc, extra + ['--units', src_dir], cwd, env)
        result = (p.returncode, p.stdout, p.stderr)
        if key:
            _cache_put(key, result)
        return result

    def one(job):
        rel, _kind = job
        rc, out, err, _img = _run_shadow(cc, src_abs, src_dir, rel, 'c', True, 'units', None, extra, env)
        recs = []
        text = out.decode('utf-8', 'replace')
        for rec in _records(text):
            f = _file_of(rec)
            if os.path.basename(f) == os.path.basename(rel) and (('boot/' in rel.replace('\\', '/')) == ('/boot/' in f.replace('\\', '/'))):
                recs.append(rec)
        return rel, rc, ''.join(recs).encode('utf-8'), err

    with ThreadPoolExecutor(max_workers=jobs) as ex:
        cres = list(ex.map(one, cjobs))
    rc_a, out_a, err_a, _ = _run_shadow(cc, src_abs, src_dir, '', 'asm', False, 'units', None, extra, env)
    arecs = []
    for rec in _records(out_a.decode('utf-8', 'replace')):
        if not _file_of(rec).endswith('.c'):
            arecs.append(rec)
    stdout = b''.join(x[2] for x in cres) + ''.join(arecs).encode('utf-8')
    stderr = b''.join(x[3] for x in cres) + err_a
    rcs = [x[1] for x in cres] + [rc_a]
    rc = 0 if all(x == 0 for x in rcs) else (1 if all(x in (0, 1) for x in rcs) else max(rcs))
    result = (rc, stdout, stderr)
    _cache_put(key, result)
    return result


def compile_image(cc, out_path, src_dir, extra=None, cwd=None, env=None):
    extra = list(extra or [])
    cwd = cwd or ROOT
    env = env or os.environ.copy()
    src_abs = src_dir if os.path.isabs(src_dir) else os.path.join(cwd, src_dir)
    jobs = jobs_count()
    cjobs = [j for j in _list_jobs(src_abs) if j[1] == 'c'] if os.path.isdir(src_abs) else []
    key = _key(cc, 'image', src_abs, src_dir, extra, env, 'all') if os.path.isdir(src_abs) else None
    if key:
        hit = _cache_get(key)
        if hit is not None:
            rc, stdout, stderr, img = hit
            with open(out_path, 'wb') as f:
                f.write(img)
            return rc, stdout, stderr
    if jobs <= 1 or len(cjobs) <= 1:
        p = _serial(cc, extra + ['--image', out_path, src_dir], cwd, env)
        img = open(out_path, 'rb').read() if os.path.exists(out_path) else b''
        if key:
            _cache_put(key, (p.returncode, p.stdout, p.stderr, img))
        return p.returncode, p.stdout, p.stderr

    def one(job):
        rel, _kind = job
        return (rel,) + _run_shadow(cc, src_abs, src_dir, rel, 'c', True, 'image', None, extra, env)

    with ThreadPoolExecutor(max_workers=jobs) as ex:
        cres = list(ex.map(one, cjobs))
    rc_stub, stub_stdout, _se, stubimg = _run_shadow(cc, src_abs, src_dir, '', 'asm', True, 'image', None, extra, env)
    rc_a, out_a, err_a, asmimg = _run_shadow(cc, src_abs, src_dir, '', 'asm', False, 'image', None, extra, env)
    merged = bytearray(asmimg)
    base = stubimg if stubimg else bytes([0xFF]) * len(merged)
    for _rel, _rc, _so, _se, img in cres:
        if len(img) != len(merged):
            continue
        for i, b in enumerate(img):
            if i < len(base) and b == base[i]:
                continue
            if merged[i] == 0xFF or merged[i] == b:
                merged[i] = b
    with open(out_path, 'wb') as f:
        f.write(merged)
    # Summary: function counts add when stub assembly places no function.
    stdout = _image_summary(env, cres, out_a, stub_stdout, merged)
    stderr = b''.join(x[3] for x in cres) + err_a
    rcs = [x[1] for x in cres] + [rc_a, rc_stub]
    rc = 0 if all(x == 0 for x in rcs) else (1 if all(x in (0, 1) for x in rcs) else max(rcs))
    _cache_put(key, (rc, stdout, stderr, bytes(merged)))
    return rc, stdout, stderr


def _parse_summary(stdout):
    m = re.search(rb'SW_VERSION (\d+): (\d+) functions, (\d+) bytes placed, (\d+) bytes left 0xFF',
                  stdout or b'')
    if not m:
        return None
    return tuple(int(x) for x in m.groups())


def _image_summary(env, cres, asm_stdout, stub_stdout, merged):
    asm = _parse_summary(asm_stdout)
    stub = _parse_summary(stub_stdout)
    stub_n = stub[1] if stub else 0
    funcs = asm[1] if asm else 0
    for item in cres:
        sm = _parse_summary(item[2])
        if sm:
            funcs += sm[1] - stub_n
    ver = asm[0] if asm else int(env.get('SW_VERSION') or 430069)
    placed = sum(1 for b in merged if b != 0xFF)
    left = len(merged) - placed
    line = 'SW_VERSION %d: %d functions, %d bytes placed, %d bytes left 0xFF\n' % (ver, funcs, placed, left)
    return line.encode()
