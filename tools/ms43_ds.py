#!/usr/bin/env python3
"""ms43_ds: reader/assembler for the data-source files src/ms43/data/*.ds and the boot sector sources
src/ms43/boot/asm/*.asm.  Kept as its own module: it is their language, used by the linker and its tests.

A .ds file holds objects of the MS430069 code area that are not compiled C: code disassembled from the image (round-trip
verified), jump/pointer tables, strings, constant tables, generated tables.  Every value that is an ADDRESS is a
symbol reference (`@sym+k`), resolved at link time into a relocation; nothing in a .ds file pins a location.

  .obj NAME KIND CLASS legacy=0xNNNNN [align=N]     KIND: code|data.  `legacy` = identity in the stock image (naming key only)
  .db 1,2,0xFF            bytes
  .dw 0x1234, @sym+2, L_label     16-bit words; @sym = offset of the symbol in its 64 KB segment (jump tables / near pointers)
  .dd 0x12345678          32-bit integer
  .dp @sym+k              24-bit physical address of sym as a 32-bit word (range tables)
  .far @sym+k             far pointer: u16 offset, u16 segment
  .ascii "text" / .asciz "text"
  .fill N,V
  NAME:                   label (global alias if it does not start with L_)
  <instruction>           assembler text; address operands are written @[flags:]sym[+k]:
        calls @f_x  jmps @f_x  callr/calla/jmpa @f_x   (far / file offset form)
        mov r4,[@w1:d_x+4]   near operand through DPPn window n (page checked at link)
        extp #@d_x, #2  +  mov r4,[@d_x]   EXTP page + offset group (offset 14 bits)
     flags: hi / lo force the 0x80000 mirror / low alias of the target (default: file >= 0x10000 -> hi), wN = DPP window.

The boot sector sources src/ms43/boot/asm/*.asm are written in the same language, with these additions:
  @size:NAME / @xsum:NAME  (.dw) length in bytes / XOR of the 16-bit words of object NAME, filled after placement
  .include "file.inc"     read the file (relative to the including one) in place
  .bit NAME, WORD, N      named bit N of the bit-addressable word WORD (an operand `NAME` reads WORD.N)
  .equ NAME, EXPR         named constant.  In an instruction a bare NAME is replaced by its value; @NAME[+k] is the
                          absolute address NAME (a reference into code or data that is not in this source: it follows
                          the object that holds that address when the program objects are present).  The addend of
                          an @ reference may use .equ names and several terms (@ecu_ident+IDENT_SERIAL+2)
  #if EXPR / #elif EXPR / #else / #endif     SW_VERSION selects lines (EXPR may use SW_VERSION and .equ names)
  .db/.dw/.dd EXPR,...    values may be expressions of numbers and .equ names (+ - * / % << >> & | ^ ~, integer division)
  .be24 EXPR,...          24-bit big-endian values
  .obj NAME KIND CLASS [run=EXPR]   no `legacy=`: the object's address follows from the link order.  run= assembles the
                          object for that address (code copied to RAM and executed there); its labels are run addresses.
  A comment `; 430069: 0xNNNNN` on the .obj line documents the object's address in 430069 (checked by the linker).
"""
import os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ms43_link as L

DOCADDR = re.compile(r';.*\b430069:\s*0x([0-9A-Fa-f]{5})')
TOK = re.compile(r'@(?:(hi|lo|w\d):)*([A-Za-z_.][\w.]*)(?:([+-])(0x[0-9A-Fa-f]+|\d+))?')
TOKFULL = re.compile(r'@((?:(?:hi|lo|w\d):)*)([A-Za-z_.][\w.]*)(?:([+-])(0x[0-9A-Fa-f]+|\d+))?')

class DSError(Exception):
    pass

