#!/usr/bin/env python3
"""Compile src/ms42 for all four MS42 versions and compare with local images.

The firmware images are not in the repository. By default they are read from
roms/MS42<ver>.bin. Pass another directory or set MS42_IMAGES to override this. For each version, c166cc builds
src/ms42 with SW_VERSION=<ver> using link/ms42-v*-addrs.json and compares every
emitted function byte-for-byte at its exact file offset in that version's image.
A switch jump table's base address is left unresolved by the compiler (0xFFFF);
it is taken from the stock instruction and checked against the table words.
"""
import os
import sys
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CC = os.path.join(ROOT, 'src', 'c166cc', 'c166cc')
SRC = os.path.join(ROOT, 'src', 'ms42')

VERSIONS = [
    ('0110C6', 'MS420110C6.bin', 280744),
    ('0110AD', 'MS420110AD.bin', 267026),
    ('0110AB', 'MS420110AB.bin', 266928),
    ('011025', 'MS42011025.bin', 246640),
]

# Explicit non-code exclusions (everything outside these inside CODE_REGIONS
# must be covered by a C function or an asm carve manifest, or be reported):
#   - Pure 0xFF / 0x00 2-byte-aligned flash padding
#   - Boot interrupt vector table (0x00000..0x00228) and flash header/trailer (0x03350..0x04000)
#   - Loader header/trailer (0x08000..0x080EC, 0x0B4B6..0x0C000) and read-only lookup/ASCII tables
#   - Calibration data segment (0x40000..0x60000)
#   - Isolated 2-byte alignment stubs (single rets/reti/ret/jmpr <= 2 B)
CODE_REGIONS = [
    ('boot',   0x00228, 0x03350),
    ('loader', 0x080EC, 0x0B4B6),
    ('prog1',  0x10000, 0x40000),
    ('prog2',  0x60000, 0x78000),
]

# Documented read-only data tables embedded inside the 0x08000..0x0B4B6 loader ROM:
# ASCII part-number string ("657722540x"), SSC/PWM/RAM-test bitmask & pattern tables.
LOADER_RODATA_RANGES = {
    '0110C6': [
        (0x084CC, 0x084D8), (0x08CA0, 0x08CA6), (0x093B0, 0x093E0), (0x09428, 0x09448),
        (0x09662, 0x09672), (0x09910, 0x0991C), (0x09C06, 0x09C0E), (0x09E14, 0x09E1C),
        (0x0A20E, 0x0A218), (0x0A950, 0x0A95E), (0x0AAFC, 0x0AB0A), (0x0ACC2, 0x0ACD8),
        (0x0B3B2, 0x0B3D8),
    ],
    '0110AD': [
        (0x084B4, 0x084C2), (0x08C10, 0x08C16), (0x09320, 0x09350), (0x09398, 0x093B8),
        (0x095D2, 0x095E2), (0x09880, 0x0988C), (0x09B34, 0x09B3C), (0x09D1E, 0x09D26),
        (0x0A118, 0x0A122), (0x0A850, 0x0A85E), (0x0A9FC, 0x0AA0A), (0x0ABC2, 0x0ABD8),
        (0x0B2B2, 0x0B2D8),
    ],
    '0110AB': [
        (0x084B4, 0x084C2), (0x08C10, 0x08C16), (0x09320, 0x09350), (0x09398, 0x093B8),
        (0x095D2, 0x095E2), (0x09880, 0x0988C), (0x09B34, 0x09B3C), (0x09D1E, 0x09D26),
        (0x0A118, 0x0A122), (0x0A850, 0x0A85E), (0x0A9FC, 0x0AA0A), (0x0ABC2, 0x0ABD8),
        (0x0B2B2, 0x0B2D8),
    ],
    '011025': [
        (0x084B4, 0x084C2), (0x08C10, 0x08C16), (0x09320, 0x09350), (0x09398, 0x093B8),
        (0x095D2, 0x095E2), (0x09880, 0x0988C), (0x09B34, 0x09B3C), (0x09D1E, 0x09D26),
        (0x0A118, 0x0A122), (0x0A850, 0x0A85E), (0x0A9FC, 0x0AA0A), (0x0ABC2, 0x0ABD8),
        (0x0B2B2, 0x0B2D8),
    ],
}


