#!/usr/bin/env python3
"""ms43_declchk: return types of one function declared in several C units of src/ms43 (the cross-unit companion of
c166cc REDECLCHK, which checks one translation unit). Each unit declares the externals it calls itself, so a function
can be declared `void` in one file and `uint16` in another; the compiler cannot see that. This scans the file-scope
declarations and definitions of all C files and headers and compares the return types:
  width  - the return width or void-ness differs;
  sign   - only the signedness differs.
Either is an error unless the name is in KNOWN below (with the reason it cannot agree).
Used by tools/test_link.py (make ms43-link-test)."""
import re, glob, os, sys, collections
ROOT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'src', 'ms43')
files=sorted(glob.glob(ROOT+'/*.c')+glob.glob(ROOT+'/*.h')+glob.glob(ROOT+'/boot/*.c')+glob.glob(ROOT+'/boot/*.h'))
def strip(s):
    s=re.sub(r'/\*.*?\*/',' ',s,flags=re.S); s=re.sub(r'//[^\n]*','',s); return s
Q={'const','volatile','extern','static','register','near','far','huge','_near','_far','_huge','inline'}
decl=collections.defaultdict(list)
for f in files:
    s=strip(open(f).read())
    s=re.sub(r'^\s*#.*$','',s,flags=re.M)
    s=re.sub(r'\b(?:_interrupt|_using)\s*\([^)]*\)',' ',s)
    # top-level only: remove brace bodies
    out=[];d=0
    for ch in s:
        if ch=='{': d+=1; out.append(';' if d==1 else ''); continue
        if ch=='}': d-=1; continue
        if d==0: out.append(ch)
    t=''.join(out)
    for st in t.split(';'):
        st=' '.join(st.split())
        if '(' not in st or st.startswith('typedef') or '=' in st: continue
        m=re.match(r'((?:[A-Za-z_]\w*\s+)+?)(\**\s*[A-Za-z_]\w*\s*\(.*)$',st)
        if not m: continue
        base=[w for w in m.group(1).split() if w not in Q]
        rest=m.group(2)
        # split declarators at top-level commas
        parts=[];lvl=0;cur=''
        for ch in rest:
            if ch=='(': lvl+=1
            if ch==')': lvl-=1
            if ch==',' and lvl==0: parts.append(cur); cur=''; continue
            cur+=ch
        parts.append(cur)
        for p in parts:
            mm=re.match(r'\s*(\**)\s*([A-Za-z_]\w*)\s*\(',p)
            if not mm: continue
            if 'bit' in base and False: pass
            rt=' '.join(base)+(' '+mm.group(1) if mm.group(1) else '')
            decl[mm.group(2)].append((rt,os.path.relpath(f,ROOT)))
WIDTH = {'void': 0, 'bit': 1, 'uint8': 8, 'sint8': 8, 'char': 8, 'uint16': 16, 'sint16': 16, 'int': 16,
         'uint32': 32, 'sint32': 32, 'long': 32}
# name -> why its declarations cannot agree (none at present: every declaration matches what the body returns)
KNOWN = {}
def width(t):
    if t.endswith('*'): return 'ptr'
    w = [x for x in t.split() if x in WIDTH or x.startswith(('far_', 'huge_'))]
    if not w: return t
    x = w[-1]
    return WIDTH.get(x.replace('far_', '').replace('huge_', ''), x)
def check():
    """-> (new mismatches, known mismatches, of which sign-only), each a list of (name, [(type, file)])"""
    new, known, sign = [], [], []
    for n, l in sorted(decl.items()):
        ts = set(t for t, _ in l)
        if len(ts) < 2: continue
        item = (n, sorted(set(l)))
        (known if n in KNOWN else new).append(item)
        if len(set(width(t) for t in ts)) == 1: sign.append(item)
    return new, known, sign
if __name__ == '__main__':
    new, known, sign = check()
    for tag, lst in (('NEW', new), ('known', known), ('of which sign-only', sign)):
        for n, l in lst: print(tag, n, ', '.join('%s (%s)' % x for x in l))
    sys.exit(1 if new else 0)
