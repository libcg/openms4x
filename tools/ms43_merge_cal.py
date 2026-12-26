#!/usr/bin/env python3
"""Merge the calibration of an existing MS43 binary into a zero-cal build image.

  ms43_merge_cal.py --base images/ms43_430069_zerocal.bin --donor tuned.bin -o flash.bin
  ms43_merge_cal.py --base ... --donor cal_only_64k.bin -o flash.bin     (64 KB read of 0x70000-0x7FFFF)
  ms43_merge_cal.py --check-only --donor some.bin --version 430069        (validate a donor, write nothing)

Donor kinds are detected by size:
  524288 bytes  full 512 KB dump: flash 0x70000-0x7EFFF is taken from it (code region ignored; a warning
                reports how many code bytes differ from the build).
  65536 bytes   calibration-only read: file offset 0 == flash 0x70000 (the usual 64 KB
                calibration read), so file offset 0xF000-0xFFFF is the tail sector.
Anything else is refused.

Checks (see cal/README.md): size, version ident at 0x70008 and 0x70042 == the build's SW_VERSION, the
0x7FFF0 marker, CRC16 at 0x73FE0, monitor sum at 0x72FFC. Mismatches are WARNINGS and the donor bytes are
left untouched unless --fix-checksums is given. An ident mismatch is an ERROR (--force overrides).
Exit status: 0 ok, 1 ok-with-warnings (only with --strict), 2 refused.
"""
import argparse, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ms43cal as C


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--base', help='zero-cal image from the build (512 KB)')
    ap.add_argument('--donor', required=True, help='existing MS43 binary: 512 KB dump or 64 KB cal read')
    ap.add_argument('-o', '--out', help='merged image to write')
    ap.add_argument('--version', type=int, help='SW_VERSION layout (default: inferred from the base file name or 430069)')
    ap.add_argument('--fix-checksums', action='store_true', help='recompute cal monitor sum and CRC16 (default: warn only)')
    ap.add_argument('--copy-tail', action='store_true', help='also copy donor 0x7F000-0x7FFFF (persistent data)')
    ap.add_argument('--force', action='store_true', help='proceed past an ident/version mismatch (dangerous)')
    ap.add_argument('--check-only', action='store_true', help='validate the donor, write nothing')
    ap.add_argument('--strict', action='store_true', help='exit 1 when there are warnings')
    ap.add_argument('-q', '--quiet', action='store_true')
    a = ap.parse_args(argv)
    if not a.check_only:
        if not a.base:
            ap.error('--base is required unless --check-only')
        if not a.out:
            ap.error('-o/--out is required unless --check-only')
    try:
        has_base = bool(a.base)
        base = open(a.base, 'rb').read() if has_base else (b'\x00' * C.IMG_SIZE)
        detected = C.detect_base_version(base) if has_base else None
        ver = a.version
        if ver is None:
            if detected is not None:
                ver = detected
            elif os.environ.get('SW_VERSION'):
                try:
                    ver = int(os.environ['SW_VERSION'])
                except ValueError:
                    raise C.CalError('invalid SW_VERSION environment variable: %r' % os.environ['SW_VERSION'])
            else:
                ver = 430069
                if a.base:
                    for v in (430037, 430055, 430056, 430064, 430066, 430069, 430070):
                        if str(v) in os.path.basename(a.base):
                            ver = v
        elif detected is not None and detected != ver and not a.force:
            raise C.CalError('base image %s is SW_VERSION %d but --version %d was requested (use --force to override)' % (
                a.base, detected, ver))
        L = C.load_layout(ver)
        data = open(a.donor, 'rb').read()
        kind, cal64 = C.donor_to_cal64(data)
        print('donor: %s (%d bytes) -> %s, maps onto flash 0x70000-0x7FFFF  sha256 %s' % (a.donor, len(data), kind, C.sha256(data)[:16]))
        out, rep = C.merge(base, cal64, L, fix_checksums=a.fix_checksums, copy_tail=a.copy_tail, force=a.force,
                           check_only=(a.check_only and not has_base))
    except (C.CalError, OSError) as e:
        print('ERROR:', e, file=sys.stderr); return 2
    if kind == 'full-512K' and a.base and not a.check_only and not rep['errors']:
        nd = sum(1 for i in range(L['code_region']['end'] + 1) if data[i] != base[i])
        if nd:
            rep['warnings'].append('donor code region (0x0-0x6FFFF) differs from the build in %d bytes (patched/other firmware?); '
                                   'only the calibration is taken from the donor, the code stays as built. Calibration made for '
                                   'patched code may not work with this code.' % nd)
    inf = rep['info']
    if not a.quiet:
        print('idents:', inf.get('idents'))
        if 'crc16' in inf:
            c, m = inf['crc16'], inf['monitor_sum']
            print('cal CRC16 @0x73FE0: stored 0x%04X computed 0x%04X %s' % (c['stored'], c['computed'], 'OK' if c['stored'] == c['computed'] else 'MISMATCH'))
            print('monitor sum @0x72FFC: stored 0x%08X computed 0x%08X %s%s' % (m['stored'], m['computed'], 'OK' if m['stored'] == m['computed'] else 'MISMATCH',
                  '  (check disabled by cal switch 0x70E07)' if inf.get('monitor_check_disabled_by_cal') else ''))
    for w in rep['warnings']:
        print('WARNING:', w, file=sys.stderr)
    for x in rep['actions']:
        print('ACTION:', x)
    if rep['errors']:
        for e in rep['errors']:
            print('REFUSED:', e, file=sys.stderr)
        return 2
    if a.check_only:
        return 1 if (a.strict and rep['warnings']) else 0
    open(a.out, 'wb').write(out)
    print('wrote %s (%d bytes) sha256 %s' % (a.out, len(out), C.sha256(out)))
    return 1 if (a.strict and rep['warnings']) else 0


if __name__ == '__main__':
    sys.exit(main())