def find_uncovered_code(ver, img, covered):
    ro = set()
    for s, e in LOADER_RODATA_RANGES.get(ver, ()):
        ro.update(range(s, e))
    gaps = []
    for rname, lo, hi in CODE_REGIONS:
        i = lo
        while i < hi:
            if covered[i] or i in ro:
                i += 1
                continue
            j = i
            while j < hi and not covered[j] and j not in ro:
                j += 1
            chunk = img[i:j]
            a, b = 0, len(chunk)
            while a + 2 <= b and chunk[a:a + 2] in (b'\xff\xff', b'\x00\x00'):
                a += 2
            while b - 2 >= a and chunk[b - 2:b] in (b'\xff\xff', b'\x00\x00'):
                b -= 2
            if b - a >= 4:
                gaps.append((rname, i + a, i + b))
            i = j
    return gaps


def parse_units(text):
    units = []
    cur = None
    for line in text.splitlines():
        if line == 'BEGIN':
            cur = {'name': '', 'shown': '', 'lang': '', 'off': 0, 'code': b'', 'status': '', 'err': '',
                   'lines': [], 'dpp': [], 'ann': [], 'tab': []}
        elif line == 'END':
            units.append(cur)
            cur = None
        elif cur is not None:
            if line.startswith('name '):
                cur['name'] = line[5:]
            elif line.startswith('shown '):
                cur['shown'] = line[6:]
            elif line.startswith('lang '):
                cur['lang'] = line[5:].strip()
            elif line.startswith('off '):
                cur['off'] = int(line[4:].strip(), 16)
            elif line.startswith('|'):
                cur['lines'].append(line[1:])
            elif line.startswith('dpp '):
                cur['dpp'] = [int(x, 16) for x in line[4:].split()]
            elif line.startswith('ANN '):
                cur['ann'].append(line[4:].split())
            elif line.startswith('TAB '):
                cur['tab'].append(line[4:].split())
            elif line.startswith('code '):
                h = line[5:].strip()
                cur['code'] = bytes.fromhex(h) if h else b''
            elif line.startswith('status '):
                cur['status'] = line[7:]
            elif line.startswith('err '):
                cur['err'] = line[4:]
    return units


def _insn_size(code, off):
    """Length of the C166 instruction at off: 2 or 4 bytes, fixed by its first byte."""
    global _BY_OP
    if _BY_OP is None:
        sys.path.insert(0, os.path.join(ROOT, 'third-party', 'therudywolf-MS4X', 'tools'))
        import c166
        _BY_OP = {op: size for op, (size, _dec) in c166.BY_OP.items()}
    return _BY_OP.get(code[off], 2)


_BY_OP = None


def resolve_jumptables(u, img):
    """Fill in the jump-table base immediates the compiler leaves as 0xFFFF.

    The compiler emits an add of 0xFFFF before a switch jump table and records
    the instruction as an imm_near annotation. The stock immediate at the same
    place gives the table's near address. The table is accepted only when every
    word equals the address of the case label the compiler assigned to it, so a
    function whose code differs elsewhere still fails the byte comparison.
    Returns the patched code, or None when the unit has no usable jump table.
    """
    anns = [a for a in u['ann'] if len(a) >= 4 and a[1] == 'imm_near']
    if not anns or not u['tab'] or len(u['dpp']) != 4:
        return None
    code = bytearray(u['code'])
    insn_of_line = {}
    n = 0
    for i, line in enumerate(u['lines']):
        t = line.strip()
        if not t or t.startswith(';') or t.endswith(':'):
            continue
        insn_of_line[i] = n
        n += 1
    offs = []
    o = 0
    while o < len(code):
        offs.append(o)
        o += _insn_size(code, o)
    if n != len(offs):
        return None
    for a in anns:
        li = int(a[0])
        tname = a[3]
        if li not in insn_of_line:
            return None
        o = offs[insn_of_line[li]]
        if _insn_size(code, o) != 4 or o + 4 > len(code):
            return None
        at = u['off'] + o
        near = img[at + 2] | (img[at + 3] << 8)
        page = u['dpp'][near >> 14]
        table = (page << 14) | (near & 0x3FFF)
        words = [t for t in u['tab'] if t[0] == tname]
        if not words:
            return None
        for t in words:
            k = int(t[1])
            want = int(t[3], 16)
            p = table + 2 * k
            if p + 2 > len(img) or (img[p] | (img[p + 1] << 8)) != want:
                return None
        code[o + 2] = near & 0xFF
        code[o + 3] = near >> 8
    return bytes(code)



