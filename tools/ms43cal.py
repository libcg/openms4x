#!/usr/bin/env python3
"""ms43cal: calibration-region helpers for the MS43 matching decompilation project.

Layout facts live in cal/layout/layout_<SW_VERSION>.json (one file per software version; the same tools serve every version that has a layout file).
Everything here is plain Python 3 (stdlib only).
"""
import hashlib, json, os, struct

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
LAYOUT_DIR = os.path.join(ROOT, 'cal', 'layout')
IMG_SIZE = 0x80000
CAL64_SIZE = 0x10000
CAL_BASE = 0x70000


class CalError(Exception):
    pass


def _h(v):
    return int(v, 0) if isinstance(v, str) else v


def _conv(o):
    """Convert every '0x..' string in the layout to int (except the marker bytes / names)."""
    if isinstance(o, dict):
        return {k: (v if k in ('bytes', 'name', 'source_path', 'sha256',
                               'status', '_comment', '_note') else _conv(v)) for k, v in o.items()}
    if isinstance(o, list):
        return [_conv(x) for x in o]
    if isinstance(o, str) and o.startswith('0x'):
        return int(o, 16)
    return o


def load_layout(version):
    p = os.path.join(LAYOUT_DIR, 'layout_%d.json' % int(version))
    if not os.path.exists(p):
        raise CalError('no layout for SW_VERSION %s (expected %s)' % (version, p))
    return _conv(json.load(open(p)))


def sha256(b):
    return hashlib.sha256(b).hexdigest()


# ---- checksums ------------------------------------------------------------------------------
def crc16_arc_seeded(data, seed):
    c = seed
    for byte in data:
        c ^= byte
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
    return c


def u16(b, a):
    return struct.unpack_from('<H', b, a)[0]


def u32(b, a):
    return struct.unpack_from('<I', b, a)[0]


class Img:
    """A 512 KB image view with a convenient absolute-address accessor."""
    def __init__(self, data):
        if len(data) != IMG_SIZE:
            raise CalError('expected a 512 KB image')
        self.b = data


def cal_crc16(img, L, cal_hdr=None):
    """Return (stored, computed, ranges_used, notes) for the cal CRC16. `img` is a 512 KB bytes-like.
    Ranges are read from the cal header inside `img` (count at count_addr, u32 start/end pairs)."""
    c = L['cal_crc16']
    notes = []
    n = img[c['count_addr']]
    if not 1 <= n <= 8:
        raise CalError('cal CRC range count byte at 0x%X is %d (not a sane 1..8)' % (c['count_addr'], n))
    rs = [struct.unpack_from('<II', img, c['entries_addr'] + 8 * i) for i in range(n)]
    for s, e in rs:
        if not (CAL_BASE <= s <= e < IMG_SIZE):
            raise CalError('cal CRC range 0x%X-0x%X is outside the flash cal bank' % (s, e))
    exp = [tuple(x) for x in c['expected_ranges']]
    if rs != exp:
        notes.append('cal-header CRC ranges %s differ from the layout %s' %
                     ([(hex(a), hex(b)) for a, b in rs], [(hex(a), hex(b)) for a, b in exp]))
    seed = img[c['seed_addr']] | img[c['seed_addr'] + 1] << 8
    data = b''.join(bytes(img[s:e + 1]) for s, e in rs)
    return u16(img, c['addr']), crc16_arc_seeded(data, seed), rs, notes


