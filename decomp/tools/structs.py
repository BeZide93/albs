"""The objects without a table of virtual functions: what lies in them and who has a pointer to one -> build/hints.json.

  structs.py            after infer.py, which finds out where pointers to classes go
  structs.py ADDRESS    what a function says about its pointers

Every value that is used as an address belongs to a group. Values that are copied into each other, given to the same parameter,
returned or kept in the same place are one group, unless what is done with them doesn't fit together. What a group's functions
read and write at which offset makes up its struct, called S_ and the first function that takes one.
"""
import collections
import concurrent.futures as cf
import functools
import json
import math
import os
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import classes  # noqa: E402
import flow  # noqa: E402
import infer  # noqa: E402
from arm import Hard  # noqa: E402
from draft import SIZE, Draft, database, linear, s32  # noqa: E402
from game import BSS_END, CONFIG, RODATA, the_game  # noqa: E402

FAR = 0x20000                                                               # no object is larger
GENERIC = 2                                                                 # a parameter says something about its pointer from so many offsets on
W = {'w': ('int', 4, True, 's32'), 'f': ('float', 4), 'd': ('float', 8), 'u8': ('int', 1, False, 'u8'), 's8': ('int', 1, True, 's8'), 'u16': ('int', 2, False, 'u16'), 's16': ('int', 2, True, 's16')}
VECTOR = ('class', 'sead::Vector3f')
ARRAYS = {int(v, 16) for k, v in CONFIG.items() if k.startswith('vec_')}                # what makes or unmakes all objects of an array


def made(n):
    return n.startswith('S_')