def assemble_boot_asm(ver):
    """Assemble local src/ms42/boot/asm/*.asm objects for ver using c166.assemble.
    Returns list of (name, file_addr, code_bytes, err_or_None)."""
    import glob
    import re
    boot_dir = os.path.join(SRC, 'boot', 'asm')
    if not os.path.isdir(boot_dir):
        return []
    paths = sorted(glob.glob(os.path.join(boot_dir, '*.asm')))
    if not paths:
        return []
    sys.path.insert(0, os.path.join(ROOT, 'third-party', 'therudywolf-MS4X', 'tools'))
    import c166
    ver_int = int(ver, 16)
    results = []
    for path in paths:
        raw_lines = open(path).read().splitlines()
        # Preprocess #if SW_VERSION == 0x... / #else / #endif
        lines = []
        stack = [True]
        for ln in raw_lines:
            s = ln.strip()
            m = re.match(r'^#if\s+SW_VERSION\s*(==|!=)\s*(0x[0-9A-Fa-f]+|\d+)$', s)
            if m:
                op, val = m.group(1), int(m.group(2), 0)
                cond = (ver_int == val) if op == '==' else (ver_int != val)
                stack.append(stack[-1] and cond)
                continue
            if s == '#else':
                parent = stack[-2] if len(stack) >= 2 else True
                stack[-1] = parent and (not stack[-1])
                continue
            if s == '#endif':
                if len(stack) > 1:
                    stack.pop()
                continue
            if stack[-1]:
                lines.append(ln)
        # Split into .obj blocks
        objs = []
        cur = None
        for ln in lines:
            s = ln.strip()
            if not s or s.startswith(';'):
                continue
            if s.startswith('.obj '):
                # .obj NAME code asm [run=0xRUN] ; VER: 0xADDR
                m_addr = re.search(r';.*0x([0-9A-Fa-f]{4,5})', ln)
                if not m_addr:
                    results.append((os.path.basename(path), 0, b'', f'missing address comment on {s}'))
                    cur = None
                    continue
                addr = int(m_addr.group(1), 16)
                hdr = s.split(';')[0].strip().split()
                name = hdr[1]
                run = None
                for tok in hdr[2:]:
                    if tok.startswith('run='):
                        run = int(tok[4:], 0)
                cur = {'name': name, 'addr': addr, 'org': run if run is not None else addr, 'lines': []}
                objs.append(cur)
            elif cur is not None:
                # Normalize .dw/.db to dw/db for c166.assemble
                t = ln.lstrip()
                if t.startswith('.dw '):
                    cur['lines'].append('    dw ' + t[4:])
                elif t.startswith('.db '):
                    cur['lines'].append('    db ' + t[4:])
                else:
                    cur['lines'].append(ln)
        for o in objs:
            try:
                src_txt = '\n'.join(o['lines']) + '\n'
                code = c166.assemble(src_txt, org=o['org'])
                if isinstance(code, dict):
                    code = b''.join(chunk for _, chunk in sorted(code.items()))
                elif isinstance(code, list):
                    code = b''.join(chunk for _, chunk in sorted(code))
                results.append((o['name'], o['addr'], bytes(code), None))
            except Exception as ex:
                results.append((o['name'], o['addr'], b'', f'{os.path.basename(path)} {o["name"]}: {ex}'))
    return results


