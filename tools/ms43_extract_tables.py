#!/usr/bin/env python3
"""ms43_extract_tables: generate local C header initializers in src/ms43/generated/
from the user's own stock MS430069 / MS430037 512 KB firmware dumps and the tracked
layout manifest link/tables_manifest.json (which stores only addresses, lengths, and
types — zero stock firmware bytes).

Usage:
  python3 tools/ms43_extract_tables.py [--version 430069|430037|all] [--force]
"""
import argparse
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
sys.path.insert(0, HERE)
import ms43_hashes as H
import ms43_stock as S
MANIFEST = os.path.join(ROOT, 'link', 'tables_manifest.json')
OUT_DIR = os.path.join(ROOT, 'src', 'ms43', 'generated')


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


def c_escape(raw):
    out = []
    for b in raw:
        if b == 0x22:
            out.append('\\"')
        elif b == 0x5C:
            out.append('\\\\')
        elif 0x20 <= b < 0x7F:
            out.append(chr(b))
        else:
            out.append('\\x%02X' % b)
    return '"' + ''.join(out) + '"'


def fmt_value(fmt, raw):
    n = len(raw)
    if fmt == 'u8':
        return ', '.join('0x%02X' % b for b in raw)
    if fmt == 'u16':
        assert n % 2 == 0, 'u16 length %d not even' % n
        return ', '.join('0x%04X' % struct.unpack_from('<H', raw, i)[0] for i in range(0, n, 2))
    if fmt == 'u32':
        assert n % 4 == 0, 'u32 length %d not multiple of 4' % n
        return ', '.join('0x%08XUL' % struct.unpack_from('<I', raw, i)[0] for i in range(0, n, 4))
    if fmt == 'str':
        return c_escape(raw)
    if fmt == 'cstr':
        if n > 0 and raw[-1] == 0:
            return c_escape(raw[:-1])
        return c_escape(raw)
    if fmt == 'u8_2d':
        assert n % 2 == 0
        return ', '.join('{ 0x%02X, 0x%02X }' % (raw[i], raw[i + 1]) for i in range(0, n, 2))
    if fmt == 'boot_ident':
        assert n == 16
        return '{ 0x%02X, 0x%02X }, 0x%02X, 0x%02X, %s' % (
            raw[0], raw[1], raw[2], raw[3], c_escape(raw[4:16])
        )
    if fmt == 'tab_ccp':
        assert n % 6 == 0
        items = []
        for i in range(0, n, 6):
            addr, seg, idx, flags = struct.unpack_from('<HBBH', raw, i)
            items.append('{ 0x%04X, 0x%02X, 0x%02X, 0x%04X }' % (addr, seg, idx, flags))
        return ', '.join(items)
    if fmt == 'romchk_seed':
        assert n % 6 == 0
        items = []
        for i in range(0, n, 6):
            seed, k = struct.unpack_from('<IH', raw, i)
            items.append('{ 0x%08XUL, 0x%04X }' % (seed, k))
        return ', '.join(items)
    if fmt == 'romchk_range':
        assert n % 8 == 0
        items = []
        for i in range(0, n, 8):
            a, b = struct.unpack_from('<II', raw, i)
            items.append('{ 0x%08XUL, 0x%08XUL }' % (a, b))
        return ', '.join(items)
    raise ValueError('unknown format: %s' % fmt)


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


def is_up_to_date(manifest, req_vers, overrides):
    deps = [MANIFEST, os.path.abspath(__file__)]
    rom_shas = {}
    for v in ('430069', '430066', '430064', '430056', '430055', '430070', '430037'):
        p = find_stock(v, overrides.get(v))
        if p:
            deps.append(p)
            rom_shas[v] = H.stock_zerocal(open(p, 'rb').read(), v)
        elif v in req_vers:
            return False
    newest_dep = max(os.path.getmtime(p) for p in deps)
    for hdr in manifest:
        p = os.path.join(OUT_DIR, hdr)
        if not os.path.isfile(p):
            return False
        if os.path.getmtime(p) < newest_dep:
            return False
        txt = open(p).read()
        for v in req_vers:
            if ('#define MS43_GEN_HAS_%s 1' % v) not in txt:
                return False
        for v, sha in rom_shas.items():
            if ('/* stock_sha256 %s %s */' % (v, sha)) not in txt:
                return False
    return True


def main():
    ap = argparse.ArgumentParser(description='Extract local MS43 stock data tables into src/ms43/generated/')
    ap.add_argument('--version', default='all', choices=['430069', '430066', '430064', '430056', '430055', '430070', '430037', 'all'])
    ap.add_argument('--force', action='store_true')
    ap.add_argument('--images', default=None, help='Directory of local stock images (default: roms/)')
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

    manifest = json.load(open(MANIFEST))
    req_vers = ['430069', '430066', '430064', '430056', '430055', '430070', '430037'] if args.version == 'all' else [args.version]
    overrides = {'430069': args.stock_430069, '430056': args.stock_430056, '430055': args.stock_430055, '430064': args.stock_430064, '430066': args.stock_430066, '430070': args.stock_430070, '430037': args.stock_430037}

    if not args.force and is_up_to_date(manifest, req_vers, overrides):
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
            'This repository does not include stock Siemens/BMW firmware bytes.\n'
            'Place your own 512 KB stock dump(s) at:\n'
            '  roms/MS430069.bin  (for SW_VERSION=430069)\n'
            '  roms/MS430037.bin  (for SW_VERSION=430037)\n'
            'and re-run the version target (for example, `make ms430069` or `make ms430069-extract`). See README.md for setup instructions.\n'
            % ', '.join(missing)
        )
        return 1

    os.makedirs(OUT_DIR, exist_ok=True)
    for hdr, entries in manifest.items():
        lines = [
            '/* Auto-generated locally by tools/ms43_extract_tables.py from stock .bin. Do not commit. */',
        ]
        for v in sorted(imgs):
            lines.append('/* stock_sha256 %s %s */' % (v, H.stock_zerocal(imgs[v][1], v)))
            lines.append('#define MS43_GEN_HAS_%s 1' % v)
        lines.append('')
        first = True
        for v in ('430069', '430066', '430064', '430056', '430055', '430070', '430037'):
            if v not in imgs:
                continue
            lines.append(('#if' if first else '#elif') + ' SW_VERSION == ' + v)
            first = False
            _, data = imgs[v]
            for e in entries:
                spec = e.get(v)
                if not spec:
                    continue
                addr, length = spec
                val = fmt_value(e['fmt'], data[addr:addr + length])
                lines.append('#define %s %s' % (e['macro'], val))
        lines.append('#else')
        lines.append('#error "Missing locally extracted stock tables for this SW_VERSION. Place your stock .bin in roms/ and run make extract. See README.md."')
        lines.append('#endif')
        lines.append('')
        open(os.path.join(OUT_DIR, hdr), 'w').write('\n'.join(lines))

    vers_str = ', '.join('%s (%s)' % (v, os.path.relpath(imgs[v][0], ROOT)) for v in sorted(imgs))
    print('ms43_extract_tables: generated %d headers in src/ms43/generated/ for %s' % (len(manifest), vers_str))
    return 0


if __name__ == '__main__':
    sys.exit(main())
