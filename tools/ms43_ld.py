"""ms43_ld: the MS43 linker script and the object list the linker derives from it.
Kept as its own module: it is the language of link/*.ld, used by the linker and the script-strictness tests.

A script is plain text, one statement per line, `#` starts a comment.  link/ms43.ld holds what both SW_VERSIONs share
(memory map, fill, segment rule, pins, ROM check fixups); link/ms<version>.ld includes it and gives the link order.

  include FILE                   read FILE (relative to the including script) in place
  memory flash START END         the code area; the calibration sector starts at END
  fill BYTE                      value of every byte the linker pads
  segment SIZE                   a code object never straddles a SIZE boundary (moved to the next one instead)
  pin OBJECT start|end           OBJECT starts the code area / the block from OBJECT to the last object ends at its end
  symbol NAME start|end OBJECT [ADDEND]
                                 layout symbol: the start or end of OBJECT plus ADDEND
  fixup NAME KIND store=S seed=X ranges=A:B,... [ends=excl]
                                 check value recomputed over the linked image (KIND crc16arc or wsum32)
  align SIZE                     pad with the fill byte to the next multiple of SIZE
  section NAME START END         the following objects fill START..END (link/boot.ld: boot 0x00000-0x0FFFF; program)
  org ADDR                       pad with the fill byte up to ADDR (an address the hardware, the boot code or a tool fixes)
  reserve NAME SIZE              SIZE bytes written per ECU (identification, history): erased in the link, never source;
                                 a local data object NAME (src/ms43/data) fills it for the stock comparison
  FILE.ds .. OBJECT              the next objects of data source FILE.ds, in source order, up to and including OBJECT
  FILE.asm .. OBJECT             the same for the boot sector assembly sources src/ms43/boot/asm/FILE.asm
  FILE.asm .. OBJECT?            the same, for an OBJECT only one SW_VERSION assembles (`#if SW_VERSION`): where the
                                 source does not define it, the statement places nothing
  FILE.c .. OBJECT               the same for the initialised data of boot sector C source FILE.c (c166cc --cdata); in the program
                                 area FILE.c is a src/ms43/*.c file with a `const T x[] = {  /* 430069: 0x... */` table, OBJECT is pc_<HEX>
                                 (its 430069 address); it takes the place of the local data objects it covers (430037: via the data map)
  FILE.c NAME ...                compiled functions of FILE.c (asm/FILE.s for hand-written assembly), in this order
  FILE.c NAME ... run=ADDR       the same for one RAM image the boot sector copies to ADDR and runs there (a routine
                                 boot_run_blocks loads): its functions are placed here (their load addresses) and
                                 assembled to run one after the other from ADDR, as compiled (c166cc reads
                                 the `run=` groups from `link/boot.ld`); the first NAME is the image's object.  A NAME that
                                 is an initialised object of FILE.c (the next one in source order) is placed there as
                                 data and is part of the image (a word object word-aligned, after a fill byte; the image
                                 ends on a word boundary)
  FILE.c NAME? ... [run=ADDR]    the same for functions only one SW_VERSION compiles (`#if SW_VERSION`; every NAME
                                 ends in `?`): where the source does not define the first, the statement places nothing
  jumptables NAME ...            the switch jump tables of the compiled functions NAME, in the order the compiler emits them
                                 (and the `.swtab` tables of hand-written units); a carved data object at the same place
                                 is superseded by the table (also one that a table and the program-area C table
                                 placed right after it cover together; a data object whose tail is the table keeps only the bytes before it)

NAME and OBJECT are source names (bound to an address symbol by the definition's `430069: 0x...` comment) or address
symbols.  Every object comes from the sources: compiled functions and their sizes from c166cc, jump tables from the
compiled switch statements, boot objects from src/ms43/boot/asm, data objects from src/ms43/data.  The script holds no
addresses or sizes of objects (only the `section`, `org` and `reserve` statements of the boot sector).
The first section is laid out from its sources before the link (pre-layout): those objects need no local data, and
in a source-only link they are placed exactly as in a full one.
"""
import os, re
from collections import OrderedDict


