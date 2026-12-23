#!/usr/bin/env python3
"""ms43_carve: regenerate the local data sources src/ms43/data/seg1..6.ds (and data/430037/) from the local stock images
and the tracked carve lists link/carve/<version>/segN.carve, which hold only layout: object headers (name, kind, class,
legacy address), labels, directive kinds and counts, and the symbolic operands of instructions/words (names and
addends).  Every byte value, instruction and string comes from the stock image at generation time; nothing
stock-derived is in a carve list.

  python3 tools/ms43_carve.py gen [ROOT] [--out DIR]   write the .ds files (default: ROOT/src/ms43/data)
  python3 tools/ms43_carve.py check [ROOT] [--link]    regenerate into a temp dir and diff against the local files;
                                                       --link also links both versions from the regenerated copy (a temp
                                                       tree whose src/ms43/data is the regenerated one) and requires
                                                       stock_zerocal YES
  python3 tools/ms43_carve.py extract [ROOT]           (maintenance) rebuild the carve lists from the local .ds files;
                                                       refuses any line it cannot express as layout only

Carve list records (one per .ds line, runs compressed with *N):
  ; text        comment line, verbatim          E   empty line
  O rest        '.obj rest' header               L name   label line 'name:'
  I[ k=sym ...] instruction decoded at the current address; in operand k the address is written as the symbol sym
  B n           .db of n bytes                   W it,it  .dw words, each '.' / 'd' (value from the image, hex / decimal) or a symbol
  A n / Z n     .ascii / .asciz of n bytes       F sym / P sym   .far / .dp of a symbol
  D it,...      .dd                              X n      .fill n,<image byte>
"""
import os, re, sys, tempfile, subprocess, difflib

VERS = {'430069': (('roms/MS430069.bin',), ''), '430037': (('roms/MS430037.bin',), '430037/')}
SEGS = ['seg%d.ds' % i for i in range(1, 7)]
SYM_OP = re.compile(r'^(#|\[)?(@[A-Za-z0-9_:.]+([+-](0x[0-9A-Fa-f]+|\d+))?|[Ll]\w*_[0-9A-Fa-f]+([+-](0x[0-9A-Fa-f]+|\d+))?)(\])?$')
HEX = re.compile(r'0x[0-9A-Fa-f]+')
SYM_IT = re.compile(r'^(@[A-Za-z0-9_:.]+([+-](0x[0-9A-Fa-f]+|\d+))?|[Ll]\w*_[0-9A-Fa-f]+)$')


def c166mod(root):
    sys.path.insert(0, os.path.join(root, 'third-party', 'therudywolf-MS4X', 'tools'))
    import c166
    return c166


def ops(text):
    t = text.split(' ', 1)
    return t[0], (t[1].split(', ') if len(t) > 1 else [])


def esc(b):
    out = []
    for c in b:
        ch = chr(c)
        if ch == '"': out.append('\\"')
        elif ch == '\\': out.append('\\\\')
        elif 0x20 <= c < 0x7F: out.append(ch)
        else: out.append('\\x%02X' % c)
    return ''.join(out)


def unesc_len(s):
    s = re.sub(r'\\x[0-9A-Fa-f]{2}', 'x', s)
    return len(s.replace('\\"', '"').replace('\\\\', '\\'))


class Gen:
    def __init__(self, c166, img):
        self.c, self.img, self.p = c166, img, 0

    def insn(self, subs):
        d = self.c.decode(self.img, self.p)
        t = self.c.insn_text(d)
        self.p += d.size
        if not subs:
            return t
        m, o = ops(t)
        for k, v in subs.items():
            o[k] = v[1:] if v.startswith('!') else HEX.sub(lambda _m: v, o[k], count=1)
        return m + ' ' + ', '.join(o)

    def take(self, n):
        b = self.img[self.p:self.p + n]
        self.p += n
        return b