def collect(w):
    """What one function says: ('eq', node, node), ('acc', node, offset, size, stride), ('part', node, offset, node), ('step', node, n), ('text', node)."""
    out, f, db, numbers = [], w.f.addr, w.db, {}

    def declared_in(c, off):
        """The class of a line that a field belongs to."""
        for x in reversed([c, *db.bases(c)]):
            if off < db.classes[x]['size']:
                return x
        return c

    def node(e, n=0):
        """The group a value belongs to; None: not an address."""
        e = w.open(e)
        if n > 12:
            return None
        t = w.typ(e) if e[0] in ('w', 'ld', 'c', 'buf') else None
        if t and t[0] == 'ptr':
            if t[1][0] == 'class' and not made(t[1][1]) and t[1][1] in db.classes:
                return ('cls', t[1][1])
            if t[1][3:] == ('char',):
                return ('text',)
        if e[0] == 'w':
            if w.etype(e) in 'fd':
                return None
            v = w.value.get(e)
            if v is not None and v[0] == 'call':
                return result(v[1])
            if v is not None:
                return node(v, n + 1)
            if e[1][0] == 'in' and not w.defs.get(e):
                r = e[1][2]
                return ('param', f, r[1] if r[0] == 'r' else 4 + r[1] // 4) if r[0] in 'rk' and r[1] >= 0 else None
            if number(e):
                return None
            return ('local', f, zlib.crc32(repr(e[1]).encode()))
        if e[0] == 'ld' and e[1] == 'w':
            if t and t[0] == 'float' or known_field(e[2]):                  # not a pointer to anything new
                return None
            at = place(e[2], n + 1)
            return ('at', *at[:2]) if at and at[0] and 0 <= at[1] < FAR and not (at[2] and at[1] >= at[2]) else None if not at else ('var', at[1]) if at[0] is None else None
        if e[0] == 'c' and RODATA <= e[1] < BSS_END and not classes.is_table(w.game, e[1]):
            return ('glob', e[1])
        if e[0] == 'buf':
            return ('local', f, e[1])
        return None

    def number(v):
        """Whether a variable never holds an address: it counts, or gets only constants."""
        if v not in numbers:
            es = [dict(b.ops[i][1]).get(v) if b.ops[i][0] == 'set' else None for b, i in (w.at[p] for p in w.defs.get(v, ()))]
            numbers[v] = w.counts(v, 4) or bool(es) and all(e is not None and w.open(e)[0] == 'c' and not RODATA <= w.open(e)[1] < BSS_END for e in es)
        return numbers[v]

    def known_field(a):
        """Whether an address is in a class that has a header."""
        parts, _ = linear(w.open(a))
        return any((t := w.typ(p)) and t[0] == 'ptr' and t[1][0] == 'class' and t[1][1] not in db.made for p in parts)

    def result(o):
        t = w.open(o[1])
        if t[0] == 'c':
            return ('ret', t[1] & ~1)
        v = w.virtual(t, [w.open(a) for a in o[2]]) if t[0] == 'ld' else None
        return ('vret', db.root(v[2], v[0] // 4), v[0] // 4) if v and v[2] in db.made else None

    def place(a, n=0):
        """(node of the object, offset, stride) of an address; (None, address, stride) if it is a variable's."""
        parts, const = linear(w.open(a))
        if not parts:
            return (None, const, 0) if RODATA <= const < BSS_END else None
        ones = [p for p, k in parts.items() if k == 1]
        rest = [k for k in parts.values() if k != 1]
        known = [p for p in ones if (t := w.typ(p)) and t[0] == 'ptr']
        base = known[0] if known else ones[0] if len(ones) == 1 else None
        stride = functools.reduce(math.gcd, [abs(k) for k in rest], 0) or (1 if len(ones) > 1 else 0)
        if base is None:
            return ('glob', const, stride) and (None, const, stride) if RODATA <= const < BSS_END and not ones else None
        if RODATA <= const < BSS_END:                                       # an index into a table, not an object
            return None
        x = node(base, n + 1)
        return (x, s32(const), stride) if x and x != ('text',) else None

    def part(e):
        """(node, 0) or (node, offset) for a value that is passed on."""
        e = w.open(e)
        if e[0] in ('+', '-'):
            at = place(e)
            return at if at and at[0] and 0 <= at[1] < FAR and not (at[2] and at[1] >= at[2]) else None
        x = node(e)
        return (x, 0, 0) if x else None

    def same(e, y):
        if e[0] == 'sel':
            same(e[2], y)
            same(e[3], y)
            return
        at = part(e)
        if not at or not y:
            return
        if at[1] or at[2]:
            out.append(('part', at[0], at[1], y, at[2]))
        elif at[0] != y:
            out.append(('eq', at[0], y))

    def look(e):
        for x in flow.walk(e):
            if x[0] == 'ld':
                touch(x[2], SIZE[x[1]], x[1])

    def touch(a, size, kind):
        at = place(a)
        if at and at[0] and 0 <= at[1] < FAR:
            out.append(('acc', at[0], at[1], kind, at[2]))

    if w.cls in db.classes and db.at.get(f, {}).get('cls') == w.cls:
        out.append(('eq', ('param', f, 0), ('cls', w.cls)))
    for e in w.numbers():
        if x := node(e):
            out.append(('num', x))
    for b in w.each():
        for o in b.ops:
            for e in flow.exprs(o):
                look(w.open(e))
            if o[0] == 'st':
                touch(o[2], SIZE[o[1]], o[1])
                if o[1] == 'w':
                    at = place(o[2])
                    v = w.open(o[3])
                    if at and at[0] is None and not at[2]:
                        same(v, ('var', at[1]))
                    elif at and at[0] and at[1] >= 0 and not (at[2] and at[1] >= at[2]) and (at[0][0] != 'cls' or at[0][1] in db.made):
                        if at[1] < FAR:
                            same(v, ('at', *at[:2]))
            elif o[0] == 'copy':
                to, of = place(o[2]), place(o[3])
                ts = [w.typ(w.open(o[2])), w.typ(w.open(o[3]))]
                vec = o[1] == 3 and any(t == ('ptr', VECTOR) for t in ts)
                for at in (to, of):
                    if at and at[0] and 0 <= at[1] < FAR:
                        out.append(('part', at[0], at[1], ('cls', VECTOR[1]), at[2]) if vec else ('copy', at[0], at[1], o[1], at[2]))
                if to and of and to[0] and of[0] and o[1] == 3 and not vec:
                    out.append(('vec', to[0], to[1], of[0], of[1]))
            elif o[0] == 'set':
                for v, e in o[1]:
                    if v in w.value or w.kind(v) in 'fd':
                        continue
                    e = w.open(e)
                    x = node(v)
                    if e[0] in ('+', '-') and e[2][0] == 'c' and w.root(e[1]) == w.root(v):
                        out.append(('step', x, abs(s32(e[2][1]))))
                    elif x:
                        same(e, x)
            elif o[0] == 'call':
                ints = [x for x in o[2] if w.etype(x) not in 'fd']
                t = w.open(o[1])
                v = w.virtual(t, [w.open(x) for x in o[2]]) if t[0] == 'ld' else None
                g = w.callee(o)
                if t[0] == 'c' and t[1] & ~1 in ARRAYS:                     # any array at all: its objects are what the constructor takes
                    by, size = (w.open(x) for x in ints[1:3]) if len(ints) > 3 else (t, t)
                    at = part(ints[0])
                    if at and by[0] == size[0] == 'c' and by[1] and not at[2]:
                        out.append(('part', at[0], at[1], ('param', by[1] & ~1, 0), size[1]))
                    continue
                for i, x in enumerate(ints):
                    want = None
                    if g and (ps := ([('ptr', ('class', g['cls']))] if not g['static'] else []) + [p for _, p in g['ps']]) and i < len(ps) and not any(p[0] == 'float' for p in ps):
                        p = ps[i]
                        want = ('cls', p[1][1]) if p[0] in ('ptr', 'ref') and p[1][0] == 'class' and not made(p[1][1]) and p[1][1] in db.classes else ('text',) if p[0] == 'ptr' and p[1][3:] == ('char',) else None
                    if not want:
                        want = ('param', t[1] & ~1, i) if t[0] == 'c' else ('slot', db.root(v[2], v[0] // 4), v[0] // 4, i) if v and v[2] in db.made else None
                    if want:
                        same(w.open(x), want)
        for e in b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []:
            look(w.open(e))
        if b.term[0] == 'ret' and isinstance(b.cond, list) and b.cond and w.etype(b.cond[0]) not in 'fd' and w.sig[2] & 3 == 1:
            same(w.open(b.cond[0]), ('ret', f))
    return out


def job(addrs):
    db, game, out = database(), the_game(), []
    import translate as T
    for a in addrs:
        try:
            out.append((a, collect(Draft(game.at[a], game, T.program(), db))))
        except (Hard, RecursionError):
            pass
        except Exception as e:
            print(f'{a:08X} {type(e).__name__}: {e}')
    return out


def says(d):
    """Whether something is read or written through a group's values."""
    return d['acc'] or d['in'] or d['parts'] or d['cls']


class Groups:
    """Groups of values that point to the same kind of thing."""

    def __init__(self, db):
        self.db, self.up, self.data = db, {}, {}

    def find(self, x):
        up, r = self.up, x
        while up.get(r, r) != r:
            r = up[r]
        while up.get(x, x) != r:
            up[x], x = r, up[x]
        return r

    def of(self, x):
        """The data of a node's group. A place in an object is the same for the whole group of the object."""
        x = self.canon(x)
        if x not in self.data:
            self.up.setdefault(x, x)
            self.data[x] = {'acc': collections.defaultdict(collections.Counter), 'in': {}, 'cls': collections.Counter(), 'steps': collections.Counter(), 'who': {x}, 'parts': collections.defaultdict(list)}
            if x[0] == 'cls':
                self.data[x]['cls'][x[1]] += 1
        return self.data[x]

    def canon(self, x):
        if x[0] == 'at':
            base = self.canon(x[1])
            self.of_(base)
            if base[0] == 'cls' and (own := self.owner(base[1], x[2])) != base[1]:
                base = self.canon(('cls', own))
                self.of_(base)
            d = self.data[base]['in']
            if x[2] not in d:
                y = ('at', base, x[2])
                self.up.setdefault(y, y)
                d[x[2]] = y
            return self.find(d[x[2]])
        return self.find(x)

    def of_(self, x):
        if x not in self.data:
            self.of(x) if x[0] != 'at' else self.data.setdefault(x, {'acc': collections.defaultdict(collections.Counter), 'in': {}, 'cls': collections.Counter(), 'steps': collections.Counter(), 'who': {x}, 'parts': collections.defaultdict(list)})

    def owner(self, c, off):
        """The class of a line that has the field: each has its own."""
        for x in reversed([c, *self.db.bases(c)]):
            if off < self.db.classes[x]['size']:
                return x
        return c

    def fits(self, a, b):
        """Whether what is done with two groups fits together."""
        if a.get('num') and says(b) or b.get('num') and says(a):            # a number and a pointer
            return False
        ca, cb = set(a['cls']), set(b['cls'])
        if ca and cb or (ca | cb) & self.db.made:                    # infer.py has said where those go; nearly anything would fit into them
            return False
        for x, y in ((a, b), (b, a)):
            for c in x['cls']:
                size = self.db.classes[c]['size']
                if any(o >= size for o in y['acc']) or y['steps'] and any(s % size for s in y['steps']):
                    return False
        sa, sb = {s for s in a['steps'] if s > 4}, {s for s in b['steps'] if s > 4}
        if sa and sb and not any(x % y == 0 or y % x == 0 for x in sa for y in sb):
            return False
        for s, o in ((sa, b), (sb, a)):
            if s and o['acc'] and max(o['acc']) >= max(s):
                return False
        def floats(ks):
            """Whether a word is a float; None: it may be either."""
            f, w = ks.get('f', 0), ks.get('w', 0)
            return True if f > w else False if w > 1 and not f else None
        both = odd = 0
        small, big = sorted((a['acc'], b['acc']), key=len)
        for o, ks in small.items():
            n = max(SIZE[k] for k in ks)
            if o in big:
                both += 1
                odd += max(SIZE[k] for k in big[o]) != n or n == 4 and {floats(ks), floats(big[o])} == {True, False}
            else:
                odd += any(o < q < o + n for q in range(o + 1, o + n) if q in big) or any(q in big and max(SIZE[k] for k in big[q]) > o - q for q in range(o - 3, o))
        return odd * 5 <= both

    def union(self, x, y, strict=True):
        """Makes one group of two. False if they don't fit together."""
        self.of(x), self.of(y)
        todo, first = [(x, y)], True
        while todo:
            x, y = todo.pop()
            x, y = self.canon(x), self.canon(y)
            if x == y:
                continue
            self.of_(x), self.of_(y)
            a, b = self.data[x], self.data[y]
            if strict and not self.fits(a, b):
                if first:
                    return False
                continue
            first = False
            if (len(a['who']), a['cls'] and 1 or 0) < (len(b['who']), b['cls'] and 1 or 0) and not a['cls'] or b['cls'] and not a['cls']:
                x, y, a, b = y, x, b, a
            self.up[y] = x
            for o, c in b['acc'].items():
                a['acc'][o].update(c)
            for k in ('cls', 'steps'):
                a[k].update(b[k])
            a['who'] |= b['who']
            if n := a.get('num', 0) + b.get('num', 0):
                a['num'] = n
            for o, ps in b['parts'].items():
                a['parts'][o] += ps
            for o, z in b['in'].items():
                if o in a['in']:
                    todo.append((a['in'][o], z))
                else:
                    a['in'][o] = z
            del self.data[y]
        return True


def solve(db, said):
    g = Groups(db)
    calls, rets, vecs, joins = [], [], [], []
    for a, xs in said:
        for x in xs:
            k = x[0]
            if k == 'eq':
                p, q = x[1], x[2]
                if q[0] in ('param', 'slot') and q[1:2] != (a,):
                    calls.append((p, q))
                elif p[0] in ('ret', 'vret') or q[0] in ('ret', 'vret') and q[1] != a:
                    rets.append((p, q))
                elif ('text',) in (p, q):
                    g.of(p if q == ('text',) else q).setdefault('text', 1)
                else:
                    joins.append((p, q))
            elif k == 'acc':
                d = g.of(x[1])
                d['acc'][x[2]][x[3]] += 1
                if x[4]:
                    d['steps'][x[4]] += 1
            elif k == 'num':
                g.of(x[1])['num'] = g.of(x[1]).get('num', 0) + 1
            elif k == 'step' and x[1] and x[2]:
                g.of(x[1])['steps'][x[2]] += 1
            elif k == 'copy':
                d = g.of(x[1])
                for i in range(x[3]):
                    d['acc'][x[2] + 4 * i]['w'] += 0
                if x[4]:
                    d['steps'][x[4]] += 1
            elif k == 'part':
                g.of(x[1])['parts'][x[2]].append(x[3])
                if x[4]:
                    g.of(x[1])['steps'][x[4]] += 1
            elif k == 'vec':
                vecs.append(x[1:])
    def weight(y):
        d = g.of(y)
        return len(d['acc']) + len(d['in']) + len(d['parts']) + 50 * bool(d['cls'])
    for p, q in sorted(joins, key=lambda c: -min(weight(c[0]), weight(c[1]))):          # now that it's known what is done with each; those that say most first
        g.union(p, q)
    # The versions of a virtual function take the same.
    for a, f in db.at.items():
        if f['virtual'] and f['cls'] in db.made and f['name'][:2] in ('vf', 'sf'):
            i = next((i for i, s in enumerate(db.slots(f['cls'])) if s[0] == f['name']), None)
            if i is not None:
                r = db.root(f['cls'], i)
                for n in range(1, 8):
                    if ('param', a, n) in g.up:
                        g.union(('param', a, n), ('slot', r, i, n))
                if ('ret', a) in g.up:
                    g.union(('ret', a), ('vret', r, i))
    # Parameters that say something about their pointer: what is given to them is of that kind.
    asked = lambda p, q: q if q[0] in ('param', 'slot') else p if p[0] in ('ret', 'vret') else q
    edges = calls + rets
    for _ in range(3):
        left = []
        for p, q in sorted(edges, key=lambda c: -min(weight(c[0]), weight(c[1]))):
            target = asked(p, q)
            d = g.of(target)
            if len(d['acc']) >= GENERIC or d['acc'] and max(d['acc']) > 4 or d['cls'] or len(d['in']) > 1:
                g.union(p, q)
            else:
                left.append((p, q))
        edges = left
    # Those that don't: all callers may give the same.
    to = collections.defaultdict(list)
    for p, q in edges:
        t = asked(p, q)
        to[g.canon(t)].append(p if t is q else q)
    for t, ps in to.items():
        groups = collections.Counter(g.canon(p) for p in ps)
        big = [x for x in groups if weight(x) >= 2]
        if len(big) == 1 and groups[big[0]] * 2 >= sum(groups.values()):
            g.union(t, big[0])
    # Parts: what lies inside at an offset is what a function takes that gets its address.
    for _ in range(3):
        for x in list(g.data):
            if x not in g.data:
                continue
            for o, ps in list(g.data[x]['parts'].items()):
                first = None
                for p in ps:
                    if p == ('text',):
                        continue
                    if first is None or weight(p) > weight(first):
                        first, p = p, first
                    if p and first and x in g.data and g.canon(p) != g.canon(first):
                        g.union(p, first)
                if x not in g.data:
                    break
    return g, vecs


def layout(db, g, vecs):
    """Names and fields for the groups that have something in them."""
    for a, o, b, q in vecs:                                                 # three words copied from a vector are a vector
        for x, i, y, j in ((a, o, b, q), (b, q, a, o)):
            d = g.of(x)
            if all('f' in d['acc'].get(i + 4 * n, ()) for n in range(3)) or ('cls', VECTOR[1]) in d['parts'].get(i, ()):
                g.of(y)['parts'][j].append(('cls', VECTOR[1]))
    names, made_, sizes = {}, {}, {}

    def reach(d):
        return max([o + max(SIZE[k] for k in ks) if ks else o + 4 for o, ks in d['acc'].items()] + [o + 4 for o in d['in']] or [0])

    def kind(x):
        """The type a group's pointers have, without 'pointer to'."""
        x = g.canon(x)
        d = g.data.get(x)
        if d is None:
            return None
        if d['cls']:
            return ('class', next(iter(d['cls'])))
        if d.get('num', 0) > sum(sum(c.values()) for c in d['acc'].values()):
            return None
        if x in names:
            return ('class', names[x])
        if d.get('text') and not d['acc']:
            return ('int', 1, False, 'char')
        if set(d['acc']) == {0} and not d['in'] and not d['parts']:         # one number, or many of the same
            ks = d['acc'][0]
            k = ks.most_common(1)[0][0] if ks else 'w'
            if len({SIZE[q] for q in ks}) == 1 and all(s % SIZE[k] == 0 and s <= SIZE[k] * 4 for s in d['steps']):
                return W[k] if k != 'd' else None
        return None
    said = lambda d: (len(d['acc']) + len(d['in']) + len(d['parts']) >= 2 or d['acc'] and max(d['acc']) > 0 or any(d['parts']))
    taken = set()
    for x in sorted(g.data, key=str):
        d = g.data[x]
        if d['cls'] or not said(d):
            continue
        fs = sorted(w[1] for w in d['who'] if w[0] == 'param')
        vs = sorted(w[1] for w in d['who'] if w[0] == 'var')
        us = sorted(w[1] for w in d['who'] if w[0] == 'glob')
        rs = sorted(w[1] for w in d['who'] if w[0] == 'ret')
        slots = sorted(f'{w[1]}_{w[2]:X}' for w in d['who'] if w[0] == 'slot')
        fields = sorted(f'{w[1][1]}_{w[2]:X}' for w in d['who'] if w[0] == 'at' and w[1][0] == 'cls')
        ins = sorted(str(w) for w in d['who'] if w[0] == 'at')
        n = f'S_{fs[0]:08X}' if fs else f'S_{vs[0]:08X}' if vs else f'S_{us[0]:08X}' if us else f'S_{rs[0]:08X}' if rs else 'S_' + slots[0] if slots else 'S_' + fields[0].replace('::', '_') if fields else None
        if n is None and ins:                                               # what another struct points to: named after that
            n = '?'
        if n is None:
            continue
        while n != '?' and n in taken:
            n += '_'
        taken.add(n)
        names[x] = n
    for _ in range(6):                                                      # now those that hang on another
        for x, n in list(names.items()):
            if n != '?':
                for o, y in g.data[x]['in'].items():
                    y = g.canon(y)
                    if names.get(y) == '?':
                        m = f'{n}_{o:X}'
                        while m in taken:
                            m += '_'
                        taken.add(m)
                        names[y] = m
    names = {x: n for x, n in names.items() if n != '?'}

    def size_of(x, seen=()):
        n = names.get(x)
        if n is None or x in seen:
            return 0
        if n not in sizes:
            d = g.data[x]
            r = reach(d)
            for o, ps in d['parts'].items():
                for p in ps:
                    p = g.canon(p)
                    t = db.classes[next(iter(g.data[p]['cls']))]['size'] if p in g.data and g.data[p]['cls'] else size_of(p, (*seen, x))
                    r = max(r, o + min(t, 0x4000))
            steps = [s for s in d['steps'] if r <= s < FAR]
            r = functools.reduce(math.gcd, steps) if steps and functools.reduce(math.gcd, steps) >= r else r
            big = max([SIZE[k] for ks in d['acc'].values() for k in ks] + [4 if d['in'] or d['parts'] else 1])
            sizes[n] = max(r + min(big, 4) - 1 & -min(big, 4), 1)
        return sizes[n]
    embeds = collections.defaultdict(dict)
    for x, d in list(g.data.items()):
        own = names.get(x)
        c = next(iter(d['cls'])) if d['cls'] else None
        if not own and not c:
            continue
        whole = size_of(x) if own else db.classes[c]['size']
        # What lies inside: whole objects first, then numbers in the gaps.
        spots = {}
        for o, ps in d['parts'].items():
            best = None
            for p in ps:
                p = g.canon(p) if p != ('text',) else None
                if p is None or p == x or p not in g.data:
                    continue
                t = kind(p)
                if t and t[0] == 'class':
                    s = db.classes[t[1]]['size'] if t[1] in db.classes and not made(t[1]) else size_of(p)
                    if s and o + s <= max(whole, o + s if own else 0) and (best is None or s > best[1]):
                        best = t, s
            if best:
                spots[o] = best
        if c:
            for o, (t, s) in spots.items():
                if o:
                    embeds[c][o] = t, s
            continue
        fields, at = [], 0
        for o in sorted(set(d['acc']) | set(d['in']) | set(spots)):
            if o < at:
                continue
            ks = d['acc'].get(o)
            if o in spots and not (o == 0 and spots[0][1] >= whole and own):
                t, s = spots[o]
                later = [q for q in sorted(set(d['acc']) | set(d['in'])) if o < q < o + s]
                fields.append((o, t, s))
                at = o + s
                continue
            inner = g.canon(d['in'][o]) if o in d['in'] else None
            t = kind(inner) if inner else None
            if t:
                fields.append((o, ('ptr', t), 4))
                at = o + 4
                continue
            if not ks and o not in d['in']:
                k = 'w'
            else:
                k = ks.most_common(1)[0][0] if ks else 'w'
                if k == 'w' and ks and ks['f']:
                    k = 'f'
            if o % SIZE[k]:
                continue
            fields.append((o, W[k], SIZE[k]))
            at = o + SIZE[k]
        made_[own] = {'size': max(whole, at), 'fields': fields}
    # Nothing can lie in itself, and what lies in something has to fit there.
    def ok(n, seen=()):
        s = made_[n]
        if n in done:
            return
        done.add(n)
        for i, (o, t, z) in reversed(list(enumerate(s['fields']))):
            if t[0] != 'class':
                continue
            if t[1] in made_:
                if t[1] in seen or t[1] == n:
                    del s['fields'][i]
                    continue
                ok(t[1], (*seen, n))
                z = made_[t[1]]['size']
            a = align(t[1])
            if o % a or z != (made_[t[1]]['size'] if t[1] in made_ else db.classes[t[1]]['size']) or i + 1 < len(s['fields']) and o + z > s['fields'][i + 1][0]:
                del s['fields'][i]
            else:
                s['fields'][i] = o, t, z
        a = align(n)
        s['size'] = max([s['size']] + [o + z for o, _, z in s['fields']]) + a - 1 & -a

    @functools.lru_cache(None)
    def align(n):
        if n not in made_:
            return 4
        return max([1] + [align(t[1]) if t[0] == 'class' else z for _, t, z in made_[n]['fields']])
    done = set()
    for n in made_:
        ok(n)
    for c, x in embeds.items():
        for o, (t, z) in list(x.items()):
            if t[1] in made_ and (made_[t[1]]['size'] != z or o % align(t[1])):
                del x[o]
    return names, made_, embeds, kind


def forget(hints):
    """Takes out what an earlier run said."""
    ours = lambda t: isinstance(t, (list, tuple)) and (len(t) > 1 and t[0] == 'class' and made(t[1]) or any(ours(x) for x in t))
    for v in (v for v in hints.values() if isinstance(v, dict)):
        for a, t in list(v.items()):
            if isinstance(t, dict):
                for i in [i for i, x in t.items() if ours(x)]:
                    del t[i]
            elif ours(t):
                del v[a]


def main():
    if len(sys.argv) > 1 and sys.argv[1][0] != '-':
        for x in job([int(sys.argv[1], 16)])[0][1]:
            print(x)
        return
    hints = json.load(open(infer.OUT))
    if '--dry' not in sys.argv:
        for k in ('structs', 'embeds'):
            hints.pop(k, None)
        forget(hints)
        with open(infer.OUT, 'w') as f:
            json.dump(hints, f)
        infer.known.cache_clear()
    db = database()
    fs = [f.addr for f in the_game().functions if not f.thumb]
    says = []
    with cf.ProcessPoolExecutor(20) as ex:
        for r in ex.map(job, [fs[i::160] for i in range(160)]):
            says += r
    says.sort()
    if '--dry' in sys.argv:
        import pickle
        pickle.dump(says, open(infer.OUT.replace('hints.json', 'says.pkl'), 'wb'))
    print(len(says), 'functions,', sum(len(x) for _, x in says), 'statements', flush=True)
    g, vecs = solve(db, says)
    names, structs, embeds, kind = layout(db, g, vecs)
    n = collections.Counter()

    def tell(where, key, node, i=None):
        t = kind(node)
        if not t:
            return
        t = ('ptr', t)
        to = hints[where].setdefault(key, {}) if i is not None else hints[where]
        i = key if i is None else i
        if i not in to:
            to[i] = t
            n[where] += 1
    for x in list(g.up):
        if x[0] == 'param':
            f = db.at.get(x[1])
            if x[2] or not f or f['static']:
                tell('param', f'{x[1]:08X}', x, str(x[2]))
        elif x[0] == 'ret':
            tell('ret', f'{x[1]:08X}', x)
        elif x[0] == 'var':
            tell('var', f'{x[1]:08X}', x)
        elif x[0] == 'slot' and x[3]:
            tell('slot', f'{x[1]} {x[2]}', x, str(x[3]))
        elif x[0] == 'at' and x[1][0] == 'cls' and x[1][1] in db.made:
            tell('field', x[1][1], x, f'{x[2]:X}')
    hints['structs'] = structs
    hints['embeds'] = {c: {f'{o:X}': v for o, v in x.items()} for c, x in embeds.items()}
    with open(infer.OUT if '--dry' not in sys.argv else infer.OUT.replace('.json', '_dry.json'), 'w') as f:
        json.dump(hints, f)
    print(len(structs), 'structs with', sum(len(s['fields']) for s in structs.values()), 'fields,', sum(len(x) for x in embeds.values()), 'objects inside classes;', dict(n))


if __name__ == '__main__':
    main()
