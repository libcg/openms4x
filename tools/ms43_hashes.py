#!/usr/bin/env python3
"""Published sha256 values for MS43 builds of this tree. The file holds hashes only, not firmware bytes.

  source_*      default build: C and hand-written asm only (no src/ms43/data, no stock image);
                source_boot = its boot sector 0x00000-0x0FFFF
  stock_zerocal optional local check when local data sources are present (per-ECU 0x03C40-0x03FD9
                erased to 0xFF, calibration 0x70000-0x7EFFF zeroed; contains no per-vehicle bytes)
  functions     per-function sha256 of compiled/assembled bytes at the bound address
"""
import hashlib, json, os

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
PATH = os.path.join(ROOT, 'link', 'hashes.json')

ECU_IDENT_START = 0x03C40
ECU_IDENT_SIZE = 922

def sha256(b):
    return hashlib.sha256(b).hexdigest()

def load():
    with open(PATH) as f:
        return json.load(f)

def of(ver):
    return load()[str(ver)]

def stock_zerocal(data, ver):
    """SHA-256 of a 512 KB stock dump with per-ECU 0x03C40-0x03FD9 erased and cal 0x70000-0x7EFFF zeroed."""
    import ms43cal as C
    L = C.load_layout(int(ver))
    img = bytearray(C.IMG_SIZE)
    img[:0x70000] = data[:0x70000]
    img[ECU_IDENT_START:ECU_IDENT_START + ECU_IDENT_SIZE] = b'\xff' * ECU_IDENT_SIZE
    ts, te = L['tail_sector']['start'], L['tail_sector']['end']
    img[ts:te + 1] = b'\xff' * (te + 1 - ts)
    mk = L['tail_marker']['addr']
    img[mk:mk + 4] = bytes.fromhex(L['tail_marker']['bytes'])
    return sha256(bytes(img))
