"""Read per-routine records from c166cc --units."""
import os, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CC = os.path.join(ROOT, 'src', 'c166cc', 'c166cc')


class AnnLine(str):
    """An output line with the linker annotations c166cc attached to it (`ANN` records; the text is unchanged).
    `.ann` holds tuples:
      ('imm_near', value, 'swtab_XXXXX', 0)               jump-table base immediate
      ('imm_code', value, label, 0, addr|None)            segment offset of a label of the file (hand-written assembly);
                                                          addr: the label's address, whose segment may differ from the line's
      ('imm_addr?', value, name, page|None, base|None)    immediate equal to the address of `&name` (candidate)
      ('farptr_page?', value, name, base|None)            immediate equal to the EXTP page of such a far object
    base is the object's address in the SW_VERSION being built."""
    def __new__(cls, text, ann=()):
        s = str.__new__(cls, text)
        s.ann = tuple(ann)
        return s


def _opt_hex(t):
    return None if t == '-' else int(t, 16)


def _ann_record(f):
    """f = ['ANN', line, kind, value, name, page|-, base|-]"""
    kind, val, name = f[2], int(f[3], 16), f[4]
    if kind == 'imm_near':
        return (kind, val, name, 0)
    if kind == 'imm_code':
        return (kind, val, name, 0, _opt_hex(f[6]) if len(f) > 6 else None)
    if kind == 'imm_addr?':
        return (kind, val, name, _opt_hex(f[5]), _opt_hex(f[6]))
    return (kind, val, name, _opt_hex(f[6]))


def _attach(unit):
    anns = unit.pop('anns')
    for i, rec in anns:
        if 0 <= i < len(unit['lines']):
            l = unit['lines'][i]
            unit['lines'][i] = AnnLine(l, getattr(l, 'ann', ()) + (rec,))


def parse_units(text):
    units, cur = [], None
    for line in text.splitlines():
        if line == 'BEGIN':
            cur = {'lines': [], 'labs': [], 'tabs': [], 'code': b'', 'err': '', 'file': '',
                   'lang': '', 'name': '', 'shown': '', 'off': 0, 'run': None, 'dpp': None, 'status': '', 'anns': []}
            continue
        if cur is None:
            continue
        if line == 'END':
            _attach(cur)
            units.append(cur)
            cur = None
            continue
        if line.startswith('|'):
            cur['lines'].append(line[1:])
        elif line.startswith('file '):
            cur['file'] = line[5:]
        elif line.startswith('lang '):
            cur['lang'] = line[5:]
        elif line.startswith('name '):
            cur['name'] = line[5:]
        elif line.startswith('shown '):
            cur['shown'] = line[6:]
        elif line.startswith('off '):
            cur['off'] = int(line[4:], 16)
        elif line.startswith('run '):
            cur['run'] = int(line[4:], 16)     # compiled for this run address (the code is copied there)
        elif line.startswith('dpp '):
            cur['dpp'] = [int(x, 16) for x in line[4:].split()]
        elif line.startswith('status '):
            cur['status'] = line[7:]
        elif line.startswith('err'):
            cur['err'] = line[4:] if line.startswith('err ') else ''
        elif line.startswith('code '):
            h = line[5:].strip()
            cur['code'] = bytes.fromhex(h) if h else b''
        elif line.startswith('LAB '):
            name, pc = line[4:].split()
            cur['labs'].append((name, int(pc, 16)))
        elif line.startswith('ANN '):
            f = line.split()
            cur['anns'].append((int(f[1]), _ann_record(f)))
        elif line.startswith('TAB '):
            tid, idx, lab, word = line[4:].split()
            tname = tid if tid.startswith('swtab_') else 'swtab_%05X' % int(tid, 16)
            cur['tabs'].append((tname, int(idx), lab, int(word, 16)))
    return units


