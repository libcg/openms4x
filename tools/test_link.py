#!/usr/bin/env python3
"""Tests for the relocatable link step (tools/ms43_link.py): link from the linker script,
check the published sha256, and run the relocatability tests (padding, no-relocation control, overflow, DPP page).
Does not read a stock image."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ms43_link as L

def link_stage(S, snap):
    """read the link script and link; a script or link error is returned as text, never raised"""
    try:
        doc, pack = L.load_script(S, snap)
        return doc, pack, L.run_link(doc, pack, S), None
    except Exception as ex:                       # ScriptError, LinkError, or a bug: link-test must say FAIL
        msg = ' '.join(str(ex).split())
        return None, None, None, '%s: %s' % (type(ex).__name__, msg[:400])

def broken_script_fails(S, snap):
    """deliberate break: a copy of the link script with a line naming no object must fail the link stage"""
    import tempfile, shutil
    keep = L.SCRIPT
    with tempfile.TemporaryDirectory() as td:
        for f in os.listdir(os.path.dirname(keep)):
            if f.endswith('.ld'): shutil.copy(os.path.join(os.path.dirname(keep), f), td)
        bad = os.path.join(td, os.path.basename(keep))
        with open(bad, 'a') as fh: fh.write('\nseg6.ds .. no_such_object\n')
        L.SCRIPT = bad
        try:
            err = link_stage(S, snap)[3]
        finally:
            L.SCRIPT = keep
    return err is not None and 'no_such_object' in err

def code_offset_other_segment():
    """synthetic: `mov r4, #LABEL` at 0x5FFB6 whose label (annotated with its address) is at 0x646B2 in segment 6 resolves
    to that label and is kept in segment 6; without the address the label is taken in the line's segment (0x546B2)"""
    import ccunits
    asked = []
    def lookup(f):
        asked.append(f)
        return ('obj_%05X' % (f & ~0xFFF), f & 0xFFF)
    def one(ann):
        un = []
        l = ccunits.AnnLine('mov r4, #0x46B2', [ann])
        return L.imm_relocs([l], 0x5FFB6, [0x5FFB6], L.DEFAULT_DPP, lookup, un), un
    r, un = one(('imm_code', 0x46B2, 'step_646B2', 0, 0x646B2))
    ok = not un and len(r) == 1 and (r[0].kind, r[0].sym, r[0].addend, r[0].win) == ('seg16', 'obj_64000', 0x6B2, 6)
    r, un = one(('imm_code', 0x46B2, 'step_546B2', 0, None))
    return ok and not un and len(r) == 1 and (r[0].sym, r[0].win) == ('obj_54000', None) and asked == [0x646B2, 0x546B2]

def boot_labels_derived():
    """synthetic: ms43_v37map maps a global label inside a boot assembly object of the same name in both versions
    (boot_trap_stkov at boot_trap+4), not a label only one version defines, and keeps object and alias entries"""
    import ms43_v37map as VM
    a = {'objects': {'boot_trap': {'legacy': 0x3054, 'size': 16}, 'f_62FAE': {'legacy': 0x62FAE, 'size': 200}},
         'aliases': [{'name': 'f_63018', 'of': 'f_62FAE', 'off': 0x6A}],
         'labels': {'boot_trap': {'boot_trap_stkov': 4, 'only69': 8}}}
    b = {'objects': {'boot_trap': {'legacy': 0x3054, 'size': 16}, 'f_62FAE': {'legacy': 0x58000, 'size': 200}},
         'labels': {'boot_trap': {'boot_trap_stkov': 4}}}
    return VM.derived_code(a, b) == {'3054': '3054', '3058': '3058', '62FAE': '58000', '63018': '5806A'}

