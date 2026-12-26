"""Walk a stock MS43 image and list every function the control-flow walker finds.

The list is the program-area baseline the harness reports against (for example 639 functions /
127,426 B in 430069 and 603 / 120,766 B in 430037): entry points from the vector table
and from validated far-call targets, walked with calls followed, then each `sub_`
label walked for its own range. It is derived from the stock image at run time, not
stored as addresses.
"""
def functions_of(img, asm=None):
    if asm is None:
        import sys, os
        sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                        '..', 'third-party', 'therudywolf-MS4X', 'tools'))
        import c166 as asm
    prof = asm.PROFILES['ms43']
    seen, labels, xrefs, errors = asm.walk(img, asm.vectors(img, prof) + asm.far_calls(img, prof),
                                           prof, follow_calls=True)
    out = {}
    for s in sorted(t for t, n in labels.items() if n.startswith('sub_')):
        w = asm.walk(img, [s], prof)[0]
        offs = sorted(w)
        end = max(o + w[o].size for o in offs)
        out['%05X' % s] = dict(start=s, end=end, insns=len(w),
                               contiguous=all(offs[i] + w[offs[i]].size == offs[i + 1] for i in range(len(offs) - 1)),
                               has_calls=any(w[o].flow == 'call' for o in offs))
    return out
