"""What is a pointer to what, over the whole program -> build/hints.json, which the made-up declarations of tools/decl.py use.

  infer.py [ROUNDS]

A function's parameter has the type that its callers pass or that it passes on itself; a field and a variable that of what is
stored in them; a result that of what is returned. Several classes: the parent they have in common. Every round knows what the
one before it found.
"""
import collections
import concurrent.futures as cf
import functools
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import flow  # noqa: E402
from arm import Hard  # noqa: E402
from game import BSS_END, CONFIG, ROOT, RODATA, the_game  # noqa: E402

OUT = os.environ.get('HINTS') or ROOT + '/build/hints.json'
ARRAYS = {int(v, 16) for k, v in CONFIG.items() if k.startswith('vec_')}                # they take anything


def targets(game, f):
    """{offset in a class's table: how many whole-number arguments fit}: the register a virtual function is called through can't hold one."""
    from classes import word
    out, code = {}, [word(game, a) for a in range(f.addr, f.addr + f.size & ~3, 4)]
    for i, w in enumerate(code):
        if w & 0x0FFFFFD0 != 0x012FFF10 or w & 15 > 3:                      # bx or blx through r0 to r3
            continue
        r = w & 15
        for x in reversed(code[max(i - 12, 0):i]):
            if x >> 25 & 7 == 5 or x & 0x0FFFFFD0 == 0x012FFF10:            # another way in or out
                break
            if x >> 12 & 15 == r and x >> 26 & 3 == 1 and x >> 20 & 1:
                if x >> 25 & 1 == 0 and x >> 21 & 15 == 12 and x >> 16 & 15 < 13:
                    n = x & 0xFFF
                    out[n] = min(out.get(n, 4), r)
                break
            if x >> 26 & 3 == 0 and x >> 12 & 15 == r and x >> 23 & 3 != 2:
                break
    return out