def expand(lines):
    for ln in lines:
        m = re.match(r'^(.*)\*(\d+)$', ln)
        if m and not ln.startswith(';'):
            for _ in range(int(m.group(2))):
                yield m.group(1)
        else:
            yield ln


def gen_file(c166, img, carve_lines):
    g = Gen(c166, img)
    out = []
    for r in expand(carve_lines):
        if r.startswith(';'):
            out.append(r); continue
        k, _, a = r.partition(' ')
        if k == 'E': out.append('')
        elif k == 'O':
            out.append('.obj ' + a)
            m = re.search(r'legacy=0x([0-9A-F]+)', a)
            g.p = int(m.group(1), 16)
        elif k == 'L': out.append(a + ':')
        elif k == 'I':
            subs = {}
            for it in a.split('\t') if a else []:
                i, _, v = it.partition('=')
                subs[int(i)] = v
            out.append('    ' + g.insn(subs))
        elif k == 'B': out.append('    .db ' + ','.join('0x%02X' % x for x in g.take(int(a))))
        elif k == 'W':
            its = []
            for it in a.split(','):
                w = g.take(2)
                v = w[0] | w[1] << 8
                its.append('0x%04X' % v if it == '.' else '%d' % v if it == 'd' else it)
            out.append('    .dw ' + ','.join(its))
        elif k == 'D':
            its = []
            for it in a.split(','):
                w = g.take(4)
                v = int.from_bytes(w, 'little')
                its.append('0x%08X' % v if it == '.' else '%d' % v if it == 'd' else it)
            out.append('    .dd ' + ','.join(its))
        elif k in ('A', 'Z'):
            b = g.take(int(a))
            out.append('    %s "%s"' % ('.ascii' if k == 'A' else '.asciz', esc(b[:-1] if k == 'Z' else b)))
        elif k == 'F': g.take(4); out.append('    .far ' + a)
        elif k == 'P': g.take(4); out.append('    .dp ' + a)
        elif k == 'R':
            n, _, t = a.partition('\t')
            g.take(int(n)); out.append(t)
        elif k == 'X':
            b = g.take(int(a))
            out.append('    .fill %d,0x%02X' % (int(a), b[0]))
        else:
            raise SystemExit('bad carve record %r' % r)
    return '\n'.join(out)