class DObj:
    def __init__(self, name, kind, cls, legacy, align, fname):
        self.name, self.kind, self.cls, self.legacy, self.align, self.file = name, kind, cls, legacy, align, fname
        self.items = []          # (lineno, kind, payload)
        self.size = None; self.labels = {}; self.relocs = None
        self.lang = 'ds'
        self.run = None          # run address (code executed from RAM); None = runs where it is placed
        self.doc69 = None        # documented 430069 address (`; 430069: 0x...` on the .obj line)
        self.equ = {}            # named constants visible to the object

def parse_ds(text, fname, equ=None):
    equ = {} if equ is None else equ
    objs, cur, dirs = [], None, []
    for no, raw in enumerate(text.splitlines(), 1):
        if raw.lstrip().startswith(';'):
            continue
        l = strip_comment(raw)
        if not l.strip():
            continue
        s = l.strip()
        if s.startswith('.sym ') or s.startswith('.fixup '):
            dirs.append((fname, no, s)); continue
        if s.startswith('.obj'):
            w = s.split()
            kv = dict(x.split('=') for x in w[4:])
            cur = DObj(w[1], w[2], w[3], int(kv['legacy'], 0) if 'legacy' in kv else None, int(kv.get('align', '1'), 0), fname)
            if 'run' in kv:
                cur.run = eval_expr(kv['run'], equ, fname, no)
            m = DOCADDR.search(raw)
            if m:
                cur.doc69 = int(m.group(1), 16)
            objs.append(cur)
        elif cur is None:
            raise DSError('%s:%d: outside an object' % (fname, no))
        else:
            cur.items.append((no, s))
    return objs, dirs

def strip_comment(raw):
    """the line without its `;` comment (a `;` inside a string is text)"""
    q = False
    for i, ch in enumerate(raw):
        if ch == '"':
            q = not q
        elif ch == ';' and not q:
            return raw[:i].rstrip()
    return raw.rstrip()

def fold_refs(text, equ):
    """`@sym+NAME+k` with .equ names and several addends -> `@sym+0xN` (one addend)"""
    text = subst_equ(text, equ)
    def rep(m):
        v = 0
        for sg, n in re.findall(r'([+-])\s*(0x[0-9A-Fa-f]+|\d+)', m.group(2)):
            v += int(n, 0) * (-1 if sg == '-' else 1)
        return m.group(1) + ('+0x%X' % v if v > 0 else ('-0x%X' % -v if v < 0 else ''))
    return re.sub(r'(@(?:(?:hi|lo|w\d|size|xsum):)*[A-Za-z_.][\w.]*)((?:\s*[+-]\s*(?:0x[0-9A-Fa-f]+|\d+))+)', rep, text)

_EXPR_OK = re.compile(r'^[\w\s+\-*/%<>&|^~()]*$')

def eval_expr(e, equ, fname='?', no=0):
    """Integer value of an expression of numbers and .equ names (integer division)."""
    e = e.strip()
    try:
        return int(e, 0)
    except ValueError:
        pass
    if not _EXPR_OK.match(e):
        raise DSError('%s:%d: bad expression %r' % (fname, no, e))
    def name(m):
        n = m.group(0)
        if re.fullmatch(r'0[xX][0-9A-Fa-f]+|\d+', n):
            return str(int(n, 0))
        if n not in equ or isinstance(equ[n], tuple):
            raise DSError('%s:%d: unknown name %s in %r' % (fname, no, n, e))
        return '(%d)' % equ[n]
    py = re.sub(r'0[xX][0-9A-Fa-f]+|\b\w+\b', name, e).replace('/', '//')
    return int(eval(py, {'__builtins__': {}}, {}))

def subst_equ(text, equ):
    """Instruction text with bare .equ names replaced by their values (a `@NAME` operand stays symbolic)."""
    if not equ:
        return text
    def rep(m):
        n = m.group(2)
        if m.group(1) or n not in equ:
            return m.group(0)
        v = equ[n]
        if isinstance(v, tuple):
            return '0x%X.%d' % v
        return '0x%X' % v if v >= 10 else str(v)
    return re.sub(r'(@(?:(?:hi|lo|w\d):)*)?\b([A-Za-z_][\w]*)\b', rep, text)