def evidence(w):
    """[(what, type)] from one function: what is ('param', function, i), ('ret', function), ('field', class, offset), ('var', address)."""
    out, db = [], w.db
    a0 = w.f.addr

    def good(t):
        return t and t[0] == 'ptr' and (t[1][0] == 'class' or t[1][3:] == ('char',))

    def about(e, t):
        """What an expression is, whose value turns out to be of a type."""
        e = w.open(e)
        if not good(t):
            return
        if e[0] == 'w' and e[1][0] == 'in' and e[1][2][0] == 'r' and not w.defs.get(e):
            out.append((('param', a0, e[1][2][1]), t))
        elif e[0] == 'w':
            v = w.value.get(e)
            if v is not None and v[0] == 'call' and (q := w.open(v[1][1]))[0] == 'c':
                out.append((('ret', q[1] & ~1), t))
            elif v is None:
                for p in w.defs.get(e, ()):
                    b, i = w.at[p]
                    o = b.ops[i]
                    x = dict(o[1]).get(e) if o[0] == 'set' else None
                    if x is not None and x[0] in ('ld',):
                        about(x, t)
                    elif o[0] == 'call' and (q := w.open(o[1]))[0] == 'c' and o[4].get(('r', 0)) == e:
                        out.append((('ret', q[1] & ~1), t))
        elif e[0] == 'ld' and e[1] == 'w' and t[1][0] == 'class':
            p = w.open(e[2])
            if p[0] == 'c' and RODATA <= p[1] < BSS_END:
                out.append((('var', p[1]), t))
                return
            base, off = (p[1], p[2][1]) if p[0] == '+' and p[2][0] == 'c' else (p, 0)
            q = w.typ(base)
            if q and q[0] == 'ptr' and q[1][0] == 'class' and off < db.classes.get(q[1][1], {}).get('size', 0):
                out.append((('field', q[1][1], off), t))
    def key(e):
        """What an address comes from."""
        e = w.open(e)
        if e[0] == 'w' and e[1][0] == 'in' and e[1][2][0] == 'r' and not w.defs.get(e):
            return 'param', a0, e[1][2][1]
        if e[0] == 'w' and (v := w.value.get(e)) is not None and v[0] == 'call' and (q := w.open(v[1][1]))[0] == 'c':
            return 'ret', q[1] & ~1
        if e[0] == 'ld' and e[1] == 'w':
            p = w.open(e[2])
            if p[0] == 'c' and RODATA <= p[1] < BSS_END:
                return 'var', p[1]
            base, off = (p[1], p[2][1]) if p[0] == '+' and p[2][0] == 'c' else (p, 0)
            q = w.typ(base)
            if q and q[0] == 'ptr' and q[1][0] == 'class' and off < db.classes.get(q[1][1], {}).get('size', 0):
                return 'field', q[1][1], off
        if e[0] == 'w' and len(w.defs.get(e, ())) == 1:
            b, i = w.at[w.defs[e][0]]
            o = b.ops[i]
            if o[0] == 'set' and (x := dict(o[1]).get(e)) and x[0] == 'ld':
                return key(x)
            if o[0] == 'call' and (q := w.open(o[1]))[0] == 'c' and o[4].get(('r', 0)) == e:
                return 'ret', q[1] & ~1
        return None

    # How far into its arguments it reaches: what they are is at least that big.
    from flow import walk
    from draft import SIZE

    def reach(e):
        for x in walk(e):
            if x[0] == 'ld':
                far(x[2], SIZE[x[1]])

    def far(p, size):
        p = w.open(p)
        base, off = (p[1], p[2][1]) if p[0] == '+' and p[2][0] == 'c' else (p, 0)
        if 0 <= off < 0x100000 and (k := key(base)):
            most[k] = max(most.get(k, 0), off + size)
    most = {}
    for b in w.each():
        for o in b.ops:
            if o[0] == 'st':
                far(o[2], SIZE[o[1]])
            for e in flow.exprs(o):
                reach(w.open(e))
        for e in b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []:
            reach(w.open(e))
    out += [(('reach', *k), n) for k, n in most.items()]
    out += [(('num', *k), 1) for k in {key(e) for e in w.numbers()} if k]
    through = targets(w.game, w.f)
    for b in w.each():                                                      # what is asked for its class has one that can say
        for e in [e for o in b.ops for e in flow.exprs(o)] + (b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []):
            for x in walk(w.open(e)) if isinstance(e, tuple) else ():
                if x[0] == 'cast':
                    c = w.infos[x[1][1]]
                    about(x[2], ('ptr', ('class', [c, *db.bases(c)][-1])))
    for b in w.each():
        for o in b.ops:
            if o[0] == 'call':
                t = w.open(o[1])
                f = w.callee(o)
                ints = [x for x in o[2] if w.etype(x) not in 'fd']
                if t[0] == 'c' and t[1] < BSS_END and t[1] & ~1 not in ARRAYS:
                    if (s := w.sigs.get(t[1] & ~1)) and s[2] & 3 == 3 and (got := w.got(o)):
                        out.append((('long', t[1] & ~1), ('r', 1) in got))
                    for i, x in enumerate(ints[:4]):
                        x = w.open(x)
                        if x == ('c', 0):
                            out.append((('null', 'param', t[1] & ~1, i), 1))
                        k = ('ptr', ('class', 'sead::SafeString')) if x[0] == 'str' else w.typ(x)
                        if good(k):
                            out.append((('param', t[1] & ~1, i), k))
                v = w.virtual(t, [w.open(x) for x in o[2]]) if t[0] == 'ld' else None
                if v and v[2] in db.made:
                    root = db.root(v[2], v[0] // 4)
                    got = w.got(o)
                    out.append((('sret', root, v[0] // 4), 'f' if ('s', 0) in got else 'i' if got else 'n'))
                    out.append((('sargs', root, v[0] // 4), len(ints) - (w.open(ints[-1]) == t)))
                    if v[0] in through:
                        out.append((('scap', root, v[0] // 4), through[v[0]]))
                    for i, x in enumerate(ints[1:4]):
                        x = w.open(x)
                        if x == ('c', 0):
                            out.append((('null', 'slot', root, v[0] // 4, i + 1), 1))
                        k = ('ptr', ('class', 'sead::SafeString')) if x[0] == 'str' else w.typ(x)
                        if good(k):
                            out.append((('slot', root, v[0] // 4, i + 1), k))
                if f:
                    for x, k in w.wants(o, f):
                        about(x, ('ptr', k[1]) if k[0] == 'ref' else k)
            elif o[0] == 'st' and o[1] == 'w':
                k = w.typ(o[3])
                v = w.open(o[3])
                if good(k) and v[0] != 'str':
                    about(('ld', 'w', o[2]), k)
        if b.term[0] == 'ret' and b.cond:
            k = w.typ(b.cond[0])
            if good(k) and k[1][0] == 'class':
                out.append((('ret', a0), k))
            if w.me and w.me['ret'][0] == 'ptr':
                about(b.cond[0], w.me['ret'])
    return out


@functools.lru_cache(1)
def base(_):
    from draft import database
    return database()


def job(what):
    from draft import Draft
    import translate as T
    n, addrs = what
    db, game, votes = base(n), the_game(), collections.defaultdict(collections.Counter)
    for a in addrs:
        try:
            w = Draft(game.at[a], game, T.program(), db)
            for k, t in set(evidence(w)):
                votes[k][t] += 1
        except (Hard, RecursionError):
            pass
        except Exception as e:
            print(f'{a:08X} {type(e).__name__}: {e}')
    return {k: dict(v) for k, v in votes.items()}


def join(db, ts, reach=0):
    """The type that all have in common, or None; one that is at least so big, if there is any."""
    names = [t[1][1] for t in ts if t[1][0] == 'class' and t[1][1] in db.classes]
    if not names:
        return ts[0] if ts and all(t == ts[0] for t in ts) else None
    line = [names[0], *db.bases(names[0])]
    for n in names[1:]:
        up = {n, *db.bases(n)}
        line = [x for x in line if x in up]
    if line and db.classes[line[0]]['size'] < reach:
        big = collections.Counter(next((x for x in reversed([n, *db.bases(n)]) if db.classes[x]['size'] >= reach), None) for n in names)
        big.pop(None, None)
        return ('ptr', ('class', big.most_common(1)[0][0])) if big else None
    return ('ptr', ('class', line[0])) if line else None


def main():
    rounds = int(sys.argv[1]) if len(sys.argv) > 1 else 4
    from draft import database
    fs = [f.addr for f in the_game().functions if not f.thumb]
    if os.path.exists(OUT):
        os.remove(OUT)
    database()
    for n in range(rounds):
        votes = collections.defaultdict(collections.Counter)
        known.cache_clear()
        with cf.ProcessPoolExecutor(20) as ex:
            for r in ex.map(job, [(n, fs[i::160]) for i in range(160)]):
                for k, v in r.items():
                    votes[k].update(v)
        db = database()
        family = {}                                                         # what the versions of a virtual function look at together
        for a, f in db.at.items():
            if f['virtual'] and f['cls'] in db.made and (m := re.fullmatch(r'vf([0-9A-F]+)', f['name'])):
                family[a] = db.root(f['cls'], int(m[1], 16) // 4), int(m[1], 16) // 4
        for k in [k for k in votes if (k[0] == 'param' and k[1] in family and k[2] or k[:2] == ('reach', 'param') and k[2] in family and k[3])]:
            if k[0] == 'param':
                votes[('slot', *family[k[1]], k[2])].update(votes[k])
            else:
                votes[('reach', 'slot', *family[k[2]], k[3])].update(votes[k])
        out, lost = {'param': {}, 'ret': {}, 'field': {}, 'var': {}, 'slot': {}, 'sret': {}, 'sargs': {}}, 0
        out['long'] = sorted(f'{k[1]:08X}' for k, v in votes.items() if k[0] == 'long' and v[True] >= v[False])
        for k, v in votes.items():
            if k[0] in ('reach', 'scap', 'num', 'long', 'null'):
                continue
            if (num := votes.get(('num', *k))) and (k[0] == 'param' or num[1] * 4 >= sum(v.values())):      # it's calculated with: a number
                lost += 1
                continue
            if k[0] == 'sargs':
                out['sargs'][f'{k[1]} {k[2]}'] = min([max(n for n in v if v[n] * 12 >= max(v.values())), *(n for n, x in votes.get(('scap', *k[1:]), {}).items() if x * 4 >= sum(v.values()))])
                continue
            if k[0] == 'sret':
                used = v['i'] + v['f']
                out['sret'][f'{k[1]} {k[2]}'] = 'n' if used * 8 < v['n'] or not used else 'f' if v['f'] > v['i'] else 'i'
                continue
            far = max(votes.get(('reach', *k), {0: 1}))
            ts = list(v)
            t = join(db, ts, far)
            if t is None:                                                   # one voice against many doesn't count
                top, many = v.most_common(1)[0]
                rest = [x for x in ts if v[x] * 8 >= many]
                t = join(db, rest, far) if many >= 8 else None
            if t is None:
                lost += 1
                continue
            if t == ['ptr', ['class', 'sead::SafeString']] or t == ('ptr', ('class', 'sead::SafeString')):
                if k[0] in ('param', 'slot') and ('null', *(('slot', *family[k[1]], k[2]) if k[0] == 'param' and k[1] in family else k)) not in votes:
                    t = 'ref', t[1]                                          # a text that is always there
            if k[0] == 'param':
                out['param'].setdefault(f'{k[1]:08X}', {})[str(k[2])] = t
            elif k[0] == 'slot':
                out['slot'].setdefault(f'{k[1]} {k[2]}', {})[str(k[3])] = t
            elif k[0] == 'field':
                out['field'].setdefault(k[1], {})[f'{k[2]:X}'] = t
            else:
                out[k[0]][f'{k[1]:08X}'] = t
        with open(OUT, 'w') as f:
            json.dump(out, f)
        print(f'round {n + 1}:', ', '.join(f'{sum(len(x) for x in v.values()) if k in ("param", "field", "slot") else len(v)} {k}' for k, v in out.items()), f'- {lost} without anything in common', flush=True)


@functools.lru_cache(None)
def known():
    from decl import tup
    if not os.path.exists(OUT):
        return {'param': {}, 'ret': {}, 'field': {}, 'var': {}, 'slot': {}, 'sret': {}, 'sargs': {}, 'structs': {}, 'embeds': {}}
    import names
    k = json.load(open(OUT))
    for n in names.same():                                                  # what turned out to be something else
        k.get('structs', {}).pop(n, None)
        k['field'].pop(n, None)
        k.get('embeds', {}).pop(n, None)
    k = json.loads(names.renamed(json.dumps(k)))
    return {'slot': {a: {int(i): tup(t) for i, t in v.items()} for a, v in k['slot'].items()}, 'sret': k['sret'], 'sargs': k['sargs'],
            **({'long': set(k['long'])} if 'long' in k else {}),
            'param': {a: {int(i): tup(t) for i, t in v.items()} for a, v in k['param'].items()}, 'ret': {a: tup(t) for a, t in k['ret'].items()},
            'structs': {n: {'size': s['size'], 'fields': [(o, tup(t), z) for o, t, z in s['fields']]} for n, s in k.get('structs', {}).items()},
            'embeds': {n: {int(o, 16): (tup(t), z) for o, (t, z) in v.items()} for n, v in k.get('embeds', {}).items()},
            'field': {n: {int(o, 16): tup(t) for o, t in v.items()} for n, v in k['field'].items()}, 'var': {int(a, 16): tup(t) for a, t in k['var'].items()}}


if __name__ == '__main__':
    main()
