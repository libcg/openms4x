#!/usr/bin/env python3
"""Published sha256 values for MS43 builds of this tree. The file holds hashes only, not firmware bytes.

  source_*     default build: C and hand-written asm only (no src/ms43/data, no stock image);
               source_boot = its boot sector 0x00000-0x0FFFF
  stock_*      optional local check when the local data sources are present
  functions    per-function sha256 of compiled/assembled bytes at the bound address
"""
import hashlib, json, os

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
PATH = os.path.join(ROOT, 'link', 'hashes.json')

def sha256(b):
    return hashlib.sha256(b).hexdigest()

def load():
    with open(PATH) as f:
        return json.load(f)

def of(ver):
    return load()[str(ver)]

