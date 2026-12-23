#!/usr/bin/env python3
"""Compile src/ms43 with c166cc and write a code image. No stock dump is read.

  images/ms43_<ver>_code.bin     0x70000 bytes. Each compiled or hand-written function is
                                 placed at its address. Bytes with no source stay 0xFF
                                 (program data objects when their sources are absent).  The boot
                                 sector 0x00000-0x0FFFF is linked from src/ms43/boot (link/boot.ld);
                                 its per-ECU reserved areas stay erased.
  images/ms43_<ver>_zerocal.bin  that code, calibration 0x70000-0x7EFFF zero, tail 0xFF
                                 with the 42 24 48 90 marker.

The published sha256 of these files is in link/hashes.json (source_code / source_zerocal).
"""
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import ms43cal as C

VER = int(os.environ.get('SW_VERSION', '430069'))
CODE_END = 0x70000
SRC = os.path.join(ROOT, 'src', 'ms43')
CC = os.path.join(ROOT, 'src', 'c166cc', 'c166cc')


def zerocal(code, version):
    L = C.load_layout(version)
    img = bytearray(C.IMG_SIZE)
    img[:CODE_END] = code
    ts, te = L['tail_sector']['start'], L['tail_sector']['end']
    img[ts:te + 1] = b'\xff' * (te + 1 - ts)
    mk = L['tail_marker']['addr']
    img[mk:mk + 4] = bytes.fromhex(L['tail_marker']['bytes'])
    return bytes(img)


def main(argv=None):
    if argv is None:
        argv = sys.argv[1:]
    version = VER
    if '--version' in argv:
        version = int(argv[argv.index('--version') + 1])
    os.environ['SW_VERSION'] = str(version)
    if not os.path.isfile(CC):
        sys.stderr.write('c166cc is not built (%s)\n' % CC)
        return 2
    outdir = os.path.join(ROOT, 'images')
    os.makedirs(outdir, exist_ok=True)
    code_path = os.path.join(outdir, 'ms43_%d_code.bin' % version)
    zero_path = os.path.join(outdir, 'ms43_%d_zerocal.bin' % version)
    r = subprocess.run([CC, '--image', code_path, SRC], cwd=ROOT)
    if r.returncode != 0:
        return r.returncode
    code = open(code_path, 'rb').read()
    # the source-only link of this SW_VERSION (no local data sources): boot sector, program-area C tables and every
    # compiled function in place.  c166cc --image must agree with it wherever the image has a byte.
    import json
    r = subprocess.run([sys.executable, os.path.join(HERE, 'ms43_link.py'), 'link', '--no-images'], cwd=ROOT,
                       env=dict(os.environ, SW_VERSION=str(version), MS43_DATA='0'), capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stdout + r.stderr)
        return r.returncode or 1
    lp = os.path.join(ROOT, 'link', 'out', 'ms%d_code.bin' % version if version == 430069 else os.path.join('%d' % version, 'ms%d_code.bin' % version))
    linked = open(lp, 'rb').read()[:CODE_END]
    bad = [a for a in range(len(code)) if code[a] != 0xFF and code[a] != linked[a]]
    if bad:
        sys.stderr.write('ERROR: c166cc --image and the source-only link disagree at 0x%05X\n' % bad[0])
        return 1
    boot = linked[:0x10000]
    code = linked
    open(code_path, 'wb').write(code)
    r = subprocess.run([sys.executable, os.path.join(HERE, 'ms43_link.py'), 'boot', '--out', os.devnull], cwd=ROOT,
                       env=dict(os.environ, SW_VERSION=str(version), MS43_DATA='0'), capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stdout + r.stderr)
        return r.returncode or 1
    bc = json.loads(r.stdout.strip().splitlines()[-1])
    print('boot     %d / %d B from src/ms43/boot (%.2f%%), reserved %s' % (bc['built'], bc['denom'], bc['pct'],
          ', '.join('%s 0x%05X+%d' % (nm, a, n) for a, n, nm in bc['reserved'])))
    zc = zerocal(code, version)
    open(zero_path, 'wb').write(zc)
    print('code    ', code_path, C.sha256(code))
    print('zerocal ', zero_path, C.sha256(zc))
    import ms43_hashes as H
    h = H.of(version)
    ok = True
    if h.get('source_code') and C.sha256(code) != h['source_code']:
        print('ERROR: code sha256 does not match published source_code', file=sys.stderr)
        ok = False
    if h.get('source_boot') and C.sha256(boot) != h['source_boot']:
        print('ERROR: boot sector sha256 does not match published source_boot', file=sys.stderr)
        ok = False
    if h.get('source_zerocal') and C.sha256(zc) != h['source_zerocal']:
        print('ERROR: zerocal sha256 does not match published source_zerocal', file=sys.stderr)
        ok = False
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
