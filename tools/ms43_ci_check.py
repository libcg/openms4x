#!/usr/bin/env python3
"""ms43_ci_check: ROM-free CI checks for one SW_VERSION (after tools/ms43_ci_stubs.py).

  python3 tools/ms43_ci_check.py [--version 430069|430037]

1. Harness: every C function must match its per-function sha256 in link/hashes.json.
   Hand-written asm is stubbed without a ROM, so asm units are only required to assemble.
2. Source-only image build (tools/ms43_build.py, MS43_DATA=0): code, boot sector and zerocal
   sha256 must match ci_source_code / ci_source_boot / ci_source_zerocal in link/hashes.json.
"""
import hashlib
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
sys.path.insert(0, HERE)
import ms43_hashes as H

VER = os.environ.get('SW_VERSION', '430069')


def sha(b):
    return hashlib.sha256(b).hexdigest()


def main(argv):
    ver = argv[argv.index('--version') + 1] if '--version' in argv else VER
    env = dict(os.environ, SW_VERSION=ver, MS43_DATA='0')
    bad = 0

    p = subprocess.run([sys.executable, os.path.join(HERE, 'harness.py')], cwd=ROOT, env=env,
                       capture_output=True, text=True)
    rows = [ln.split() for ln in p.stdout.splitlines() if ln.strip()]
    c_rows = [r for r in rows if len(r) >= 3 and not r[0].startswith('asm/') and not r[0].startswith('digests:')]
    c_bad = [r for r in c_rows if r[2] != 'MATCH']
    asm_err = [r for r in rows if len(r) >= 3 and r[0].startswith('asm/') and r[2] in ('ASMERR', 'ERROR', 'CCERR', 'FILEERR')]
    if not c_rows or c_bad or asm_err:
        bad = 1
        for r in (c_bad + asm_err)[:20]:
            print('FAIL', ' '.join(r))
        if not c_rows:
            sys.stderr.write(p.stdout + p.stderr)
    print('harness %s: %d / %d C functions match link/hashes.json' % (ver, len(c_rows) - len(c_bad), len(c_rows)))

    p = subprocess.run([sys.executable, os.path.join(HERE, 'ms43_build.py'), '--version', ver], cwd=ROOT, env=env,
                       capture_output=True, text=True)
    out = p.stdout + p.stderr
    hard = [ln for ln in out.splitlines() if ('ERROR' in ln and 'does not match published source_' not in ln)
            or 'Traceback' in ln or 'disagree' in ln]
    if hard or (p.returncode != 0 and not any('does not match published source_' in ln for ln in out.splitlines())):
        bad = 1
        sys.stderr.write(out)
    h = H.of(int(ver))
    code_p = os.path.join(ROOT, 'images', 'ms43_%s_code.bin' % ver)
    zero_p = os.path.join(ROOT, 'images', 'ms43_%s_zerocal.bin' % ver)
    if not (os.path.isfile(code_p) and os.path.isfile(zero_p)) or hard:
        print('image %s: FAIL (build did not produce images)' % ver)
        return 1
    code = open(code_p, 'rb').read()
    got = {'ci_source_code': sha(code), 'ci_source_boot': sha(code[:0x10000]),
           'ci_source_zerocal': sha(open(zero_p, 'rb').read())}
    for k, v in got.items():
        ok = h.get(k) == v
        bad |= not ok
        print('image %s %s: %s %s' % (ver, k, v, 'OK' if ok else 'MISMATCH (expected %s)' % h.get(k)))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