def main():
    snap = L.make_snapshot(); L.toolchain(snap)
    S = L.compile_sources(snap)
    doc, pack, res, err = link_stage(S, snap)
    if err:
        print('[FAIL] link from %s: %s' % (os.path.relpath(L.SCRIPT, L.ROOT), err))
        print('1 failure(s)')
        return 1
    fails = 0
    ok = broken_script_fails(S, snap)
    print('[%s] a link script error makes link-test fail (deliberate break: a line naming no object)' % ('PASS' if ok else 'FAIL'))
    fails += not ok
    st = L.verify(res, build_images=True, log=lambda *a: print(*a))
    ok = st['ok'] and st.get('exact_ok', True) and st.get('zerocal_ok', True)
    print('[%s] linked image matches the published hash (%s)' % ('PASS' if ok else 'FAIL', st.get('kind', '')))
    fails += not ok
    ug = getattr(S, 'unguarded', None) or []
    print('[%s] every compiled definition has a counterpart in SW_VERSION=%d (version-specific functions are #if-guarded)%s' % (
        'PASS' if not ug else 'FAIL', L.VER, '' if not ug else ': ' + ', '.join('%s (%s)' % (n, f) for n, f, _ in ug[:12])))
    fails += bool(ug)
    seen, twice = {}, []
    for n, sv in S.items():
        if getattr(sv, 'off', None) is not None and sv.status == 'OK':
            if sv.off in seen: twice.append('%s/%s @%05X' % (seen[sv.off], n, sv.off))
            seen[sv.off] = n
    print('[%s] no two source definitions are placed at the same offset%s' % ('PASS' if not twice else 'FAIL', '' if not twice else ': ' + ', '.join(twice[:12])))
    fails += bool(twice)
    import ms43_ld as LD, ms43_dslink as DL, copy
    recs, _ = (DL.load_ds(snap) if L.data_enabled() else ({}, []))
    from collections import OrderedDict
    recs = OrderedDict(list(DL.load_boot(snap)[0].items()) + list(recs.items()))
    names = LD.source_names(os.path.join(L.ROOT, 'src', 'c166cc', 'c166cc'), os.path.join(snap, 'src', 'ms43'))
    sc = LD.parse(L.SCRIPT)
    fi = max(i for i, stt in enumerate(sc.order) if stt[0] == 'fn')
    def refused(mod, want):
        s2 = copy.deepcopy(sc); mod(s2)
        try:
            LD.build(s2, S, recs, names)
        except LD.ScriptError as ex:
            return any(w in str(ex) for w in want.split('|'))
        return False
    def drop(s2): del s2.order[fi]
    def twice_fn(s2): s2.order.append(s2.order[fi])
    def unknown(s2): s2.order.append(('fn', s2.order[fi][1], ['no_such_function'], 'test'))
    def early_org(s2):                            # boot sector: an org below the objects before it
        i = next(i for i, stt in enumerate(s2.order) if stt[0] == 'org' and stt[1] == 0x03C24)
        s2.order[i] = ('org', 0x03000, 'test')
    def boot_swap(s2):                            # boot sector: two compiled loader functions swapped
        b = [i for i, stt in enumerate(s2.order) if stt[0] == 'fn' and stt[1] in ('boot.c', 'boot_rx.c')][:2]
        s2.order[b[0]], s2.order[b[1]] = s2.order[b[1]], s2.order[b[0]]
    def boot_reserve(s2):                         # boot sector: a reserved area of another size
        i = next(i for i, stt in enumerate(s2.order) if stt[0] == 'reserve')
        s2.order[i] = s2.order[i][:2] + (s2.order[i][2] - 2,) + s2.order[i][3:]
    def split_line(s2):                           # a carved object several functions of one line replace: split the line
        i = multi[0]; st = s2.order[i]
        s2.order[i:i + 1] = [(st[0], st[1], [n], st[3]) for n in st[2]]
    multi = []
    if recs:                                      # lines whose contiguous functions together supersede one carved object
        sym = lambda n: names.get(n, n)
        for i, st in enumerate(sc.order):
            if st[0] == 'fn' and len(st[2]) > 1 and all(sym(n) in S and S[sym(n)].n > 0 for n in st[2]):
                a0, e0 = S[sym(st[2][0])].off, S[sym(st[2][0])].off + S[sym(st[2][0])].n
                if any(getattr(r, 'legacy', None) == a0 and r.size > e0 - a0 and not getattr(r, 'boot', False)
                       for r in recs.values()):
                    multi.append(i)
    def ds_dropped(s2):                           # a `.ds ..` line just before a function dropped (the next line of the
        del s2.order[dsi[0]]                      # file then lays its objects out after the function)
    dsi = []
    if recs:
        for i, st in enumerate(sc.order[:-1]):
            nx = sc.order[i + 1]
            if st[0] == 'ds' and not st[2].endswith('?') and nx[0] == 'fn' and names.get(nx[2][0], nx[2][0]) in S and \
               any(t[0] == 'ds' and t[1] == st[1] for t in sc.order[i + 1:]) and \
               not any(getattr(r, 'boot', False) for r in recs.values() if os.path.basename(r.file) == st[1]):
                dsi.append(i)
    if dsi:
        ok = refused(ds_dropped, 'out of stock order')
        print('[%s] a carved object a `.ds ..` line no longer places before a function (laid out after it) is refused' % ('PASS' if ok else 'FAIL'))
        fails += not ok
    if multi:
        ok = refused(split_line, 'overlaps compiled')
        print('[%s] a carved object holding several functions is superseded only by one line that lists them all' % ('PASS' if ok else 'FAIL'))
        fails += not ok
    for title, mod, want in (('a function left out of the link order is refused', drop, 'is not placed'),
                             ('a function placed twice is refused', twice_fn, 'placed twice'),
                             ('an unknown name in the link order is refused', unknown, 'no compiled function'),
                             ('boot sector: an org the objects before it already passed is refused', early_org, 'already reach'),
                             ('boot sector: a compiled function laid out away from its bound address is refused', boot_swap, 'is bound to'),
                             ('boot sector: a reserved area of another size is refused (430069 addresses / local data object)', boot_reserve,
                              'its `430069:` comment says|does not fill reserve')):
        if mod is boot_reserve and L.VER != 430069 and not L.data_enabled():
            continue                              # 430037 source-only: nothing fixes the size of the reserved area
        ok = refused(mod, want)
        print('[%s] %s' % ('PASS' if ok else 'FAIL', title))
        fails += not ok
    ok = boot_labels_derived()
    print('[%s] the 430037 code map derives the global labels of boot assembly objects' % ('PASS' if ok else 'FAIL'))
    fails += not ok
    ok = code_offset_other_segment()
    print('[%s] a code offset loaded in one segment for a label of another resolves to that label and stays in its segment' % ('PASS' if ok else 'FAIL'))
    fails += not ok
    m = LD.merge_spans([(0x6E816, 0x6E822), (0x6E7FE, 0x6E80A), (0x6E80A, 0x6E816), (0x6E900, 0x6E910)])
    ok = m == [(0x6E7FE, 0x6E822), (0x6E900, 0x6E910)]
    print('[%s] a carved object a jump table and the C table after it cover together is superseded (touching spans join)' % ('PASS' if ok else 'FAIL'))
    fails += not ok
    import ms43_declchk as DC
    new, known, sign = DC.check()
    print('[%s] every function has one return type across the C units (%d known exceptions)%s' % (
        'PASS' if not new else 'FAIL', len(known), '' if not new else ': ' + ', '.join(
            '%s: %s' % (n, ', '.join('%s (%s)' % x for x in l)) for n, l in new[:6])))
    fails += bool(new)
    import ms43_mapchk as MC
    bad = MC.check()
    print('[%s] no two 430069 keys of the 430037 code, bit and data maps share a target unless listed with evidence%s' % (
        'PASS' if not bad else 'FAIL', '' if not bad else ': ' + '; '.join('%s %s <- %s: %s' % (k, t, ' '.join(ks), w) for k, t, ks, w in bad[:6])))
    fails += bool(bad)
    print('relocatability:')
    for name, good, detail in L.selftest(S, doc, pack):
        fails += not good
    print('%d failure(s)' % fails)
    return 1 if fails else 0

if __name__ == '__main__':
    sys.exit(main())