def cal_monitor_sum(img, L, ranges_src=None, use_layout_only=False):
    """Return (stored, computed, ranges, notes). Ranges + seed come from the CODE-region table in
    `ranges_src` (default: img itself; the merge tool passes the built image because the donor 64 KB
    file has no code region). Falls back to the layout when the table is not plausible."""
    m = L['cal_monitor_sum']
    notes = []
    exp = [tuple(x) for x in m['expected_ranges']]
    if use_layout_only:
        rs, seed = exp, 0xA5A5A5A5
    else:
        src = ranges_src if ranges_src is not None else img
        rs = [tuple(struct.unpack_from('<II', src, m['ranges_addr'] + 8 * i)) for i in range(m['range_count'])]
        seed = u32(src, m['seed_addr'])
        if rs != exp or seed != 0xA5A5A5A5:
            notes.append('code-region monitor table (ranges %s, seed 0x%08X) does not match the layout; using the layout'
                         % ([(hex(a), hex(b)) for a, b in rs], seed))
            rs, seed = exp, 0xA5A5A5A5
    t = seed
    for s, e in rs:
        t += sum(struct.unpack_from('<%dH' % ((e - s) // 2), img, s))
    return u32(img, m['addr']), t & 0xFFFFFFFF, rs, notes


# ---- donor handling -------------------------------------------------------------------------
def donor_to_cal64(data):
    """Detect the donor kind by size and return (kind, cal64) where cal64 is the 64 KB window that
    maps 1:1 onto flash 0x70000-0x7FFFF (file offset 0 == 0x70000)."""
    if len(data) == IMG_SIZE:
        return 'full-512K', bytes(data[CAL_BASE:IMG_SIZE])
    if len(data) == CAL64_SIZE:
        return 'cal-64K', bytes(data)
    raise CalError('donor size %d bytes is neither 524288 (full dump) nor 65536 (64 KB calibration read of '
                   '0x70000-0x7FFFF)' % len(data))


def cal_idents(cal64, L):
    out = []
    for r in L['ident']['cal_version_ascii']:
        a = r['addr'] - CAL_BASE
        out.append((r['addr'], cal64[a:a + r['len']]))
    return out


def check_donor(cal64, L, force=False):
    """Validate a donor's 64 KB window. Returns (errors, warnings, info)."""
    errs, warns, info = [], [], {}
    want = str(L['sw_version']).encode()
    idents = cal_idents(cal64, L)
    info['idents'] = [(hex(a), v.decode('latin-1')) for a, v in idents]
    found = set(v for a, v in idents)
    if all(len(v) == 6 and v[:4] == b'4300' and v.isdigit() for a, v in idents) is False:
        if all(set(v) <= {0xFF} or set(v) <= {0} for a, v in idents):
            errs.append('donor has no software-version ident at 0x70008/0x70042 (blank). Not a MS43 calibration read?')
        else:
            errs.append('donor ident at 0x70008/0x70042 is not a 4300xx version string: %s' % info['idents'])
    elif len(found) != 1:
        errs.append('donor idents at 0x70008 and 0x70042 disagree: %s' % info['idents'])
    elif found != {want}:
        errs.append('donor is software %s but this build is %s: the cal layout, CRC ranges and map addresses '
                    'differ between versions' % (list(found)[0].decode(), want.decode()))
    tail_marker = cal64[L['tail_marker']['addr'] - CAL_BASE:L['tail_marker']['addr'] - CAL_BASE + 4]
    info['tail_marker'] = tail_marker.hex()
    if tail_marker.hex() != L['tail_marker']['bytes']:
        warns.append('donor lacks the 0x7FFF0 "calibration programmed" marker (%s, expected %s)' %
                     (tail_marker.hex(), L['tail_marker']['bytes']))
    return errs, warns, info


def donor_tail_changed(cal64, L):
    t0 = L['tail_sector']['start'] - CAL_BASE
    t = cal64[t0:]
    mk = L['tail_marker']['addr'] - CAL_BASE - t0
    base = bytearray(b'\xff' * len(t)); base[mk:mk + 4] = bytes.fromhex(L['tail_marker']['bytes'])
    return [i + L['tail_sector']['start'] for i in range(len(t)) if t[i] != base[i]]


def merge(base, cal64, L, *, fix_checksums=False, copy_tail=False, force=False, check_only=False):
    """Merge the donor cal window into `base` (a 512 KB zero-cal image). Returns (image, report dict)."""
    if len(base) != IMG_SIZE:
        raise CalError('base image must be 512 KB')
    rep = {'errors': [], 'warnings': [], 'info': {}, 'actions': []}
    errs, warns, info = check_donor(cal64, L)
    rep['info'].update(info); rep['warnings'] += warns
    if errs:
        if force:
            rep['warnings'] += ['FORCED past: ' + e for e in errs]
        else:
            rep['errors'] += errs
            return None, rep
    cs, ce = L['cal_region']['start'], L['cal_region']['end']
    if not check_only and any(base[cs:ce + 1]):
        rep['warnings'].append('base cal region (0x%X-0x%X) is not zeroed; it is overwritten by the donor' % (cs, ce))
    out = bytearray(base)
    out[cs:ce + 1] = cal64[:ce + 1 - CAL_BASE]
    ts, te = L['tail_sector']['start'], L['tail_sector']['end']
    changed = donor_tail_changed(cal64, L)
    if copy_tail:
        out[ts:te + 1] = cal64[ts - CAL_BASE:]
        rep['actions'].append('copied donor tail sector 0x%X-0x%X (--copy-tail)' % (ts, te))
    elif changed:
        rep['warnings'].append('donor tail sector 0x%X-0x%X differs from the built (0xFF + marker) in %d bytes, first at 0x%X '
                               '(persistent data written by a running ECU, not calibration). NOT copied; use --copy-tail to keep it.'
                               % (ts, te, len(changed), changed[0]))
    # checksums
    out = bytes(out)
    st, cm, rs, notes = cal_crc16(out, L)
    rep['warnings'] += notes
    rep['info']['crc16'] = {'stored': st, 'computed': cm, 'ranges': [(hex(a), hex(b)) for a, b in rs]}
    mst, mcm, mrs, mnotes = cal_monitor_sum(out, L, ranges_src=base if _table_ok(base, L) else None, use_layout_only=check_only)
    rep['warnings'] += mnotes
    rep['info']['monitor_sum'] = {'stored': mst, 'computed': mcm, 'ranges': [(hex(a), hex(b)) for a, b in mrs]}
    sw = L['cal_monitor_sum']['disable_switch']
    disabled = out[sw['addr']] == sw['value']
    rep['info']['monitor_check_disabled_by_cal'] = disabled
    out = bytearray(out)
    # fix order: monitor sum first (it lies inside the CRC ranges), then the CRC16
    if mst != mcm:
        msg = 'cal monitor sum mismatch: stored 0x%08X, computed 0x%08X (0x%X)' % (mst, mcm, L['cal_monitor_sum']['addr'])
        if fix_checksums:
            struct.pack_into('<I', out, L['cal_monitor_sum']['addr'], mcm)
            rep['actions'].append('FIXED ' + msg)
        else:
            rep['warnings'].append(msg + (' (cal byte 0x70E07 == 0xA5 disables this check)' if disabled else
                                   ' - the DME will raise a calibration-monitor fault. Left unchanged; use --fix-checksums.'))
    if fix_checksums:
        st2, cm2, _, _ = cal_crc16(bytes(out), L)
        if st2 != cm2:
            struct.pack_into('<H', out, L['cal_crc16']['addr'], cm2)
            rep['actions'].append('FIXED cal CRC16: stored 0x%04X -> 0x%04X (0x%X)' % (st2, cm2, L['cal_crc16']['addr']))
    elif st != cm:
        rep['warnings'].append('cal CRC16 mismatch: stored 0x%04X, computed 0x%04X (0x%X) - the DME will flag a calibration '
                               'checksum fault. Left unchanged; use --fix-checksums.' % (st, cm, L['cal_crc16']['addr']))
    return bytes(out), rep


def _table_ok(base, L):
    m = L['cal_monitor_sum']
    exp = [tuple(x) for x in m['expected_ranges']]
    try:
        rs = [tuple(struct.unpack_from('<II', base, m['ranges_addr'] + 8 * i)) for i in range(m['range_count'])]
    except struct.error:
        return False
    return rs == exp and u32(base, m['seed_addr']) == 0xA5A5A5A5


def detect_base_version(base):
    """Detect SW_VERSION (430069 or 430037) from a 512 KB base image's code-region monitor table."""
    if len(base) != IMG_SIZE:
        return None
    matches = []
    for v in (430069, 430066, 430064, 430056, 430055, 430070, 430037):
        try:
            L = load_layout(v)
        except CalError:
            continue
        if _table_ok(base, L):
            matches.append(v)
    return matches[0] if len(matches) == 1 else None
