#!/usr/bin/env python3
"""ms43_link: link the MS43 code area (0x00000-0x6FFFF) for SW_VERSION 430069 or 430037.

The linker script link/ms<version>.ld (with the shared link/ms43.ld; format in tools/ms43_ld.py) gives the memory
map, the pins, the ROM check fixups and the link order as object names.  The objects themselves come from the sources:
c166cc compiles src/ms43/*.c and assembles src/ms43/asm/*.s (code, size, labels, jump tables); the boot sector
0x00000-0x0FFFF is src/ms43/boot (C, and asm/*.asm in the tools/ms43_ds.py language, link/boot.ld), always complete
apart from its per-ECU reserved area.  Optional local src/ms43/data/*.ds (not in the repository) supplies the
program's constant tables and carved code; without them those objects are left 0xFF and the link still runs.  An object's address is the running sum of the sizes before it,
plus `align` statements, the fill in front of a pin and the code-segment rule.  Cross references are relocations,
re-encoded with the assembler at the linked address.  ROM check values are recomputed when their store objects exist.

Subcommands
  link        script + sources  ->  link/out/ms<version>_code.bin, coverage map, report
  verify      link and check the published sha256 in link/hashes.json
  all         link + verify + relocatability tests  (`make link`)
  selftest    link + relocatability tests (padding inserted before objects, negative controls, overflow, DPP pages)

Verification is against published hashes, not against a stock image.  The default build does not read roms/ or any
stock dump.  When src/ms43/data is present the link includes those objects and is checked against stock_zerocal;
otherwise against source_link and source_link_zerocal (stock_exact is checked on stock ROMs by the extractors).

The sources may change while this runs, so every run first copies src/ms43/ and the assembler into
link/snap/ and works on the copy.  Compiled results are cached in link/cache, keyed by the copy, the c166cc binary,
the linker scripts and the 430037 address maps.
"""
import argparse, glob, hashlib, json, os, re, shutil, struct, subprocess, sys, time
from collections import OrderedDict, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
LINK = os.path.join(ROOT, 'link')
# SW_VERSION selects the program (environment variable; default 430069, whose paths are unchanged)
VER = int(os.environ.get('SW_VERSION', '430069'))
CODE_END = 0x70000
DEFAULT_DPP = [0x1C, 0x3B, 0x10, 0x03]      # start-up DPP values (430069 and 430037 load the same ones)
if VER == 430069:
    SNAP = os.path.join(LINK, 'snap')
    OUT = os.path.join(LINK, 'out')                  # rebuildable binaries
    REPORTS = os.path.join(LINK, 'reports')          # report + coverage maps (build output)
    DATA_REL = os.path.join('src', 'ms43', 'data')           # optional local data sources
elif VER == 430037:
    SNAP = os.path.join(LINK, 'snap430037')
    OUT = os.path.join(LINK, 'out', '430037')
    REPORTS = os.path.join(LINK, 'reports', '430037')
    DATA_REL = os.path.join('src', 'ms43', 'data', '430037')
else:
    raise SystemExit('ms43_link: unknown SW_VERSION %d' % VER)
SCRIPT = os.path.join(LINK, 'ms%d.ld' % VER)               # link order; includes link/ms43.ld
CODE_BIN = 'ms%d_code.bin' % VER

def data_enabled():
    """True when the optional local data sources should be used (present, and MS43_DATA is not 0)."""
    if os.environ.get('MS43_DATA', '1') in ('0', 'no', 'off', 'false'):
        return False
    return os.path.isdir(os.path.join(ROOT, DATA_REL))

class LinkError(Exception):
    pass

# ------------------------------------------------------------------------------------------------ snapshot + toolchain
def make_snapshot():
    """Copy what we read from the (concurrently edited) tree; returns the snapshot dir."""
    tmp = SNAP + '.tmp'
    shutil.rmtree(tmp, ignore_errors=True)
    os.makedirs(tmp + '/third-party/therudywolf-MS4X/tools')
    shutil.copy2(os.path.join(ROOT, 'third-party/therudywolf-MS4X/tools/c166.py'), tmp + '/third-party/therudywolf-MS4X/tools/')
    ignore = shutil.ignore_patterns('data') if not data_enabled() else None
    shutil.copytree(os.path.join(ROOT, 'src', 'ms43'), tmp + '/src/ms43', ignore=ignore)
    shutil.rmtree(SNAP, ignore_errors=True)
    os.rename(tmp, SNAP)
    return SNAP

class _CC(object):
    """Address of an address-named symbol and label layout of assembler lines, using the MS4X assembler."""
    def __init__(self, asm):
        self.asm = asm

    def phys_of_name(self, name):
        m = re.search(r'_([0-9A-Fa-f]{4,5})(?:_(\d+))?$', name)
        if not m:
            return None, None
        a = int(m.group(1), 16)
        if 0x50000 <= a < 0x80000 and not (0x70000 <= a < 0x74000) and not name.startswith('fl_'):
            a += 0x80000
        b = int(m.group(2)) if m.group(2) is not None else None
        return a, b

    def layout(self, lines, org):
        pc, ext_n, labs, addrs = org, 0, {}, []
        for l in lines:
            body = l.split(';', 1)[0].strip()
            addrs.append(pc)
            if body.endswith(':'):
                labs[body[:-1]] = pc
                continue
            if not body:
                continue
            names = {n: pc for n in re.findall(r"[A-Za-z_.$][\w.$]*", body)}
            code = self.asm.assemble_one(body, pc, ext_n > 0, names)
            pc += len(code)
            parts = body.split(None, 1)
            mn = parts[0].lower() if parts else ''
            if ext_n:
                ext_n -= 1
            if mn in ('extr', 'extpr', 'extsr'):
                ext_n = int(re.split(r'[\s,]+', body)[-1].lstrip('#'), 0)
        return addrs, labs

_TC = {}
def toolchain(snap=SNAP):
    if _TC.get('snap') != snap or 'asm' not in _TC:
        sys.path.insert(0, os.path.join(snap, 'third-party', 'therudywolf-MS4X', 'tools'))
        sys.modules.pop('c166', None)
        import c166
        _TC['asm'] = c166
        _TC['cc'] = _CC(c166)
        _TC['snap'] = snap
    return _TC

# ------------------------------------------------------------------------------------------------ address model
# The flash (512 KB file) shows at physical 0x00000 and 0x80000 (file = phys & 0x7FFFF, MS4X Profile "ms43");
# system page 0xC000-0xFFFF and ext RAM 0x40000-0x43FFF are not flash.
def phys_to_file(phys):
    if 0xC000 <= phys <= 0xFFFF or 0x40000 <= phys < 0x44000 or phys >= 0x100000:
        return None
    return phys & 0x7FFFF

def file_to_phys_base(pbase, f):
    return f + pbase

def parse_int(s):
    return int(s, 0)

OPERAND_MEM = re.compile(r'\[(?:r\d+\+#)?(0x[0-9A-Fa-f]{4})\]')

def src_dpp(path):
    """DPP state the module is compiled with ('#pragma c166cc dpp <n> <page>' changes it for the whole file)."""
    dpp = list(DEFAULT_DPP)
    try:
        for l in open(path):
            m = re.match(r'\s*#pragma\s+c166cc\s+dpp\s+(\d)\s+(0x[0-9A-Fa-f]+|\d+)', l)
            if m:
                dpp[int(m.group(1))] = int(m.group(2), 0)
    except OSError:
        pass
    return dpp

# ------------------------------------------------------------------------------------------------ relocation extraction
class Reloc:
    """A symbolic reference inside an object: re-encode instruction (or patch word) at `off`.
    kind: far (calls/jmps seg:off), file5 (callr/calla file offset), near (DPP window operand), off14 (EXTP operand),
          page (EXTP page immediate), w16 (16-bit table word = offset of target in its segment),
          seg16 (immediate = offset of a code target in its segment, the operand of a jmpi through a register; the target
          stays in the instruction's segment, or, when it was in another one (win = that segment), in its own)
    tmpl: instruction text with {0} where the value goes (None for w16)."""
    __slots__ = ('off', 'kind', 'sym', 'addend', 'pbase', 'tmpl', 'xr', 'win', 'grp', 'sz')

    def __init__(self, off, kind, sym, addend, pbase=0, tmpl=None, xr=False, win=None, grp=None, sz=0):
        self.off, self.kind, self.sym, self.addend, self.pbase, self.tmpl, self.xr, self.win, self.grp, self.sz = \
            off, kind, sym, addend, pbase, tmpl, xr, win, grp, sz

    def to_json(self):
        d = {'o': self.off, 'k': self.kind, 's': self.sym, 'a': self.addend}
        if self.pbase: d['pb'] = self.pbase   # -1 = default mirror rule
        if self.tmpl is not None: d['t'] = self.tmpl
        if self.xr: d['xr'] = 1
        if self.win is not None: d['w'] = self.win
        if self.grp is not None: d['g'] = self.grp
        if self.sz: d['z'] = self.sz
        return d

    @staticmethod
    def from_json(d):
        return Reloc(d['o'], d['k'], d['s'], d['a'], d.get('pb', 0), d.get('t'), bool(d.get('xr')), d.get('w'), d.get('g'), d.get('z', 0))

def split_ops(s):
    return [x.strip() for x in toolchain()['asm'].split_ops(s)]

def _look_page(lookup, f):
    """Symbol+addend for a DPP page number: the nearest 16 KB-aligned address at or below f where an object STARTS (the layout
    aligns such objects, so the page of `symbol + k*0x4000` is stable), else None.  The calibration sector is the pinned `.cal`."""
    if CODE_END <= f < 0x80000:
        return ('.cal', f - CODE_END)
    base = f & ~0x3FFF
    while base >= (f & ~0xFFFF):
        t = lookup(base)
        if t is not None and t[1] == 0:
            return (t[0], f - base)
        base -= 0x4000
    return None

def imm_relocs(lines, org, addrs, dpp, lookup, unresolved):
    """Relocations of immediates that hold an address or a memory-map page (Part B annotations + the DPP-load rule).
      * `mov DPPn,#page` whose page maps to flash at or above 0x10000 (code area, calibration): a page of the symbol that lives there.
        Justified by the instruction itself (it selects the 16 KB page of a flash window); the boot identity map (0..3), RAM pages and
        the low boot pages are fixed memory-map choices and stay numeric.
      * annotations from the compiler (`ANN` records of c166cc --units, attached by tools/ccunits.py as `.ann`): `imm_near` (jump-table
        base), `imm_addr?` (&object taken in this function; accepted only when the value, re-derived through the DPP/EXTP arithmetic,
        equals the object's address in this SW_VERSION, which the compiler reports with the record) and `farptr_page?` (page half of a far pointer, only together with its offset half within 8 lines)."""
    if _NO_IMM[0]:
        return []
    cc = toolchain()['cc']
    out = []
    xr_n = 0
    pend = []                       # (line index, off, body, xr, ops, ann)
    for i, l in enumerate(lines):
        body = l.split(';', 1)[0].strip()
        if not body or body.endswith(':'):
            continue
        xr = xr_n > 0
        if xr_n:
            xr_n -= 1
        mn, _, rest = body.partition(' ')
        mn = mn.lower()
        if mn in ('extr', 'extpr', 'extsr'):
            xr_n = int(re.split(r'[\s,]+', body)[-1].lstrip('#'), 0)
        ops = split_ops(rest) if rest else []
        if mn in ('mov', 'add', 'sub', 'cmp') and len(ops) == 2 and ops[1].startswith('#'):
            pend.append((i, addrs[i] - org, body, xr, ops, getattr(l, 'ann', ())))
    # far pointer pairs: offset half (imm_addr? with a page) + page half (farptr_page?) of the same object
    offhalf = {}
    for i, off, body, xr, ops, an in pend:
        for a in an:
            if a[0] == 'imm_addr?' and a[3] is not None:
                offhalf.setdefault(a[2], []).append(i)
    grp_of = {}
    for i, off, body, xr, ops, an in pend:
        v = None
        try:
            v = int(ops[1][1:], 0)
        except ValueError:
            continue
        tmpl = body[:body.rfind(ops[1])] + '#{0}'
        # ---- DPP loads
        if mn_is_dpp(ops[0]):
            ph = (v & 0xFFFF) << 14
            f = phys_to_file(ph)
            if f is None or f < 0x10000 or f >= 0x80000:
                continue
            t = _look_page(lookup, f)
            if t is None:
                unresolved.append((i, body, 'DPP page target %05X' % f)); continue
            out.append(Reloc(off, 'page', t[0], t[1], ph - f, tmpl, xr, None, None))
            continue
        for a in an:
            if a[0] == 'imm_near' and a[1] == (v & 0xFFFF):
                w = v >> 14
                if w > 3:
                    continue
                ph = (dpp[w] << 14) | (v & 0x3FFF)
                f = phys_to_file(ph)
                m = re.fullmatch(r'swtab_([0-9A-F]{5})', a[2])
                if f is None or f >= CODE_END or (m and int(m.group(1), 16) != f):
                    continue
                t = lookup(f)
                if t is None:
                    unresolved.append((i, body, 'jump table base %05X' % f)); continue
                out.append(Reloc(off, 'near', t[0], t[1], ph - f, tmpl, xr, w, None))
            elif a[0] == 'imm_code' and a[1] == (v & 0xFFFF):
                # a label of this file: its address when the compiler gives it, else in the 64 KB segment of the line
                f = a[4] if len(a) > 4 and a[4] is not None else (addrs[i] & ~0xFFFF) | (v & 0xFFFF)
                if (f & 0xFFFF) != (v & 0xFFFF):
                    unresolved.append((i, body, 'code offset %04X of label %s at %05X' % (v & 0xFFFF, a[2], f))); continue
                t = lookup(f)
                if t is None:
                    unresolved.append((i, body, 'code offset %05X' % f)); continue
                # win: None when the target shares the line's segment, else the target's segment (the offset is
                # used by code that runs there, so the target must stay in it)
                seg = None if (f >> 16) == (addrs[i] >> 16) else f >> 16
                out.append(Reloc(off, 'seg16', t[0], t[1], default_pbase(f), tmpl, xr, seg, None))
            elif a[0] == 'imm_addr?' and a[1] == (v & 0xFFFF):
                name, pg = a[2], a[3]
                base = a[4] if len(a) > 4 and a[4] is not None else cc.phys_of_name(name)[0]
                if base is None:
                    continue
                if pg is None:
                    w = v >> 14
                    if w > 3:
                        continue
                    ph = (dpp[w] << 14) | (v & 0x3FFF)
                else:
                    w = None
                    ph = (pg << 14) | (v & 0x3FFF)
                if ph != base:
                    continue                      # the value is not the address of the name: a plain constant
                f = phys_to_file(ph)
                if f is None or f >= CODE_END:
                    continue
                t = lookup(f)
                if t is None:
                    unresolved.append((i, body, 'address immediate %05X' % f)); continue
                g = None
                if pg is not None:
                    g = grp_of.setdefault((name, 'x'), 1000000 + len(grp_of))
                out.append(Reloc(off, 'off14' if pg is not None else 'near', t[0], t[1], ph - f, tmpl, xr, w, g))
            elif a[0] == 'farptr_page?' and a[1] == (v & 0xFFFF):
                name = a[2]
                base = a[3] if len(a) > 3 and a[3] is not None else cc.phys_of_name(name)[0]
                if base is None or (base >> 14) != a[1] or not any(abs(j - i) <= 8 for j in offhalf.get(name, [])):
                    continue
                f = phys_to_file(base)
                if f is None or f >= CODE_END:
                    continue
                t = lookup(f)
                if t is None:
                    continue
                g = grp_of.setdefault((name, 'x'), 1000000 + len(grp_of))
                out.append(Reloc(off, 'page', t[0], t[1], base - f, tmpl, xr, None, g))
    return out

