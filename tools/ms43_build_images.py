#!/usr/bin/env python3
"""Wrap a 0x70000-byte code region in a 512 KB zero-cal image.

  images/ms43_<ver>_code.bin     the code region
  images/ms43_<ver>_zerocal.bin  code + calibration 0x70000-0x7EFFF = 0x00,
                                 tail sector 0xFF + marker 42 24 48 90 at 0x7FFF0

`--code` is a 0x70000-byte file or a 512 KB image whose calibration is ignored
(the linker output, or the file `make` already wrote). This tool does not read
a stock dump. To merge a calibration, use `make merge DONOR=...`.
"""
import argparse, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ms43cal as C
import ms43_hashes as H

def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--version', type=int, default=int(os.environ.get('SW_VERSION', 430069)))
    ap.add_argument('--code', default='', help='code region file (default: images/ms43_<ver>_code.bin)')
    ap.add_argument('--outdir', default=os.path.join(C.ROOT, 'images'))
    a = ap.parse_args(argv)
    L = C.load_layout(a.version)
    ce = L['code_region']['end'] + 1
    cpath = a.code or os.path.join(a.outdir, 'ms43_%d_code.bin' % a.version)
    if not os.path.isfile(cpath):
        print('ERROR: no code file %s (run `make` or `make link` first)' % cpath, file=sys.stderr)
        return 2
    d = open(cpath, 'rb').read()
    if len(d) == C.IMG_SIZE:
        d = d[:ce]
    if len(d) != ce:
        print('ERROR: code input must be 0x%X bytes (or 512 KB), got %d' % (ce, len(d)), file=sys.stderr)
        return 2
    code = d
    os.makedirs(a.outdir, exist_ok=True)
    cs, ceal = L['cal_region']['start'], L['cal_region']['end']
    zc = bytearray(C.IMG_SIZE)
    zc[:ce] = code
    mk = L['tail_marker']['addr']
    ts, te = L['tail_sector']['start'], L['tail_sector']['end']
    zc[ts:te + 1] = b'\xff' * (te + 1 - ts)
    zc[mk:mk + 4] = bytes.fromhex(L['tail_marker']['bytes'])
    zc = bytes(zc)
    assert not any(zc[cs:ceal + 1])
    p = lambda n: os.path.join(a.outdir, 'ms43_%d_%s.bin' % (a.version, n))
    open(p('code'), 'wb').write(code)
    open(p('zerocal'), 'wb').write(zc)
    print('code source      :', cpath)
    print('code             : %s  %s' % (p('code'), C.sha256(code)))
    print('zerocal          : %s  %s' % (p('zerocal'), C.sha256(zc)))
    return 0

if __name__ == '__main__':
    sys.exit(main())
