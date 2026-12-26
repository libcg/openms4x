#!/usr/bin/env python3
"""Compile every function in src/ms43 and check it against published per-function sha256
digests (link/hashes.json). No stock image is read by default.

With STOCK=path (or STOCK=1 to use the local roms/ dump), also byte-compare each function
to that image and print the program-area match totals (optional local check).
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
sys.path.insert(0, HERE)
import ccunits, ms43_hashes as H

VER = int(os.environ.get('SW_VERSION', '430069'))
STOCK_PATHS = {430069: 'roms/MS430069.bin', 430066: 'roms/MS430066.bin', 430064: 'roms/MS430064.bin', 430056: 'roms/MS430056.bin', 430055: 'roms/MS430055.bin', 430070: 'roms/MS430070.bin', 430037: 'roms/MS430037.bin'}

def stock_path():
    v = os.environ.get('STOCK')
    if not v or v in ('0', 'off', 'no', 'false'):
        return None
    if v in ('1', 'on', 'yes', 'true'):
        return os.path.join(ROOT, STOCK_PATHS[VER])
    return v if os.path.isabs(v) else os.path.join(ROOT, v)

def _resolve_swtabs(units):
    """Resolve symbolic jump-table base immediates (#0xFFFF) using link/ms<VER>.ld so per-function digests
    and STOCK compares see the linked bytes without c166cc needing hardcoded jump-table addresses."""
    import struct
    import ms43_ld as LD, ms43_dslink as DL
    sys.path.insert(0, os.path.join(ROOT, 'third-party', 'therudywolf-MS4X', 'tools'))
    import c166
    DEFAULT_DPP = [0x1C, 0x3B, 0x10, 0x03]
    sc = LD.parse(os.path.join(ROOT, 'link', 'ms%d.ld' % VER))
    names = LD.source_names(os.path.join(ROOT, 'src', 'c166cc', 'c166cc'), os.path.join(ROOT, 'src', 'ms43'))
    brecs, _ = DL.load_boot(ROOT)
    for n, r in brecs.items():
        if getattr(r, 'prog', False):
            a69 = int(n.split('_', 1)[1], 16)
            r.legacy = a69 if VER == 430069 else LD._v_data(VER, a69, n, [])
    by_fn = {u['name']: u for u in units if u['status'] == 'OK'}
    tab_addr = {}
    jt_cur = None
    for st in sc.order:
        if st[0] == 'ds':
            r_ = brecs.get(st[2])
            jt_cur = (r_.legacy + r_.size) if (r_ is not None and getattr(r_, 'prog', False) and r_.legacy is not None) else None
        elif st[0] == 'jt':
            for nm in st[1]:
                u = by_fn.get(names.get(nm, nm))
                if not u or not u['tabs']:
                    continue
                ext = {}
                order = []
                for tname, idx, lab, _w in u['tabs']:
                    if tname not in ext:
                        order.append(tname)
                    ext[tname] = max(ext.get(tname, 0), idx + 1)
                for tname in order:
                    if jt_cur is not None:
                        tab_addr[tname] = jt_cur
                        jt_cur += 2 * ext[tname]
        else:
            jt_cur = None
    for u in units:
        if u['status'] != 'OK' or not u['code'] or not u['tabs']:
            continue
        buf = bytearray(u['code'])
        org = u['off'] if u.get('run') is None else u['run']
        pc = org
        for line in u['lines']:
            text = str(line).split(';')[0].strip()
            if not text or text.endswith(':'):
                continue
            size = c166.decode(buf, pc - org).size
            for an in getattr(line, 'ann', ()):
                if an[0] == 'imm_near' and an[1] == 0xFFFF and an[2] in tab_addr:
                    f = tab_addr[an[2]]
                    ph = f + (0x80000 if f >= 0x10000 else 0)
                    w = DEFAULT_DPP.index(ph >> 14)
                    near = (w << 14) | (ph & 0x3FFF)
                    buf[pc - org + size - 2:pc - org + size] = struct.pack('<H', near)
            pc += size
        u['code'] = bytes(buf)


def run(only=None, img=None, fun=None):
    digest = H.of(VER).get('functions') or {}
    rows = []
    units = ccunits.load_units(os.path.join(ROOT, 'src', 'ms43'))
    _resolve_swtabs(units)
    for u in units:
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
