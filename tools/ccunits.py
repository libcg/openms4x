"""Read per-routine records from c166cc --units."""
import os, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CC = os.path.join(ROOT, 'src', 'c166cc', 'c166cc')


class AnnLine(str):
    """An output line with the linker annotations c166cc attached to it (`ANN` records; the text is unchanged).
    `.ann` holds tuples:
      ('imm_near', value, 'swtab_XXXXX', 0)               jump-table base immediate
      ('imm_code', value, label, 0, addr|None)            segment offset of a label of the file (hand-written assembly);
                                                          addr: the label's address, whose segment may differ from the line's
      ('imm_addr?', value, name, page|None, base|None)    immediate equal to the address of `&name` (candidate)
      ('farptr_page?', value, name, base|None)            immediate equal to the EXTP page of such a far object
    base is the object's address in the SW_VERSION being built."""
    def __new__(cls, text, ann=()):
        s = str.__new__(cls, text)
        s.ann = tuple(ann)
        return s


def _opt_hex(t):
    return None if t == '-' else int(t, 16)


def _ann_record(f):
    """f = ['ANN', line, kind, value, name, page|-, base|-]"""
    kind, val, name = f[2], int(f[3], 16), f[4]
    if kind == 'imm_near':
        return (kind, val, name, 0)
    if kind == 'imm_code':
        return (kind, val, name, 0, _opt_hex(f[6]) if len(f) > 6 else None)
    if kind == 'imm_addr?':
        return (kind, val, name, _opt_hex(f[5]), _opt_hex(f[6]))
    return (kind, val, name, _opt_hex(f[6]))


def _attach(unit):
    anns = unit.pop('anns')
    for i, rec in anns:
        if 0 <= i < len(unit['lines']):
            l = unit['lines'][i]
            unit['lines'][i] = AnnLine(l, getattr(l, 'ann', ()) + (rec,))


def parse_units(text):
    units, cur = [], None
    for line in text.splitlines():
        if line == 'BEGIN':
            cur = {'lines': [], 'labs': [], 'tabs': [], 'code': b'', 'err': '', 'file': '',
                   'lang': '', 'name': '', 'shown': '', 'off': 0, 'run': None, 'status': '', 'anns': []}
            continue
        if cur is None:
            continue
        if line == 'END':
            _attach(cur)
            units.append(cur)
            cur = None
            continue
        if line.startswith('|'):
            cur['lines'].append(line[1:])
        elif line.startswith('file '):
            cur['file'] = line[5:]
        elif line.startswith('lang '):
            cur['lang'] = line[5:]
        elif line.startswith('name '):
            cur['name'] = line[5:]
        elif line.startswith('shown '):
            cur['shown'] = line[6:]
        elif line.startswith('off '):
            cur['off'] = int(line[4:], 16)
        elif line.startswith('run '):
            cur['run'] = int(line[4:], 16)     # compiled for this run address (the code is copied there)
        elif line.startswith('status '):
            cur['status'] = line[7:]
        elif line.startswith('err'):
            cur['err'] = line[4:] if line.startswith('err ') else ''
        elif line.startswith('code '):
            h = line[5:].strip()
            cur['code'] = bytes.fromhex(h) if h else b''
        elif line.startswith('LAB '):
            name, pc = line[4:].split()
            cur['labs'].append((name, int(pc, 16)))
        elif line.startswith('ANN '):
            f = line.split()
            cur['anns'].append((int(f[1]), _ann_record(f)))
        elif line.startswith('TAB '):
            toff, idx, lab, word = line[4:].split()
            cur['tabs'].append((int(toff, 16), int(idx), lab, int(word, 16)))
    return units


def load_units(src_dir):
    if not os.path.isfile(CC):
        raise RuntimeError('c166cc is not built (%s)' % CC)
    p = subprocess.run([CC, '--units', src_dir], cwd=ROOT, capture_output=True, text=True)
    if p.returncode not in (0, 1):
        raise RuntimeError(p.stderr.strip() or 'c166cc --units failed')
    return parse_units(p.stdout)
