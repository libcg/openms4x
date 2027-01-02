#!/usr/bin/env python3
"""ms42_extract_asm: generate local C166 assembly sources in src/ms42/asm/ and
src/ms42/boot/asm/ from the user's own stock MS42 512 KB firmware dumps and the
tracked structural carve lists in link/ms42_asm_carve/ (which hold ONLY
addresses, sizes, labels, directives, and symbolic operands — zero stock
opcodes, instruction mnemonics, or raw ROM bytes).

Usage:
  python3 tools/ms42_extract_asm.py [--images DIR] [--version 0110C6|0110AD|0110AB|011025|all] [--force]
"""
import argparse
import glob
import hashlib
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
CARVE_DIR = os.path.join(ROOT, 'link', 'ms42_asm_carve')
BOOT_OUT = os.path.join(ROOT, 'src', 'ms42', 'boot', 'asm')
APP_OUT = os.path.join(ROOT, 'src', 'ms42', 'asm')

VERSIONS = [
    ('0110C6', 'MS420110C6.bin'),
    ('0110AD', 'MS420110AD.bin'),
    ('0110AB', 'MS420110AB.bin'),
    ('011025', 'MS42011025.bin'),
]
VER_LIST = [v for v, _ in VERSIONS]
VER_FILE = dict(VERSIONS)
HEX = re.compile(r'0x[0-9A-Fa-f]+')


def c166mod():
    p = os.path.join(ROOT, 'third-party', 'therudywolf-MS4X', 'tools')
    if p not in sys.path:
        sys.path.insert(0, p)
    import c166
    return c166


def split_ops(text):
    t = text.split(None, 1)
    return t[0].lower(), ([x.strip() for x in t[1].split(',')] if len(t) > 1 else [])


def compress_records(recs):
    out = []
    for r in recs:
        if out and out[-1][0] == r and not r.startswith(';'):
            out[-1][1] += 1
        else:
            out.append([r, 1])
    return '\n'.join(r if n == 1 else '%s*%d' % (r, n) for r, n in out) + '\n'


def expand_records(lines):
    for ln in lines:
        ln = ln.rstrip('\r\n')
        if not ln or ln.startswith(';'):
            continue
        m = re.match(r'^(.*)\*(\d+)$', ln)
        if m:
            for _ in range(int(m.group(2))):
                yield m.group(1)
        else:
            yield ln


def norm_sfr_extr(c166, op, in_extr):
    if not in_extr:
        return op
    m = re.fullmatch(r'([A-Za-z_][A-Za-z0-9_]*)(\.\d+)?', op)
    if m and m.group(1) in c166.SFR_ADDR:
        a = c166.SFR_ADDR[m.group(1)]
        if 0xFE00 <= a <= 0xFFFF:
            return '0x%04X%s' % (a - 0x0E00, m.group(2) or '')
    m = re.fullmatch(r'\[([A-Za-z_][A-Za-z0-9_]*)\]', op)
    if m and m.group(1) in c166.SFR_ADDR:
        a = c166.SFR_ADDR[m.group(1)]
        if 0xFE00 <= a <= 0xFFFF:
            return '[0x%04X]' % (a - 0x0E00)
    return op


def decode_insn(c166, img, pc, subs, in_extr=False):
    d = c166.decode(img, pc)
    dec = c166.insn_text(d)
    m0, o0 = split_ops(dec)
    new_extr = int(o0[0].lstrip('#'), 0) if m0 == 'extr' else None
    ops = [norm_sfr_extr(c166, x, in_extr) for x in o0]
    for k, v in subs.items():
        ops[k] = v[1:] if v.startswith('!') else HEX.sub(lambda _m: v, ops[k], count=1)
    text = (m0 + ' ' + ', '.join(ops)) if ops else m0
    return text, d.size, new_extr


def parse_subs(rest):
    subs = {}
    if not rest:
        return subs
    for tok in rest.split(' '):
        if not tok:
            continue
        k, v = tok.split('=', 1)
        subs[int(k)] = v
    return subs


def gen_boot_section(c166, img, carve_lines):
    out = []
    pc = 0
    extr_rem = 0
    for r in expand_records(carve_lines):
        k, _, a = r.partition(' ')
        if k == 'O':
            # O 0xADDR SIZE NAME code asm [run=0xRUN] ; comment
            parts = a.split(None, 2)
            pc = int(parts[0], 16)
            hdr = parts[2]
            extr_rem = 0
            out.append('')
            out.append('.obj ' + hdr)
        elif k == 'L':
            out.append(a + ':')
        elif k == 'W':
            items = []
            for it in a.split(','):
                w = img[pc] | (img[pc + 1] << 8)
                pc += 2
                items.append('0x%04X' % w if it == '.' else it)
            out.append('    .dw ' + ', '.join(items))
        elif k == 'I':
            in_extr = extr_rem > 0
            if extr_rem > 0:
                extr_rem -= 1
            subs = parse_subs(a)
            text, sz, new_extr = decode_insn(c166, img, pc, subs, in_extr=in_extr)
            pc += sz
            if new_extr is not None:
                extr_rem = new_extr
            out.append('    ' + text)
        else:
            raise SystemExit('bad boot carve record: %r' % r)
    return '\n'.join(out)


