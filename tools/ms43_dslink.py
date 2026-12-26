#!/usr/bin/env python3
"""ms43_dslink: link-side support for the data sources src/ms43/data/*.ds (loader + cache), the symbol table and the
check-value fixups of the linker script.
Kept as its own module: the symbol table and ROM-check fixups are shared by the linker and its tests."""
import hashlib, os, pickle, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ms43_link as L
import ms43_ds as D

CACHE = os.path.join(L.LINK, 'cache', 'ds.pkl' if L.VER == 430069 else 'ds_%d.pkl' % L.VER)

BOOT_REL = os.path.join('src', 'ms43', 'boot', 'asm')
BOOT_C_REL = os.path.join('src', 'ms43', 'boot')
PROG_C_REL = os.path.join('src', 'ms43')
_PROG_TABLE = re.compile(r'^(?:static\s+)?const\s[^;(]*=\s*\{', re.M)
CC_BIN = os.path.join(L.ROOT, 'src', 'c166cc', 'c166cc')
BOOT_CACHE = os.path.join(L.LINK, 'cache', 'boot.pkl' if L.VER == 430069 else 'boot_%d.pkl' % L.VER)

class Rec:
    boot = False
    def __init__(self, obj, buf0, relocs0):
        self.obj, self.buf0, self.relocs0 = obj, buf0, relocs0
        self.size = obj.size; self.labels = {k: v for k, v in obj.labels.items() if not k.startswith('L_')}
        self.name, self.kind, self.cls, self.legacy = obj.name, obj.kind, obj.cls, obj.legacy
        self.file = obj.file
        self.insn = []

def _key(snap):
    h = hashlib.sha256()
    d = os.path.join(snap, L.DATA_REL)
    for f in sorted(os.listdir(d)) if os.path.isdir(d) else []:
        if f.endswith('.ds'):
            h.update(f.encode()); h.update(open(os.path.join(d, f), 'rb').read())
    for p in (os.path.join(L.HERE, 'ms43_ds.py'), os.path.join(L.HERE, 'ms43_dslink.py'), os.path.join(snap, 'third-party/therudywolf-MS4X/tools/c166.py')):
        h.update(open(p, 'rb').read())
    h.update(b'v3')
    return h.hexdigest()

def load_ds(snap, use_cache=True):
    """-> (recs: OrderedDict name -> Rec, dirs: list of (file, line, text)); bytes assembled at the stock (legacy) place."""
    from collections import OrderedDict
    key = _key(snap)
    if use_cache and os.path.exists(CACHE):
        try:
            k, recs, dirs = pickle.load(open(CACHE, 'rb'))
            if k == key:
                return recs, dirs
        except Exception:
            pass
    d = os.path.join(snap, L.DATA_REL)
    objs, dirs = D.load_dir(d)
    recs = OrderedDict()
    for o in objs:
        if o.name in recs:
            raise L.LinkError('duplicate data object %s (%s and %s)' % (o.name, recs[o.name].file, o.file))
        pcs = D.prepare(o)
        buf, rl = D.emit(o, pcs, o.legacy)
        recs[o.name] = Rec(o, buf, rl)
        recs[o.name].insn = [off for off, k, dta in pcs if k == 'insn']
        n_imm = 0
        for no_, t_ in o.items:
            if t_.startswith(('extp', 'exts', 'extr', 'atomic', 'bfld', 'mov DPP')): continue
            for m_ in re.finditer(r'#0x([0-9A-Fa-f]{4})\b', t_):
                if 0x4000 <= int(m_.group(1), 16) < 0x8000: n_imm += 1
        recs[o.name].imm_cands = n_imm
        o.items = None                         # keep the pickle small: text is re-read from the files when needed
    os.makedirs(os.path.dirname(CACHE), exist_ok=True)
    pickle.dump((key, recs, dirs), open(CACHE + '.tmp', 'wb'), protocol=4)
    os.replace(CACHE + '.tmp', CACHE)
    return recs, dirs