def check_version(ver, img, denom):
    env = dict(os.environ)
    env['SW_VERSION'] = ver
    make = os.environ.get('MAKE') or 'make'
    m = subprocess.run([make, '--no-print-directory', 'ms42-cc-units', 'SW_VERSION=%s' % ver],
                       cwd=ROOT, env=env, close_fds=False, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    obj = os.path.join(ROOT, 'link', 'obj', 'ms42-%s' % ver)
    class P:
        pass
    proc = P()
    if m.returncode != 0:
        proc.returncode = m.returncode
        proc.stdout = ''
        proc.stderr = (m.stdout + m.stderr).decode('utf-8', 'replace')
    else:
        proc.returncode = int(open(os.path.join(obj, 'ms42-units.rc')).read().strip())
        proc.stdout = open(os.path.join(obj, 'ms42-units.out'), 'rb').read().decode('utf-8', 'replace')
        proc.stderr = open(os.path.join(obj, 'ms42-units.err'), 'rb').read().decode('utf-8', 'replace')
    units = parse_units(proc.stdout + proc.stderr)
    ok = 0
    absent = 0
    bad = 0
    covered = bytearray(len(img))
    mismatches = []
    seen_names = set()
    seen_addrs = {}
    if proc.returncode != 0 and not units:
        mismatches.append(f'CC_FAIL {ver} rc={proc.returncode} {(proc.stderr or proc.stdout).strip()[:200]}')
        bad += 1
    for u in units:
        if u['status'] == 'FILEERR':
            mismatches.append(f'FILEERR {ver} {u["err"]}')
            bad += 1
            continue
        name = u['name']
        if not (name.startswith('f_') or name.startswith('n_')):
            continue
        if u['status'] == 'ABSENT' or (ver != '0110C6' and u['status'] == 'CCERR' and 'NoCounterpart:' in u['err']):
            absent += 1
            continue
        nkey = (u['lang'], name)
        if nkey in seen_names:
            mismatches.append(f'DUPLICATE {ver} {name} ({u["shown"]})')
            bad += 1
            continue
        seen_names.add(nkey)
        if u['status'] != 'OK' or not u['code']:
            mismatches.append(f'COMPILE {ver} {name} ({u["shown"]}) {u["status"]} {u["err"]}')
            bad += 1
            continue
        addr = u['off']
        if ver == '0110C6' and addr in seen_addrs:
            mismatches.append(f'DUPLICATE_ADDR {ver} {name}->{u["shown"]}@{addr:05X} (already matched by {seen_addrs[addr]})')
            bad += 1
            continue
        code = u['code']
        stock = img[addr:addr + len(code)]
        if stock != code and u['tab']:
            patched = resolve_jumptables(u, img)
            if patched is not None:
                code = patched
                stock = img[addr:addr + len(code)]
        if stock != code:
            mismatches.append(f'MISMATCH {ver} {name}->{u["shown"]}@{addr:05X} stock={stock.hex()} cc={code.hex()}')
            bad += 1
            continue
        ok += 1
        if addr not in seen_addrs:
            seen_addrs[addr] = name
        covered[addr:addr + len(code)] = b'\x01' * len(code)
    for bname, baddr, bcode, berr in assemble_boot_asm(ver):
        if berr is not None:
            mismatches.append(f'BOOTASM {ver} {bname} {berr}')
            bad += 1
            continue
        if baddr in seen_addrs:
            mismatches.append(f'DUPLICATE_ADDR {ver} {bname}@{baddr:05X} (already matched by {seen_addrs[baddr]})')
            bad += 1
            continue
        stock = img[baddr:baddr + len(bcode)]
        if stock != bcode:
            mismatches.append(f'MISMATCH {ver} boot/{bname}@{baddr:05X} stock={stock.hex()} cc={bcode.hex()}')
            bad += 1
            continue
        ok += 1
        seen_addrs[baddr] = bname
        covered[baddr:baddr + len(bcode)] = b'\x01' * len(bcode)
    matched_bytes = sum(covered)
    uncovered = find_uncovered_code(ver, img, covered)
    uncov_bytes = sum(e - s for _, s, e in uncovered)
    pct = 100.0 * matched_bytes / denom if denom else 0.0
    print(f'{ver}: {ok} matching ({absent} unmapped), {matched_bytes} / {denom} bytes ({pct:.2f}%), failures {bad}')
    if uncovered:
        desc = ', '.join(f'{r}:{s:05X}..{e:05X}({e - s}B)' for r, s, e in uncovered)
        print(f'  UNCOVERED {ver} ({len(uncovered)} gaps, {uncov_bytes} B): {desc}')
    for m in mismatches[:20]:
        print(' ', m)
    if len(mismatches) > 20:
        print(f'  ... and {len(mismatches) - 20} more')
    return bad


def main():
    args = sys.argv[1:]
    only = None
    if '--version' in args:
        i = args.index('--version')
        only = args[i + 1]
        args = args[:i] + args[i + 2:]
    image_dir = None
    if '--images' in args:
        i = args.index('--images')
        image_dir = args[i + 1]
        args = args[:i] + args[i + 2:]
    if args:
        image_dir = args[0]
    if not image_dir:
        image_dir = os.environ.get('MS42_IMAGES') or os.path.join(ROOT, 'roms')
    if not image_dir or not os.path.isdir(image_dir):
        print('usage: ms42_match.py [--version VER] [--images DIR] [directory of local MS42 images (default: roms/)]')
        return 2
    subprocess.check_call(['make', '-C', os.path.join(ROOT, 'src', 'c166cc')], stdout=subprocess.DEVNULL)
    total_bad = 0
    for ver, fname, denom in VERSIONS:
        if only and ver != only:
            continue
        path = os.path.join(image_dir, fname)
        if not os.path.isfile(path):
            print('missing', path)
            return 2
        img = open(path, 'rb').read()
        bad = check_version(ver, img, denom)
        total_bad += bad
    return 1 if total_bad else 0


if __name__ == '__main__':
    sys.exit(main())
