#!/usr/bin/env python3
"""ms43_extract_asm: generate local C166 assembly sources in src/ms43/asm/ and
src/ms43/boot/asm/ from the user's own stock MS430069 / MS430037 512 KB firmware
dumps and the tracked structural carve lists in link/asm_carve/ (which hold ONLY
addresses, labels, directives, and symbolic operands — zero stock opcodes,
instruction mnemonics, or raw ROM bytes).

Usage:
  python3 tools/ms43_extract_asm.py [--version 430069|430037|all] [--force]
  python3 tools/ms43_extract_asm.py --extract   (maintenance: rebuild link/asm_carve/)
"""
import argparse
import glob
import os
import re
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
sys.path.insert(0, HERE)
import ms43_hashes as H
import ms43_stock as S
CARVE_DIR = os.path.join(ROOT, 'link', 'asm_carve')
BOOT_OUT = os.path.join(ROOT, 'src', 'ms43', 'boot', 'asm')
APP_OUT = os.path.join(ROOT, 'src', 'ms43', 'asm')

HEX = re.compile(r'0x[0-9A-Fa-f]+')


def c166mod():
    p = os.path.join(ROOT, 'third-party', 'therudywolf-MS4X', 'tools')
    if p not in sys.path:
        sys.path.insert(0, p)
    import c166
    return c166


IMAGES_DIR = None


def find_stock(ver, override=None):
    if override:
        return override if os.path.isfile(override) else None
    env = os.environ.get('STOCK_' + ver)
    if env and os.path.isfile(env):
        return env
    if IMAGES_DIR:
        p = os.path.join(IMAGES_DIR, 'MS%s.bin' % ver)
        return p if os.path.isfile(p) else None
    for rel in S.stock_candidates(ver):
        p = os.path.join(ROOT, rel)
        if os.path.isfile(p):
            return p
    return None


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
        if ln.startswith(';'):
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


# ---- Boot assembly (.asm) generation & extraction ----

def gen_boot_file(c166, img, carve_lines):
    out = ['; Auto-generated locally by tools/ms43_extract_asm.py from stock .bin. Do not commit.']
    pc = 0
    for r in expand_records(carve_lines):
        k, _, a = r.partition(' ')
        if k == 'INC':
            out.append('.include "%s"' % a)
        elif k == 'O':
            addr_s, _, hdr = a.partition(' ')
            pc = int(addr_s, 16)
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
            subs = parse_subs(a)
            text, sz, _ = decode_insn(c166, img, pc, subs)
            pc += sz
            out.append('    ' + text)
        else:
            raise SystemExit('bad boot carve record: %r' % r)
    out.append('')
    return '\n'.join(out)


def extract_boot(c166, img):
    sys.path.insert(0, HERE)
    import ms43_ds as D

    boot_carve_dir = os.path.join(CARVE_DIR, 'boot')
    os.makedirs(boot_carve_dir, exist_ok=True)
    shutil.copyfile(os.path.join(BOOT_OUT, 'boot.inc'), os.path.join(boot_carve_dir, 'boot.inc'))

    asm_files = sorted(glob.glob(os.path.join(BOOT_OUT, '*.asm')))
    objs, equ = D.load_asm(asm_files, 430069)
    objs_by_file = {}
    for o in objs:
        objs_by_file.setdefault(os.path.basename(o.file), []).append(o)

    for path in asm_files:
        fname = os.path.basename(path)
        f_objs = objs_by_file.get(fname, [])
        recs = [
            '; Structural layout for src/ms43/boot/asm/%s (zero stock opcodes or ROM bytes).' % fname,
            '; Regenerate locally from your stock .bin with: make ms43-extract',
            'INC boot.inc',
        ]
        for o in f_objs:
            pc = o.doc69
            assert pc is not None, 'missing doc69 for %s' % o.name
            recs.append('O 0x%05X %s %s %s    ; 430069: 0x%05X' % (pc, o.name, o.kind, o.cls, pc))
            for no, ln in o.items:
                s = ln.split(';')[0].strip()
                if not s:
                    continue
                if s.endswith(':'):
                    recs.append('L ' + s[:-1])
                    continue
                if s.startswith('.dw '):
                    its = [x.strip() for x in s[4:].split(',')]
                    w_its = []
                    for it in its:
                        if it in ('LOADER_TAG_1', 'LOADER_TAG_2') or re.fullmatch(r'0x[0-9A-Fa-f]+', it):
                            w_its.append('.')
                        else:
                            w_its.append(it)
                        pc += 2
                    recs.append('W ' + ','.join(w_its))
                    continue
                # Instruction
                d = c166.decode(img, pc)
                dec = c166.insn_text(d)
                pc += d.size
                m0, o0 = split_ops(dec)
                m1, o1 = split_ops(s)
                if m0 != m1 or len(o0) != len(o1):
                    raise SystemExit('boot %s:%d mismatch: %r vs %r' % (fname, no, s, dec))
                subs = []
                for k, (x, y) in enumerate(zip(o0, o1)):
                    if x != y:
                        # Only allow symbolic substitutions (labels, @syms, equs)
                        if not (('@' in y) or re.fullmatch(r'L_\d+', y) or any(e in y for e in equ) or re.match(r'^(#|\[)?[A-Za-z_]', y)):
                            raise SystemExit('boot %s:%d non-symbolic sub %r -> %r' % (fname, no, x, y))
                        subs.append('%d=!%s' % (k, y))
                recs.append('I' + ((' ' + ' '.join(subs)) if subs else ''))
        out_path = os.path.join(boot_carve_dir, fname.replace('.asm', '.carve'))
        open(out_path, 'w').write(compress_records(recs))
    print('extracted %d boot carve files + boot.inc into link/asm_carve/boot/' % len(asm_files))


