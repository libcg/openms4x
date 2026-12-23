#!/usr/bin/env python3
"""Published sha256 values for MS43 builds of this tree. The file holds hashes only, not firmware bytes.

  source_*     default build: C and hand-written asm only (no src/ms43/data, no stock image);
               source_boot = its boot sector 0x00000-0x0FFFF
  stock_*      optional local check when the local data sources are present
  functions    per-function sha256 of compiled/assembled bytes at the bound address
"""
import hashlib, json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
PATH = os.path.join(ROOT, 'link', 'hashes.json')

STOCK_EXACT = {
    430069: 'a728f30aec2582863e273404d175f7bd7570101307ad8cddd31a0747b6b83fbf',
    430037: '3368c12eacc7eda6eac1ba50f95721269a7a4280af3c788906d910d6ef850bd2',
}
STOCK_ZEROCAL = {
    430069: '285292054962b98d0680c9a5e9c9d81d559ee1b3953fd11a7227a5c23343b92a',
    430037: '8114070ac015e1ff5680af702e4b1ee556252c9d6fb35dcdcfd233ca7d98d8d6',
}

def sha256(b):
    return hashlib.sha256(b).hexdigest()

def load():
    with open(PATH) as f:
        return json.load(f)

def save(doc):
    tmp = PATH + '.tmp'
    with open(tmp, 'w') as f:
        json.dump(doc, f, indent=2, sort_keys=False)
        f.write('\n')
    os.replace(tmp, PATH)

def of(ver):
    return load()[str(ver)]

def check(label, data, expected):
    got = sha256(data)
    return got == expected, got