def extract_file(c166, img, text, where):
    g = Gen(c166, img)
    rec = []
    for no, ln in enumerate(text.split('\n'), 1):
        s = ln.strip()
        def bad(why):
            raise SystemExit('%s:%d: %s: %r' % (where, no, why, ln))
        if ln.startswith(';'):
            rec.append(ln); continue
        if not s:
            if ln: bad('whitespace line')
            rec.append('E'); continue
        if ln.startswith('.obj '):
            rec.append('O ' + ln[5:])
            g.p = int(re.search(r'legacy=0x([0-9A-F]+)', ln).group(1), 16); continue
        if re.match(r'^[A-Za-z_0-9.]+:$', ln):
            rec.append('L ' + ln[:-1]); continue
        if not ln.startswith('    ') or ln.startswith('     ') or ln != ln.rstrip():
            bad('layout')
        d, _, a = s.partition(' ')
        if re.match(r'^    \.d[dw] 0 +; .*filled at link time.*$', ln):
            rec.append('R %d\t%s' % (4 if d == '.dd' else 2, ln)); g.p += 4 if d == '.dd' else 2; continue
        if d == '.db':
            n = len(a.split(',')); r = 'B %d' % n
        elif d == '.dw':
            its = []
            for it in a.split(','):
                its.append('.' if re.match(r'^0x[0-9A-F]{4}$', it) else 'd' if re.match(r'^\d+$', it) else it)
                if its[-1] not in '.d' and not SYM_IT.match(it): bad('word item')
            r = 'W ' + ','.join(its)
        elif d == '.dd':
            its = []
            for it in a.split(','):
                its.append('.' if re.match(r'^0x[0-9A-F]{8}$', it) else 'd' if re.match(r'^\d+$', it) else it)
                if its[-1] not in '.d' and not SYM_IT.match(it): bad('dword item')
            r = 'D ' + ','.join(its)
        elif d in ('.ascii', '.asciz'):
            if not (a.startswith('"') and a.endswith('"')): bad('string')
            n = unesc_len(a[1:-1]) + (1 if d == '.asciz' else 0)
            r = '%s %d' % ('A' if d == '.ascii' else 'Z', n)
        elif d in ('.far', '.dp'):
            if not SYM_IT.match(a): bad('far/dp item')
            r = ('F ' if d == '.far' else 'P ') + a
        elif d == '.fill':
            r = 'X %d' % int(a.split(',')[0], 0)
        elif d.startswith('.'):
            bad('directive')
        else:
            p0 = g.p
            t = g.insn({})
            m0, o0 = ops(t); m1, o1 = ops(s)
            if m0 != m1 or len(o0) != len(o1): bad('instruction differs from the decoder (%s)' % t)
            subs = []
            for i, (x, y) in enumerate(zip(o0, o1)):
                if x != y:
                    hx = HEX.findall(x)
                    tok = None
                    if SYM_IT.match(y) and re.fullmatch(r'0x[0-9A-F]+(:0x[0-9A-F]+)?', x):
                        subs.append('%d=!%s' % (i, y)); continue
                    if hx:
                        pre, post = x.split(hx[0], 1)
                        if y.startswith(pre) and y.endswith(post) and len(y) > len(pre) + len(post):
                            tok = y[len(pre):len(y) - len(post)]
                    if tok is None or not SYM_IT.match(tok): bad('operand %d is not a symbol in place of an address (%s)' % (i, x))
                    subs.append('%d=%s' % (i, tok))
            r = 'I' + (' ' + '\t'.join(subs) if subs else '')
            rec.append(r); continue
        g2 = Gen(c166, img); g2.p = g.p
        line = gen_file(c166, img, ['O x legacy=0x%05X' % g.p, r]).split('\n')[1]
        if line != ln: bad('regenerates as %r' % line)
        n = {'B': lambda: int(r[2:]), 'W': lambda: 2 * len(r[2:].split(',')), 'D': lambda: 4 * len(r[2:].split(',')),
             'A': lambda: int(r[2:]), 'Z': lambda: int(r[2:]), 'F': lambda: 4, 'P': lambda: 4, 'X': lambda: int(r[2:])}[r[0]]()
        g.p += n
        rec.append(r)
    # run-length compress
    out = []
    for r in rec:
        if out and not r.startswith(';') and out[-1][0] == r:
            out[-1][1] += 1
        else:
            out.append([r, 1])
    return '\n'.join(r if n == 1 else '%s*%d' % (r, n) for r, n in out) + '\n'


def resolve_img(root, cands):
    for rel in cands:
        p = os.path.join(root, rel)
        if os.path.exists(p):
            return p
    return os.path.join(root, cands[0])


def files(root):
    for v, (cands, sub) in VERS.items():
        img = resolve_img(root, cands)
        for s in SEGS:
            yield v, img, os.path.join(root, 'src', 'ms43', 'data', sub, s), \
                os.path.join(root, 'link', 'carve', v, s.replace('.ds', '.carve')), sub + s


def gen(root, out):
    c166 = c166mod(root)
    n = 0
    for v, img, ds, cv, rel in files(root):
        if not os.path.exists(cv): continue
        if not os.path.exists(img): raise SystemExit('missing local stock image %s' % img)
        txt = gen_file(c166, open(img, 'rb').read(), open(cv).read().rstrip('\n').split('\n'))
        dst = os.path.join(out, rel)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        open(dst, 'w').write(txt)
        n += 1
    return n