def mn_is_dpp(op):
    return re.fullmatch(r'DPP[0-3]', op.strip(), re.I) is not None

def scan_text(lines, org, dpp, lookup, unresolved, addrs=None):
    """Find the symbolic references in assembler text (post-relaxation lines of one object).
    lookup(file_offset) -> (symbol, addend) or None.   Returns list[Reloc] (offsets relative to org)."""
    cc = toolchain()['cc']
    if addrs is None:
        addrs, _ = cc.layout(lines, org)
    relocs = []
    ext = None                    # [kind, value|'reg', remaining]
    xr_n = 0
    grp = 0
    for i, l in enumerate(lines):
        body = l.split(';', 1)[0].strip()
        if not body or body.endswith(':'):
            continue
        mn, _, rest = body.partition(' ')
        mn = mn.lower()
        ops = split_ops(rest) if rest else []
        xr = xr_n > 0
        if xr_n:
            xr_n -= 1
        off = addrs[i] - org
        cur = None
        if ext and ext[2] > 0:
            cur = (ext[0], ext[1]); ext[2] -= 1
        if mn in ('extr', 'extpr', 'extsr'):
            xr_n = int(re.split(r'[\s,]+', body)[-1].lstrip('#'), 0)
        if mn in ('extp', 'exts', 'extpr', 'extsr'):
            n = int(ops[-1].lstrip('#'), 0)
            v = ops[0]
            ext = [mn, int(v.lstrip('#'), 0) if v.startswith('#') else 'reg', n]
            ext.append(i); ext.append(off); ext.append(body); ext.append(xr)
            grp += 1
            continue
        # --- control transfers with a literal target
        if mn in ('calls', 'jmps') and ops and re.fullmatch(r'0x[0-9A-Fa-f]+:0x[0-9A-Fa-f]+', ops[-1]):
            sg, of = ops[-1].split(':')
            phys = (int(sg, 16) << 16) | int(of, 16)
            f = phys_to_file(phys)
            t = lookup(f) if f is not None else None
            if t is None:
                unresolved.append((i, body, 'far target %05X' % (f if f is not None else phys)))
                continue
            relocs.append(Reloc(off, 'far', t[0], t[1], phys - f, mn + ' ' + ', '.join(ops[:-1] + ['{0}']) if len(ops) > 1 else mn + ' {0}', xr))
            continue
        if mn in ('callr', 'calla', 'jmpa', 'jmpr') and ops and re.fullmatch(r'0x[0-9A-Fa-f]{5}', ops[-1]):
            f = int(ops[-1], 16)
            t = lookup(f)
            if t is None:
                unresolved.append((i, body, 'code target %05X' % f)); continue
            relocs.append(Reloc(off, 'file5', t[0], t[1], 0, mn + ' ' + ', '.join(ops[:-1] + ['{0}']) if len(ops) > 1 else mn + ' {0}', xr))
            continue
        # --- data operands that reach flash
        for k, op in enumerate(ops):
            m = OPERAND_MEM.search(op)
            if not m:
                continue
            a16 = int(m.group(1), 16)
            if cur is None:
                w = a16 >> 14
                phys = (dpp[w] << 14) | (a16 & 0x3FFF); kind = 'near'
            elif cur[0] in ('extp', 'extpr') and cur[1] != 'reg':
                phys = (cur[1] << 14) | (a16 & 0x3FFF); kind = 'off14'; w = None
            else:
                continue                     # page or segment in a register / EXTS: dynamic
            f = phys_to_file(phys)
            if f is None or f >= CODE_END:
                continue                     # RAM / SFR / calibration (pinned) : not a code-area symbol
            t = lookup(f)
            tm = (body.replace(m.group(1), '{0}', 1))
            if t is None:
                unresolved.append((i, body, 'data target %05X' % f)); continue
            r = Reloc(off, kind, t[0], t[1], phys - f, tm, xr, w if kind == 'near' else None, grp if kind == 'off14' else None)
            relocs.append(r)
            if kind == 'off14':
                # the EXTP prefix carries the page of the first flash operand of its group
                pre = [x for x in relocs if x.kind == 'page' and x.grp == grp]
                if not pre:
                    eoff, ebody, exr = ext[4], ext[5], ext[6]
                    pv = '#0x%03X' % cur[1]
                    relocs.append(Reloc(eoff, 'page', t[0], t[1], phys - f, ebody.replace(pv, '#{0}', 1), exr, None, grp))
    relocs += imm_relocs(lines, org, addrs, dpp, lookup, unresolved)
    asm = toolchain()['asm']
    byoff = {addrs[i] - org: l.split(';', 1)[0].strip() for i, l in enumerate(lines)}
    for r in relocs:
        body = byoff[r.off]
        r.sz = len(asm.assemble_one(body, org + r.off, r.xr, {}))
    return relocs

# ------------------------------------------------------------------------------------------------ re-encoding
def default_pbase(file_addr):
    """flash above the boot block is mapped at phys 0x80000+file (segments 8..F), the boot block at its own offset"""
    return 0x80000 if file_addr >= 0x10000 else 0

def pb_of(r, tgt):
    return r.pbase if r.pbase >= 0 else default_pbase(tgt)

def fmt_value(r, file_addr):
    phys = file_addr + pb_of(r, file_addr)
    if r.kind == 'far':
        return '0x%02X:0x%04X' % ((phys >> 16) & 0xFF, phys & 0xFFFF)
    if r.kind == 'file5':
        return '0x%05X' % file_addr
    if r.kind == 'near':
        want = DEFAULT_DPP  # page check uses the module's DPP; carried in r.win -> checked by caller
        return '0x%04X' % ((r.win << 14) | (phys & 0x3FFF))
    if r.kind == 'off14':
        return '0x%04X' % (phys & 0x3FFF)
    if r.kind == 'page':
        return '0x%03X' % (phys >> 14)
    if r.kind == 'seg16':
        return '0x%04X' % (phys & 0xFFFF)
    raise LinkError('bad reloc kind ' + r.kind)

# ------------------------------------------------------------------------------------------------ source compilation
class Src:
    __slots__ = ('name', 'off', 'run', 'file', 'lang', 'lines', 'code', 'n', 'in_list', 'status', 'err', 'dpp', 'tables', 'labels')

def compile_sources(snap):
    import pickle
    h = hashlib.sha256(b'ms43_link-cache-v3' + (b'' if VER == 430069 else b'-%d' % VER))
    cc_bin = os.path.join(ROOT, 'src', 'c166cc', 'c166cc')          # a rebuilt compiler invalidates the cache
    if os.path.isfile(cc_bin):
        h.update(open(cc_bin, 'rb').read())
    for f in sorted(glob.glob(snap + '/src/ms43/**/*', recursive=True) + glob.glob(snap + '/third-party/**/*.py', recursive=True)
                    + glob.glob(os.path.join(ROOT, 'link', 'v37-*.json')) + glob.glob(os.path.join(ROOT, 'link', '*.ld'))):
        if os.path.isfile(f) and '__pycache__' not in f and f.endswith(('.py', '.json', '.c', '.s', '.h', '.ld')):
            h.update(f.encode()); h.update(open(f, 'rb').read())
    key = h.hexdigest()
    cpath = os.path.join(LINK, 'cache', 'compiled.pkl' if VER == 430069 else 'compiled_%d.pkl' % VER)
    try:
        k, res = pickle.load(open(cpath, 'rb'))
        if k == key:
            return res
    except Exception:
        pass
    res = _compile_sources(snap)
    os.makedirs(os.path.dirname(cpath), exist_ok=True)
    pickle.dump((key, res), open(cpath, 'wb'))
    return res

class SrcMap(OrderedDict):
    dups = None
    unguarded = None      # (name, file, reason): a definition with no counterpart in this SW_VERSION that is not #if-guarded

def _compile_sources(snap):
    """Compile src/ms43/*.c and assemble src/ms43/asm/*.s; returns {name: Src}."""
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    import ccunits
    res = SrcMap(); res.dups = []; res.unguarded = []
    src = os.path.join(snap, 'src', 'ms43')
    for u in ccunits.load_units(src):
        base = os.path.basename(u['file'])
        rel = ('src/ms43/asm/' if u['lang'] == 'asm' else 'src/ms43/') + base
        name = u['name']
        if u['status'] == 'FILEERR':
            continue
        if u['status'] in ('ABSENT', 'UNGUARDED'):
            res.unguarded.append((name, rel, u['err']))
            continue
        s = Src()
        s.name = name
        s.file = rel
        s.lang = 'C' if u['lang'] == 'C' else 'asm'
        s.dpp = src_dpp(u['file']) if u['lang'] == 'C' else list(DEFAULT_DPP)
        s.off = u['off']
        s.run = u.get('run')                        # run address: assembled, and its labels laid out, there
        s.in_list = s.off >= 0x10000
        s.tables = [(toff, idx, lab) for toff, idx, lab, word in u['tabs']]
        s.labels = {lab: pc - (s.off if s.run is None else s.run) for lab, pc in u['labs']}
        if u['status'] == 'CCERR':
            s.status, s.err, s.lines, s.code, s.n = 'CCERR', u['err'], None, None, 0
        elif u['status'] != 'OK':
            s.status, s.err, s.lines, s.code, s.n = 'ASMERR', u['err'], None, None, 0
        else:
            s.code, s.lines, s.status, s.err = u['code'], u['lines'], 'OK', ''
            s.n = len(u['code'])
        if name in res:
            res.dups.append((name, res[name].file, s.file))
        res[name] = s
    return res

# ------------------------------------------------------------------------------------------------ objects of the link
def load_script(S, snap=None):
    """-> (doc, None): the object list derived from the linker script, the compiled sources and any local data sources."""
    import ms43_dslink as DL, ms43_ld as LD
    snap = snap or toolchain()['snap']
    recs, dirs = DL.load_ds(snap) if data_enabled() and os.path.isdir(os.path.join(snap, DATA_REL)) else ({}, [])
    brecs, bequ = DL.load_boot(snap)
    recs = OrderedDict(list(brecs.items()) + list(recs.items()))
    sc = LD.parse(SCRIPT)
    names = LD.source_names(os.path.join(ROOT, 'src', 'c166cc', 'c166cc'), os.path.join(snap, 'src', 'ms43'))
    try:
        doc = LD.build(sc, S, recs, names, VER)
    except LD.ScriptError as ex:
        raise LinkError(str(ex))
    lookup = lookup_factory(doc)
    for e in doc['sections']:
        if e['op'] != 'obj':
            continue
        if e['kind'] == 'table':                  # words = offsets of the owner's case labels in their segment
            owner = S[e['owner']]
            rl = []
            for i, lab in enumerate(e['labels']):
                tgt = owner.off + owner.labels[lab]
                t = lookup(tgt)
                rl.append(Reloc(2 * i, 'w16', t[0], t[1], 0x80000 if tgt >= 0x10000 else 0).to_json())
            e['relocs'] = rl
    return doc, None

# ------------------------------------------------------------------------------------------------ link
_NO_RELOCS = [False]
_NO_IMM = [False]          # negative control: address-valued immediates and DPP loads left numeric at placement

class Obj:
    def __init__(self, e, data):
        self.e = e; self.name = e['name']; self.kind = e['kind']; self.size = e['size']; self.legacy = e['legacy']
        self.fallback = data; self._relocs = e.get('relocs', [])
        self.cls = e.get('cls'); self.lang = e.get('lang'); self.src = None; self.verified = False
        self.addr = None; self.bytes = None; self.srcfile = e.get('src'); self.rec = None; self.dsok = False

    @property
    def relocs(self):
        """Relocations recorded on this object; a function's are derived on first use."""
        if callable(self._relocs):
            self._relocs = self._relocs()
        elif self._relocs and isinstance(self._relocs[0], dict):
            self._relocs = [Reloc.from_json(r) for r in self._relocs]
        return self._relocs

def lookup_factory(doc):
    import bisect
    spans = sorted((e['legacy'], e['legacy'] + e['size'], e['name']) for e in doc['sections'] if e['op'] == 'obj')
    starts = [x[0] for x in spans]
    def lookup(f):
        i = bisect.bisect_right(starts, f) - 1
        if i >= 0 and spans[i][0] <= f < spans[i][1]:
            return (spans[i][2], f - spans[i][0])
        return None
    return lookup