def subst_imm_labels(text, names):
    """`#label` immediates (the address of a label of this object) as numbers; the assembler takes only numbers there."""
    return re.sub(r'#([A-Za-z_][\w.]*)\b', lambda m: '#0x%04X' % (names[m.group(1)] & 0xFFFF) if m.group(1) in names else m.group(0), text)

def preprocess(path, ver, equ, seen=None, once=None):
    """Lines of an assembly source after .include, .equ and #if/#elif/#else/#endif; .equ names are added to equ.
    A file is included once per set `once` (the names it defines are shared by every source of one link)."""
    seen = seen or []
    once = set() if once is None else once
    if path in seen:
        raise DSError('%s: included recursively' % path)
    out, stack = [], []           # stack of [taking, any_taken]
    base = os.path.dirname(path)
    rel = os.path.relpath(path, L.ROOT)
    for no, raw in enumerate(open(path).read().splitlines(), 1):
        s = strip_comment(raw).strip()
        env = dict(equ, SW_VERSION=ver)
        if s.startswith('#if '):
            take = all(t for t, _ in stack)
            v = take and bool(eval_cond(s[4:], env, rel, no))
            stack.append([v, v]); continue
        if s.startswith('#elif '):
            if not stack: raise DSError('%s:%d: #elif without #if' % (rel, no))
            top = stack[-1]; outer = all(t for t, _ in stack[:-1])
            v = outer and not top[1] and bool(eval_cond(s[6:], env, rel, no))
            top[0] = v; top[1] = top[1] or v; continue
        if s == '#else':
            if not stack: raise DSError('%s:%d: #else without #if' % (rel, no))
            top = stack[-1]; outer = all(t for t, _ in stack[:-1])
            top[0] = outer and not top[1]; top[1] = True; continue
        if s == '#endif':
            if not stack: raise DSError('%s:%d: #endif without #if' % (rel, no))
            stack.pop(); continue
        if not all(t for t, _ in stack):
            continue
        if s.startswith('.include'):
            m = re.match(r'\.include\s+"([^"]+)"', s)
            if not m: raise DSError('%s:%d: .include "file"' % (rel, no))
            inc = os.path.normpath(os.path.join(base, m.group(1)))
            if inc not in once:
                once.add(inc)
                out += preprocess(inc, ver, equ, seen + [path], once)
            continue
        if s.startswith('.equ'):
            m = re.match(r'\.equ\s+([A-Za-z_]\w*)\s*,\s*(.+)$', s)
            if not m: raise DSError('%s:%d: .equ NAME, EXPR' % (rel, no))
            if m.group(1) in equ: raise DSError('%s:%d: %s defined twice' % (rel, no, m.group(1)))
            equ[m.group(1)] = eval_expr(m.group(2), env, rel, no); continue
        if s.startswith('.bit'):
            m = re.match(r'\.bit\s+([A-Za-z_]\w*)\s*,\s*(.+?)\s*,\s*(\d+)$', s)
            if not m: raise DSError('%s:%d: .bit NAME, WORD, BIT' % (rel, no))
            if m.group(1) in equ: raise DSError('%s:%d: %s defined twice' % (rel, no, m.group(1)))
            equ[m.group(1)] = (eval_expr(m.group(2), env, rel, no), int(m.group(3))); continue
        out.append(raw)
    if stack:
        raise DSError('%s: #if without #endif' % rel)
    return out

def eval_cond(e, env, fname, no):
    e2 = e.replace('&&', ' and ').replace('||', ' or ').replace('!=', ' NE ').replace('!', ' not ').replace(' NE ', '!=')
    def name(m):
        n = m.group(0)
        if n in ('and', 'or', 'not'): return n
        if re.fullmatch(r'0[xX][0-9A-Fa-f]+|\d+', n): return str(int(n, 0))
        if n not in env: raise DSError('%s:%d: unknown name %s' % (fname, no, n))
        return str(env[n])
    if not re.fullmatch(r'[\w\s()=<>!&|+\-*]*', e):
        raise DSError('%s:%d: bad condition %r' % (fname, no, e))
    return eval(re.sub(r'0[xX][0-9A-Fa-f]+|\b\w+\b', name, e2), {'__builtins__': {}}, {})