# ---- Application assembly (.s) generation & extraction ----

def preprocess_s(text, ver):
    out = []
    stack = [True]
    for ln in text.splitlines():
        s = ln.strip()
        m = re.match(r'^#if\s+SW_VERSION\s*(==|!=)\s*(\d+)$', s)
        if m:
            op, val = m.group(1), int(m.group(2))
            cond = (ver == val) if op == '==' else (ver != val)
            stack.append(stack[-1] and cond)
            continue
        if s == '#else':
            parent = stack[-2] if len(stack) >= 2 else True
            stack[-1] = parent and (not stack[-1])
            continue
        if s == '#endif':
            stack.pop()
            continue
        if stack[-1]:
            out.append(ln)
    return out


def is_symbolic_op(y, x):
    if y == x:
        return False
    y_nohex = HEX.sub('', y)
    x_nohex = HEX.sub('', x)
    if y_nohex == x_nohex:
        return False
    if re.fullmatch(r'[#\[\]\+\-0-9\s]+', y_nohex) and re.fullmatch(r'[#\[\]\+\-0-9\s]+', x_nohex):
        return False
    if re.fullmatch(r'0x[0-9A-Fa-f]+\.\d+', y) and re.fullmatch(r'[A-Za-z0-9_]+\.\d+', x):
        return False
    if re.fullmatch(r'\[?0x[0-9A-Fa-f]+\]?', y) and re.fullmatch(r'\[?[A-Za-z0-9_]+\]?', x):
        return False
    return True


def gen_app_section(c166, img, carve_lines):
    out = []
    pc = 0
    extr_rem = 0

    for r in expand_records(carve_lines):
        k, _, a = r.partition(' ')
        if k == 'F':
            addr_s, _, hdr = a.partition(' ')
            pc = int(addr_s, 16)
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
            out.append('    .dw ' + a)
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


def get_asm_units(ver):
    sys.path.insert(0, HERE)
    import ccunits
    with tempfile.TemporaryDirectory() as tmp:
        for h in glob.glob(os.path.join(ROOT, 'src', 'ms43', '*.h')):
            os.symlink(h, os.path.join(tmp, os.path.basename(h)))
        os.symlink(os.path.join(ROOT, 'src', 'ms43', 'generated'), os.path.join(tmp, 'generated'))
        ver_dir = os.path.join(ROOT, 'src', 'ms43', 'ver')   # per-version headers included as ver/<SW_VERSION>/*.h
        if os.path.isdir(ver_dir):
            os.symlink(os.path.abspath(ver_dir), os.path.join(tmp, 'ver'))
        os.symlink(APP_OUT, os.path.join(tmp, 'asm'))
        env = dict(os.environ, SW_VERSION=str(ver))
        p = subprocess.run(
            [os.path.join(ROOT, 'src', 'c166cc', 'c166cc'), '--units', tmp],
            env=env, capture_output=True, text=True,
        )
        if p.returncode not in (0, 1):
            raise SystemExit(p.stderr or 'c166cc --units failed')
        return [u for u in ccunits.parse_units(p.stdout) if u['lang'] == 'asm']