class ScriptError(Exception):
    pass


class Script:
    def __init__(self):
        self.flash = None              # (start, end)
        self.fill = 0xFF
        self.segment = None
        self.pins = []                 # (object, 'start'|'end', why)
        self.syms = []                 # dict(name, at, obj, add)
        self.fixups = []
        self.order = []                # ('ds', file, last) | ('fn', file, [names]) | ('jt', [names]) | ('align', n), each + (where,)
        self.files = []
        self.fnrun = {}                # where of a `FILE.c NAME ... run=ADDR` statement: ADDR
        self.fnopt = set()             # where of a `FILE.c NAME? ...` statement (functions one version compiles)


def _num(tok, where):
    try:
        return int(tok, 0)
    except ValueError:
        raise ScriptError('%s: bad number %r' % (where, tok))


def parse(path, sc=None):
    sc = sc or Script()
    sc.files.append(path)
    base = os.path.dirname(path)
    for no, raw in enumerate(open(path), 1):
        where = '%s:%d' % (os.path.relpath(path), no)
        line = raw.split('#', 1)
        why = line[1].strip() if len(line) > 1 else ''
        w = line[0].split()
        if not w:
            continue
        k = w[0]
        if k == 'include':
            parse(os.path.join(base, w[1]), sc)
        elif k == 'memory':
            if len(w) != 4 or w[1] != 'flash':
                raise ScriptError('%s: memory flash START END' % where)
            sc.flash = (_num(w[2], where), _num(w[3], where))
        elif k == 'fill':
            sc.fill = _num(w[1], where)
        elif k == 'segment':
            sc.segment = _num(w[1], where)
        elif k == 'pin':
            if len(w) != 3 or w[2] not in ('start', 'end'):
                raise ScriptError('%s: pin OBJECT start|end' % where)
            sc.pins.append((w[1], w[2], why))
        elif k == 'symbol':
            if len(w) not in (4, 5) or w[2] not in ('start', 'end'):
                raise ScriptError('%s: symbol NAME start|end OBJECT [ADDEND]' % where)
            sc.syms.append(dict(name=w[1], at=w[2], obj=w[3], add=_num(w[4], where) if len(w) > 4 else 0, where=where))
        elif k == 'fixup':
            try:
                kv = dict(x.split('=', 1) for x in w[3:])
                sc.fixups.append(dict(name=w[1], kind=w[2], store=kv['store'], seed=kv['seed'],
                                      ranges=[tuple(r.split(':')) for r in kv['ranges'].split(',')], ends=kv.get('ends', 'incl')))
            except (ValueError, KeyError):
                raise ScriptError('%s: fixup NAME KIND store=S seed=X ranges=A:B,... [ends=excl]' % where)
        elif k == 'align':
            n = _num(w[1], where)
            if n <= 0 or n & (n - 1):
                raise ScriptError('%s: align needs a power of two' % where)
            sc.order.append(('align', n, where))
        elif k == 'section':
            if len(w) != 4:
                raise ScriptError('%s: section NAME START END' % where)
            sc.order.append(('section', w[1], _num(w[2], where), _num(w[3], where), where))
        elif k == 'org':
            if len(w) != 2:
                raise ScriptError('%s: org ADDR' % where)
            sc.order.append(('org', _num(w[1], where), where))
        elif k == 'reserve':
            if len(w) != 3:
                raise ScriptError('%s: reserve NAME SIZE' % where)
            sc.order.append(('reserve', w[1], _num(w[2], where), why, where))
        elif k == 'jumptables':
            sc.order.append(('jt', w[1:], where))
        elif k.endswith(('.ds', '.asm')) or (k.endswith('.c') and len(w) == 3 and w[1] == '..'):
            if len(w) != 3 or w[1] != '..':
                raise ScriptError('%s: FILE.ds|FILE.asm|FILE.c .. OBJECT' % where)
            last = w[2]
            if last.endswith('?') and not k.endswith('.asm'):
                raise ScriptError('%s: OBJECT? (an object one version defines) is for FILE.asm' % where)
            sc.order.append(('ds', k, last, where))
        elif k.endswith(('.c', '.s')):
            run = [x for x in w[1:] if x.startswith('run=')]
            names = [x for x in w[1:] if not x.startswith('run=')]
            if len(run) > 1 or (run and w[-1] != run[0]):
                raise ScriptError('%s: FILE.c NAME ... [run=ADDR]' % where)
            if run:
                sc.fnrun[where] = _num(run[0][4:], where)
            opt = [x.endswith('?') for x in names]
            if any(opt):
                if not all(opt):
                    raise ScriptError('%s: NAME? (functions one version compiles) for every NAME of the line' % where)
                names = [x[:-1] for x in names]
                sc.fnopt.add(where)
            sc.order.append(('fn', k, names, where))
        else:
            raise ScriptError('%s: unknown statement %r' % (where, k))
    return sc