def load_asm(paths, ver):
    """Objects of the boot sector assembly sources (in file order) and their named constants."""
    equ, objs, once = {}, [], set()
    for p in paths:
        lines = preprocess(p, ver, equ, None, once)
        a, dirs = parse_ds('\n'.join(lines), os.path.relpath(p, L.ROOT), equ)
        if dirs:
            raise DSError('%s: .sym/.fixup are linker-script statements' % p)
        for o in a:
            o.equ = equ
        objs += a
    return objs, equ

def _val(tok, o, no):
    tok = tok.strip()
    return int(tok, 0)

def _sym(tok, no, fname):
    m = TOKFULL.fullmatch(tok.strip())
    if not m:
        return None
    flags = [f for f in m.group(1).split(':') if f]
    add = 0
    if m.group(3):
        add = int(m.group(4), 0) * (-1 if m.group(3) == '-' else 1)
    return dict(sym=m.group(2), add=add, flags=flags)

def pbase_for(flags, file_addr):
    if 'hi' in flags: return 0x80000
    if 'lo' in flags: return 0
    return 0x80000 if file_addr >= 0x10000 else 0

def _split_args(s):
    out, cur, q = [], '', False
    for ch in s:
        if ch == '"': q = not q
        if ch == ',' and not q:
            out.append(cur.strip()); cur = ''
        else:
            cur += ch
    if cur.strip(): out.append(cur.strip())
    return out

def _asm(asm, txt, pc, xr, names):
    """assemble one instruction; the EXTR window is tracked, but decoded text of an ESFR operand also assembles without it"""
    try:
        return asm.assemble_one(txt, pc, xr, names)
    except Exception:
        if xr:
            return asm.assemble_one(txt, pc, False, names)
        raise