def extract_app(c166, imgs):
    for ver_s, (_, img) in sorted(imgs.items()):
        ver = int(ver_s)
        ver_dir = os.path.join(CARVE_DIR, ver_s)
        os.makedirs(ver_dir, exist_ok=True)
        units = get_asm_units(ver)
        by_file = {}
        for u in units:
            by_file.setdefault(os.path.basename(u['file']), []).append(u)
        for fname in sorted(by_file.keys()):
            src_path = os.path.join(APP_OUT, fname)
            lines = preprocess_s(open(src_path).read(), ver)
            u_list = by_file[fname]
            u_idx = 0
            pc = None
            u_end = None
            in_swtab = False
            recs = [
                '; Structural layout for src/ms43/asm/%s (SW_VERSION %s; zero stock opcodes or ROM bytes).' % (fname, ver_s),
                '; Regenerate locally from your stock .bin with: make ms43-extract',
            ]
            for ln in lines:
                s = ln.split(';')[0].strip()
                if not s:
                    continue
                if s.startswith('.swtab'):
                    in_swtab = True
                    recs.append('S ' + s[6:].strip())
                    continue
                if s.startswith('.endswtab'):
                    in_swtab = False
                    recs.append('E')
                    continue
                if in_swtab:
                    assert s.startswith('.dw '), 'unexpected swtab line: %r' % s
                    recs.append('W ' + s[4:].strip())
                    continue
                if s.endswith(':') and not ln.startswith(' '):
                    lab = s[:-1]
                    if u_idx < len(u_list):
                        u = u_list[u_idx]
                        is_hdr = bool(re.search(r';\s*(430069|430037):\s*0x', ln)) or (u['shown'] == lab) or (u['name'] == lab)
                        if is_hdr or pc is None or pc == u_end:
                            pc = u['off']
                            u_end = pc + len(u['code'])
                            u_idx += 1
                            # Keep only the label + 430069/430037 address tag (strip any prose)
                            m_tag = re.search(r';\s*(?:430069|430037):\s*0x[0-9A-Fa-f]+', ln)
                            hdr = ('%s:    %s' % (lab, m_tag.group(0))) if m_tag else (lab + ':')
                            recs.append('F 0x%05X %s' % (pc, hdr))
                            continue
                    recs.append('L ' + lab)
                    continue
                if s.endswith(':'):
                    recs.append('L ' + s[:-1])
                    continue
                # Instruction
                assert pc is not None, 'pc is None in %s at %r' % (fname, ln)
                d = c166.decode(img, pc)
                dec = c166.insn_text(d)
                pc += d.size
                m0, o0 = split_ops(dec)
                m1, o1 = split_ops(s)
                if m0 != m1 or len(o0) != len(o1):
                    raise SystemExit('app %s %s 0x%05X mismatch: %r vs %r' % (ver_s, fname, pc - d.size, s, dec))
                subs = []
                for k, (x, y) in enumerate(zip(o0, o1)):
                    if is_symbolic_op(y, x):
                        subs.append('%d=!%s' % (k, y))
                recs.append('I' + ((' ' + ' '.join(subs)) if subs else ''))
            out_path = os.path.join(ver_dir, fname.replace('.s', '.carve'))
            open(out_path, 'w').write(compress_records(recs))
        print('extracted %d app carve files for %s into link/asm_carve/%s/' % (len(by_file), ver_s, ver_s))


# ---- Up-to-date check & CLI ----

def all_carve_inputs():
    paths = [os.path.abspath(__file__)]
    for d in ('boot', '430069', '430066', '430064', '430056', '430055', '430070', '430037'):
        p = os.path.join(CARVE_DIR, d)
        if os.path.isdir(p):
            for f in os.listdir(p):
                paths.append(os.path.join(p, f))
    return paths


def validate_stock(ver, path, data):
    if len(data) != 0x80000:
        sys.stderr.write('ERROR: stock image %s has wrong size (%d bytes; expected 524288-byte 512 KB dump)\n' % (path, len(data)))
        return False
    expected = H.of(int(ver)).get('stock_zerocal')
    if not expected:
        sys.stderr.write('ERROR: missing stock_zerocal hash for SW_VERSION %s in link/hashes.json\n' % ver)
        return False
    got = H.stock_zerocal(data, ver)
    if got != expected:
        sys.stderr.write('ERROR: stock image %s zerocal sha256 %s does not match published stock_zerocal for SW_VERSION %s (%s)\n' % (
            path, got, ver, expected))
        return False
    return True


