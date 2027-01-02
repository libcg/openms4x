"""Per-file c166cc runs driven by make, and the step that combines their outputs.

c166cc compiles a whole source tree at once.  To compile one file, make runs
this helper, which builds a shadow tree where the other .c files are named
*.bind.h (so address bindings still load) and, for a C file, where the
hand-written assembly keeps only its label-binding lines.  One more run uses
the real assembly with every .c file left as a binding.  Each run writes its
stdout, stderr and exit status (and the image) under link/obj/<SW_VERSION>/.

  ccfile.py units|image --src DIR --file REL --out PREFIX [-- EXTRA]
  ccfile.py asm-units|asm-image|stub-image --src DIR --out PREFIX [-- EXTRA]
  ccfile.py combine-units --src DIR --dir OBJDIR --out PREFIX
  ccfile.py combine-image --src DIR --dir OBJDIR --out PREFIX
  ccfile.py deps --src DIR --file REL --out DEPFILE --target NAME
  ccfile.py stamp-binds --src DIR --out FILE [-- EXTRA]
  ccfile.py stamp-flags --out FILE
  ccfile.py stamp-env --out FILE
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CC = os.path.join(ROOT, 'src', 'c166cc', 'c166cc')


def list_c(src):
    out = []
    for sub in ('', 'boot'):
        d = os.path.join(src, sub) if sub else src
        if not os.path.isdir(d):
            continue
        for name in sorted(os.listdir(d)):
            if name.endswith('.c'):
                out.append(os.path.join(sub, name) if sub else name)
    return out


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


def _shadow_arg(src_dir, work):
    if os.path.isabs(src_dir):
        rel = src_dir.lstrip(os.sep)
        return work, rel, (rel, src_dir)
    return work, src_dir, None


def _rewrite(data, rewrite):
    if not rewrite or not data:
        return data
    rel, absolute = rewrite
    return data.replace(rel.encode(), absolute.encode())


def run_shadow(src_dir, keep_rel, keep_kind, stub, mode, extra):
    src_abs = src_dir if os.path.isabs(src_dir) else os.path.join(ROOT, src_dir)
    work = tempfile.mkdtemp(prefix='ccfile_')
    try:
        cwd, arg, rewrite = _shadow_arg(src_dir, work)
        dst = os.path.join(work, arg)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        _link_tree(src_abs, dst, keep_rel, keep_kind)
        if stub:
            _stub_asm(dst)
        img = None
        if mode == 'units':
            cmd = [CC] + extra + ['--units', arg]
            p = subprocess.run(cmd, cwd=cwd, capture_output=True)
        else:
            out = os.path.join(work, 'out.bin')
            cmd = [CC] + extra + ['--image', out, arg]
            p = subprocess.run(cmd, cwd=cwd, capture_output=True)
            img = open(out, 'rb').read() if os.path.exists(out) else b''
        return p.returncode, _rewrite(p.stdout, rewrite), _rewrite(p.stderr, rewrite), img
    finally:
        shutil.rmtree(work, ignore_errors=True)


def write_atomic(path, data):
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    fd, tmp = tempfile.mkstemp(prefix='.tmp', dir=os.path.dirname(os.path.abspath(path)))
    with os.fdopen(fd, 'wb') as f:
        f.write(data)
    os.replace(tmp, path)


def stamp(path, data):
    """Write data to path only when the content changed, so make sees no change otherwise."""
    if isinstance(data, str):
        data = data.encode()
    try:
        with open(path, 'rb') as f:
            if f.read() == data:
                return
    except OSError:
        pass
    write_atomic(path, data)


def save_run(prefix, rc, out, err, img):
    write_atomic(prefix + '.out', out)
    write_atomic(prefix + '.err', err)
    if img is not None:
        write_atomic(prefix + '.bin', img)
    write_atomic(prefix + '.rc', ('%d\n' % rc).encode())


def _records(text):
    parts = text.split('BEGIN\n')
    return ['BEGIN\n' + p for p in parts[1:]]


def _file_of(rec):
    for ln in rec.splitlines():
        if ln.startswith('file '):
            return ln[5:]
    return ''


def _read(path, binary=True):
    with open(path, 'rb') as f:
        return f.read()


def _rc(path):
    try:
        return int(_read(path).strip() or b'0')
    except OSError:
        return 2


def _combine_rc(rcs):
    return 0 if all(x == 0 for x in rcs) else (1 if all(x in (0, 1) for x in rcs) else max(rcs))


def _key(rel):
    return rel.replace('/', '__')


def combine_units(src, objdir, prefix, asm='asm'):
    src_abs = src if os.path.isabs(src) else os.path.join(ROOT, src)
    stdout, stderr, rcs = [], [], []
    for rel in list_c(src_abs):
        base = os.path.join(objdir, 'u', _key(rel))
        text = _read(base + '.out').decode('utf-8', 'replace')
        boot = rel.startswith('boot/')
        for rec in _records(text):
            f = _file_of(rec)
            if os.path.basename(f) == os.path.basename(rel) and (boot == ('/boot/' in f.replace('\\', '/'))):
                stdout.append(rec.encode('utf-8'))
        stderr.append(_read(base + '.err'))
        rcs.append(_rc(base + '.rc'))
    abase = os.path.join(objdir, 'u', asm)
    for rec in _records(_read(abase + '.out').decode('utf-8', 'replace')):
        if not _file_of(rec).endswith('.c'):
            stdout.append(rec.encode('utf-8'))
    stderr.append(_read(abase + '.err'))
    rcs.append(_rc(abase + '.rc'))
    write_atomic(prefix + '.out', b''.join(stdout))
    write_atomic(prefix + '.err', b''.join(stderr))
    write_atomic(prefix + '.rc', ('%d\n' % _combine_rc(rcs)).encode())
    return 0


def _parse_summary(stdout):
    m = re.search(rb'SW_VERSION (\d+): (\d+) functions, (\d+) bytes placed, (\d+) bytes left 0xFF', stdout or b'')
    if not m:
        return None
    return tuple(int(x) for x in m.groups())


def combine_image(src, objdir, prefix):
    src_abs = src if os.path.isabs(src) else os.path.join(ROOT, src)
    cs = list_c(src_abs)
    abase = os.path.join(objdir, 'i', 'asm')
    sbase = os.path.join(objdir, 'i', 'stub')
    merged = bytearray(_read(abase + '.bin'))
    stubimg = _read(sbase + '.bin')
    base = stubimg if stubimg else bytes([0xFF]) * len(merged)
    outs, errs, rcs = [], [], []
    for rel in cs:
        b = os.path.join(objdir, 'i', _key(rel))
        img = _read(b + '.bin')
        outs.append(_read(b + '.out'))
        errs.append(_read(b + '.err'))
        rcs.append(_rc(b + '.rc'))
        if len(img) != len(merged):
            continue
        for i, v in enumerate(img):
            if i < len(base) and v == base[i]:
                continue
            if merged[i] == 0xFF or merged[i] == v:
                merged[i] = v
    asm = _parse_summary(_read(abase + '.out'))
    stub = _parse_summary(_read(sbase + '.out'))
    stub_n = stub[1] if stub else 0
    funcs = asm[1] if asm else 0
    for o in outs:
        sm = _parse_summary(o)
        if sm:
            funcs += sm[1] - stub_n
    ver = asm[0] if asm else int(os.environ.get('SW_VERSION') or 430069)
    placed = sum(1 for b in merged if b != 0xFF)
    summary = 'SW_VERSION %d: %d functions, %d bytes placed, %d bytes left 0xFF\n' % (ver, funcs, placed, len(merged) - placed)
    rcs += [_rc(abase + '.rc'), _rc(sbase + '.rc')]
    stderr = b''.join(errs) + _read(abase + '.err')
    write_atomic(prefix + '.bin', bytes(merged))
    write_atomic(prefix + '.out', summary.encode())
    write_atomic(prefix + '.err', stderr)
    write_atomic(prefix + '.rc', ('%d\n' % _combine_rc(rcs)).encode())
    return 0


def _cpp_version():
    v = os.environ.get('SW_VERSION', '')
    # MS42 versions are written as 011025..0110C6 and are hexadecimal.
    return '0x' + v if v.startswith('0110') else v


def deps(src, rel, out, target):
    d = os.path.dirname(rel)
    inc = os.path.join(src, d) if d else src
    cmd = ['cpp', '-M', '-MP', '-MT', target, '-undef', '-nostdinc', '-DSW_VERSION=%s' % _cpp_version(),
           '-I', inc, '-I', src, os.path.join(src, rel)]
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True)
    if p.returncode != 0:
        sys.stderr.write(p.stderr.decode('utf-8', 'replace'))
        return p.returncode
    write_atomic(out, p.stdout)
    return 0


def stamp_binds(src, out, extra):
    p = subprocess.run([CC, '--binds', src], cwd=ROOT, capture_output=True)
    stamp(out, p.stdout)
    return 0


def stamp_flags(out):
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    import ccunits
    ff = ccunits.write_target_flags(ROOT)
    data = b''
    if ff:
        data = open(ff, 'rb').read()
        os.unlink(ff)
    stamp(out, data)
    return 0


def stamp_env(out):
    """Record the environment variables c166cc reads: SW_VERSION and its codegen switches."""
    names = {'SW_VERSION'}
    srcdir = os.path.join(ROOT, 'src', 'c166cc')
    for name in sorted(os.listdir(srcdir)):
        if name.endswith(('.c', '.h')):
            text = open(os.path.join(srcdir, name), errors='replace').read()
            names.update(re.findall(r'env_(?:on|int)\("(RVLEFT|[A-Z0-9_]+)"', text))
            names.update(re.findall(r'getenv\("([A-Z0-9_]+)"\)', text))
    names.discard('TMPDIR')
    lines = ['%s=%s' % (k, os.environ[k]) for k in sorted(names) if k in os.environ]
    stamp(out, '\n'.join(lines) + '\n')
    return 0


def main(argv):
    if not argv:
        sys.stderr.write(__doc__)
        return 2
    cmd = argv[0]
    extra = []
    if '--' in argv:
        i = argv.index('--')
        extra = argv[i + 1:]
        argv = argv[:i]
    opts = {}
    i = 1
    while i < len(argv):
        if argv[i].startswith('--') and i + 1 < len(argv):
            opts[argv[i][2:]] = argv[i + 1]
            i += 2
        else:
            i += 1
    src = opts.get('src', 'src/ms43')
    if cmd in ('units', 'image'):
        rel = opts['file']
        rc, out, err, img = run_shadow(src, rel, 'c', True, cmd, extra)
        save_run(opts['out'], rc, out, err, img)
        return 0 if rc in (0, 1) else rc
    if cmd in ('asm-units', 'asm-image', 'stub-image'):
        mode = 'units' if cmd == 'asm-units' else 'image'
        rc, out, err, img = run_shadow(src, '', 'asm', cmd == 'stub-image', mode, extra)
        save_run(opts['out'], rc, out, err, img)
        return 0 if rc in (0, 1) else rc
    if cmd == 'combine-units':
        return combine_units(src, opts['dir'], opts['out'], opts.get('asm', 'asm'))
    if cmd == 'combine-image':
        return combine_image(src, opts['dir'], opts['out'])
    if cmd == 'deps':
        return deps(src, opts['file'], opts['out'], opts['target'])
    if cmd == 'stamp-binds':
        return stamp_binds(src, opts['out'], extra)
    if cmd == 'stamp-flags':
        return stamp_flags(opts['out'])
    if cmd == 'stamp-env':
        return stamp_env(opts['out'])
    sys.stderr.write('ccfile.py: unknown command %s\n' % cmd)
    return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
