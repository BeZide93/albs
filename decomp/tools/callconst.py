"""callconst.py: parameters declared as small numbers that a caller gives a constant that doesn't fit, such as -1 for a u8. Prints what
they should be; --go changes the lines of TYPES that say it."""
import collections, glob, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import draft, names
from game import the_game
g, db = the_game(), draft.database()
FITS = {('int', 1, False): (0, 0xFF), ('int', 1, True): (-0x80, 0x7F), ('int', 2, False): (0, 0xFFFF), ('int', 2, True): (-0x8000, 0x7FFF)}
NAMES = {(1, False): 'u8', (1, True): 's8', (2, False): 'u16', (2, True): 's16'}


def places(f):
    """{register: (parameter's number, its type)}"""
    i, out = 0 if f['static'] or not f['cls'] else 1, {}
    if f['ret'][0] == 'class' and db.size(f['ret']) > 4:
        i += 1
    for k, (n, t) in enumerate(f['ps']):
        if t[0] == 'float':
            continue
        two = t[0] in ('int', 'float') and t[1] == 8
        i += i & 1 if two else 0
        out[i] = k, t
        i += 2 if two else 1
    return out


def constant(ws, i, q):
    """What a register is set to right before a call, if that is a constant."""
    for j in range(i - 1, max(-1, i - 14), -1):
        w = ws[j]
        if w >> 25 & 7 == 5 or w & 0x0FFFFFD0 == 0x012FFF10:                # a branch or call
            return None
        if w >> 26 & 3 == 0 and w >> 12 & 15 == q and w >> 21 & 15 not in (8, 9, 10, 11) or w >> 26 & 3 == 1 and w >> 20 & 1 and w >> 12 & 15 == q or \
                w >> 25 & 7 == 4 and w >> 20 & 1 and w >> q & 1:
            if w >> 28 == 14 and w >> 25 & 7 == 1 and w >> 21 & 15 in (13, 15):
                v, r = w & 0xFF, (w >> 8 & 15) * 2
                v = (v >> r | v << 32 - r) & 0xFFFFFFFF
                v = v ^ 0xFFFFFFFF if w >> 21 & 15 == 15 else v
                return v - (1 << 32) if v >> 31 else v
            return None
    return None


given = collections.defaultdict(lambda: collections.defaultdict(list))
want = {a: {q: x for q, x in places(f).items() if q < 4 and x[1][:3] in FITS and x[1][3] != 'bool'} for a, f in db.at.items() if a in g.at}
for a, f in g.at.items():
    if f.thumb:
        continue
    ws = g.words(f)
    for i, w in enumerate(ws):
        if w >> 25 & 7 == 5 and w >> 28 != 15:
            o = w & 0xFFFFFF
            t = f.addr + 4 * i + 8 + 4 * (o - ((o >> 23) << 24))
            for q in want.get(t, ()):
                if (v := constant(ws, i, q)) is not None:
                    given[t, q][v].append(a)
todo = {}
for (t, q), vs in sorted(given.items()):
    k, ty = want[t][q]
    lo, hi = FITS[ty[:3]]
    if all(lo <= v <= hi for v in vs):
        continue
    new = next((NAMES[ty[1], s] for s in (True, False) if all(FITS['int', ty[1], s][0] <= v <= FITS['int', ty[1], s][1] for v in vs)), 's32')
    f = db.at[t]
    odd = [v for v in vs if not lo <= v <= hi]
    print(f'{t:08X} {f["cls"]}::{f["name"]} parameter {k + 1} {f["ps"][k][0]}: {ty[3]} -> {new}, gets {sorted(odd)[:4]} from {sum(len(vs[v]) for v in odd)} of {sum(map(len, vs.values()))}')
    todo.setdefault(t, {})[k] = ty[3], new
print(len(todo))
if '--go' in sys.argv:
    done = 0
    for p in sorted(glob.glob(names.PLACE + '/*.txt')):
        out, changed = [], False
        for l in open(p, encoding='utf-8'):
            m = re.match(r'(func|template) (\w{8}) (.*)\((.*)\)(.*)\n$', l)
            s = re.match(r'(slot) (\S+ \w+) (.*)\((.*)\)(.*)\n$', l)
            t = int(m[2], 16) if m and re.fullmatch(r'[0-9A-F]{8}', m[2]) else None
            if t is None and s:
                t = next((a for a in todo if db.at[a]['virtual'] and db.at[a]['name'] == s[3].split()[-1].lstrip('*&') and db.at[a]['cls'] == s[2].split()[0]), None)
                m = s
            if t in todo:
                ps, deep, cur = [], 0, ''
                for ch in m[4] + ',':
                    deep += {'<': 1, '>': -1, '(': 1, ')': -1}.get(ch, 0)
                    if ch == ',' and not deep:
                        ps.append(cur)
                        cur = ''
                    else:
                        cur += ch
                for k, (old, new) in todo[t].items():
                    if k < len(ps) and re.search(rf'\b{old}\b', ps[k]):
                        ps[k], changed, done = re.sub(rf'\b{old}\b', new, ps[k], count=1), True, done + 1
                l = f'{m[1]} {m[2]} {m[3]}({",".join(ps)}){m[5]}\n'
            out.append(l)
        if changed:
            open(p, 'w', encoding='utf-8', newline='\n').writelines(out)
    print(done, 'changed')