def gen_app_section(c166, img, carve_lines):
    out = []
    pc = 0
    extr_rem = 0
    for r in expand_records(carve_lines):
        k, _, a = r.partition(' ')
        if k == 'F':
            # F 0xADDR SIZE f_ADDR: ; VER: 0xADDR
            parts = a.split(None, 2)
            pc = int(parts[0], 16)
            hdr = parts[2]
            extr_rem = 0
            out.append('')
            out.append(hdr)
        elif k == 'L':
            out.append(a + ':')
        elif k == 'S':
            out.append('.swtab ' + a)
        elif k == 'E':
            out.append('.endswtab')
        elif k == 'W':
            items = []
            for it in a.split(','):
                if it == '.':
                    w = img[pc] | (img[pc + 1] << 8)
                    pc += 2
                    items.append('0x%04X' % w)
                else:
                    items.append(it)
            out.append('    dw ' + ', '.join(items))
        elif k == 'I':
            in_extr = extr_rem > 0
            if extr_rem > 0:
                extr_rem -= 1
            subs = parse_subs(a)
            text, sz, new_extr = decode_insn(c166, img, pc, subs, in_extr=in_extr)
            pc += sz
            if new_extr is not None:
                extr_rem = new_extr
            out.append('    ' + text)
        else:
            raise SystemExit('bad app carve record: %r' % r)
    return '\n'.join(out)


def find_stock(image_dir, ver):
    if not image_dir:
        return None
    p = os.path.join(image_dir, VER_FILE[ver])
    return p if os.path.isfile(p) else None


def all_carve_inputs():
    paths = [os.path.abspath(__file__)]
    for d in ('boot',) + tuple(VER_LIST):
        p = os.path.join(CARVE_DIR, d)
        if os.path.isdir(p):
            for f in sorted(os.listdir(p)):
                if f.endswith('.carve'):
                    paths.append(os.path.join(p, f))
    return paths


def img_sha(data):
    return hashlib.sha256(data).hexdigest()[:16]


def is_up_to_date(image_dir, req_vers):
    app_stamp = os.path.join(APP_OUT, '.extracted')
    boot_stamp = os.path.join(BOOT_OUT, '.extracted')
    if not (os.path.isfile(app_stamp) and os.path.isfile(boot_stamp)):
        return False
    deps = all_carve_inputs()
    rom_shas = {}
    for v in VER_LIST:
        p = find_stock(image_dir, v)
        if p:
            deps.append(p)
            rom_shas[v] = img_sha(open(p, 'rb').read())
        elif v in req_vers:
            return False
    newest_dep = max(os.path.getmtime(p) for p in deps)
    if os.path.getmtime(app_stamp) < newest_dep or os.path.getmtime(boot_stamp) < newest_dep:
        return False
    have = {}
    for tok in open(app_stamp).read().split():
        if '=' in tok:
            k, val = tok.split('=', 1)
            have[k] = val
    for v in req_vers:
        if v not in have:
            return False
    for v, sha in rom_shas.items():
        if have.get(v) != sha:
            return False
    return True