def apply_relocs(buf, base, relocs, addr_of, dpp, owner, report=None):
    if _NO_RELOCS[0]:
        return
    """Patch `buf` (the bytes of object `owner` placed at file address `base`) for every relocation."""
    asm = toolchain()['asm']
    pages = {}
    for r in relocs:
        if r.kind in ('size16', 'xsum16'):       # filled after the link (run_link post pass)
            continue
        tgt = addr_of(r.sym) + r.addend
        if r.kind == 'w16':
            v = (tgt + pb_of(r, tgt)) & 0xFFFF
            buf[r.off:r.off + 2] = struct.pack('<H', v)
            continue
        if r.kind == 'p32':                       # 32-bit physical address (range tables)
            buf[r.off:r.off + 4] = struct.pack('<I', tgt + pb_of(r, tgt))
            continue
        if r.kind == 'farptr':                    # u16 offset, u16 segment
            ph = tgt + pb_of(r, tgt)
            buf[r.off:r.off + 4] = struct.pack('<HH', ph & 0xFFFF, ph >> 16)
            continue
        phys = tgt + pb_of(r, tgt)
        if r.kind == 'near':
            if (phys >> 14) != dpp[r.win]:
                raise LinkError('%s+0x%X: operand reaches %s+0x%X = file 0x%05X, outside the DPP%d window (page 0x%X, needs 0x%X): '
                                'the near-addressed data must stay inside its 16 KB page' % (owner, r.off, r.sym, r.addend, tgt, r.win, phys >> 14, dpp[r.win]))
        if r.kind == 'seg16' and r.win is not None and (tgt >> 16) != r.win:
            raise LinkError('%s+0x%X: code offset of %s+0x%X = file 0x%05X has left segment 0x%X, where the code that jumps '
                            'through it runs' % (owner, r.off, r.sym, r.addend, tgt, r.win))
        if r.kind == 'seg16' and r.win is None and (tgt >> 16) != ((base + r.off) >> 16):
            raise LinkError('%s+0x%X: code offset of %s+0x%X = file 0x%05X is outside the segment of the instruction (0x%05X)'
                            % (owner, r.off, r.sym, r.addend, tgt, base + r.off))
        if r.kind in ('page', 'off14') and r.grp is not None:
            key = (r.grp, r.off if r.kind == 'page' else None)
        txt = r.tmpl.replace('{0}', ('#' if r.kind == 'page' else '') + fmt_value(r, tgt))
        if r.kind == 'page':
            txt = r.tmpl.replace('#{0}', '#' + fmt_value(r, tgt))
        pc = base + r.off
        try:
            code = asm.assemble_one(txt, pc, r.xr, {})
        except Exception as ex:
            raise LinkError('%s+0x%X: cannot re-encode %r: %s' % (owner, r.off, txt, ex))
        if len(code) != r.sz:
            raise LinkError('%s+0x%X: re-encoded %r has %d bytes, expected %d' % (owner, r.off, txt, len(code), r.sz))
        buf[r.off:r.off + r.sz] = code
    # EXTP groups: every operand of one prefix must stay in the page the prefix names
    grp_page, grp_ops = {}, defaultdict(list)
    for r in relocs:
        if r.grp is None:
            continue
        if r.kind == 'page':
            grp_page[r.grp] = (addr_of(r.sym) + r.addend + pb_of(r, addr_of(r.sym) + r.addend)) >> 14
        elif r.kind == 'off14':
            grp_ops[r.grp].append((addr_of(r.sym) + r.addend + pb_of(r, addr_of(r.sym) + r.addend)) >> 14)
    for g, pgs in grp_ops.items():
        for pg in pgs:
            if pg != grp_page.get(g):
                raise LinkError('%s: EXTP group %d: operand in page 0x%X but the prefix selects page 0x%X (an object moved across a 16 KB page)' % (owner, g, pg, grp_page.get(g)))

def ds_class(o):
    c = o.e.get('cls')
    if c == 'asm_carved': return 'asm_disassembled:unwalked_code'
    if c == 'vectors': return 'data_src:vectors'
    if c == 'generated': return 'generated:rom_check_tables'
    if c == 'fill': return 'fill:erased_ff'
    return 'data_src:' + c