def prepare(o, resolve_default=None):
    """Pass 1: sizes, label offsets and reloc descriptors of an object (independent of placement).
    Returns the list of 'pieces' used to emit bytes at a given org."""
    tc = L.toolchain(); asm = tc['asm']
    pieces = []          # (offset, kind, data)
    pc, xr_n, ext = 0, 0, None
    grpn = 0
    labels = {}
    all_labels = set()
    for no_, s_ in o.items:
        m_ = re.match(r'^([A-Za-z_][\w.]*):', s_)
        if m_ and not s_.startswith('.'): all_labels.add(m_.group(1))
    for no, s in o.items:
        # labels
        m = re.match(r'^([A-Za-z_][\w.]*):\s*(.*)$', s)
        if m and not s.startswith('.'):
            labels[m.group(1)] = pc
            s = m.group(2).strip()
            if not s:
                continue
        if s.startswith('.'):
            d, _, rest = s.partition(' ')
            args = _split_args(rest)
            ev = lambda a: eval_expr(a, o.equ, o.file, no)
            if d == '.db':
                b = bytes(ev(a) & 0xFF for a in args); pieces.append((pc, 'raw', b)); pc += len(b)
            elif d == '.be24':
                for a in args:
                    v = ev(a)
                    if not 0 <= v < 1 << 24: raise DSError('%s:%d: %s does not fit 24 bits' % (o.file, no, a))
                    pieces.append((pc, 'raw', v.to_bytes(3, 'big'))); pc += 3
            elif d == '.dw':
                for a in args:
                    if a.startswith('@'):
                        a = fold_refs(a, o.equ)
                    mx = re.fullmatch(r'@(size|xsum):([A-Za-z_.][\w.]*)', a)
                    sy = _sym(a, no, o.file) if a.startswith('@') and not mx else None
                    if mx:                  # length in bytes / XOR of the words of an object (linker post-pass)
                        pieces.append((pc, 'w16x', (mx.group(1), mx.group(2))))
                    elif sy:
                        pieces.append((pc, 'w16', sy))
                    elif re.fullmatch(r'L_\w+|[A-Za-z_]\w*', a) and a not in o.equ and not re.fullmatch(r'0x[0-9A-Fa-f]+|\d+', a):
                        pieces.append((pc, 'w16l', a))
                    else:
                        pieces.append((pc, 'raw', struct.pack('<H', ev(a) & 0xFFFF)))
                    pc += 2
            elif d == '.dd':
                for a in args:
                    pieces.append((pc, 'raw', struct.pack('<I', ev(a) & 0xFFFFFFFF))); pc += 4
            elif d in ('.dp', '.far'):
                sy = _sym(fold_refs(args[0], o.equ), no, o.file)
                if sy is None: raise DSError('%s:%d: %s needs @symbol' % (o.file, no, d))
                pieces.append((pc, 'p32' if d == '.dp' else 'far', sy)); pc += 4
            elif d in ('.ascii', '.asciz'):
                st = rest.strip()
                assert st[0] == '"' and st[-1] == '"', (o.file, no)
                b = bytes(re.sub(r'\\x([0-9A-Fa-f]{2})', lambda m: chr(int(m.group(1), 16)), st[1:-1].replace('\\"', '"').replace('\\\\', '\\')), 'latin-1')
                if d == '.asciz': b += b'\0'
                pieces.append((pc, 'raw', b)); pc += len(b)
            elif d == '.fill':
                n, v = ev(args[0]), ev(args[1]) if len(args) > 1 else 0
                pieces.append((pc, 'raw', bytes([v & 0xFF]) * n)); pc += n
            else:
                raise DSError('%s:%d: unknown directive %s' % (o.file, no, d))
            continue
        # instruction
        s = fold_refs(s, o.equ)
        mn, _, rest = s.partition(' ')
        mn = mn.lower()
        ops = [x for x in asm.split_ops(rest)] if rest else []
        xr = xr_n > 0
        if xr_n: xr_n -= 1
        cur_ext = None
        if ext and ext[2] > 0:
            cur_ext = ext; ext[2] -= 1
        if mn in ('extr', 'extpr', 'extsr'):
            xr_n = int(re.split(r'[\s,]+', s)[-1].lstrip('#'), 0)
        toks = [(i, TOKFULL.search(x)) for i, x in enumerate(ops)]
        toks = [(i, m_) for i, m_ in toks if m_]
        info = None
        if toks:
            i, m_ = toks[0]
            sy = _sym(m_.group(0), no, o.file)
            if mn in ('calls', 'jmps'): kind = 'far'
            elif mn in ('callr', 'calla', 'jmpa', 'jmpr'): kind = 'file5'
            elif mn in ('extp', 'extpr', 'exts', 'extsr'): kind = 'page'
            elif mn == 'mov' and ops[0].strip().upper() in ('DPP0', 'DPP1', 'DPP2', 'DPP3') and ops[1].startswith('#'): kind = 'page'   # DPP load = page of a symbol
            elif ext_active(cur_ext): kind = 'off14'
            else: kind = 'near'
            g = (grpn + 1) if (kind == 'page' and mn.startswith('ext')) else (cur_ext[4] if (kind == 'off14' and cur_ext) else None)
            info = (kind, sy, s.replace(m_.group(0), '{0}', 1), xr, g)
        if mn in ('extp', 'extpr', 'exts', 'extsr'):
            grpn += 1
            ext = [mn, 'imm' if (ops and ops[0].startswith('#')) else 'reg', int(ops[-1].lstrip('#'), 0), pc, grpn]
        pieces.append((pc, 'insn', (s, info, xr)))
        # size: assemble with placeholders
        txt = s
        base = o.run if o.run is not None else (o.legacy or 0)
        if info:
            kind = info[0]
            ph = {'far': '0x00:0x0000', 'file5': '0x%05X' % (base + pc + 2), 'near': '0x%04X' % 0x4100, 'off14': '0x0100', 'page': '0x000'}[kind]
            txt = s.replace(TOKFULL.search(s).group(0), ph, 1)
            if kind == 'page':
                txt = s.replace(TOKFULL.search(s).group(0), ph, 1)
        names = {k: v + base for k, v in labels.items()}
        for k in all_labels:
            names.setdefault(k, pc + base)
        txt = subst_imm_labels(txt, names)
        sz = len(_asm(asm, txt, pc + base, xr, names))
        pieces[-1] = (pc, 'insn', (s, info, xr, sz))
        pc += sz
    o.size = pc; o.labels = labels
    return pieces