def source_names(cc_bin, src_dir):
    """{source name: address symbol} from c166cc --binds (the `430069: 0x...` comments of the definitions)."""
    import subprocess
    p = subprocess.run([cc_bin, '--binds', src_dir], capture_output=True, text=True)
    if p.returncode:
        raise ScriptError('c166cc --binds failed: %s' % p.stderr.strip())
    out = {}
    for l in p.stdout.splitlines():
        n, s = l.split()
        out[n] = s
    return out


_V37_DATA = []

def _v37_data(a69, name, errors):
    """430037 stock address of a flash table that 430069 has at a69 (the `data` map of link/v37-addrs.json)."""
    import json
    if not _V37_DATA:
        with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'link', 'v37-addrs.json')) as f:
            _V37_DATA.append(json.load(f)['data'])
    v = _V37_DATA[0].get('%X' % (a69 + 0x80000 if 0x50000 <= a69 < 0x80000 else a69))
    if v is None:
        errors.append('%s: no 430037 counterpart in the data map of link/v37-addrs.json' % name)
        return None
    v = int(v, 16)
    return v - 0x80000 if v >= 0x80000 else v


def merge_spans(spans):
    """[(start, end)] -> the same ranges with touching or overlapping ones joined, sorted: a carved object that a jump
    table and the program-area C table right after it cover together lies inside one merged span (superseded)"""
    out = []
    for a, b in sorted(spans):
        if out and a <= out[-1][1]:
            out[-1] = (out[-1][0], max(out[-1][1], b))
        else:
            out.append((a, b))
    return out