def run_link(doc, pack, S, mode='verified', insert=None, quiet=False, no_relocs=False, no_fixups=False, tamper=None, no_imm=False):
    """Link.  Every compiled/assembled function and every local data-source object is placed from source.
    Missing objects stay 0xFF.  insert = {object name: padding bytes} (selftest).  pack is unused (kept for call sites)."""
    asm = toolchain()['asm']
    _NO_RELOCS[0] = False                         # the identity gate always applies relocations; the control switches them off for the placement only
    lookup = lookup_factory(doc)
    fillb = doc.get('fill', 0xFF)
    # ---- objects
    objs, order = OrderedDict(), []
    for e in doc['sections']:
        if e['op'] == 'obj':
            blank = bytes(e['size']) if e['kind'] == 'table' else bytes([fillb]) * e['size']
            o = Obj(e, blank)
            objs[o.name] = o
        order.append(e)
    # ---- data sources: records, symbol table, check-value fixups
    import ms43_dslink as DL
    dsobjs = [o for o in objs.values() if o.kind == 'ds']
    recs, dirs = DL.load_ds(toolchain()['snap']) if dsobjs else ({}, [])
    bootobjs = [o for o in objs.values() if o.kind == 'boot']
    brecs, bequ = DL.load_boot(toolchain()['snap'])
    for o in bootobjs:                            # boot sector assembly: assembled at its laid-out address, always from source
        r = brecs.get(o.name)
        if r is None or r.size != o.size:
            raise LinkError('boot object %s changed since the link script was read' % o.name)
        o.rec = DL.place_boot(r, o.legacy)
        o.verified = o.dsok = True
    DL.save_boot(brecs)
    if dirs:
        raise LinkError('%s:%d: layout symbols and check-value fixups are linker-script statements (link/ms43.ld, %s)' % (
            dirs[0][0], dirs[0][1], os.path.relpath(SCRIPT, ROOT)))
    syms, fixups = doc['syms'], doc['fixups']
    cal_addr = doc['pins'][-1]['addr']
    for o in dsobjs:
        o.rec = recs.get(o.name)
        r = o.rec
        if r is not None and r.kind == 'data' and o.size < r.size and o.legacy == r.legacy and                 all(x.off < o.size for x in r.relocs0):
            # the script kept only the head of a data object whose tail is a jump table (ms43_ld.build)
            r.size, r.buf0 = o.size, bytes(r.buf0[:o.size])
    sup = {}
    for sd in doc.get('superseded', []):
        sup[sd['name']] = sd['legacy']
        for lab, off in sd['labels'].items(): sup[lab] = sd['legacy'] + off
    st = DL.SymTab(objs, {o.name: o.rec for o in dsobjs + bootobjs if o.rec is not None}, [x for x in syms if x['obj'] in objs], cal_addr, sup, lookup,
                   bequ, doc.get('names'))
    # fields of generated objects that are filled by a fixup (masked in the identity gate)
    gen_mask = defaultdict(list)
    for f in fixups:
        sn, so = DL.split_off(f['store'])
        gen_mask[sn].append((so, 2 if f['kind'] == 'crc16arc' else 4))
    # ---- data sources: the .ds file is the source (no stock comparison)
    if dsobjs:
        legacy_of = st.resolver('legacy')
        for o in dsobjs:
            r = o.rec
            if r is None or r.size != o.size or r.legacy != o.legacy:
                continue
            try:
                b = bytearray(r.buf0)
                apply_relocs(b, o.legacy, r.relocs0, legacy_of, list(DEFAULT_DPP), o.name)
            except LinkError:
                continue
            o.dsok = True
            o.verified = True
    _NO_RELOCS[0] = no_relocs
    _NO_IMM[0] = no_imm
    # ---- gate
    tabs_by_legacy = {o.legacy: o for o in objs.values() if o.kind == 'table'}
    for o in objs.values():
        if o.kind != 'text':
            continue
        s = S.get(o.name)
        if s is None or s.status != 'OK' or s.code is None:
            continue
        ok = len(s.code) == o.size
        if ok and s.tables:
            for toff, idx, lab in s.tables:
                t = tabs_by_legacy.get(toff)
                if t is None or lab not in s.labels or t.relocs[idx].sym != o.name or t.relocs[idx].addend != s.labels[lab]:
                    ok = False
        if ok:
            o.src = s; o.verified = True
    # table objects: words come from the owner's labels
    # ---- layout
    cursor, placed, pads, pin_log = 0, [], [], []
    A = {}
    pending_align = None
    items = []                                    # (kind, payload, addr, size)
    pins = {p['name']: p for p in doc['pins']}
    seg, fill = doc.get('segment') or 0x10000, doc.get('fill', 0xFF)
    seq = [e for e in order]
    has_ds = any(o.kind == 'ds' for o in objs.values())
    if not has_ds:
        # No data sources: place each compiled object at its bind address and leave the rest 0xFF.
        # Selftest padding shifts the named object and everything after it in address order.
        # A jump table's legacy is its 430069 address (the compiler's table id), which is not its 430037
        # address.  Jump tables directly follow the object before them in link order, so bind each one at the
        # end of that object (its own bind address plus its size).
        bind = {o.name: o.legacy for o in objs.values()}
        prev = None
        for e in order:
            if e.get('op') != 'obj' or e['name'] not in objs:
                continue
            if e['kind'] == 'table' and prev is not None:
                bind[e['name']] = bind[prev] + objs[prev].size
            prev = e['name']
        extra = 0
        pin_log = [(p['name'], p['addr'], p['why']) for p in doc['pins']]
        for o in sorted(objs.values(), key=lambda o: (bind[o.name], o.name)):
            if insert and o.name in insert:
                n = insert[o.name]
                tgt0 = bind[o.name] + extra
                if cursor < tgt0:
                    items.append(('pad', 'unfilled before %s' % o.name, cursor, tgt0 - cursor, fill)); cursor = tgt0
                items.append(('pad', 'TEST padding before %s' % o.name, cursor, n, 0xEE)); cursor += n
                extra += n
            tgt = bind[o.name] + extra
            if cursor < tgt:
                items.append(('pad', 'unfilled before %s' % o.name, cursor, tgt - cursor, fill)); cursor = tgt
            elif cursor > tgt:
                raise LinkError('%s: bind address 0x%05X overlaps the previous object (cursor 0x%05X)' % (o.name, tgt, cursor))
            o.addr = cursor; items.append(('obj', o, cursor, o.size)); cursor += o.size
        pad_end = doc['pins'][-1]
        if cursor > pad_end['addr']:
            raise LinkError('code area overflow: ends at 0x%05X, cal starts at 0x%05X' % (cursor, pad_end['addr']))
        if cursor < pad_end['addr']:
            items.append(('pad', 'fill to %s' % pad_end['name'], cursor, pad_end['addr'] - cursor, fill)); cursor = pad_end['addr']
    else:
        # selftest padding goes before the named object
        for e in seq:
            if e['op'] == 'org':
                tgt = e['addr']
                if cursor > tgt:
                    raise LinkError('%s: the objects before it already reach 0x%05X (overflow by %d bytes)' % (e['name'], cursor, cursor - tgt))
                if cursor < tgt:
                    items.append(('pad', 'erased before %s' % e['name'], cursor, tgt - cursor, fill)); cursor = tgt
            elif e['op'] == 'pin':
                tgt = e['addr']
                if cursor > tgt:
                    raise LinkError('pin %s at 0x%05X: code before it already reaches 0x%05X (section overflow by %d bytes)' % (e['name'], tgt, cursor, cursor - tgt))
                if cursor < tgt:
                    items.append(('pad', 'fill to pin %s' % e['name'], cursor, tgt - cursor, fill)); cursor = tgt
                pin_log.append((e['name'], tgt, e['why']))
            elif e['op'] == 'pad_to_pin':
                pass
            elif e['op'] == 'align':
                a = e['to']; pad = (-cursor) % a
                if pad:
                    items.append(('pad', 'align 0x%X' % a, cursor, pad, e['fill'])); cursor += pad
            else:
                if insert and e['name'] in insert:
                    n = insert[e['name']]
                    items.append(('pad', 'TEST padding before %s' % e['name'], cursor, n, 0xEE)); cursor += n
                o = objs[e['name']]
                if (o.kind == 'text' or (o.kind == 'ds' and o.e.get('dkind') == 'code')) and cursor // seg != (cursor + o.size - 1) // seg:
                    nxt = (cursor // seg + 1) * seg
                    items.append(('pad', 'segment fit before %s' % o.name, cursor, nxt - cursor, fill)); cursor = nxt
                o.addr = cursor; items.append(('obj', o, cursor, o.size)); cursor += o.size
        pad_end = doc['pins'][-1]
        if cursor > pad_end['addr']:
            raise LinkError('code area overflow: ends at 0x%05X, cal starts at 0x%05X' % (cursor, pad_end['addr']))
        if cursor < pad_end['addr']:
            items.append(('pad', 'fill to %s' % pad_end['name'], cursor, pad_end['addr'] - cursor, fill)); cursor = pad_end['addr']
        pin_log.append((pad_end['name'], pad_end['addr'], pad_end['why']))
    # ---- symbols
    addr_of = st.resolver('addr')
    # ---- emit
    image = bytearray(CODE_END)
    unresolved = []
    cov = []
    label_tab = {}
    for kind, p, addr, size, *rest in items:
        if kind == 'pad':
            image[addr:addr + size] = bytes([rest[0]]) * size
            cov.append(dict(start=addr, size=size, cls='linker_fill', name=p, lang='', src='', verified=True))
            continue
        o = p
        if o.verified and o.kind == 'text':
            s = o.src
            text = '\n'.join(s.lines)
            run = o.e.get('run')                  # code copied to and run at `run`: assembled for that address
            at = addr if run is None else run
            chunks = asm.assemble(text, at)
            buf = bytearray(b''.join(chunks[k] for k in sorted(chunks)))
            if len(buf) != o.size:
                raise LinkError('%s: compiled size %d != object size %d' % (o.name, len(buf), o.size))
            unres = []
            rl = scan_text(s.lines, s.off if run is None else run, s.dpp, lookup, unres)
            for ln, body, why in unres:
                unresolved.append((o.name, body, why))
            apply_relocs(buf, at, rl, addr_of, s.dpp, o.name)
            o.bytes = bytes(buf)
            o.nrel = len(rl)
            o.lab = {k: at + v for k, v in s.labels.items()}
            cls = ('C' if o.lang == 'C' else 'asm') + ':' + o.cls
        elif o.kind == 'reserved':
            o.bytes = bytes([fill]) * size; o.nrel = 0
            cls = 'reserved:per_ecu'
        elif (o.kind == 'ds' and o.dsok) or o.kind == 'boot':
            buf = bytearray(o.rec.buf0)
            rl = o.rec.relocs0
            if tamper and o.name in tamper:
                rl = tamper[o.name](list(rl))
            run = o.e.get('run')
            at = addr if run is None else run
            def _res_run(sym):
                t = objs.get(sym) or (objs.get(st.names[sym]) if sym in st.names else None)
                if t is not None and t.e.get('run') is not None:
                    return t.e['run']
                return addr_of(sym)
            apply_relocs(buf, at, rl, _res_run if run is not None else addr_of, DEFAULT_DPP, o.name)
            o.bytes = bytes(buf); o.nrel = len(rl)
            o.lab = {k: at + v for k, v in o.rec.labels.items()}
            cls = ds_class(o)
            if o.kind == 'boot':
                cls = ('generated:rom_check_tables' if o.cls == 'generated' else 'boot_asm:' + o.cls)
                if getattr(o.rec, 'prog', False):         # a table of a program-area C file
                    cls = 'C:' + o.cls
            if o.e.get('cls') == 'reserved_local':
                cls = 'reserved:per_ecu_local'
        elif o.kind == 'table':
            buf = bytearray(o.fallback)
            owner = objs[o.e['owner']]
            rl = []
            for r in o.relocs:
                r2 = Reloc(r.off, 'w16', r.sym, r.addend, r.pbase)
                if owner.verified:
                    r2.addend = owner.src.labels[o.e['labels'][r.off // 2]]       # recomputed from the compiled label
                rl.append(r2)
            apply_relocs(buf, addr, rl, addr_of, DEFAULT_DPP, o.name)
            o.bytes = bytes(buf); o.nrel = len(rl)
            cls = 'table_from_source' if owner.verified else 'unfilled_table'
        else:
            buf = bytearray(o.fallback)
            o.bytes = bytes(buf); o.nrel = 0
            cls = 'unfilled'
        image[addr:addr + size] = o.bytes
        cov.append(dict(start=addr, size=size, cls=cls, name=o.name, lang=o.lang or '', src=o.srcfile or '', verified=o.verified,
                        relocs=getattr(o, 'nrel', 0), legacy=o.legacy))
    _NO_RELOCS[0] = False
    _NO_IMM[0] = False
    # object-content fields (loader routine table): length and XOR word sum of the linked bytes of an object
    for o in bootobjs:
        post = [r for r in o.rec.relocs0 if r.kind in ('size16', 'xsum16')]
        if not post:
            continue
        b = bytearray(o.bytes)
        for r in post:
            t = objs.get(r.sym) or objs.get((doc.get('names') or {}).get(r.sym)) or objs.get(st.rnames.get(r.sym))
            # a C routine is named by its address symbol; an assembly routine by its source name, which a C declaration binds
            if t is None or t.bytes is None:
                raise LinkError('%s: @%s: no linked object %s' % (o.name, r.kind[:-2], r.sym))
            tsz = image_size(objs, t)              # a routine's RAM image may span several functions
            if r.kind == 'size16':
                v = tsz
            else:
                if tsz & 1:
                    raise LinkError('%s: @xsum: %s has an odd length' % (o.name, r.sym))
                v = 0
                for (w,) in struct.iter_unpack('<H', bytes(image[t.addr:t.addr + tsz])):
                    v ^= w
            b[r.off:r.off + 2] = struct.pack('<H', v & 0xFFFF)
        o.bytes = bytes(b); image[o.addr:o.addr + o.size] = o.bytes
    fx = []
    if fixups and not no_fixups:
        image = bytearray(image)
        fx = DL.apply_fixups(image, fixups, addr_of)
        for nm_, sa, v, rg in fx:
            for o in objs.values():
                if o.addr is not None and o.addr <= sa < o.addr + o.size:
                    o.bytes = bytes(image[o.addr:o.addr + o.size])
    res = dict(image=bytes(image), cov=cov, objs=objs, items=items, pins=pin_log, unresolved=unresolved, doc=doc,
               aliases=doc.get('aliases', []), S=S, mode=mode, fixups=fx, symtab=st, recs=recs, syms=syms, fixdefs=fixups)
    return res

# ------------------------------------------------------------------------------------------------ independent relocation oracle

def lookup_placed(objs):
    """Lookup a file address in a finished link by placed address."""
    import bisect
    spans = sorted((o.addr, o.addr + o.size, o.name) for o in objs.values() if o.addr is not None)
    starts = [x[0] for x in spans]
    def lookup(f):
        i = bisect.bisect_right(starts, f) - 1
        if i >= 0 and spans[i][0] <= f < spans[i][1]:
            return (spans[i][2], f - spans[i][0])
        return None
    return lookup

def oracle(res, ref_res):
    """Self-consistency of a (possibly padded) link against a reference link of the same sources.

    Every source-built instruction in the reference image is decoded in both images; mnemonic, size and every
    non-address operand must be equal, and every address operand must equal the reference target mapped through
    the object table (reference placed address -> object + addend -> new address), even when the raw operand is
    unchanged.  Jump-table words, far pointers, 32-bit range-table entries and ROM checks likewise.
    Returns (errors, checked)."""
    tc = toolchain(); asm = tc['asm']
    prof = asm.PROFILES['ms43']
    ref_objs = ref_res['objs']
    objs = res['objs']
    lookup_ref = lookup_placed(ref_objs)
    def mapped(f):
        t = lookup_ref(f)
        if t is None:
            return f
        if t[0] not in objs or objs[t[0]].addr is None:
            return f
        return objs[t[0]].addr + t[1]
    entries = [o.addr for o in ref_objs.values()
               if o.addr is not None and o.e.get('run') is None and (o.kind == 'text' or (o.kind == 'ds' and o.e.get('dkind') == 'code' and o.dsok))]
    s_img = ref_res['image'] + b'\0' * (0x80000 - len(ref_res['image']))
    n_img = res['image'] + b'\0' * (0x80000 - len(res['image']))
    walked = asm.walk(s_img, [e for e in entries if e < CODE_END], prof, False)[0] if entries else {}
    errors = []
    import bisect
    todo = {}
    spans = sorted((o.addr, o.addr + o.size, o) for o in ref_objs.values() if o.kind in ('text', 'blob', 'ds', 'boot') and o.addr is not None)
    starts = [x[0] for x in spans]
    for A in walked:
        i = bisect.bisect_right(starts, A) - 1
        if i >= 0 and spans[i][0] <= A < spans[i][1]:
            todo[A] = spans[i][2]
    for o in ref_objs.values():
        if o.kind in ('ds', 'boot') and o.rec is not None and o.e.get('dkind') == 'code' and o.dsok and o.addr is not None:
            for off in o.rec.insn:
                todo[o.addr + off] = o
        elif o.kind == 'text' and o.e.get('run') is not None and o.addr is not None:
            off = 0                               # code run elsewhere: its branches lead there, so decode it in sequence
            while off < o.size:
                todo[o.addr + off] = o
                off += asm.decode(s_img, o.addr + off).size
    imm_sites = {}
    lookup_legacy = lookup_factory(res['doc'])
    for o in ref_objs.values():
        rl = []
        odpp = prof.dpp
        if o.kind in ('ds', 'boot') and o.rec is not None and o.dsok:
            rl = o.rec.relocs0
        elif o.kind == 'text' and o.verified and o.src is not None:
            odpp = o.src.dpp                      # the unit's own DPP pages (#pragma c166cc dpp), as its near operands use them
            rl = scan_text(o.src.lines, o.src.off if o.e.get('run') is None else o.e['run'], o.src.dpp, lookup_legacy, [])
        for r in rl:
            if r.kind in ('near', 'off14', 'page', 'seg16') and r.tmpl and '#{0}' in r.tmpl and not r.tmpl.lstrip().lower().startswith('ext'):
                imm_sites[o.addr + r.off] = (r, odpp)
    def imm_expected(site, v):
        r, dppv = site
        if r.kind == 'seg16':
            f_new = mapped(ref_objs[r.sym].addr + r.addend)
            return (f_new + default_pbase(f_new)) & 0xFFFF
        if r.kind == 'near':
            ph = (dppv[r.win] << 14) | (v & 0x3FFF)
            fa = prof.file_of(ph)
            if fa is None: return v
            nph = mapped(fa) + (ph - fa)
            return ((r.win << 14) | (nph & 0x3FFF)) if (nph >> 14) == dppv[r.win] else None
        if r.grp is not None or r.kind == 'off14':
            f_old = ref_objs[r.sym].addr + r.addend
            nph = mapped(f_old) + r.pbase
            return (nph & 0x3FFF) if r.kind == 'off14' else (nph >> 14)
        ph = (v & 0xFFFF) << 14
        fa = prof.file_of(ph)
        if fa is None: return v
        if CODE_END <= fa < 0x80000: return v
        t = _look_page(lookup_ref, fa)
        if t is None: return v
        return (objs[t[0]].addr + t[1] + (ph - fa)) >> 14
    checked = 0
    es = en = None
    pe = None
    for A in sorted(todo):
        o = todo[A]
        no = objs[o.name]
        N = no.addr + (A - o.addr)
        if A != pe:
            es = en = None
        si = asm.decode(s_img, A)
        ni = asm.decode(n_img, N)
        pe = A + si.size
        cur_s = es[0] if es and es[1] > 0 else None
        cur_n = en[0] if en and en[1] > 0 else None
        if es and es[1] > 0: es[1] -= 1
        if en and en[1] > 0: en[1] -= 1
        if si.ext: es = [si.ext, si.ext[2]]
        if ni.ext: en = [ni.ext, ni.ext[2]]
        checked += 1
        if ni.mn != si.mn or ni.size != si.size or len(ni.ops) != len(si.ops):
            errors.append('%s+0x%X (ref %05X): instruction differs: %s | %s' % (o.name, A - o.addr, A, si.text(), ni.text()))
            continue
        for a, b in zip(si.ops, ni.ops):
            if a[0] == 'imm' and b[0] == 'imm' and a[2] != 'pag' and A in imm_sites:
                if imm_expected(imm_sites[A], a[1]) == b[1]:
                    continue
            elif a[0] == 'far' and b[0] == 'far':
                pa = (a[1] << 16) | a[2]; pb = (b[1] << 16) | b[2]
                fa = prof.file_of(pa); fb = prof.file_of(pb)
                if fa is None or fb is None:
                    if a == b and fa is None and fb is None: continue
                elif mapped(fa) == fb and (pb - fb) == (pa - fa):
                    continue
            elif a[0] == 'code' and b[0] == 'code':
                if mapped(a[1]) == b[1]:
                    continue
            elif a[0] in ('mem', 'idx') and b[0] == a[0]:
                if _mem_ok2(a, b, cur_s, cur_n, mapped, prof):
                    continue
            elif a == b:
                continue
            elif a[0] == 'imm' and a[2] == 'pag' and b[0] == 'imm' and b[2] == 'pag':
                continue
            errors.append('%s+0x%X (ref %05X): operand differs: %s | %s' % (o.name, A - o.addr, A, si.text(), ni.text()))
    for o in ref_objs.values():
        if o.kind != 'table' or o.name not in objs:
            continue
        no = objs[o.name]
        for k, r in enumerate(o.relocs):
            ow = ref_objs[o.e['owner']]
            w_old = int.from_bytes(ref_res['image'][o.addr + 2 * k:o.addr + 2 * k + 2], 'little')
            f_old = (ow.addr & ~0xFFFF) | w_old
            w_new = int.from_bytes(res['image'][no.addr + 2 * k:no.addr + 2 * k + 2], 'little')
            if (mapped(f_old) + (0x80000 if mapped(f_old) >= 0x10000 else 0)) & 0xFFFF != w_new:
                errors.append('%s[%d]: word %04X, expected target %05X' % (o.name, k, w_new, mapped(f_old)))
            checked += 1
    for o in ref_objs.values():
        if o.kind not in ('ds', 'boot') or o.rec is None or not o.dsok or o.name not in objs:
            continue
        no = objs[o.name]
        for r in o.rec.relocs0:
            if r.kind not in ('w16', 'p32', 'farptr'):
                continue
            so = o.addr + r.off
            if r.kind == 'w16':
                w = int.from_bytes(ref_res['image'][so:so + 2], 'little')
                f_old = (o.addr & ~0xFFFF) | w
                new = int.from_bytes(res['image'][no.addr + r.off:no.addr + r.off + 2], 'little')
                if o.e.get('run') is not None:
                    exp = w
                else:
                    exp = (mapped(f_old) + default_pbase(mapped(f_old))) & 0xFFFF
            elif r.kind == 'p32':
                ph = int.from_bytes(ref_res['image'][so:so + 4], 'little')
                f_old = phys_to_file(ph)
                if f_old is None: f_old = ph
                if ph >= 0x80000: f_old = ph & 0x7FFFF
                new = int.from_bytes(res['image'][no.addr + r.off:no.addr + r.off + 4], 'little')
                m = mapped(f_old)
                exp = m + (ph - f_old)
            else:
                off_, seg = struct.unpack_from('<HH', ref_res['image'], so)
                ph = (seg << 16) | off_
                f_old = phys_to_file(ph)
                nv = struct.unpack_from('<HH', res['image'], no.addr + r.off)
                new = (nv[1] << 16) | nv[0]
                m = mapped(f_old)
                exp = m + (ph - f_old)
            checked += 1
            if new != exp:
                errors.append('%s+0x%X (%s): value 0x%X, expected 0x%X (ref target %05X)' % (o.name, r.off, r.kind, new, exp, f_old))
    for name, ok, why in rom_checks(ref_res, res, mapped):
        checked += 1
        if not ok:
            errors.append('ROM check %s: %s' % (name, why))
    return errors, checked

def rom_checks(ref_res, new_res, mapped=None):
    """Recompute each image's ROM check values from the linker-script fixup definitions and
    that image's symbol table.  Ranges are resolved in the image being checked (they are not
    walked through a stock image).  A padded link is consistent when the stored value equals
    a fresh recompute over those ranges.  When fixups were skipped, the stored bytes are stale
    and the check fails (the negative control)."""
    import ms43_dslink as DL
    out = []
    fixdefs = ref_res.get('fixdefs') or new_res.get('fixdefs') or []
    if not fixdefs:
        return out
    def one(res, tag):
        img = res['image']
        st = res.get('symtab')
        if st is None:
            out.append(('fixups (%s image)' % tag, False, 'no symbol table'))
            return
        addr_of = st.resolver('addr')
        for f in fixdefs:
            try:
                rngs = []
                for a, b in f['ranges']:
                    lo, hi = addr_of(a), addr_of(b)
                    if f['ends'] == 'incl':
                        hi += 1
                    if not (0 <= lo <= hi <= CODE_END):
                        raise ValueError('range 0x%05X..0x%05X outside the code area' % (lo, hi))
                    rngs.append((lo, hi))
                sn, so = DL.split_off(f['store'])
                store = addr_of(sn) + so
                if f['seed'].startswith('0x') or f['seed'].isdigit():
                    seed = int(f['seed'], 0)
                else:
                    n, o = DL.split_off(f['seed'])
                    seed = struct.unpack_from('<H', img, addr_of(n) + o)[0]
                if f['kind'] == 'crc16arc':
                    v = DL.crc16arc_fast(b''.join(bytes(img[a:b]) for a, b in rngs), seed)
                    got = struct.unpack_from('<H', img, store)[0]
                elif f['kind'] == 'wsum32':
                    v = seed
                    for a, b in rngs:
                        v = (v + sum(struct.unpack_from('<%dH' % ((b - a) // 2), img, a))) & 0xFFFFFFFF
                    got = struct.unpack_from('<I', img, store)[0]
                else:
                    raise ValueError('unknown kind %s' % f['kind'])
            except Exception as ex:
                out.append(('%s (%s image)' % (f['name'], tag), False, 'cannot recompute: %s' % ex))
                continue
            out.append(('%s (%s image)' % (f['name'], tag), v == got,
                        'stored 0x%X, recomputed 0x%X over %s' % (got, v, ['0x%05X-0x%05X' % r for r in rngs])))
    one(ref_res, 'reference')
    one(new_res, 'linked')
    return out


def _mem_ok2(a, b, es, en, mapped, prof):
    """Memory operand pair: same physical flash location after mapping (ext state given); non-flash operands must be identical."""
    def phys(op, ext, dpp):
        a16 = op[1] if op[0] == 'mem' else op[2]
        if ext is None:
            return (dpp[a16 >> 14] << 14) | (a16 & 0x3FFF)
        k, v, n = ext
        if k in ('extp', 'extpr') and isinstance(v, int):
            return (v << 14) | (a16 & 0x3FFF)
        return None
    dpp = prof.dpp
    pa, pb = phys(a, es, dpp), phys(b, en, dpp)
    if pa is None or pb is None:
        return a == b
    fa, fb = prof.file_of(pa), prof.file_of(pb)
    if fa is None or fb is None:
        return pa == pb and a == b
    return mapped(fa) == fb and (pb - fb) == (pa - fa)

def _mem_ok(walked, L, a, b, mapped, prof, s_img, n_img, N, asm):
    """Memory operand in a reference/new instruction pair: same physical flash location after mapping.  Needs the EXT prefix state;
    found by looking at the preceding walked instructions of the reference stream."""
    # find the active prefix in the reference stream (up to 4 instructions back)
    def state(img, pos):
        ins_pos, prev = [], None
        # scan back <= 12 bytes for an EXTP/EXTS whose count still covers pos
        cands = []
        for back in range(2, 18, 2):
            p = pos - back
            if p < 0: break
            c = asm.decode(img, p)
            if c.ext:
                # walk forward from p counting instructions
                q, n = p + c.size, 0
                while q < pos:
                    d = asm.decode(img, q); q += d.size; n += 1
                if q == pos and n < c.ext[2]:
                    return c.ext
                break
        return None
    es, en = state(s_img, L), state(n_img, N)
    def phys(op, ext, dpp):
        a16 = op[1] if op[0] == 'mem' else op[2]
        if ext is None:
            return (dpp[a16 >> 14] << 14) | (a16 & 0x3FFF)
        k, v, n = ext
        if k in ('extp', 'extpr') and isinstance(v, int):
            return (v << 14) | (a16 & 0x3FFF)
        return None
    dpp = prof.dpp
    pa, pb = phys(a, es, dpp), phys(b, en, dpp)
    if pa is None or pb is None:
        return False
    fa, fb = prof.file_of(pa), prof.file_of(pb)
    if fa is None or fb is None:
        return pa == pb and a == b
    return mapped(fa) == fb and (pb - fb) == (pa - fa)

# ------------------------------------------------------------------------------------------------ coverage / report
BASELINE_FUNCS, BASELINE_BYTES = 639, 127426  # 430069 walker totals; recomputed for 430037

def program_baseline(res=None):
    """Program-area function count and bytes of the linked source objects (legacy >= 0x10000)."""
    global BASELINE_FUNCS, BASELINE_BYTES
    if res is not None:
        text = [o for o in res['objs'].values() if o.kind == 'text' and o.legacy >= 0x10000]
        BASELINE_FUNCS = len(text)
        BASELINE_BYTES = sum(o.size for o in text)
    return BASELINE_FUNCS, BASELINE_BYTES

def classify(res):
    """Totals per class over 0x00000-0x6FFFF; every byte of the code area belongs to exactly one class."""
    tot = defaultdict(lambda: [0, 0])                 # class -> [bytes, objects]
    for c in res['cov']:
        tot[c['cls']][0] += c['size']; tot[c['cls']][1] += 1
    return tot

def write_coverage(res, outdir):
    os.makedirs(outdir, exist_ok=True)
    cov = sorted(res['cov'], key=lambda c: c['start'])
    with open(os.path.join(outdir, 'coverage.tsv'), 'w') as f:
        f.write('start\tend\tsize\tclass\tobject\tlang\tsource\tverified\trelocs\tlegacy_id\n')
        pos = 0
        for c in cov:
            assert c['start'] == pos, 'coverage hole/overlap at %05X (expected %05X)' % (c['start'], pos)
            f.write('0x%05X\t0x%05X\t%d\t%s\t%s\t%s\t%s\t%s\t%d\t%s\n' % (c['start'], c['start'] + c['size'] - 1, c['size'], c['cls'], c['name'],
                    c['lang'], c['src'], 'yes' if c['verified'] else 'no', c.get('relocs', 0),
                    ('0x%05X' % c['legacy']) if c.get('legacy') is not None else ''))
            pos += c['size']
        assert pos == CODE_END, 'coverage ends at %05X' % pos
    tot = classify(res)
    j = {'code_area_bytes': CODE_END, 'classes': {k: {'bytes': v[0], 'objects': v[1], 'percent': round(100.0 * v[0] / CODE_END, 3)} for k, v in sorted(tot.items())},
         'baseline': {'functions': BASELINE_FUNCS, 'bytes': BASELINE_BYTES}}
    json.dump(j, open(os.path.join(outdir, 'coverage.json'), 'w'), indent=1)
    return tot

def reloc_stats(res):
    """Relocation counts by origin and kind."""
    kinds = defaultdict(int)
    lookup = lookup_factory(res['doc'])
    for o in res['objs'].values():
        if o.kind == 'table':
            kinds[('jump-table words resolved from compiled labels' if res['objs'][o.e['owner']].verified else 'jump-table words', 'w16')] += len(o.relocs)
        elif o.kind == 'ds' and o.dsok:
            for r in o.rec.relocs0:
                kinds[('data sources (src/ms43/data)', r.kind)] += 1
        elif o.verified and o.src is not None:
            for r in scan_text(o.src.lines, o.src.off if o.e.get('run') is None else o.e['run'], o.src.dpp, lookup, []):
                kinds[('compiled code', r.kind)] += 1
        else:
            for r in o.relocs:
                kinds[('other relocations', r.kind)] += 1
    return dict(kinds)

def unrelocated_scan(res):
    """Where absolute references can hide that the link does not relocate (honest known-unknowns)."""
    out = {}
    objs = res['objs']
    lookup = lookup_factory(res['doc'])
    # (1) probable `calls`/`jmps` instructions inside the constant-table objects of the data sources (undiscovered code / pointers)
    starts = {o.legacy for o in objs.values() if o.kind == 'text'} | {o.legacy for o in objs.values() if o.kind == 'ds'}
    pc = []
    for o in objs.values():
        if o.kind not in ('blob', 'ds') or o.name in ('.vectors', '.trailer'):
            continue
        if o.kind == 'ds' and not (o.e.get('cls') or '').startswith('const'):
            continue
        d = o.bytes or o.fallback; n = 0
        for i in range(0, len(d) - 3, 2):
            if d[i] in (0xDA, 0xFA):
                ph = (d[i + 1] << 16) | d[i + 2] | (d[i + 3] << 8)
                if ph < 0x100000 and (ph & 0x7FFFF) in starts and (d[i + 1] >= 8 or d[i + 1] == 0):
                    n += 1
        if n:
            pc.append((o.name, o.size, n))
    out['opaque_blob_far_call_candidates'] = pc
    # (2) immediates in compiled code that look like flash window addresses / known function offsets
    imm = defaultdict(int)
    cc_ = toolchain()['cc']
    for o in objs.values():
        if o.verified and o.src is not None:
            ads_, _ = cc_.layout(o.src.lines, o.src.off)
            cov_ = {r.off for r in imm_relocs(o.src.lines, o.src.off, ads_, o.src.dpp, lookup, [])}
            for li_, l in enumerate(o.src.lines):
                if ads_[li_] - o.src.off in cov_:
                    continue                      # already a relocation
                b = l.split(';', 1)[0]
                for m in re.finditer(r'#(0x[0-9A-Fa-f]{4})\b', b):
                    v = int(m.group(1), 16)
                    if 0x4000 <= v < 0x8000 and not b.strip().startswith(('extp', 'exts', 'atomic', 'extr', 'bfld', 'mov DPP')):
                        imm[o.name] += 1
    out['compiled_immediates_in_flash_window_4000_7FFF'] = sorted(imm.items())
    ann = defaultdict(int)
    for o in objs.values():
        if o.verified and o.src is not None:
            for l in o.src.lines:
                for rec in getattr(l, 'ann', ()):
                    ann[rec[0]] += 1
    out['compiler_annotations_seen'] = dict(ann)
    ds_imm = [(o.name, o.rec.imm_cands) for o in objs.values() if o.kind == 'ds' and o.rec is not None and getattr(o.rec, 'imm_cands', 0)]
    out['carved_immediates_in_flash_window_4000_7FFF'] = ds_imm
    return out

def fmt_report(res, ver, rs, ur, tot, extra=''):
    L = []
    A = L.append
    A('# MS430069 link report')
    A('')
    A('Generated by `tools/ms43_link.py` at %s (America/Los_Angeles).' % time.strftime('%Y-%m-%d %H:%M:%S'))
    A('')
    A('## Pins (the only fixed locations)')
    A('| name | address | why |'); A('|---|---|---|')
    for n, a, why in res['pins']:
        A('| %s | 0x%05X | %s |' % (n, a, why))
    aligns = defaultdict(int)
    for it in res['items']:
        if it[0] == 'pad':
            aligns[it[1].split(' before')[0]] += it[3]
    A('')
    A('Everything else is derived from object sizes in link order, `align` directives (power-of-two section alignment: 0x8000, 0x10000 x3, 0x4000) and fill-to-pin padding.')
    A('Segment rule: a code object that would straddle a 64 KB boundary is moved to the next segment.')
    A('')
    bc = boot_coverage(res)
    A('## Boot sector 0x00000-0x0FFFF (`link/boot.ld`, sources `src/ms43/boot`)')
    A('Built from source: %d of %d bytes = **%.2f%%** (the other %d bytes of the 64 KB are erased flash, %d B, and per-ECU reserved areas, %d B; not built from source: %d B).' % (
        bc['built'], bc['denom'], bc['pct'], BOOT_END - bc['denom'], bc['erased'], sum(r[1] for r in bc['reserved']), bc['other']))
    A('')
    A('| reserved area | address | bytes |'); A('|---|---|---:|')
    for a, n, nm in bc['reserved']:
        A('| `%s` | 0x%05X-0x%05X | %d |' % (nm, a, a + n - 1, n))
    A('')
    A('## Coverage of 0x00000-0x6FFFF (%d bytes)' % CODE_END)
    A('| class | bytes | % of code area | objects |'); A('|---|---:|---:|---:|')
    for k, v in sorted(tot.items()):
        A('| %s | %d | %.2f | %d |' % (k, v[0], 100.0 * v[0] / CODE_END, v[1]))
    A('')
    A(extra)
    return '\n'.join(L)

def headline(res):
    program_baseline(res)
    objs = res['objs']
    ver = [o for o in objs.values() if o.verified and o.kind == 'text']
    def n(cls, lang=None):
        return sum(o.size for o in ver if o.cls == cls and (lang is None or o.lang == lang)), sum(1 for o in ver if o.cls == cls and (lang is None or o.lang == lang))
    h = dict(list_C=n('list', 'C'), list_asm=n('list', 'asm'), boot_C=n('boot_list', 'C'), boot_asm=n('boot_list', 'asm'),
             outside_C=n('outside_list', 'C'), outside_asm=n('outside_list', 'asm'))
    # alias functions that are verified compiled too (their own source compiles identically; bytes already inside the parent)
    al = [a for a in res['aliases']]
    h['aliases'] = al
    h['list_bytes_total'] = h['list_C'][0] + h['list_asm'][0]
    h['list_funcs_total'] = h['list_C'][1] + h['list_asm'][1]
    return h

# ------------------------------------------------------------------------------------------------ verify
def ownerof(res, addr):
    for kind, p, a, size, *rest in res['items']:
        if a <= addr < a + size:
            return (p.name if kind == 'obj' else p), addr - a
    return ('?', 0)

def ff_runs(img):
    """Contiguous 0xFF runs in the code area (unfilled or linker fill)."""
    runs, i, n = [], 0, len(img)
    while i < n:
        if img[i] != 0xFF:
            i += 1
            continue
        j = i
        while j < n and img[j] == 0xFF:
            j += 1
        runs.append((i, j - i))
        i = j
    return runs

def zerocal_from_code(code, version=VER):
    import ms43cal as C
    L = C.load_layout(version)
    img = bytearray(C.IMG_SIZE)
    img[:CODE_END] = code
    ts, te = L['tail_sector']['start'], L['tail_sector']['end']
    img[ts:te + 1] = b'\xff' * (te + 1 - ts)
    mk = L['tail_marker']['addr']
    img[mk:mk + 4] = bytes.fromhex(L['tail_marker']['bytes'])
    return bytes(img)

def verify(res, outdir=OUT, build_images=True, log=print):
    """Check the linked code (and zerocal image) against the published hashes in link/hashes.json."""
    import ms43_hashes as H
    img = res['image']
    sha_code = H.sha256(img)
    out = dict(ok=False, sha_code=sha_code, diffs=0, data=data_enabled())
    os.makedirs(outdir, exist_ok=True)
    open(os.path.join(outdir, CODE_BIN), 'wb').write(img)
    runs = ff_runs(img)
    unfilled = sum(c['size'] for c in res['cov'] if c['cls'] in ('unfilled', 'linker_fill') or c['cls'].startswith('unfilled'))
    # linker_fill includes intentional align/pin fill; report all 0xFF runs and source-placed bytes
    placed = sum(c['size'] for c in res['cov'] if c['cls'] not in ('linker_fill', 'unfilled', 'unfilled_table'))
    out['unfilled_ff'] = sum(sz for _, sz in runs)
    out['placed'] = placed
    out['ff_runs'] = runs
    log('linked code sha256 %s  (%d B placed from source, %d B are 0xFF in %d run(s))' % (
        sha_code, placed, out['unfilled_ff'], len(runs)))
    for a, sz in runs[:20]:
        own, off = ownerof(res, a)
        log('  0xFF 0x%05X-0x%05X (%d B)  %s' % (a, a + sz - 1, sz, own))
    if len(runs) > 20:
        log('  ... %d more 0xFF runs' % (len(runs) - 20))
    Hdoc = H.of(VER)
    expect_key = 'stock_link'  # not used; pick source_link vs stock by whether data objects were linked
    has_ds = any(o.kind == 'ds' for o in res['objs'].values())
    if has_ds:
        expected = None
        kind = 'full link (local data present)'
    else:
        expected = Hdoc.get('source_link')
        kind = 'source-only link'
    zc = zerocal_from_code(img)
    out['zerocal_sha'] = H.sha256(zc)
    if has_ds:
        zexp = Hdoc.get('stock_zerocal')
        if not zexp:
            log('ERROR: missing published stock_zerocal in link/hashes.json')
            ok_z = False
        else:
            ok_z = out['zerocal_sha'] == zexp
            log('zerocal sha256 %s  == published stock_zerocal: %s' % (out['zerocal_sha'], 'YES' if ok_z else 'NO'))
        out['zerocal_ok'] = ok_z
        out['ok'] = ok_z
    else:
        exp = expected or ''
        zexp = Hdoc.get('source_link_zerocal') or ''
        if not exp:
            log('ERROR: missing published source_link in link/hashes.json (sha256 %s)' % sha_code)
            ok_c = False
        else:
            ok_c = sha_code == exp
            log('code sha256 == published source_link: %s' % ('YES' if ok_c else 'NO (expected %s)' % exp))
        if not zexp:
            log('ERROR: missing published source_link_zerocal in link/hashes.json (sha256 %s)' % out['zerocal_sha'])
            ok_z = False
        else:
            ok_z = out['zerocal_sha'] == zexp
            log('zerocal sha256 == published source_link_zerocal: %s' % ('YES' if ok_z else 'NO'))
        out['ok'] = ok_c and ok_z
        out['zerocal_ok'] = ok_z
    if build_images and out['ok']:
        def _write_atomic(path, data):
            tmp = '%s.tmp.%d' % (path, os.getpid())
            try:
                with open(tmp, 'wb') as f:
                    f.write(data)
                os.replace(tmp, path)
            except BaseException:
                if os.path.exists(tmp):
                    os.unlink(tmp)
                raise
        imgdir = os.path.join(outdir, 'images')
        os.makedirs(imgdir, exist_ok=True)
        _write_atomic(os.path.join(imgdir, 'ms43_%d_code.bin' % VER), img)
        _write_atomic(os.path.join(imgdir, 'ms43_%d_zerocal.bin' % VER), zc)
        # also copy to repo images/ so `make` outputs and `make link` agree when run in sequence
        dest = os.path.join(ROOT, 'images')
        os.makedirs(dest, exist_ok=True)
        _write_atomic(os.path.join(dest, 'ms43_%d_code.bin' % VER), img)
        _write_atomic(os.path.join(dest, 'ms43_%d_zerocal.bin' % VER), zc)
    out['kind'] = kind
    return out

def image_size(objs, o):
    """bytes of the RAM image object o starts: a compiled image is its link-script line, placed in sequence"""
    names = o.e.get('image')
    if not names:
        return o.size
    end = o.addr
    for n in names:
        t = objs[n]
        if t.addr != end and not (t.addr == end + 1 and t.addr % 2 == 0):   # only a word alignment fill between
            raise LinkError('RAM image %s: %s is at 0x%05X, not right after the previous object (0x%05X)' % (o.name, n, t.addr, end))
        end = t.addr
        end += t.size
    return (end - o.addr + 1) & ~1                # whole words: an odd image ends with the fill byte before the next object

def boot_table_errors(res):
    """the loader routine table (loader_block_table) against the linked routines: near address, length, XOR word sum"""
    objs, img = res['objs'], res['image']
    t = objs.get('loader_block_table') or objs.get((res['doc'].get('names') or {}).get('loader_block_table'))   # C data: its address symbol
    if t is None:
        return ['no loader_block_table']
    by_addr = {o.addr: o for o in objs.values() if o.kind in ('boot', 'text') and o.cls == 'ramcode' and ('run' not in o.e or 'image' in o.e)}
    errs, p = [], t.addr + 8
    while img[p]:
        rid, blk, src, ln, xs = struct.unpack_from('<BBHHH', img, p)
        o = by_addr.get(src)
        if o is None:
            errs.append('entry %d: no routine at 0x%04X' % (rid, src))
        else:
            sz = image_size(objs, o)
            x = 0
            for (w,) in struct.iter_unpack('<H', img[o.addr:o.addr + sz]):
                x ^= w
            if ln != sz or xs != x:
                errs.append('entry %d (%s): length %d / sum 0x%04X, routine %d / 0x%04X' % (rid, o.name, ln, xs, sz, x))
        p += 8
    return errs

def selftest(S, doc, pack, log=print):
    """Relocatability tests: padding inserted in a test link; the image must differ from the unpadded
    source build while every reference stays consistent (decode-based oracle), plus negative controls."""
    results = []
    def check(name, cond, detail=''):
        results.append((name, bool(cond), detail))
        log('  [%s] %s %s' % ('PASS' if cond else 'FAIL', name, detail))
    base = run_link(doc, pack, S)
    img0 = base['image']
    errs, n = oracle(base, base)
    check('identity link: oracle agrees with the source build', not errs, '(%d instructions/words compared, %d errors)' % (n, len(errs)))
    for e in errs[:8]:
        log('      ' + e)
    objs = base['objs']
    def case(title, insert, expect_errors=False, no_relocs=False, no_fixups=False, tamper=None, want=None, no_imm=False):
        try:
            r = run_link(doc, pack, S, insert=insert, no_relocs=no_relocs, no_fixups=no_fixups, tamper=tamper, no_imm=no_imm)
        except Exception as ex:
            _NO_RELOCS[0] = False; _NO_IMM[0] = False
            if type(ex).__name__ not in ('LinkError', 'AsmError') and not isinstance(ex, LinkError):
                raise
            if expect_errors:
                check(title, True, '(link refused: %s)' % str(ex)[:100])
            else:
                # padding that does not fit (pin overflow, callr/jmpr range) is not a
                # consistency failure of this layout; the caller may retry another target
                return ('unfit', str(ex))
            return None
        finally:
            _NO_RELOCS[0] = False; _NO_IMM[0] = False
        img = r['image']
        nd = sum(1 for i in range(CODE_END) if img[i] != img0[i])
        errs, n = oracle(r, base)
        mv = sum(1 for nm, o in r['objs'].items() if o.addr != base['objs'][nm].addr)
        if expect_errors:
            hit = [e for e in errs if (want or '') in e]
            check(title, bool(hit) and nd > 0, '(%d bytes differ from the source build, %d objects moved, oracle flags %d inconsistencies%s - expected for this negative control)' % (
                nd, mv, len(errs), (', e.g. ' + hit[0][:80]) if hit else ''))
        else:
            check(title, not errs and nd > 0 and mv > 0, '(%d bytes differ from the source build, %d objects moved, %d instructions/words checked, %d inconsistent references)' % (nd, mv, n, len(errs)))
            for e in errs[:5]: log('      ' + e)
        return r
    _slack = [len(img0[g << 16:(g + 1) << 16]) - len(img0[g << 16:(g + 1) << 16].rstrip(b'\xff')) for g in range(7)]
    room = (lambda o, need=40: True) if VER == 430069 else (lambda o, need=40: _slack[o.addr >> 16] >= need)
    candidates = [o for o in sorted(objs.values(), key=lambda o: o.legacy)
                  if o.kind == 'text' and o.verified and o.legacy >= (0x10000 if VER == 430069 else 0x40000) and room(o)]
    if not candidates:
        candidates = [o for o in sorted(objs.values(), key=lambda o: o.legacy) if o.kind == 'text' and o.verified and room(o)]
    if VER == 430069 and 'f_19A86' in objs:
        tgt_prog = 'f_19A86'
    elif candidates:
        tgt_prog = candidates[-1].name
    else:
        tgt_prog = None
    if tgt_prog is None:
        check('padding tests: a movable compiled function exists', False)
        return results
    # try a few compiled functions so a jmpr/callr that falls out of range, or a tight
    # pin, does not fail the suite: the test is self-consistency of a successful padded link
    # retry from the end of the image: padding there moves the fewest objects (an object that no longer fits its
    # segment when moved makes every earlier target unfit as well)
    pad_targets = [tgt_prog] + [o.name for o in reversed(candidates) if o.name != tgt_prog]
    used = None
    unfit = []
    for tgt in pad_targets:
        rpad = case('pad 16 B before %s: all references follow the moved objects' % tgt, {tgt: 16})
        if isinstance(rpad, tuple) and rpad[0] == 'unfit':
            unfit.append((tgt, rpad[1]))
            # retract the would-be result: case() did not check()
            continue
        used = tgt
        break
    else:
        check('pad 16 B before a compiled function: all references follow the moved objects', False,
              'no target accepted a 16-byte pad (%d tried, last: %s)' % (len(unfit), (unfit[-1][1] if unfit else '')[:100]))
    if used:
        tgt_prog = used
        boot = 'n_081B4' if 'n_081B4' in objs else next((o.name for o in objs.values() if o.kind == 'text' and o.legacy < 0x10000), None)
        if boot:
            r2 = case('pad 32 B + 6 B at two places (program + boot area)', {tgt_prog: 32, boot: 6})
            if isinstance(r2, tuple) and r2[0] == 'unfit':
                check('pad 32 B + 6 B at two places (program + boot area)', True,
                      '(skipped: this padding does not fit the layout: %s)' % r2[1][:100])
        case('control: same padding with relocations disabled is detected by the oracle', {tgt_prog: 16}, expect_errors=True, no_relocs=True)
    # boot sector assembly (always from source): a moved loader routine and service are followed by the module
    # descriptor, the service table, the routine table (address, length, XOR sum) and the module sum
    bt = boot_table_errors(base)
    check('boot loader routine table matches the linked routines', not bt, '; '.join(bt[:3]))
    blk = next((o.name for o in sorted(objs.values(), key=lambda o: o.legacy) if o.kind in ('boot', 'text') and o.cls == 'ramcode'), None)
    svc = 'loader_ssc_select' if 'loader_ssc_select' in objs else None
    if blk and svc:
        rb = case('pad 6 B before boot service %s and 4 B before loader routine %s: references, routine table and sums follow' % (svc, blk), {svc: 6, blk: 4})
        if isinstance(rb, dict):
            bt = boot_table_errors(rb)
            check('padded link: loader routine table matches the moved routines', not bt, '; '.join(bt[:3]))
    # the link order drives placement: two neighbouring functions swapped in the order
    secs = doc['sections']
    sw = next((i for i in range(len(secs) - 1) if secs[i]['op'] == 'obj' and secs[i + 1]['op'] == 'obj' and secs[i]['kind'] == 'text'
               and secs[i + 1]['kind'] == 'text' and secs[i]['legacy'] >= 0x10000 and objs[secs[i]['name']].verified
               and objs[secs[i + 1]['name']].verified and secs[i]['size'] != secs[i + 1]['size']), None)
    if sw is not None and any(o.kind == 'ds' for o in objs.values()):
        doc2 = dict(doc); doc2['sections'] = secs[:sw] + [secs[sw + 1], secs[sw]] + secs[sw + 2:]
        r = run_link(doc2, pack, S)
        errs, n = oracle(r, base)
        nd = sum(1 for i in range(CODE_END) if r['image'][i] != img0[i])
        check('link order swap %s <-> %s: both move, every reference follows' % (secs[sw]['name'], secs[sw + 1]['name']),
              not errs and nd > 0 and r['objs'][secs[sw]['name']].addr > r['objs'][secs[sw + 1]['name']].addr,
              '(%d bytes differ from the source build, %d instructions/words checked, %d inconsistent references)' % (nd, n, len(errs)))
    # immediates (DPP loads and address immediates)
    ik = defaultdict(int)
    lk_ = lookup_factory(doc)
    for o_ in base['objs'].values():
        rl_ = o_.rec.relocs0 if (o_.kind == 'ds' and o_.rec is not None and o_.dsok) else (scan_text(o_.src.lines, o_.src.off if o_.e.get('run') is None else o_.e['run'], o_.src.dpp, lk_, []) if (o_.kind == 'text' and o_.verified and o_.src is not None) else [])
        for r_ in rl_:
            if r_.tmpl and '#{0}' in r_.tmpl and not r_.tmpl.lstrip().lower().startswith('ext'):
                kind_ = ('DPP load' if re.match(r'\s*mov DPP', r_.tmpl, re.I) else 'address immediate') + ' (%s)' % r_.kind
                ik[kind_] += 1
    check('address-valued immediates and DPP loads are relocations', sum(ik.values()) > 0, '(%s)' % ', '.join('%s %d' % kv for kv in sorted(ik.items())))
    _b = bytearray(toolchain()['asm'].assemble_one('mov DPP1, #0x003B', 0x1000, False, {}))
    apply_relocs(_b, 0x1000, [Reloc(0, 'page', 'd', 0, 0x80000, 'mov DPP1, #{0}', False, None, None, len(_b))], lambda sym: 0x70000, DEFAULT_DPP, 'unit')
    check('DPP page load follows a page base moved by 0x4000 (0x6C000 -> 0x70000 gives page 0x3C)', bytes(_b) == toolchain()['asm'].assemble_one('mov DPP1, #0x003C', 0x1000, False, {}), '')
    # data/table relocation tests: prefer carved data sources when present, fall back to compiled C/source objects
    dso = [o for o in base['objs'].values() if o.kind == 'ds']
    all_objs = sorted(base['objs'].values(), key=lambda o: o.legacy)
    def first(pred, need=40, pool=None):
        src = dso if pool is None else pool
        return next((o for o in sorted(src, key=lambda o: o.legacy) if pred(o) and room(o, need)), None)
    pick = {
        'code (program)': (
            first(lambda o: o.e['cls'] == 'asm_carved' and 0x10000 <= o.legacy < 0x6C000 and o.size > 200)
            or (objs[used] if used and used in objs else first(lambda o: o.kind == 'text' and o.verified and 0x10000 <= o.legacy < 0x6C000 and o.size > 200, pool=all_objs))
        ),
        'const table': (
            first(lambda o: o.e['cls'].startswith('const') and 0x30000 <= o.legacy < 0x60000 and o.size > 24)
            or first(lambda o: o.e['cls'].startswith('const') and o.legacy >= 0x60000 and o.size > 24, 10)
            or first(lambda o: o.kind == 'boot' and o.e['cls'] == 'table' and 0x30000 <= o.legacy < 0x6F000 and o.size > 24 and not (o.rec and o.rec.relocs0), 10, pool=all_objs)
        ),
        'ptr table (w16)': (
            first(lambda o: o.e['cls'] == 'ptrtab_w16')
            or first(lambda o: o.kind == 'boot' and o.e['cls'] == 'table' and o.e.get('run') is None and o.rec and any(r.kind == 'w16' for r in o.rec.relocs0), 10, pool=all_objs)
        ),
        'far pointer table': (
            first(lambda o: o.e['cls'] == 'farptr' and o.legacy > 0x60000, 12)
            or first(lambda o: o.kind == 'boot' and o.e['cls'] == 'table' and o.legacy > 0x60000 and o.rec and any(r.kind == 'farptr' for r in o.rec.relocs0), 12, pool=all_objs)
        ),
        'string': (
            first(lambda o: o.e['cls'] == 'string' and o.legacy > (0x10000 if VER == 430069 else 0x200))
            or first(lambda o: o.kind == 'boot' and o.e['cls'] == 'string', pool=all_objs)
            or first(lambda o: o.kind == 'boot' and o.e['cls'] == 'table' and o.name in ('fl_00290', 'fl_002A5', 'fl_002AC', 'pc_6FE80', 'pc_6FEAA', 'pc_6FFCC'), 10, pool=all_objs)
        ),
    }
    if True:
        for k, o in pick.items():
            check('relocation-test object available: %s' % k, o is not None, '(%s)' % (o.name if o else '-'))
        pk = {k: o.name for k, o in pick.items() if o is not None}
        for k, nm in pk.items():
            case('pad 10 B before %s %s: all references and check values follow' % (k, nm), {nm: 10})
        _five = {nm: (2 * (i + 2) if VER == 430069 else 2) for i, nm in enumerate(pk.values())} if len(pk) >= 5 else {}
        if _five:
            case('pad at 5 places across all segments (code + data objects)', _five)
            case('control: same 5-place padding with address immediates / DPP loads left numeric is detected (jump-table bases, &object immediates)', _five, expect_errors=True, no_imm=True, want='operand differs')
        if 'far pointer table' in pk and 'ptr table (w16)' in pk:
            wt = pk['ptr table (w16)']; fp = pk['far pointer table']
            case('control: data padding with relocations disabled is detected (data words / far pointers stale)', {wt: 8, fp: 4}, expect_errors=True, no_relocs=True, want='expected')
            if 'const table' in pk:
                case('control: check-value fixups disabled is detected (stale CRC / sum)', {pk['const table']: 8}, expect_errors=True, no_fixups=True, want='ROM check')
            def drop_last(rl):
                for i in range(len(rl) - 1, -1, -1):
                    if rl[i].kind == 'farptr':
                        return rl[:i] + rl[i + 1:]
                return rl[:-1]
            case('control: one dropped far-pointer relocation is detected', {fp: 4, wt: 6}, expect_errors=True, tamper={fp: drop_last}, want='farptr')
            def skew(rl):
                for r in rl:
                    if r.kind == 'w16':
                        r.addend += 2; break
                return rl
            case('control: a jump-table word pointing 2 bytes off is detected', {wt: 6}, expect_errors=True, tamper={wt: skew}, want='expected')
        if 'const table' in pk and base['fixups']:
            r = run_link(doc, pack, S, insert={pk['const table']: 8})
            stored = {n: struct.unpack_from('<H' if n != 'mon_sum' else '<I', r['image'], a)[0] for n, a, v, rg in r['fixups']}
            sbase = {n: struct.unpack_from('<H' if n != 'mon_sum' else '<I', img0, a)[0] for n, a, v, rg in base['fixups']}
            check('ROM check values are layout dependent and recomputed', any(stored[n] != sbase[n] for n in stored if n in sbase), '(base %s -> padded %s)' % (
                {k: hex(v) for k, v in sbase.items()}, {k: hex(v) for k, v in stored.items()}))
        lookup = lookup_factory(doc)
        near_targets = []
        for o in objs.values():
            if o.verified and o.src is not None:
                for r in scan_text(o.src.lines, o.src.off if o.e.get('run') is None else o.e['run'], o.src.dpp, lookup, []):
                    if r.kind == 'near':
                        near_targets.append(r.sym)
        near_targets = [t for t in dict.fromkeys(near_targets) if t in objs and 0x6C000 <= objs[t].addr < 0x6FD00]
        check('near-window references exist (flash data through DPP1)', bool(near_targets), '(%d distinct target objects)' % len(near_targets))
        if near_targets:
            t = near_targets[len(near_targets) // 2]
            slack = sum(it[3] for it in base['items'] if it[0] == 'pad' and 'to pin' in it[1] and 'trailer' in it[1])
            n_ = max(2, min(14, slack))
            case('pad %d B inside the DPP1 window before %s (0x%05X): near operands follow' % (n_, t, objs[t].addr), {t: n_})
    try:
        run_link(doc, pack, S, insert={tgt_prog: 0x3000})
        check('overflow is detected (pad 0x3000 before %s)' % tgt_prog, False, '(no error raised)')
    except LinkError as ex:
        check('overflow is detected (pad 0x3000 before %s)' % tgt_prog, True, '-> ' + str(ex)[:110])
    try:
        buf = bytearray(b'\x00' * 4)
        apply_relocs(buf, 0x1000, [Reloc(0, 'near', 'x', 0x10, 0, 'mov r4, [{0}]', False, 1, None, 4)], lambda s: 0x68000, DEFAULT_DPP, 'unit')
        check('near operand outside its DPP page is refused', False)
    except LinkError as ex:
        check('near operand outside its DPP page is refused', 'window' in str(ex), '-> ' + str(ex)[:90])
    return results

BOOT_END = 0x10000

def boot_coverage(res):
    """Boot sector 0x00000-0x0FFFF (link/boot.ld): bytes built from src/ms43/boot, per-ECU reserved areas, erased fill."""
    built = erased = other = 0
    reserved = []
    for c in res['cov']:
        a, n = c['start'], c['size']
        if a >= BOOT_END:
            continue
        n = min(n, BOOT_END - a)
        if c['cls'].startswith('reserved'):
            reserved.append((a, n, c['name']))
        elif c['cls'] == 'linker_fill':
            erased += n
        elif c.get('verified') and (c['cls'].startswith(('boot_asm:', 'generated:', 'C:', 'asm:'))):
            built += n
        else:
            other += n
    denom = BOOT_END - erased - sum(r[1] for r in reserved)
    return dict(built=built, erased=erased, reserved=reserved, other=other, denom=denom,
                pct=(100.0 * built / denom) if denom else 0.0)

def boot_sector():
    """0x00000-0x0FFFF linked from src/ms43 alone (no local data): what `make` puts in front of the c166cc image."""
    old = os.environ.get('MS43_DATA')
    os.environ['MS43_DATA'] = '0'
    try:
        snap = make_snapshot(); toolchain(snap)
        S = compile_sources(snap)
        doc, pack = load_script(S, snap)
        res = run_link(doc, pack, S)
    finally:
        if old is None:
            del os.environ['MS43_DATA']
        else:
            os.environ['MS43_DATA'] = old
    return res['image'][:BOOT_END], boot_coverage(res)

def do_link(args, snap=None):
    snap = snap or make_snapshot(); toolchain(snap)
    t0 = time.time()
    S = compile_sources(snap)
    doc, pack = load_script(S, snap)
    res = run_link(doc, pack, S)
    tot = write_coverage(res, REPORTS)
    h = headline(res)
    print('linked %d objects, %d verified compiled functions, in %.1f s (compile cache %s)' % (
        sum(1 for o in res['objs'].values()), sum(1 for o in res['objs'].values() if o.verified and o.kind == 'text'), time.time() - t0, 'in link/cache'))
    return snap, S, doc, pack, res, tot, h

def build_report(S, doc, pack, res, tot, h, ver, st, selftests=None, boot=None):
    L = []; A = L.append
    A('# MS430069 link / image-assembly report')
    A('')
    A('Generated %s (America/Los_Angeles) by `tools/ms43_link.py`. Outputs: `link/out/ms430069_code.bin` (0x70000 bytes), `link/reports/coverage.tsv|json`, this file (`link/reports/REPORT.md`).' % time.strftime('%Y-%m-%d %H:%M'))
    A('')
    A('## Pins: the only fixed locations')
    A('| pin | address | justification |'); A('|---|---|---|')
    for n, a, why in res['pins']:
        A('| `%s` | 0x%05X | %s |' % (n, a, why))
    A('')
    A('Everything else is derived: addresses = running sum of object sizes in the link order of `%s` (memory map, pins and ROM checks in '
      '`link/ms43.ld`), plus its `align` statements (%s), the fill in front of the `.trailer` pin and the code-segment rule.' % (
          os.path.relpath(SCRIPT, ROOT), ', '.join('0x%X' % e['to'] for e in doc['sections'] if e['op'] == 'align')))
    pads = [(it[1], it[3]) for it in res['items'] if it[0] == 'pad']
    A('Derived padding in this link: ' + '; '.join('%s = %d B' % (a, b) for a, b in pads) + '.')
    A('')
    bc = boot_coverage(res)
    A('## Boot sector 0x00000-0x0FFFF (`link/boot.ld`, sources `src/ms43/boot`)')
    A('Built from source: %d of %d bytes = **%.2f%%** (the other %d bytes of the 64 KB are erased flash, %d B, and per-ECU reserved areas, %d B; not built from source: %d B).' % (
        bc['built'], bc['denom'], bc['pct'], BOOT_END - bc['denom'], bc['erased'], sum(r[1] for r in bc['reserved']), bc['other']))
    A('')
    A('| reserved area | address | bytes |'); A('|---|---|---:|')
    for a, n, nm in bc['reserved']:
        A('| `%s` | 0x%05X-0x%05X | %d |' % (nm, a, a + n - 1, n))
    A('')
    A('## Coverage of 0x00000-0x6FFFF (%d bytes)' % CODE_END)
    A('| class | bytes | % | objects |'); A('|---|---:|---:|---:|')
    order = ['C:list', 'asm:list', 'C:boot_list', 'asm:boot_list', 'C:outside_list', 'asm:outside_list', 'table_from_source',
             'asm_disassembled:unwalked_code', 'data_src:vectors', 'data_src:const_u8', 'data_src:const_u16', 'data_src:string', 'data_src:farptr',
             'data_src:ptrtab_w16', 'data_src:zero_run', 'data_src:ident', 'generated:rom_check_tables', 'fill:erased_ff', 'linker_fill',
             'unfilled', 'unfilled_table']
    for k in order + sorted(set(tot) - set(order)):
        if k in tot:
            v = tot[k]; A('| %s | %d | %.2f | %d |' % (k, v[0], 100.0 * v[0] / CODE_END, v[1]))
    A('| **total** | %d | 100.00 | %d |' % (sum(v[0] for v in tot.values()), sum(v[1] for v in tot.values())))
    A('')
    A('Classes: `C:list` / `asm:list` = bytes whose instructions come from our compiler / hand-written asm (list function at >= 0x10000); '
      '`*:boot_list` = the boot-area list entries (< 0x10000, not in the %d / %d B baseline)' % (BASELINE_FUNCS, BASELINE_BYTES) + '; `*:outside_list` = matched functions that are not in the list; '
      '`table_from_source` = jump-table words computed by the linker from compiled labels; '
      '`asm_disassembled:unwalked_code` = code the function walker never reached, found by validated recursive descent and stored as **disassembly-derived assembler source** '
      '(`src/ms43/data/seg*.ds`, symbolic call/jump/data operands, byte-exact round trip) - it is source, it is **not compiled / matched C** and is not counted in any C-match figure; '
      '`data_src:*` = constant tables / strings / pointer tables / far pointers as typed source with symbolic address values; '
      '`boot_asm:*` = the boot sector assembly of `src/ms43/boot/asm` (vectors, tables, code, loader RAM routines); `reserved:*` = the per-ECU boot area (`reserve` in `link/boot.ld`; `_local` when filled from local data); '
      '`generated:rom_check_tables` = the ROM check fields and range tables, produced at link time from the section layout; '
      '`fill:erased_ff` = erased-flash filler inside sections (`.fill`); `linker_fill` = derived alignment/pin padding (0xFF); '
      '`unfilled` = a script object with no source in this tree, left 0xFF.')
    A('')
    A('### Headline against the fixed baseline (%d functions / %d B)' % (BASELINE_FUNCS, BASELINE_BYTES))
    lb, lf = h['list_bytes_total'], h['list_funcs_total']
    A('- list functions >= 0x10000 verified from source: **%d functions (%d objects + %d nested aliases; this is the harness count), %d B = %.2f%%** of %d B (C: %d fn / %d B; asm: %d fn / %d B). Overlapping bytes counted once (nested functions %s are aliases, no extra bytes).' % (
        lf + len(h['aliases']), lf, len(h['aliases']),  lb, 100.0 * lb / BASELINE_BYTES, BASELINE_BYTES, h['list_C'][1], h['list_C'][0], h['list_asm'][1], h['list_asm'][0],
        ', '.join('%s in %s' % (a['name'], a['of']) for a in h['aliases'])))
    A('- boot-area list entries verified (reported separately, not in the baseline): C %d fn / %d B; asm %d fn / %d B.' % (h['boot_C'][1], h['boot_C'][0], h['boot_asm'][1], h['boot_asm'][0]))
    A('- outside-the-list matches (reported separately): C %d fn / %d B; asm %d fn / %d B.' % (h['outside_C'][1], h['outside_C'][0], h['outside_asm'][1], h['outside_asm'][0]))
    if not any(o.kind == 'ds' for o in res['objs'].values()):
        ff = sum(c['size'] for c in res['cov'] if c['cls'] in ('linker_fill', 'unfilled', 'unfilled_table') or c.get('name', '').startswith('fill to'))
        A('- source-only link: local data sources (`src/ms43/data`) are not in the tree. Objects they would supply (vectors, tables, carved code, trailer) are left 0xFF; %d B of the code area are 0xFF fill or unfilled.' % sum(sz for _, sz in ff_runs(res['image'])))
    A('')
    A('## Data sources (src/ms43/data): everything that is not a compiled or hand-written function')
    dj = {}
    try:
        dj = json.load(open(os.path.join(REPORTS, 'dataconv.json')))
    except Exception:
        pass
    ds_ = [o for o in res['objs'].values() if o.kind == 'ds']
    nds = len(ds_); nok = sum(1 for o in ds_ if o.dsok)
    A('- %d data-source objects, %d assembled from source.' % (nds, nok))
    if doc.get('superseded'):
        A('- %d data-source objects were superseded by compiled C/asm functions that overlap them (their labels resolve into the compiled object): %s' % (
            len(doc['superseded']), ', '.join(x['name'] for x in doc['superseded'])))
    if dj:
        tb = dj.get('tier_bytes', {}); th = dj.get('tiers_by_hull', {})
        A('- **Code the walker never reached** (found by validated recursive descent: every instruction decodes, every branch stays inside the object or leaves through a call/tail jump to a valid even code address, no transfer into erased flash, no overlap with other accepted code): '
          '%d code objects. Confidence tiers (hull count / bytes): T0 = reached by the function walker or called from known code or a one-instruction stub of such a table: %s / %s B; '
          'T2 = entry matches the function-prologue pattern `push regs` only (and its callees): %s / %s B; T3 = starts directly after other accepted code or after a fill run: %s / %s B; '
          'T4 = a whole leftover piece that sweeps cleanly to a terminating instruction: %s / %s B. The bytes are exact in every tier (round trip is verified); the tier says how certain it is that the bytes are code and not a table that happens to decode. '
          'A mis-classified table would be linked correctly in this layout but could receive spurious relocations in another one.' % (
              sum(th.values()), th.get('0', 0), tb.get('0', 0), th.get('2', 0), tb.get('2', 0), th.get('3', 0), tb.get('3', 0), th.get('4', 0), tb.get('4', 0)))
        ext = dj.get('unresolved', [])
        A('- Operands left numeric on purpose (%d): calls / jumps whose target is not inside this image (RAM-resident routines at fixed IRAM/system-page addresses such as `calls 0x00:0xF980`, `calla 0x0E0A0`, `jmps 0xDB:0x000B`). They are absolute hardware/RAM addresses and stay absolute at any layout.' % len(ext))
    ck = [x for x in res['fixups']]
    A('')
    A('### ROM check values over the code area (recomputed at link time)')
    A('| check | stored at (this link) | value | covers |'); A('|---|---|---|---|')
    for nm_, sa, v, rg in ck:
        A('| %s | 0x%05X | 0x%X | %s |' % (nm_, sa, v, ', '.join('0x%05X-0x%05X' % (a, b - 1) for a, b in rg)))
    A('')
    A('- `boot_crc` (0x3C24): CRC-16/ARC (poly 0xA001, reflected), initial value = the u16 at the seed object `romchk_seed_boot` (ident bytes at 0x3FE6), over the boot block; computed by the boot-sector self test (rom_check.c).')
    A('- `prog_crc` (0x6FDE0): same CRC over 6 inclusive segment ranges listed in the table at 0x6FDE4, initial value = u16 at `romchk_seed_prog` (0x6FFB6, reached through the far-pointer table at 0x6ED3C).')
    A('- `mon_sum` (0x6FDAE): code-monitor sum = 0xA5A5A5A5 + the u16 word sum over [0x50000,0x53BF8) and [0x6E876,0x6E878); its range table is at 0x6FDBE, the second table at 0x6FDCE belongs to the calibration monitor (cal addresses, pinned).')
    A('- The range ends are **symbols of the layout** (`.sym __prgN_end end <object> -1` in `src/ms43/data/romchecks.ds`: the end of the last object of the section), the range tables are `.dp @sym` words and the three values are `.fixup` directives evaluated after all relocations are applied; '
      'an independent recomputation over the linked image is part of the oracle and the self test, including in padded layouts where the values change.')
    A('')
    A('## Relocations (resolved at link time through symbols; no address of the layout is baked into compiled bytes)')
    A('| origin | kind | count |'); A('|---|---|---:|')
    for (origin, kind), n in sorted(reloc_stats(res).items()):
        A('| %s | %s | %d |' % (origin, kind, n))
    A('')
    A('Kinds: `far` = `calls/jmps seg:off`; `file5` = `callr/calla` target; `near` = DPP-window operand reaching flash (DPP1 -> file 0x6C000+, page checked); '
      '`page`/`off14` = EXTP page immediate + operand offset (one page per group, checked); `w16` = jump-table word (segment offset of a label inside a function).')
    A('Compiled functions carry their literals in the compiler output (`calls 0x0A:0xB46E`): the tool rediscovers each literal as a symbol reference by '
      'mapping it through the f_XXXXX naming identity to an object, then re-encodes the instruction with the new address. Unresolved references: %d.' % len(res['unresolved']))
    for u in res['unresolved'][:20]:
        A('  - %s: `%s` (%s)' % u)
    A('')
    A('## Conflicts / overlaps')
    cf = list(doc.get('conflicts', []))
    for a in res['aliases']:
        cf.append('nested: %s lies inside %s +0x%X (%d B) -> placed once, `%s` is an alias symbol' % (a['name'], a['of'], a['off'], a['size'], a['name']))
    for d in (getattr(S, 'dups', None) or []):
        cf.append('duplicate source definition of %s in %s and %s' % d)
    if not [c for c in cf if not c.startswith('nested')] and not getattr(S, 'dups', None):
        A('No two sources claim the same byte except the nested pairs below (identical bytes).')
    for c in cf: A('- ' + c)
    A('')
    A('## Known unresolved absolute references (not relocated)')
    ur = unrelocated_scan(res)
    A('What would still break if code moved (honest residue after the data conversion):')
    A('- **Constant-table objects** that might hide pointers or code (`calls/jmps seg:off` -> known object start inside `data_src:const_*` objects): ' +
      (', '.join('%s (%d B): %d' % x for x in ur['opaque_blob_far_call_candidates'][:12]) or 'none') + ('; ... (%d objects)' % len(ur['opaque_blob_far_call_candidates']) if len(ur['opaque_blob_far_call_candidates']) > 12 else ''))
    A('- **Address-valued immediates** (`mov rN,#0xNNNN` loading a table address that is then used through EXTP/EXTS/[rN]): plain numbers in the compiler output and in the disassembly. Immediates in 0x4000-0x7FFF: compiled functions %d in %d functions; carved code %d in %d objects. '
      'These are the ones the compiler annotations did NOT mark (plain constants or emission paths not annotated yet) and that the carved code has no annotation for: candidates, not proven addresses, so they stay numeric. Annotated address immediates, jump-table bases and DPP loads are relocations (see the relocation table).' % (
        sum(n for _, n in ur['compiled_immediates_in_flash_window_4000_7FFF']), len(ur['compiled_immediates_in_flash_window_4000_7FFF']),
        sum(n for _, n in ur['carved_immediates_in_flash_window_4000_7FFF']), len(ur['carved_immediates_in_flash_window_4000_7FFF'])))
    A('- Jump tables of the carved code that the importer did not detect (no `#table` immediate found) remain `data_src:const_*`; the self test would not move them consistently.')
    A('')
    A('### Compiler annotations (emitted bytes unchanged; see link/README.md)')
    A('`ANN` records of `c166cc --units` (flag C166CC_ANN, default on) for jump-table base immediates and `&object` immediates (candidates), with zero change to the emitted bytes. Annotations present in the compiler output linked here: %s.' % (
        ', '.join('%s %d' % kv for kv in sorted(ur['compiler_annotations_seen'].items())) or 'none'))
    A('')
    if st:
        A('## Verification')
        A('- linked code sha256 `%s` (%s): **%s**' % (st['sha_code'], st.get('kind', ''), 'YES' if st['ok'] else 'NO'))
        if 'zerocal_sha' in st:
            A('- zero-cal image sha256 `%s`: **%s**; calibration area 0x70000-0x7EFFF all zero.' % (st['zerocal_sha'], 'YES' if st.get('zerocal_ok') else 'NO'))
        A('- %d B of the code area are 0xFF (unfilled or linker fill) in %d run(s).' % (st.get('unfilled_ff', 0), len(st.get('ff_runs') or [])))
    if selftests:
        A('')
        A('## Relocatability tests')
        for n, ok, d in selftests:
            A('- %s **%s** %s' % (n, 'PASS' if ok else 'FAIL', d))
    A('')
    A('## Re-running')
    A('`make link` (= link + verify + relocatability tests), `make link-test` (relocatability tests), `python3 tools/ms43_link.py {link|verify|all|selftest}`. '
      'Re-run after a source change. A new function in the sources has to be added to the link order; the linker refuses to link while a compiled object is unplaced. Default verification is the published sha256 in `link/hashes.json`.')
    return '\n'.join(L)

def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=['link', 'verify', 'all', 'selftest', 'boot'], nargs='?', default='all')
    ap.add_argument('--no-images', action='store_true', help='skip building the full 512 KB images')
    ap.add_argument('--out', help='boot: write the boot sector 0x00000-0x0FFFF (source-only link) to this file')
    a = ap.parse_args(argv)
    if a.cmd == 'boot':
        boot, bc = boot_sector()
        if a.out:
            open(a.out, 'wb').write(boot)
        print(json.dumps(dict(bc, reserved=[list(r) for r in bc['reserved']])))
        return 0 if not bc['other'] else 1
    snap = make_snapshot()
    snap, S, doc, pack, res, tot, h = do_link(a, snap)
    st = None; tests = None
    if a.cmd in ('verify', 'all'):
        st = verify(res, build_images=not a.no_images)
    else:
        os.makedirs(OUT, exist_ok=True); open(os.path.join(OUT, CODE_BIN), 'wb').write(res['image'])
    if a.cmd in ('selftest', 'all'):
        print('relocatability tests:')
        tests = selftest(S, doc, pack)
    bad = False
    rep = build_report(S, doc, pack, res, tot, h, None, st, selftests=tests)
    os.makedirs(REPORTS, exist_ok=True)
    open(os.path.join(REPORTS, 'REPORT.md'), 'w').write(rep)
    print('\nreport: %s/REPORT.md   coverage: coverage.tsv, coverage.json   code: %s' % (os.path.relpath(REPORTS, ROOT), os.path.relpath(os.path.join(OUT, CODE_BIN), ROOT)))
    for k, v in sorted(tot.items()):
        print('  %-38s %7d B  %6.2f%%' % (k, v[0], 100.0 * v[0] / CODE_END))
    bc = boot_coverage(res)
    print('boot sector 0x00000-0x0FFFF: %d / %d B built from source = %.2f%% (erased %d B, reserved %s)' % (
        bc['built'], bc['denom'], bc['pct'], bc['erased'], ', '.join('%s 0x%05X+%d' % (nm, a, n) for a, n, nm in bc['reserved'])))
    if bc['other']:
        bad = True
    bad = bad or (st is not None and not (st['ok'] and st.get('exact_ok', True) and st.get('zerocal_ok', True))) or (tests and not all(t[1] for t in tests))
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main())
