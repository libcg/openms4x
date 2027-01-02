#!/usr/bin/env python3
"""ms43_mapchk: no two 430069 keys of the 430037 address maps share a target unless link/v37-addrs.json lists the
case, with its evidence, under `shared`. Checked: the code map (v37-addrs `code` over v37-derived `code`, as c166cc
reads them), the bit map and the data map. Two different 430069 addresses are normally two different 430037
addresses; a shared target is either a wrong entry or a place where 430037 keeps one object for two 430069 ones,
which needs stock evidence. Used by tools/test_link.py (make ms43-link-test)."""
import json, os, sys, collections
LINK = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'link')
def norm(x): return x.lstrip('0') or '0'
def check():
    """-> list of (kind, target, [keys], problem)"""
    a = json.load(open(os.path.join(LINK, 'v37-addrs.json')))
    d = json.load(open(os.path.join(LINK, 'v37-derived.json')))
    code = {norm(k): v for k, v in d.get('code', {}).items()}; code.update({norm(k): v for k, v in a['code'].items()})
    shared = a.get('shared', {})
    out = []
    for kind, m in (('code', code), ('bits', a['bits']), ('data', a['data'])):
        rev = collections.defaultdict(list)
        for k, v in m.items(): rev[norm(v)].append(norm(k)) if norm(k) not in rev[norm(v)] else None
        allow = {norm(t): e for t, e in shared.get(kind, {}).items()}
        for t, ks in sorted(rev.items()):
            if len(ks) < 2: continue
            e = allow.get(t)
            if e is None: out.append((kind, t, sorted(ks), 'not listed in shared'))
            elif sorted(e.split(':')[0].split()) != sorted(ks): out.append((kind, t, sorted(ks), 'shared lists %s' % e.split(':')[0]))
        for t in allow:
            if len(rev.get(t, [])) < 2: out.append((kind, t, rev.get(t, []), 'listed in shared but not shared'))
    return out
if __name__ == '__main__':
    bad = check()
    for x in bad: print('%s %s <- %s: %s' % (x[0], x[1], ' '.join(x[2]), x[3]))
    sys.exit(1 if bad else 0)