def link_tree(root, data):
    """a temp tree that mirrors root (symlinks) except src/ms43/data (the regenerated copy) and the link outputs"""
    t = tempfile.mkdtemp(prefix='ms43carvelink_')
    for e in os.listdir(root):
        if e not in ('src', 'link'):
            os.symlink(os.path.join(root, e), os.path.join(t, e))
    os.mkdir(os.path.join(t, 'src'))
    for e in os.listdir(os.path.join(root, 'src')):
        if e != 'ms43':
            os.symlink(os.path.join(root, 'src', e), os.path.join(t, 'src', e))
    os.mkdir(os.path.join(t, 'src', 'ms43'))
    for e in os.listdir(os.path.join(root, 'src', 'ms43')):
        if e != 'data':
            os.symlink(os.path.join(root, 'src', 'ms43', e), os.path.join(t, 'src', 'ms43', e))
    os.symlink(data, os.path.join(t, 'src', 'ms43', 'data'))
    os.mkdir(os.path.join(t, 'link'))
    for e in os.listdir(os.path.join(root, 'link')):
        if e not in ('out', 'reports', 'cache', 'snap', 'snap430037'):
            os.symlink(os.path.join(root, 'link', e), os.path.join(t, 'link', e))
    return t


def link_check(root, data):
    import shutil
    src = os.path.join(root, 'src', 'ms43', 'data')
    for d, _, fs in os.walk(src):                 # local files the carve does not cover (the per-ECU boot_ecu.ds)
        for f in fs:
            rel = os.path.relpath(os.path.join(d, f), src)
            if not os.path.exists(os.path.join(data, rel)):
                os.makedirs(os.path.dirname(os.path.join(data, rel)), exist_ok=True)
                shutil.copy(os.path.join(d, f), os.path.join(data, rel))
    t = link_tree(root, data)
    ok = True
    for v in VERS:
        r = subprocess.run([sys.executable, os.path.join(t, 'tools', 'ms43_link.py'), 'all'], cwd=t,
                           env=dict(os.environ, SW_VERSION=v), capture_output=True, text=True)
        z = [l for l in r.stdout.split('\n') if 'stock_zerocal' in l]
        good = bool(z) and z[0].rstrip().endswith('YES')
        ok &= good
        print('link %s from the regenerated data: %s' % (v, z[0].strip() if z else 'no zerocal line (exit %d)' % r.returncode))
    return ok


def main():
    a = sys.argv[1:]
    mode = a.pop(0) if a else 'check'
    out = None
    if '--out' in a:
        i = a.index('--out'); out = a[i + 1]; del a[i:i + 2]
    a = [x for x in a if x != '--link']
    root = os.path.abspath(a[0] if a else os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
    if mode == 'extract':
        c166 = c166mod(root)
        for v, img, ds, cv, rel in files(root):
            if not os.path.exists(ds): continue
            os.makedirs(os.path.dirname(cv), exist_ok=True)
            open(cv, 'w').write(extract_file(c166, open(img, 'rb').read(), open(ds).read(), rel))
            print('extracted', rel)
    elif mode == 'gen':
        print('generated %d files' % gen(root, out or os.path.join(root, 'src', 'ms43', 'data')))
    elif mode == 'check':
        tmp = tempfile.mkdtemp(prefix='ms43carve_')
        gen(root, tmp)
        bad = 0
        for v, img, ds, cv, rel in files(root):
            if not os.path.exists(cv): continue
            g = open(os.path.join(tmp, rel)).read()
            l = open(ds).read() if os.path.exists(ds) else ''
            if g != l:
                bad += 1
                d = list(difflib.unified_diff(l.split('\n'), g.split('\n'), 'local/' + rel, 'carve/' + rel, lineterm='', n=0))
                print('\n'.join(d[:12]))
        print('carve check: %s (%s)' % ('OK, regeneration is identical to the local data sources' if not bad else '%d file(s) differ' % bad, tmp))
        if '--link' in a:
            a.remove('--link')
        if '--link' in sys.argv and not link_check(root, tmp):
            bad += 1
        sys.exit(1 if bad else 0)
    else:
        raise SystemExit(__doc__)


if __name__ == '__main__':
    main()