def ext_active(cur_ext):
    return cur_ext is not None and cur_ext[1] == 'imm' and cur_ext[0] in ('extp', 'extpr')

def emit(o, pieces, org):
    """Bytes of the object placed at file address `org` plus relocation descriptors; symbol operands are left as
    placeholders in the bytes (they are patched by apply_relocs / the w16-p32-far patcher)."""
    tc = L.toolchain(); asm = tc['asm']
    buf = bytearray(o.size); relocs = []
    if o.run is not None:
        org = o.run                      # assembled for the RAM address it runs at; placement only moves the bytes
    names = {k: v + org for k, v in o.labels.items()}
    page_sym = None
    for off, kind, data in pieces:
        if kind == 'raw':
            buf[off:off + len(data)] = data
        elif kind == 'w16l':
            if data not in o.labels:
                raise DSError('%s: unknown label %s' % (o.name, data))
            if o.run is not None:
                buf[off:off + 2] = struct.pack('<H', (o.run + o.labels[data]) & 0xFFFF)
                continue
            relocs.append(L.Reloc(off, 'w16', o.name, o.labels[data], -1, None, False, None, None, 2))
        elif kind == 'w16x':
            relocs.append(L.Reloc(off, data[0] + '16', data[1], 0, 0, None, False, None, None, 2))
        elif kind in ('w16', 'p32', 'far'):
            if data['sym'].startswith('L_') and data['sym'] in o.labels:
                data = dict(data, sym=o.name, add=data['add'] + o.labels[data['sym']])
            relocs.append(_datareloc(kind, off, data))
        else:
            s, info, xr, sz = data
            txt = s
            if info:
                k, sy, tmpl, xr_, g_ = info
                ph = {'far': '0x00:0x0000', 'file5': '0x%05X' % (org + off + 2), 'near': '0x%04X' % 0x4100, 'off14': '0x0100', 'page': '0x000'}[k]
                txt = s.replace(TOKFULL.search(s).group(0), ph, 1)
                win = None
                for f in sy['flags']:
                    if f.startswith('w'): win = int(f[1:])
                if k == 'near' and win is None: win = 1
                sym_, add_ = sy['sym'], sy['add']
                if sym_.startswith('L_') and sym_ in o.labels:      # a local label of this object: object + offset
                    sym_, add_ = o.name, add_ + o.labels[sym_]
                r = L.Reloc(off, k, sym_, add_, 0, tmpl, xr_, win, g_, sz)
                r.pbase = -1 if not [f for f in sy['flags'] if f in ('hi', 'lo')] else (0x80000 if 'hi' in sy['flags'] else 0)
                relocs.append(r)
            txt = subst_imm_labels(txt, names)
            code = _asm(asm, txt, org + off, xr, names)
            assert len(code) == sz, (o.name, s)
            buf[off:off + sz] = code
    return bytes(buf), relocs

def _datareloc(kind, off, data):
    k = {'w16': 'w16', 'p32': 'p32', 'far': 'farptr'}[kind]
    r = L.Reloc(off, k, data['sym'], data['add'], 0x80000 if 'hi' in data['flags'] else (0 if 'lo' in data['flags'] else -1),
                None, False, None, None, {'w16': 2, 'p32': 4, 'farptr': 4}[k])
    return r

def load_dir(path):
    objs, dirs = [], []
    import glob
    for f in sorted(glob.glob(os.path.join(path, '*.ds'))):
        a, b = parse_ds(open(f).read(), os.path.relpath(f, L.ROOT))
        objs += a; dirs += b
    return objs, dirs