def is_up_to_date(req_vers, overrides):
    app_stamp = os.path.join(APP_OUT, '.extracted')
    boot_stamp = os.path.join(BOOT_OUT, '.extracted')
    if not (os.path.isfile(app_stamp) and os.path.isfile(boot_stamp)):
        return False
    deps = all_carve_inputs()
    rom_shas = {}
    for v in ('430069', '430066', '430064', '430056', '430055', '430070', '430037'):
        p = find_stock(v, overrides.get(v))
        if p:
            deps.append(p)
            rom_shas[v] = H.stock_zerocal(open(p, 'rb').read(), v)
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
    # 1. Boot assembly (identical in 430069 and 430037; use any available stock .bin)
    os.makedirs(BOOT_OUT, exist_ok=True)
    any_img = next(iter(imgs.values()))[1]
    boot_carve_dir = os.path.join(CARVE_DIR, 'boot')
    shutil.copyfile(os.path.join(boot_carve_dir, 'boot.inc'), os.path.join(BOOT_OUT, 'boot.inc'))
    boot_carves = sorted(glob.glob(os.path.join(boot_carve_dir, '*.carve')))
    for cv in boot_carves:
        fname = os.path.basename(cv).replace('.carve', '.asm')
        txt = gen_boot_file(c166, any_img, open(cv).read().splitlines())
        open(os.path.join(BOOT_OUT, fname), 'w').write(txt)
    stamp_txt = ' '.join('%s=%s' % (v, H.stock_zerocal(imgs[v][1], v)) for v in sorted(imgs)) + '\n'
    open(os.path.join(BOOT_OUT, '.extracted'), 'w').write(stamp_txt)

    # 2. App assembly (.s)
    os.makedirs(APP_OUT, exist_ok=True)
    all_s_names = set()
    for v in ('430069', '430066', '430064', '430056', '430055', '430070', '430037'):
        d = os.path.join(CARVE_DIR, v)
        if os.path.isdir(d):
            for f in os.listdir(d):
                if f.endswith('.carve'):
                    all_s_names.add(f.replace('.carve', '.s'))

    for sname in sorted(all_s_names):
        cv_name = sname.replace('.s', '.carve')
        parts = ['; Auto-generated locally by tools/ms43_extract_asm.py from stock .bin. Do not commit.']
        for v in ('430069', '430066', '430064', '430056', '430055', '430070', '430037'):
            if v not in imgs:
                continue
            cv_path = os.path.join(CARVE_DIR, v, cv_name)
            if not os.path.isfile(cv_path):
                continue
            _, img = imgs[v]
            body = gen_app_section(c166, img, open(cv_path).read().splitlines())
            parts.append('#if SW_VERSION == ' + v)
            parts.append(body)
            parts.append('#endif')
        parts.append('')
        open(os.path.join(APP_OUT, sname), 'w').write('\n'.join(parts))
    open(os.path.join(APP_OUT, '.extracted'), 'w').write(stamp_txt)

    vers_str = ', '.join('%s (%s)' % (v, os.path.relpath(imgs[v][0], ROOT)) for v in sorted(imgs))
    print('ms43_extract_asm: generated %d boot + %d app assembly files for %s' % (len(boot_carves) + 1, len(all_s_names), vers_str))


def main():
    ap = argparse.ArgumentParser(description='Extract local MS43 C166 assembly files from stock .bin')
    ap.add_argument('--version', default='all', choices=['430069', '430066', '430064', '430056', '430055', '430070', '430037', 'all'])
    ap.add_argument('--force', action='store_true')
    ap.add_argument('--images', default=None, help='Directory of local stock images (default: roms/)')
    ap.add_argument('--extract', action='store_true', help='(maintenance) rebuild link/asm_carve/ from local sources')
    ap.add_argument('--stock-430069', default=None)
    ap.add_argument('--stock-430066', default=None)
    ap.add_argument('--stock-430064', default=None)
    ap.add_argument('--stock-430056', default=None)
    ap.add_argument('--stock-430055', default=None)
    ap.add_argument('--stock-430070', default=None)
    ap.add_argument('--stock-430037', default=None)
    args = ap.parse_args()
    global IMAGES_DIR
    IMAGES_DIR = args.images

    req_vers = ['430069', '430066', '430064', '430056', '430055', '430070', '430037'] if (args.version == 'all' or args.extract) else [args.version]
    overrides = {'430069': args.stock_430069, '430056': args.stock_430056, '430055': args.stock_430055, '430064': args.stock_430064, '430066': args.stock_430066, '430070': args.stock_430070, '430037': args.stock_430037}
    if not args.extract and not args.force and is_up_to_date(req_vers, overrides):
        return 0

    imgs = {}
    for v in ('430069', '430066', '430064', '430056', '430055', '430070', '430037'):
        p = find_stock(v, overrides[v])
        if p:
            data = open(p, 'rb').read()
            if not validate_stock(v, p, data):
                return 1
            imgs[v] = (p, data)

    missing = [v for v in req_vers if v not in imgs]
    if missing:
        sys.stderr.write(
            'ERROR: missing local stock firmware image for SW_VERSION %s.\n'
            'This repository does not include stock Siemens/BMW firmware bytes or assembly.\n'
            'Place your own 512 KB stock dump(s) at:\n'
            '  roms/MS430069.bin  (for SW_VERSION=430069)\n'
            '  roms/MS430037.bin  (for SW_VERSION=430037)\n'
            'and re-run the version target (for example, `make ms430069` or `make ms430069-extract`). See README.md for setup instructions.\n'
            % ', '.join(missing)
        )
        return 1

    if args.extract:
        c166 = c166mod()
        extract_boot(c166, imgs['430069'][1])
        extract_app(c166, imgs)
        return 0

    generate(imgs)
    return 0


if __name__ == '__main__':
    sys.exit(main())