def build(sc, S, recs, names, ver=430069):
    """Object list (the `doc` the linker places) from the script, the compiled sources S and the data records (if any).
    Missing data sources are skipped so a source-only link works without src/ms43/data.  Raises ScriptError on a
    compiled function that is unplaced, placed twice or unknown."""
    sym = lambda n: names.get(n, n)
    # a line of functions one version compiles places nothing where its first function is not compiled
    sc.order = [st for st in sc.order if not (st[0] == 'fn' and st[-1] in sc.fnopt and sym(st[2][0]) not in S)]
    # an object of a data/assembly source is named as it is defined there; a C declaration with an address
    # comment (an extern prototype) binds the same name to its address symbol, which the source does not use
    dsym = lambda n, lst: n if n in lst else sym(n)
    errors = []
    # ---- compiled functions: stock span of each (the identity the compiler emits numbers for)
    def span(s):
        return (s.off, s.off + s.n)
    listed = OrderedDict()
    for st in sc.order:
        if st[0] == 'fn':
            for n in st[2]:
                a = sym(n)
                if a in listed:
                    errors.append('%s: %s placed twice' % (st[-1], n))
                listed[a] = st
    fspans = sorted((span(S[a]) + (a,)) for a in listed if a in S and S[a].n > 0)
    # a line of compiled functions that are contiguous in the stock image (each starts where the one before it ends)
    # covers their union too: a carved object holding several of them (a function and the entry points that follow it)
    # is superseded by the line as a whole
    lspans = []
    for st in sc.order:
        if st[0] == 'fn' and len(st[2]) > 1:
            sp = [span(S[sym(n)]) for n in st[2] if sym(n) in S and S[sym(n)].n > 0]
            if len(sp) == len(st[2]) and all(sp[i][1] == sp[i + 1][0] for i in range(len(sp) - 1)):
                lspans.append((sp[0][0], sp[-1][1]))
    # ---- data sources in source order; a data object inside a placed function is superseded by it
    ds_files = OrderedDict()
    superseded = []
    import bisect
    fstarts = [x[0] for x in fspans]
    def inside(a, b):
        i = bisect.bisect_right(fstarts, a) - 1
        hit = []
        for j in range(max(i, 0), len(fspans)):
            x = fspans[j]
            if x[0] >= b:
                break
            if x[0] < b and a < x[1]:
                hit.append(x)
        return hit
    # ---- tables defined in program-area C (c166cc --cdata, objects `pc_<430069 address>`): their stock place is that address
    # (430037: through the data map of link/v37-addrs.json); the local data objects they cover are superseded
    pc_spans = []
    for n, r in recs.items():
        if getattr(r, 'prog', False):
            a69 = int(n.split('_', 1)[1], 16)
            r.legacy = a69 if ver == 430069 else _v37_data(a69, n, errors)
            if r.legacy is not None:
                pc_spans.append((r.legacy, r.legacy + r.size))
    # jump tables placed by `jumptables` lines (compiled switch tables, `.swtab` blocks of hand-written assembly): a local
    # data object inside one (the carved table at the same place) is superseded by it.  Compiled switch tables carry
    # symbolic names and follow the preceding C table (or jump table) directly in link order.
    jt_cur = None
    for st in sc.order:
        if st[0] == 'ds':
            r_ = recs.get(st[2])
            if r_ is not None and getattr(r_, 'prog', False) and r_.legacy is not None:
                jt_cur = r_.legacy + r_.size
            else:
                jt_cur = None
        elif st[0] == 'jt':
            for n in st[1]:
                s_ = S.get(sym(n))
                if s_ is not None and s_.tables:
                    ext = OrderedDict()
                    for tname, idx, lab in s_.tables:
                        ext[tname] = max(ext.get(tname, 0), idx + 1)
                    for tname, k in ext.items():
                        m_ = re.fullmatch(r'swtab_([0-9A-F]{5})', tname) if isinstance(tname, str) else None
                        toff = int(m_.group(1), 16) if m_ else jt_cur
                        if toff is not None:
                            pc_spans.append((toff, toff + 2 * k))
                            jt_cur = toff + 2 * k
        else:
            jt_cur = None
    pc_spans = merge_spans(pc_spans)
    reserved = {st[1] for st in sc.order if st[0] == 'reserve'}
    data = any(not getattr(r, 'boot', False) for r in recs.values())
    for n, r in recs.items():
        if n in reserved:                         # a local data object that fills a reserved area
            continue
        if getattr(r, 'boot', False):
            ds_files.setdefault(os.path.basename(r.file), []).append(n)
            continue
        if any(a <= r.legacy and r.legacy + r.size <= b for a, b in pc_spans):
            superseded.append(n)
            continue
        # a carved data object whose tail is a jump table placed by a `jumptables` line (the carver glued the table to the
        # bytes before it) keeps only its head: the table words come from the owner's labels
        tail = [(a, b) for a, b in pc_spans if r.legacy < a < r.legacy + r.size <= b]
        if tail and r.kind == 'data' and not getattr(r, 'prog', False):
            k = tail[0][0] - r.legacy
            if all(x.off < k for x in r.relocs0) and all(v < k for v in r.labels.values()):
                r.size, r.buf0 = k, bytes(r.buf0[:k])
        hit = inside(r.legacy, r.legacy + r.size)
        if hit:
            if any(x[0] <= r.legacy and r.legacy + r.size <= x[1] for x in hit) or \
               any(a == r.legacy and r.legacy + r.size <= b for a, b in lspans):
                superseded.append(n)
                continue
            errors.append('data object %s overlaps compiled function(s) %s' % (n, ', '.join(x[2] for x in hit)))
            continue
        ds_files.setdefault(os.path.basename(r.file), []).append(n)
    ds_pos = {f: 0 for f in ds_files}
    # ---- jump tables of each compiled function, in emission order
    def tables_of(s):
        by = OrderedDict()
        for tname, idx, lab in s.tables:
            by.setdefault(tname, {})[idx] = lab
        out = []
        for tname, d in by.items():
            n = max(d) + 1
            if len(d) != n:
                errors.append('jump table of %s has holes' % s.name)
                continue
            out.append((tname, [d[i] for i in range(n)]))
        return out
    # ---- pre-layout of the first section (the boot sector): addresses of its objects from the order and their sizes
    pre = {}
    pos = dict(ds_pos)
    cur, nsec = 0, 0
    for st in sc.order:
        kind, where = st[0], st[-1]
        if kind == 'section':
            nsec += 1
            if nsec > 1:
                break
            cur = st[2]; continue
        if nsec == 0:
            continue
        if kind == 'org':
            if cur > st[1]:
                errors.append('%s: org 0x%05X: the objects before it already reach 0x%05X' % (where, st[1], cur))
            cur = st[1]
        elif kind == 'align':
            cur += (-cur) % st[1]
        elif kind == 'reserve':
            pre[st[1]] = cur; cur += st[2]
        elif kind == 'ds':
            f = st[1]
            lst = ds_files.get(f, [])
            if st[2].endswith('?') and st[2][:-1] not in lst:
                continue                          # an object this version does not define
            last = dsym(st[2].rstrip('?'), lst)
            if last not in lst[pos.get(f, 0):]:
                continue                          # reported by the walk below
            j = lst.index(last, pos[f]) + 1
            for n in lst[pos[f]:j]:
                r = recs[n]
                if getattr(r, 'boot', False):
                    doc69 = getattr(r, 'doc69', None)
                    if ver == 430069 and doc69 is not None and doc69 != cur:
                        errors.append('%s: %s is laid out at 0x%05X, its `430069:` comment says 0x%05X' % (where, n, cur, doc69))
                    pre[n] = cur
                elif r.legacy != cur:
                    errors.append('%s: data object %s (0x%05X) in the pre-laid-out section at 0x%05X' % (where, n, r.legacy, cur))
                cur += r.size
            pos[f] = j
        elif kind == 'fn':
            cd = ds_files.get(os.path.basename(st[1])) if sc.fnrun.get(where) is not None else None
            for n in st[2]:
                s_ = S.get(sym(n))
                if s_ is None and cd is not None and dsym(n, cd) in cd:
                    d, f = dsym(n, cd), os.path.basename(st[1])
                    if cd[pos[f]:pos[f] + 1] != [d]:
                        continue                  # reported by the walk below
                    r = recs[d]
                    cur += (-cur) % getattr(r.obj, 'align', 1)   # a word object is word-aligned (fill byte)
                    doc69 = getattr(r, 'doc69', None)
                    if ver == 430069 and doc69 is not None and doc69 != cur:
                        errors.append('%s: %s is laid out at 0x%05X, its `430069:` comment says 0x%05X' % (where, n, cur, doc69))
                    pre[d] = cur
                    cur += r.size
                    pos[f] += 1
                    continue
                if s_ is None or s_.n <= 0:
                    continue
                if s_.off != cur:
                    errors.append('%s: %s is bound to 0x%05X (its `430069:` comment) but laid out at 0x%05X' % (where, n, s_.off, cur))
                cur += s_.n
            if cd is not None:
                cur += cur & 1                    # a RAM image is whole words (its XOR sum is a word sum): fill byte
        elif kind == 'jt':
            errors.append('%s: jump tables in the pre-laid-out section' % where)
    for n, a in pre.items():
        if n in recs and getattr(recs[n], 'boot', False):
            recs[n].legacy = a
    # ---- walk the order
    secs = []
    nsec = 0
    for st in sc.order:
        kind, where = st[0], st[-1]
        if kind == 'section':
            nsec += 1
            secs.append({'op': 'org', 'addr': st[2], 'name': 'section ' + st[1]})
        elif kind == 'org':
            secs.append({'op': 'org', 'addr': st[1], 'name': 'org 0x%05X' % st[1]})
        elif kind == 'reserve':
            n, size, why = st[1], st[2], st[3]
            r = recs.get(n)
            if r is not None and not getattr(r, 'boot', False):
                if r.size != size or r.legacy != pre.get(n, r.legacy):
                    errors.append('%s: local object %s (0x%05X, %d bytes) does not fill reserve %s (0x%05X, %d bytes)' % (
                        where, n, r.legacy, r.size, n, pre.get(n, -1), size))
                secs.append({'op': 'obj', 'name': n, 'legacy': r.legacy, 'size': r.size, 'kind': 'ds', 'dkind': r.kind, 'cls': 'reserved_local',
                             'lang': 'ds', 'src': r.file, 'relocs': [], 'reserved': why})
            else:
                secs.append({'op': 'obj', 'name': n, 'legacy': pre.get(n, 0), 'size': size, 'kind': 'reserved', 'cls': 'reserved',
                             'lang': '', 'src': 'link/boot.ld', 'reserved': why})
        elif kind == 'align':
            secs.append({'op': 'align', 'to': st[1], 'fill': sc.fill})
        elif kind == 'ds':
            f, last = st[1], st[2]
            if f not in ds_files:
                continue  # src/ms43/data is local-only; a source-only link skips these objects
            lst, i = ds_files[f], ds_pos[f]
            if last.endswith('?') and last[:-1] not in lst:
                continue                          # an object this version does not define
            last = dsym(last.rstrip('?'), lst)
            if last not in lst[i:]:
                errors.append('%s: %s is not ahead in %s' % (where, last, f)); continue
            j = lst.index(last, i) + 1
            for n in lst[i:j]:
                r = recs[n]
                boot = getattr(r, 'boot', False)
                secs.append({'op': 'obj', 'name': n, 'legacy': r.legacy, 'size': r.size, 'kind': 'boot' if boot else 'ds', 'dkind': r.kind,
                             'cls': r.cls, 'lang': ('C' if r.file.endswith('.c') else 'asm') if boot else 'ds', 'src': r.file, 'relocs': []})
            ds_pos[f] = j
        elif kind == 'fn':
            run0 = sc.fnrun.get(where)
            cd = ds_files.get(os.path.basename(st[1])) if run0 is not None else None
            isdata = lambda m: cd is not None and sym(m) not in S and dsym(m, cd) in cd
            img = [dsym(m, cd) if isdata(m) else sym(m) for m in st[2]]
            for n in st[2]:
                if isdata(n):                     # an initialised object of the file inside the RAM image
                    f, lst, i = os.path.basename(st[1]), cd, ds_pos[os.path.basename(st[1])]
                    d = dsym(n, lst)
                    if lst[i:i + 1] != [d]:
                        errors.append('%s: %s is not the next data object of %s' % (where, n, f)); continue
                    r = recs[d]
                    if getattr(r.obj, 'align', 1) > 1:
                        secs.append({'op': 'align', 'to': r.obj.align, 'fill': sc.fill})
                    run = run0 + sum(recs[dsym(m, cd)].size if isdata(m) else S[sym(m)].n for m in st[2][:st[2].index(n)]
                                     if isdata(m) or (sym(m) in S and S[sym(m)].n > 0))
                    secs.append({'op': 'obj', 'name': d, 'legacy': r.legacy, 'size': r.size, 'kind': 'boot', 'dkind': r.kind,
                                 'cls': r.cls, 'lang': 'C', 'src': r.file, 'relocs': [], 'run': run})
                    ds_pos[f] = i + 1
                    continue
                a = sym(n)
                s = S.get(a)
                if s is None:
                    errors.append('%s: no compiled function %s' % (where, n)); continue
                if os.path.basename(s.file) != os.path.basename(st[1]):
                    errors.append('%s: %s is defined in %s, not %s' % (where, n, s.file, st[1]))
                if s.n <= 0:
                    errors.append('%s: %s has no code (%s)' % (where, n, s.err)); continue
                cls = ('list' if s.off >= 0x10000 else 'boot_list') if s.in_list else 'outside_list'
                run = sc.fnrun.get(where)
                if run is not None:                   # one RAM image: the line's functions run one after the other
                    run += sum(recs[dsym(m, cd)].size if isdata(m) else S[sym(m)].n for m in st[2][:st[2].index(n)]
                               if isdata(m) or (sym(m) in S and S[sym(m)].n > 0))
                if run is not None or getattr(s, 'run', None) is not None:
                    if getattr(s, 'run', None) != run:
                        errors.append('%s: %s is compiled for run address %s, the script says %s' % (
                            where, n, 'none' if getattr(s, 'run', None) is None else '0x%05X' % s.run, 'none' if run is None else '0x%05X' % run))
                    cls = 'ramcode'
                e = {'op': 'obj', 'name': a, 'legacy': s.off, 'size': s.n, 'kind': 'text', 'lang': s.lang, 'src': s.file,
                     'cls': cls, 'in_list': s.in_list}
                if run is not None:
                    e['run'] = run
                    if n == st[2][0]:                 # the routine: its RAM image is the whole line
                        e['image'] = img
                secs.append(e)
            if cd is not None and any(isdata(m) for m in st[2]):
                secs.append({'op': 'align', 'to': 2, 'fill': sc.fill})   # the image ends on a word boundary
        elif kind == 'jt':
            for n in st[1]:
                s = S.get(sym(n))
                if s is None or not s.tables:
                    errors.append('%s: %s has no jump tables' % (where, n)); continue
                for tname, labs in tables_of(s):
                    prev_obj = next((x for x in reversed(secs) if x.get('op') == 'obj'), None)
                    m_ = re.fullmatch(r'swtab_([0-9A-F]{5})', tname) if isinstance(tname, str) else None
                    toff = (prev_obj['legacy'] + prev_obj['size']) if prev_obj is not None else (int(m_.group(1), 16) if m_ else 0)
                    secs.append({'op': 'obj', 'name': tname, 'legacy': toff, 'size': 2 * len(labs), 'kind': 'table',
                                 'owner': s.name, 'cls': 'jumptab', 'labels': labs})
    # ---- completeness
    for f, lst in ds_files.items():
        if ds_pos[f] and ds_pos[f] < len(lst):
            errors.append('%s: %d data objects not placed (first %s): extend its `%s .. OBJECT` statement' % (f, len(lst) - ds_pos[f], lst[ds_pos[f]], f))
    # ---- stock order: within a section the objects with a stock place (compiled functions and local data
    # objects; not jump tables, whose recorded place in 430037 is not the stock one) are laid out in stock order. A data
    # object behind one that comes after it in stock is a `.ds ..` statement that does not end before a function placed
    # among its objects (the object is pushed past the function)
    prev = None
    for e in secs:
        if e['op'] == 'org':
            prev = None
        if e['op'] != 'obj' or e['kind'] not in ('text', 'ds') or e.get('run') is not None or e.get('cls') == 'ramcode':
            continue
        if prev is not None and e['legacy'] < prev['legacy'] + prev['size']:
            errors.append('%s (stock 0x%05X) is laid out after %s (stock 0x%05X-0x%05X): out of stock order; end the `.ds ..` '
                          'statement before the function placed among its objects' % (
                              e['name'], e['legacy'], prev['name'], prev['legacy'], prev['legacy'] + prev['size'] - 1))
        prev = e
    placed = set(e['name'] for e in secs if e['op'] == 'obj')
    # a compiled function counts as placed only by its own line: a carved object of the same name does not stand in for it
    placed_text = set(e['name'] for e in secs if e['op'] == 'obj' and e['kind'] == 'text')
    aliases = []
    for a, s in S.items():
        if a in placed_text or s.status != 'OK':
            continue
        hit = [x for x in fspans if x[0] <= s.off and s.off + s.n <= x[1] and x[2] != a]
        if hit:                                   # a routine nested inside a placed one (an entry point into its code)
            o = hit[0]
            aliases.append(dict(name=a, of=o[2], off=s.off - o[0], size=s.n))
            continue
        errors.append('compiled function %s (%s) is not placed: add it to the link order' % (a, s.file))
    for e in secs:
        if e['op'] == 'obj' and e['kind'] == 'table' and e['owner'] not in placed:
            errors.append('jump tables of %s placed without the function' % e['owner'])
    # ---- pins
    pins = []
    start, end = sc.flash
    for obj, at, why in sc.pins:
        obj = sym(obj)
        idx = next((i for i, e in enumerate(secs) if e.get('name') == obj), None)
        if idx is None:
            # source-only link: the pin object is a data source that is not in the tree
            if at == 'start':
                secs.insert(0, {'op': 'pin', 'name': obj, 'addr': start, 'why': why})
                pins.append(dict(name=obj, addr=start, why=why))
            # end pin without the object: the final .cal pin still fills to the end of the code area
            continue
        if at == 'start':
            if any(e['op'] == 'obj' for e in secs[:idx]):
                errors.append('pin %s start: objects are placed before it' % obj)
            secs.insert(idx, {'op': 'pin', 'name': obj, 'addr': start, 'why': why})
            pins.append(dict(name=obj, addr=start, why=why))
        else:
            tail = secs[idx:]
            if any(e['op'] != 'obj' for e in tail):
                errors.append('pin %s end: the block after it may not contain alignment' % obj)
            addr = end - sum(e['size'] for e in tail if e['op'] == 'obj')
            secs[idx:idx] = [{'op': 'pad_to_pin', 'fill': sc.fill}, {'op': 'pin', 'name': obj, 'addr': addr, 'why': why}]
            pins.append(dict(name=obj, addr=addr, why=why))
    pins.append(dict(name='.cal', addr=end, why='end of the code area (memory flash): the calibration sector starts here'))
    # ---- symbols of the ROM checks: source names allowed
    syms = [dict(name=x['name'], at=x['at'], obj=sym(x['obj']), add=x['add']) for x in sc.syms]
    kept_syms = []
    for x in syms:
        if x['obj'] not in placed:
            if data:
                errors.append('symbol %s: no placed object %s' % (x['name'], x['obj']))
            continue
        kept_syms.append(x)
    syms = kept_syms
    # check values: all of them with the local data; without it those whose objects and symbols are all placed
    have = placed | {x['name'] for x in syms}
    def complete(f):
        need = [split(f['store'])] + [n for r_ in f['ranges'] for n in r_]
        if not re.fullmatch(r'0x[0-9A-Fa-f]+|\d+', f['seed']):
            need.append(split(f['seed']))
        return all(n in have for n in need)
    split = lambda t: re.split(r'[+-]', t, 1)[0]
    fixups = [f for f in sc.fixups if data or complete(f)]
    if errors:
        raise ScriptError('link script %s:\n  ' % sc.files[0] + '\n  '.join(errors))
    for e in secs:
        if e['op'] == 'obj':
            e['data'] = [e['legacy'], e['size']]
    doc = OrderedDict()
    doc['target'] = 'code area 0x%05X-0x%05X' % (start, end - 1)
    doc['pins'] = pins
    doc['superseded'] = [dict(name=n, legacy=recs[n].legacy, size=recs[n].size, labels=recs[n].labels) for n in superseded]
    doc['aliases'] = sorted(aliases, key=lambda x: S[x['name']].off)
    doc['conflicts'] = []
    doc['sections'] = secs
    doc['syms'] = syms
    doc['fixups'] = fixups
    doc['segment'] = sc.segment
    doc['fill'] = sc.fill
    doc['names'] = dict(names)
    return doc
