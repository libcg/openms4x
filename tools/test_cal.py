#!/usr/bin/env python3
"""Round-trip and negative tests for the calibration tooling, using synthetic donors.
`python3 tools/test_cal.py` (or `make ms43-test`). Does not read a stock image or a donor collection.
"""
import contextlib, io, os, struct, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ms43cal as C
import ms43_merge_cal as M
import ms43_hashes as H
import ms43_build as B

R = {'pass': 0, 'fail': 0}

def check(name, cond, detail=''):
    R['pass' if cond else 'fail'] += 1
    print(('PASS ' if cond else 'FAIL ') + name + (' -- ' + detail if detail and not cond else ''))

def run_cli(args):
    out, err = io.StringIO(), io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
        rc = M.main(args)
    return rc, out.getvalue(), err.getvalue()

def synth_cal(version, *, ident=None, dataset=b'SYNTH001', tweak=None, tail_byte=None, ident_b=None):
    """A 64 KB window for flash 0x70000-0x7FFFF: ident, CRC range table, zero cal, FF tail + marker."""
    L = C.load_layout(version)
    cal = bytearray(C.CAL64_SIZE)
    ts = L['tail_sector']['start'] - C.CAL_BASE
    cal[ts:] = b'\xff' * (C.CAL64_SIZE - ts)
    mk = L['tail_marker']['addr'] - C.CAL_BASE
    cal[mk:mk + 4] = bytes.fromhex(L['tail_marker']['bytes'])
    ver = (ident or str(version).encode()).ljust(6, b'0')[:6]
    for r in L['ident']['cal_version_ascii']:
        a = r['addr'] - C.CAL_BASE
        cal[a:a + r['len']] = ver if ident_b is None or r['addr'] != ident_b[0] else ident_b[1]
    did = L['ident']['cal_dataset_id']
    cal[did['addr'] - C.CAL_BASE:did['addr'] - C.CAL_BASE + did['len']] = dataset[:did['len']].ljust(did['len'])
    # CRC range table from the layout
    crc = L['cal_crc16']
    ranges = [(int(a, 0) if isinstance(a, str) else int(a), int(b, 0) if isinstance(b, str) else int(b)) for a, b in crc['expected_ranges']]
    cal[crc['count_addr'] - C.CAL_BASE] = len(ranges)
    for i, (a, b) in enumerate(ranges):
        struct.pack_into('<II', cal, crc['entries_addr'] - C.CAL_BASE + 8 * i, a, b)
    if tweak:
        tweak(cal)
    if tail_byte is not None:
        cal[0xF100] = tail_byte
    return bytes(cal)