def _boot_key(snap):
    import glob
    h = hashlib.sha256(b'boot-v1-%d' % L.VER)
    for f in sorted(glob.glob(os.path.join(snap, BOOT_REL, '*'))):
        if f.endswith(('.asm', '.inc')):
            h.update(os.path.basename(f).encode()); h.update(open(f, 'rb').read())
    for p in (os.path.join(L.HERE, 'ms43_ds.py'), os.path.join(L.HERE, 'ms43_dslink.py'), os.path.join(snap, 'third-party/therudywolf-MS4X/tools/c166.py')):
        h.update(open(p, 'rb').read())
    for f in sorted(glob.glob(os.path.join(snap, BOOT_C_REL, '*.[ch]'))):    # C sources: their initialised data
        h.update(os.path.basename(f).encode()); h.update(open(f, 'rb').read())
    for f in prog_cdata_files(snap):                                         # program-area C files with initialised data
        h.update(os.path.basename(f).encode()); h.update(open(f, 'rb').read())
    for f in sorted(glob.glob(os.path.join(snap, PROG_C_REL, '*.h'))) + sorted(glob.glob(os.path.join(snap, PROG_C_REL, 'generated', '*.h'))):
        h.update(os.path.basename(f).encode()); h.update(open(f, 'rb').read())
    if os.path.exists(CC_BIN):
        h.update(open(CC_BIN, 'rb').read())
    return h.hexdigest()

def prog_cdata_files(snap):
    """The C files of the program area (src/ms43/*.c) that define initialised tables (`const T x[] = { ... }`)."""
    import glob
    return [f for f in sorted(glob.glob(os.path.join(snap, PROG_C_REL, '*.c')))
            if _PROG_TABLE.search(open(f, errors='replace').read())]

def prog_cdata(snap):
    """The initialised data objects of the program-area C sources, as boot_cdata gives them for the boot sector:
    [(file, objects)].  Only the files that define tables are compiled (a scratch directory with them and the headers)."""
    import glob, subprocess, tempfile
    fl = prog_cdata_files(snap)
    if not fl:
        return []
    env = dict(os.environ, SW_VERSION=str(L.VER))
    with tempfile.TemporaryDirectory() as tmp:
        for f in sorted(glob.glob(os.path.join(snap, PROG_C_REL, '*.h'))) + fl:
            os.symlink(os.path.abspath(f), os.path.join(tmp, os.path.basename(f)))
        gen_dir = os.path.join(snap, PROG_C_REL, 'generated')
        if os.path.isdir(gen_dir):
            os.symlink(os.path.abspath(gen_dir), os.path.join(tmp, 'generated'))
        ver_dir = os.path.join(snap, PROG_C_REL, 'ver')   # per-version headers included as ver/<SW_VERSION>/*.h
        if os.path.isdir(ver_dir):
            os.symlink(os.path.abspath(ver_dir), os.path.join(tmp, 'ver'))
        p = subprocess.run([CC_BIN, '--cdata', tmp], capture_output=True, text=True, env=env)
    if p.returncode:
        raise L.LinkError('c166cc --cdata failed: %s' % (p.stderr.strip() or p.stdout.strip()))
    return _cdata_objects(p.stdout, PROG_C_REL)

def _cdata_objects(text, rel):
    files, cur = [], None
    for line in text.splitlines():
        if line.startswith('; FILE '):
            cur = [line[7:].strip(), []]
            files.append(cur)
        elif cur is not None:
            cur[1].append(line)
    out = []
    for f, lines in files:
        if not any(l.startswith('.obj ') for l in lines):
            continue
        objs, dirs = D.parse_ds('\n'.join(lines), os.path.join(rel, f), {})
        if dirs:
            raise L.LinkError('%s: unexpected directives in c166cc --cdata output' % f)
        for o in objs:
            o.equ = {}
        out.append((f, objs))
    return out

def boot_cdata(snap):
    """The initialised data objects of the boot sector C sources (`c166cc --cdata`), parsed like the assembly
    sources: [(file, objects)] in file order."""
    import subprocess
    d = os.path.join(snap, BOOT_C_REL)
    env = dict(os.environ, SW_VERSION=str(L.VER))
    p = subprocess.run([CC_BIN, '--cdata', d], capture_output=True, text=True, env=env)
    if p.returncode:
        raise L.LinkError('c166cc --cdata failed: %s' % (p.stderr.strip() or p.stdout.strip()))
    return _cdata_objects(p.stdout, BOOT_C_REL)