def write_target_flags(root=ROOT):
    """Derive per-file c166cc target flags from link/boot.ld and write them to a temp file (caller removes it)."""
    import tempfile
    boot_ld = os.path.join(root, 'link', 'boot.ld')
    if not os.path.isfile(boot_ld):
        return None
    lines = []
    seen = set()
    cur_org = 0
    for raw in open(boot_ld):
        ln = raw.split('#', 1)[0].strip()
        if not ln:
            continue
        w = ln.split()
        if w[0] == 'org' and len(w) == 2:
            cur_org = int(w[1], 0)
            continue
        if not w[0].endswith('.c'):
            continue
        fn = os.path.basename(w[0])
        if fn not in seen:
            seen.add(fn)
            lines.append('%s --icall 0x003040' % fn)
            lines.append('%s --far-long-helper 0x003046' % fn)
            if cur_org < 0x08000:
                lines.append('%s --no-fark2' % fn)
            else:
                lines.append('%s --dpp 0=0,2=2' % fn)
        if len(w) >= 3 and w[-1].startswith('run='):
            raddr = w[-1][4:]
            syms = [x[:-1] if x.endswith('?') else x for x in w[1:-1]]
            lines.append('%s --run %s:%s' % (fn, raddr, ','.join(syms)))
    # Level-2 safety-monitor / hardware-init modules built without XRAM register-drop optimization
    lines.append('hw_init.c --no-xrnp')
    lines.append('safety_monitor.c --no-xrnp')
    fd, path = tempfile.mkstemp(prefix='c166cc_flags_', suffix='.txt')
    with os.fdopen(fd, 'w') as fp:
        fp.write('\n'.join(lines) + '\n')
    return path


def _same_tree(a, b):
    """True when two source trees hold the same files with the same contents (src/ms43/data excluded)."""
    def walk(root):
        out = {}
        for dp, dns, fns in os.walk(root):
            rel = os.path.relpath(dp, root)
            if rel == 'data' or rel.startswith('data' + os.sep):
                dns[:] = []
                continue
            for fn in fns:
                p = os.path.join(dp, fn)
                out[os.path.normpath(os.path.join(rel, fn))] = p
        return out
    if not (os.path.isdir(a) and os.path.isdir(b)):
        return False
    fa, fb = walk(a), walk(b)
    if set(fa) != set(fb):
        return False
    for k in fa:
        with open(fa[k], 'rb') as x, open(fb[k], 'rb') as y:
            if x.read() != y.read():
                return False
    return True


def make_outputs(target, version):
    """Ask make to bring link/obj/<version> up to date; returns the object directory."""
    import subprocess
    make = os.environ.get('MAKE') or 'make'
    env = dict(os.environ, SW_VERSION=str(version))
    r = subprocess.run([make, '--no-print-directory', target, 'SW_VERSION=%d' % int(version)],
                       cwd=ROOT, env=env, close_fds=False, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    if r.returncode != 0:
        raise RuntimeError((r.stdout + r.stderr).decode('utf-8', 'replace').strip() or 'make %s failed' % target)
    return os.path.join(ROOT, 'link', 'obj', '%d' % int(version))


def load_units(src_dir):
    if not os.path.isfile(CC):
        raise RuntimeError('c166cc is not built (%s)' % CC)
    live = os.path.join(ROOT, 'src', 'ms43')
    src_abs = src_dir if os.path.isabs(src_dir) else os.path.join(ROOT, src_dir)
    version = os.environ.get('SW_VERSION', '430069')
    if os.path.realpath(src_abs) == os.path.realpath(live) or _same_tree(src_abs, live):
        obj = make_outputs('cc-units', version)
        rc = int(open(os.path.join(obj, 'units.rc')).read().strip())
        out = open(os.path.join(obj, 'units.out'), 'rb').read()
        err = open(os.path.join(obj, 'units.err'), 'rb').read().decode('utf-8', 'replace')
        if rc not in (0, 1):
            raise RuntimeError(err.strip() or 'c166cc --units failed')
        return parse_units(out.decode('utf-8', 'replace'))
    ff = write_target_flags(ROOT)
    try:
        extra = ['--file-flags', ff] if ff else []
        p = subprocess.run([CC] + extra + ['--units', src_dir], cwd=ROOT, capture_output=True, text=True)
    finally:
        if ff and os.path.exists(ff):
            os.unlink(ff)
    if p.returncode not in (0, 1):
        raise RuntimeError(p.stderr.strip() or 'c166cc --units failed')
    return parse_units(p.stdout)