def main():
    tmp = tempfile.mkdtemp(prefix='ms43cal_')
    # --- source-only 430069 images (c166cc --image + zerocal); no stock
    rc = B.main(['--version', '430069'])
    check('build 430069: exit 0', rc == 0, str(rc))
    zc = open(os.path.join(C.ROOT, 'images', 'ms43_430069_zerocal.bin'), 'rb').read()
    code = open(os.path.join(C.ROOT, 'images', 'ms43_430069_code.bin'), 'rb').read()
    H69 = H.of(430069)
    check('build: size 512 KB / 0x70000 code', len(zc) == C.IMG_SIZE and len(code) == 0x70000)
    check('build: zero-cal cal region 0x70000-0x7EFFF all 0x00', not any(zc[0x70000:0x7F000]))
    check('build: tail sector = FF + marker 42244890 at 0x7FFF0',
          zc[0x7F000:0x7FFF0] == b'\xff' * 0xFF0 and zc[0x7FFF0:0x7FFF4].hex() == '42244890' and zc[0x7FFF4:] == b'\xff' * 12)
    check('build: code sha256 == published source_code', C.sha256(code) == H69['source_code'], C.sha256(code))
    check('build: zerocal sha256 == published source_zerocal', C.sha256(zc) == H69['source_zerocal'], C.sha256(zc))

    L = C.load_layout(430069)
    pz = os.path.join(tmp, 'ms43_430069_zerocal.bin')
    open(pz, 'wb').write(zc)
    donor = synth_cal(430069)
    p64 = os.path.join(tmp, 'cal64.bin'); open(p64, 'wb').write(donor)

    rc, o, e = run_cli(['--base', pz, '--donor', p64, '-o', os.path.join(tmp, 'm64.bin'), '--fix-checksums'])
    merged = open(os.path.join(tmp, 'm64.bin'), 'rb').read() if rc == 0 else b''
    check('CLI synthetic 64K donor: exit 0', rc == 0, e)
    check('merge copies ident into the image', merged[0x70008:0x7000E] == b'430069' if merged else False)
    check('merge keeps the source code region', merged[:0x70000] == zc[:0x70000] if merged else False)
    if merged:
        st, cm, _, _ = C.cal_crc16(merged, L)
        check('--fix-checksums: CRC16 valid', st == cm, 'stored %s computed %s' % (hex(st), hex(cm)))

    # refuse bad sizes
    for n in (65535, 65537, 262144, 524287, 100):
        pn = os.path.join(tmp, 'bad%d.bin' % n); open(pn, 'wb').write(b'\x00' * n)
        rc, o, e = run_cli(['--base', pz, '--donor', pn, '-o', os.path.join(tmp, 'x.bin')])
        check('refuse donor of %d bytes' % n, rc == 2 and 'neither' in e)

    for fill in (b'\xff', b'\x00'):
        pn = os.path.join(tmp, 'blank.bin'); open(pn, 'wb').write(fill * 0x10000)
        rc, o, e = run_cli(['--base', pz, '--donor', pn, '-o', os.path.join(tmp, 'x.bin')])
        check('refuse blank (0x%02X) 64K donor' % fill[0], rc == 2 and 'ident' in e)

    d37 = synth_cal(430037)
    p37 = os.path.join(tmp, 'd37.bin'); open(p37, 'wb').write(d37)
    rc, o, e = run_cli(['--base', pz, '--donor', p37, '-o', os.path.join(tmp, 'x.bin')])
    check('refuse 430037 donor into 430069 build', rc == 2 and '430037' in e and not os.path.exists(os.path.join(tmp, 'x.bin')))
    rc, o, e = run_cli(['--base', pz, '--donor', p37, '-o', os.path.join(tmp, 'forced.bin'), '--force'])
    check('--force overrides with loud warning', rc == 0 and 'FORCED' in e)

    # disagreeing idents
    bad = bytearray(donor)
    bad[0x42:0x48] = b'430000'
    pn = os.path.join(tmp, 'id.bin'); open(pn, 'wb').write(bad)
    rc, o, e = run_cli(['--base', pz, '--donor', pn, '-o', os.path.join(tmp, 'x.bin')])
    check('refuse when 0x70008 and 0x70042 idents disagree', rc == 2 and 'disagree' in e)

    # tuned donor: flip a byte in a CRC range, checksums stale, --fix-checksums repairs
    tun = bytearray(donor)
    tun[0x100] ^= 0x10
    pn = os.path.join(tmp, 'tuned.bin'); open(pn, 'wb').write(tun)
    rc, o, e = run_cli(['--base', pz, '--donor', pn, '-o', os.path.join(tmp, 'tuned_m.bin')])
    check('tuned donor: warns about CRC16, leaves bytes as the donor', rc == 0 and 'CRC16 mismatch' in e)
    rc, o, e = run_cli(['--base', pz, '--donor', pn, '-o', os.path.join(tmp, 'tuned_f.bin'), '--fix-checksums'])
    tf = open(os.path.join(tmp, 'tuned_f.bin'), 'rb').read()
    st, cm, _, _ = C.cal_crc16(tf, L)
    check('--fix-checksums: CRC16 now valid', st == cm)

    # tail data
    tail = synth_cal(430069, tail_byte=0x12)
    pn = os.path.join(tmp, 'tail.bin'); open(pn, 'wb').write(tail)
    rc, o, e = run_cli(['--base', pz, '--donor', pn, '-o', os.path.join(tmp, 'tl.bin')])
    check('donor tail data: warned and not copied', 'tail sector' in e and open(os.path.join(tmp, 'tl.bin'), 'rb').read()[0x7F100] == 0xFF)
    rc, o, e = run_cli(['--base', pz, '--donor', pn, '-o', os.path.join(tmp, 'tl2.bin'), '--copy-tail'])
    check('--copy-tail copies it', open(os.path.join(tmp, 'tl2.bin'), 'rb').read()[0x7F100] == 0x12)

    # other versions (source-only images + synthetic donor)
    for ver in (430037, 430055, 430056, 430064, 430066, 430070):
        tag = str(ver)[-2:]
        os.environ['SW_VERSION'] = str(ver)
        rc = B.main(['--version', str(ver)])
        check('build %d: exit 0' % ver, rc == 0, str(rc))
        zc_v = open(os.path.join(C.ROOT, 'images', 'ms43_%d_zerocal.bin' % ver), 'rb').read()
        code_v = open(os.path.join(C.ROOT, 'images', 'ms43_%d_code.bin' % ver), 'rb').read()
        Hv = H.of(ver)
        check('%d: code sha256 == published source_code' % ver, C.sha256(code_v) == Hv['source_code'])
        check('%d: zerocal sha256 == published source_zerocal' % ver, C.sha256(zc_v) == Hv['source_zerocal'])
        check('%d: zero-cal cal region zero' % ver, not any(zc_v[0x70000:0x7F000]))
        pz_v = os.path.join(tmp, 'z%s.bin' % tag); open(pz_v, 'wb').write(zc_v)
        p64_v = os.path.join(tmp, 'c%s.bin' % tag); open(p64_v, 'wb').write(synth_cal(ver))
        rc, o, e = run_cli(['--base', pz_v, '--donor', p64_v, '--version', str(ver), '-o', os.path.join(tmp, 'm%s.bin' % tag), '--fix-checksums'])
        check('%d: synthetic 64K donor merges' % ver, rc == 0, e)
        rc, o, e = run_cli(['--base', pz_v, '--donor', p64, '--version', str(ver), '-o', os.path.join(tmp, 'x.bin')])
        check('430069 donor refused by the %d build' % ver, rc == 2)

    print('\n%d passed, %d failed' % (R['pass'], R['fail']))
    return 1 if R['fail'] else 0

if __name__ == '__main__':
    sys.exit(main())