def load_boot(snap, use_cache=True):
    """-> (recs, equ): the boot sector objects of src/ms43/boot/asm/*.asm and the initialised data of
    src/ms43/boot/*.c for this SW_VERSION, sized but not yet placed
    (legacy None until the pre-layout of the linker script), and the .equ names of those sources."""
    import glob
    from collections import OrderedDict
    key = _boot_key(snap)
    if use_cache and os.path.exists(BOOT_CACHE):
        try:
            k, recs, equ = pickle.load(open(BOOT_CACHE, 'rb'))
            if k == key:
                for r in recs.values():
                    r.legacy = None
                return recs, equ
        except Exception:
            pass
    objs, equ = D.load_asm(sorted(glob.glob(os.path.join(snap, BOOT_REL, '*.asm'))), L.VER)
    for f, cobjs in boot_cdata(snap):                 # CDATA: initialised C data
        objs += cobjs
    for f, cobjs in prog_cdata(snap):                 # CDATA of the program area: tables in src/ms43/*.c, placed at a data slot
        for o in cobjs:
            o.prog = True
        objs += cobjs
    recs = OrderedDict()
    for o in objs:
        if o.name in recs:
            raise L.LinkError('duplicate boot object %s (%s and %s)' % (o.name, recs[o.name].file, o.file))
        o.legacy = None
        pcs = D.prepare(o)
        r = Rec(o, None, None)
        r.boot, r.pieces, r.doc69, r.legacy, r.emitted = True, pcs, o.doc69, None, {}
        r.prog = getattr(o, 'prog', False)
        recs[o.name] = r
    os.makedirs(os.path.dirname(BOOT_CACHE), exist_ok=True)
    pickle.dump((key, recs, equ), open(BOOT_CACHE + '.tmp', 'wb'), protocol=4)
    os.replace(BOOT_CACHE + '.tmp', BOOT_CACHE)
    return recs, equ

def save_boot(recs):
    """keep the placed bytes of the boot objects in the cache (a later link at the same addresses reuses them)"""
    if not any(getattr(r, 'dirty', False) for r in recs.values()):
        return
    try:
        k, _, equ = pickle.load(open(BOOT_CACHE, 'rb'))
    except Exception:
        return
    for r in recs.values():
        r.dirty = False
    pickle.dump((k, recs, equ), open(BOOT_CACHE + '.tmp', 'wb'), protocol=4)
    os.replace(BOOT_CACHE + '.tmp', BOOT_CACHE)

def place_boot(r, legacy):
    """bytes and relocations of boot object r assembled at its laid-out address"""
    r.legacy = legacy
    if legacy not in r.emitted:
        r.emitted[legacy] = D.emit(r.obj, r.pieces, legacy)
        r.dirty = True
    r.buf0, r.relocs0 = r.emitted[legacy]
    r.insn = [off for off, k, dta in r.pieces if k == 'insn']
    r.imm_cands = 0
    return r

def split_off(tok):
    m = re.fullmatch(r'([^+\-]+)([+-](?:0x[0-9A-Fa-f]+|\d+))?', tok)
    return m.group(1), (int(m.group(2), 0) if m.group(2) else 0)