def generate(imgs):
    c166 = c166mod()
    stamp_txt = ' '.join('%s=%s' % (v, img_sha(imgs[v][1])) for v in sorted(imgs)) + '\n'

    # 1. Boot assembly (.asm)
    os.makedirs(BOOT_OUT, exist_ok=True)
    # Clean stale .asm files not backed by current manifests
    boot_dir = os.path.join(CARVE_DIR, 'boot')
    boot_carves = sorted(glob.glob(os.path.join(boot_dir, '*.carve'))) if os.path.isdir(boot_dir) else []
    want_boot = set()
    for cv in boot_carves:
        base = os.path.basename(cv)
        # Support shared *.carve (decoded from 0110C6 or any available non-25 image, or per-version if named <name>.<ver>.carve)
        m = re.match(r'^(.+)\.(0110(?:C6|AD|AB|25))\.carve$', base)
        if m:
            want_boot.add(m.group(1) + '.asm')
        else:
            want_boot.add(base.replace('.carve', '.asm'))
    for old in glob.glob(os.path.join(BOOT_OUT, '*.asm')):
        if os.path.basename(old) not in want_boot:
            os.unlink(old)

    # Group boot carves by target .asm filename
    boot_groups = {}
    for cv in boot_carves:
        base = os.path.basename(cv)
        m = re.match(r'^(.+)\.(0110(?:C6|AD|AB|25))\.carve$', base)
        if m:
            asm_name, ver = m.group(1) + '.asm', m.group(2)
            boot_groups.setdefault(asm_name, []).append((ver, cv))
        else:
            asm_name = base.replace('.carve', '.asm')
            boot_groups.setdefault(asm_name, []).append((None, cv))

    any_img = imgs['0110C6'][1] if '0110C6' in imgs else next(iter(imgs.values()))[1]
    for asm_name, entries in sorted(boot_groups.items()):
        parts = ['; Auto-generated locally by tools/ms42_extract_asm.py from stock .bin. Do not commit.']
        for ver, cv in entries:
            if ver is None:
                parts.append(gen_boot_section(c166, any_img, open(cv).read().splitlines()))
            elif ver in imgs:
                parts.append('#if SW_VERSION == 0x' + ver)
                parts.append(gen_boot_section(c166, imgs[ver][1], open(cv).read().splitlines()))
                parts.append('#endif')
        parts.append('')
        open(os.path.join(BOOT_OUT, asm_name), 'w').write('\n'.join(parts))
    open(os.path.join(BOOT_OUT, '.extracted'), 'w').write(stamp_txt)

    # 2. App assembly (.s)
    os.makedirs(APP_OUT, exist_ok=True)
    all_s_names = set()
    for v in VER_LIST:
        d = os.path.join(CARVE_DIR, v)
        if os.path.isdir(d):
            for f in os.listdir(d):
                if f.endswith('.carve'):
                    all_s_names.add(f.replace('.carve', '.s'))
    for old in glob.glob(os.path.join(APP_OUT, '*.s')):
        if os.path.basename(old) not in all_s_names:
            os.unlink(old)

    for sname in sorted(all_s_names):
        cv_name = sname.replace('.s', '.carve')
        parts = ['; Auto-generated locally by tools/ms42_extract_asm.py from stock .bin. Do not commit.']
        for v in VER_LIST:
            if v not in imgs:
                continue
            cv_path = os.path.join(CARVE_DIR, v, cv_name)
            if not os.path.isfile(cv_path):
                continue
            _, img = imgs[v]
            body = gen_app_section(c166, img, open(cv_path).read().splitlines())
            parts.append('#if SW_VERSION == 0x' + v)
            parts.append(body)
            parts.append('#endif')
        parts.append('')
        open(os.path.join(APP_OUT, sname), 'w').write('\n'.join(parts))
    open(os.path.join(APP_OUT, '.extracted'), 'w').write(stamp_txt)

    print('ms42_extract_asm: generated %d boot + %d app assembly files for %s' % (
        len(boot_groups), len(all_s_names), ', '.join(sorted(imgs))))


def main():
    ap = argparse.ArgumentParser(description='Extract local MS42 C166 assembly files from stock .bin')
    ap.add_argument('--images', default=os.environ.get('MS42_IMAGES') or os.path.join(ROOT, 'roms'), help='Directory of local MS42 stock images (default: roms/)')
    ap.add_argument('--version', default='all', choices=VER_LIST + ['all'])
    ap.add_argument('--force', action='store_true')
    args = ap.parse_args()

    req_vers = VER_LIST if args.version == 'all' else [args.version]
    if not args.images or not os.path.isdir(args.images):
        sys.stderr.write(
            'ERROR: missing MS42 stock image directory (default: roms/; override with --images DIR or MS42_IMAGES).\n'
            'This repository does not include stock Siemens/BMW firmware bytes or assembly.\n'
        )
        return 1
    if not args.force and is_up_to_date(args.images, req_vers):
        return 0

    imgs = {}
    for v in VER_LIST:
        p = find_stock(args.images, v)
        if p:
            data = open(p, 'rb').read()
            if len(data) != 0x80000:
                sys.stderr.write('ERROR: %s has wrong size (%d; expected 524288)\n' % (p, len(data)))
                return 1
            imgs[v] = (p, data)

    missing = [v for v in req_vers if v not in imgs]
    if missing:
        sys.stderr.write('ERROR: missing local MS42 stock image(s) for %s in %s\n' % (', '.join(missing), args.images))
        return 1

    generate(imgs)
    return 0


if __name__ == '__main__':
    sys.exit(main())
