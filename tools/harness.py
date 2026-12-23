#!/usr/bin/env python3
"""Compile every function in src/ms43 and check it against published per-function sha256
digests (link/hashes.json). No stock image is read by default.

With STOCK=path (or STOCK=1 to use the local roms/ dump), also byte-compare each function
to that image and print the program-area match totals (optional local check).
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
sys.path.insert(0, HERE)
import ccunits, ms43_hashes as H

VER = int(os.environ.get('SW_VERSION', '430069'))
STOCK_PATHS = {430069: 'roms/MS430069.bin', 430037: 'roms/MS430037.bin'}

def stock_path():
    v = os.environ.get('STOCK')
    if not v or v in ('0', 'off', 'no', 'false'):
        return None
    if v in ('1', 'on', 'yes', 'true'):
        return os.path.join(ROOT, STOCK_PATHS[VER])
    return v if os.path.isabs(v) else os.path.join(ROOT, v)

def run(only=None, img=None, fun=None):
    digest = H.of(VER).get('functions') or {}
    rows = []
    for u in ccunits.load_units(os.path.join(ROOT, 'src', 'ms43')):
        base = os.path.basename(u['file'])
        if u['lang'] == 'asm':
            base = 'asm/' + base
        name = u['name']
        if only and name not in only and u.get('shown') not in only:
            continue
        st = u['status']
        if st == 'FILEERR':
            rows.append((base, name, 'ERROR', 0, 0, u['err'])); continue
        if st in ('ABSENT', 'UNGUARDED'):
            rows.append((base, name, st, 0, 0, u['err'])); continue
        if st in ('CCERR', 'ASMERR'):
            rows.append((base, name, st, 0, 0, u['err'])); continue
        code = u['code']
        rec = digest.get(name)
        why = ''
        ok = rec is not None and rec.get('sha256') == H.sha256(code) and rec.get('size') == len(code)
        if rec is None:
            why = 'no published digest'
        elif rec.get('sha256') != H.sha256(code):
            why = 'sha256 %s != published %s' % (H.sha256(code), rec['sha256'])
        elif rec.get('size') != len(code):
            why = 'size %d != published %d' % (len(code), rec['size'])
        stock_ok = None
        if img is not None:
            off = u['off']
            n = len(code)
            if fun is not None:
                info = fun.get('%05X' % off)
                if info is not None:
                    n = info['end'] - off
            orig = img[off:off + n]
            stock_ok = (len(orig) == n and orig == code) if n == len(code) else False
            if stock_ok is False:
                why = (why + '; ' if why else '') + 'differs from STOCK at 0x%05X (gen %d B, range %d B)' % (off, len(code), n)
        if ok and stock_ok is False:
            status = 'DIGEST_OK'
        elif ok:
            status = 'MATCH'
        else:
            status = 'DIFF' if rec else 'NEW'
        rows.append((base, name, status, len(code) if status in ('MATCH', 'DIGEST_OK') else 0, len(code), why))
    return rows

if __name__ == '__main__':
    only = set(a for a in sys.argv[1:] if not a.startswith('-')) or None
    img = fun = None
    sp = stock_path()
    if sp:
        if not os.path.isfile(sp):
            sys.stderr.write('STOCK=%s is not a file\n' % sp)
            sys.exit(2)
        img = open(sp, 'rb').read()
        import ms43_funcs
        fun = ms43_funcs.functions_of(img)
    rows = run(only, img, fun)
    ERR_STATES = ('ABSENT', 'UNGUARDED', 'ERROR', 'CCERR', 'ASMERR', 'FILEERR')
    nm = nd = ntry = nerr = 0
    seen = set()
    for f, n, st, m, t, why in rows:
        print('%-18s %-24s %-10s %5d  %s' % (f, n, st, t, why))
        if st in ERR_STATES:
            nerr += 1
            continue
        seen.add(n)
        ntry += 1
        if st == 'MATCH':
            nm += 1
        else:
            nd += 1
    digest = H.of(VER).get('functions') or {}
    missing = sorted(set(digest.keys()) - seen) if only is None else []
    extra = ''
    if nerr:
        extra += '; %d errors' % nerr
    if missing:
        extra += '; %d published digests missing' % len(missing)
        sys.stderr.write('ERROR: %d published digest(s) in link/hashes.json were not seen: %s%s\n' % (
            len(missing), ', '.join(missing[:10]), ' ...' if len(missing) > 10 else ''))
    print('digests: %d / %d source functions match link/hashes.json; %d differ%s' % (nm, ntry, nd, extra))
    rc = 0 if (nd == 0 and nerr == 0 and not missing) else 1
    if fun is not None:
        PROG_BYTES = sum(v['end'] - v['start'] for v in fun.values() if v['start'] >= 0x10000)
        nprog = sum(1 for v in fun.values() if v['start'] >= 0x10000)
        cover = set()
        cm = cb = am = ab = pf = 0
        digest = H.of(VER)['functions']
        for f, n, st, m, t, why in rows:
            if st != 'MATCH':
                continue
            rec = digest.get(n)
            if not rec:
                continue
            off = rec.get('off')
            if off is None:                       # a digest recorded without its address
                continue
            key = '%05X' % off
            if key not in fun:
                continue
            cover.update(range(off, off + t))
            if off >= 0x10000:
                pf += 1
                if f.startswith('asm/'):
                    am += 1; ab += t
                else:
                    cm += 1; cb += t
        _pc = set(a for a in cover if a >= 0x10000)
        print('  optional STOCK compare against %s' % sp)
        print('  program area only (start >= 0x10000, the %d functions): %d functions, %d bytes counted once = %.2f%%; boot-area matches: %d bytes counted once' % (
            nprog, pf, len(_pc), 100.0 * len(_pc) / PROG_BYTES if PROG_BYTES else 0, len(cover) - len(_pc)))
        print('  compiled from C: %d functions, %d bytes; hand-written asm: %d functions, %d bytes' % (cm, cb, am, ab))
        print('  matched bytes %d of %d in the %d program functions' % (len(_pc), PROG_BYTES, nprog))
    sys.exit(rc)