class SymTab:
    """name -> file address for object names, ds labels, .sym symbols and the pins (__cal)."""
    ADDR_NAME = re.compile(r'[a-z]+(?:37)?_([0-9A-F]{5})')

    def __init__(self, objs, recs, syms, cal, sup=None, lookup=None, equ=None, names=None):
        self.objs, self.recs, self.syms, self.cal = objs, recs, syms, cal
        self.sup, self.lookup = sup or {}, lookup
        self.equ = {k: v for k, v in (equ or {}).items() if not isinstance(v, tuple)}
        self.names = names or {}
        # address symbol of an object defined in assembly under its source name, as a C declaration binds it
        self.rnames = {v: k for k, v in self.names.items() if k in objs and v not in objs}
        self.labels = {}
        for n, r in recs.items():
            for lab, off in r.labels.items():
                if lab in objs and lab != n:
                    raise L.LinkError('label %s of %s clashes with an object name' % (lab, n))
                if lab in self.labels and self.labels[lab][0] != n:
                    raise L.LinkError('label %s defined in %s and %s' % (lab, self.labels[lab][0], n))
                self.labels[lab] = (n, off)

    def resolver(self, attr):
        """attr 'addr' (linked place) or 'legacy' (stock place) -> function(sym) -> address"""
        objs, labels, cal, sup, lookup = self.objs, self.labels, self.cal, self.sup, self.lookup
        equ, names, addr_name, rnames = self.equ, self.names, self.ADDR_NAME, self.rnames
        cache = {'__cal': cal, '.cal': cal}
        for s in self.syms:                                           # symbols derived from the layout of the chosen objects
            o = objs[s['obj']]
            base = getattr(o, attr)
            cache[s['name']] = base + (o.size if s['at'] == 'end' else 0) + s['add']
        def f(sym):
            if sym in cache: return cache[sym]
            o = objs.get(sym)
            if o is not None: return getattr(o, attr)
            if sym in labels:
                n, off = labels[sym]
                return getattr(objs[n], attr) + off
            if sym in sup:                      # a label of a data object that a compiled function has since replaced
                fa = sup[sym]
                t = lookup(fa) if lookup else None
                return fa if (t is None or attr == 'legacy') else getattr(objs[t[0]], attr) + t[1]
            if sym in names and names[sym] in objs:     # source name of a compiled function (its address symbol)
                return getattr(objs[names[sym]], attr)
            if sym in rnames:                           # address symbol of an assembly object (its C declaration)
                return getattr(objs[rnames[sym]], attr)
            if sym in equ:                              # .equ name of the boot sources: an address; it follows the object
                fa = equ[sym]                           # that holds it when that object is linked (the program header)
                t = lookup(fa) if (lookup and attr != 'legacy') else None
                return fa if t is None else getattr(objs[t[0]], attr) + t[1]
            m = addr_name.fullmatch(sym)
            if m and int(m.group(1), 16) < 0x10000 and lookup:
                fa = int(m.group(1), 16)                # address symbol of a boot-sector place: the object that holds it
                t = lookup(fa)
                if t is not None:
                    return fa if attr == 'legacy' else getattr(objs[t[0]], attr) + t[1]
            if m and not L.data_enabled():
                # address symbol of a carved object (e.g. 430037-only code) whose local data source is absent:
                # the name is its stock address, and the source-only link places every object at its stock address
                return int(m.group(1), 16)
            raise L.LinkError('undefined symbol %s' % sym)
        return f

_CRCT = None
def crc16arc_fast(data, init):
    global _CRCT
    if _CRCT is None:
        t = []
        for i in range(256):
            c = i
            for _ in range(8): c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
            t.append(c)
        _CRCT = t
    c = init
    for b in data:
        c = (c >> 8) ^ _CRCT[(c ^ b) & 0xFF]
    return c

def apply_fixups(image, fixups, addr_of):
    """Compute the ROM check values of the code area from the linked image (in place); returns [(name, store addr, value)]"""
    out = []
    for f in fixups:
        rngs = []
        for a, b in f['ranges']:
            lo, hi = addr_of(a), addr_of(b)
            if f['ends'] == 'incl': hi += 1
            if not (0 <= lo <= hi <= L.CODE_END):
                raise L.LinkError('fixup %s: range %s:%s = 0x%05X..0x%05X outside the code area' % (f['name'], a, b, lo, hi))
            rngs.append((lo, hi))
        sn, so = split_off(f['store'])
        st = addr_of(sn) + so
        if f['seed'].startswith('0x') or f['seed'].isdigit():
            seed = int(f['seed'], 0)
        else:
            n, o = split_off(f['seed']); sd = addr_of(n) + o
            seed = struct.unpack_from('<H', image, sd)[0]
        if f['kind'] == 'crc16arc':
            data = b''.join(bytes(image[a:b]) for a, b in rngs)
            v = crc16arc_fast(data, seed)
            struct.pack_into('<H', image, st, v)
        elif f['kind'] == 'wsum32':
            v = seed
            for a, b in rngs:
                if (b - a) & 1: raise L.LinkError('fixup %s: odd range length' % f['name'])
                v = (v + sum(struct.unpack_from('<%dH' % ((b - a) // 2), image, a))) & 0xFFFFFFFF
            struct.pack_into('<I', image, st, v)
        else:
            raise L.LinkError('unknown fixup kind %s' % f['kind'])
        out.append((f['name'], st, v, rngs))
    return out
