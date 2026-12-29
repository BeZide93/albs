"""The compiler lets variables that aren't needed at the same time share a place on the stack. This tells them apart again.

    python tools/spots.py     -> build/auto/touch.json: what every function reads (before it writes it) and surely writes through its arguments
"""
import collections, json, multiprocessing, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import flow
from arm import Hard, c
from flow import leaves

W4 = {'w': 4, 'f': 4, 'd': 8, 'u8': 1, 's8': 1, 'u16': 2, 's16': 2}
s32 = lambda v: ((v & 0xFFFFFFFF) ^ 1 << 31) - (1 << 31)


def address(e, of):
    """(root, offset) for a root with a constant added; of gives what a value is set to, if that is one thing."""
    off = 0
    for _ in range(40):
        if e[0] == '+' and e[2][0] == 'c':
            off, e = off + s32(e[2][1]), e[1]
        elif e[0] == '+' and e[1][0] == 'c':
            off, e = off + s32(e[1][1]), e[2]
        elif e[0] == '-' and len(e) == 3 and e[2][0] == 'c':
            off, e = off - s32(e[2][1]), e[1]
        elif e[0] == 'w' and (v := of(e)) is not None:
            e = v
        else:
            break
    return e, s32(off)


def all_exprs(o):
    return [*flow.exprs(o), *(o[2:] if o[0] == 'copy' else ())]


def conds(b):
    return b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []


def singles(w):
    """Values that are set in one place."""
    there = collections.defaultdict(list)
    for b in w.each():
        for o in b.ops:
            if o[0] == 'set':
                for x, e in o[1]:
                    there[x].append(e)
            else:
                for x in list(o[4].values()) if o[0] == 'call' and len(o) > 4 else o[3] if o[0] == 'raw' else []:
                    there[x].append(None)
    n = (w.sig[0] & 15).bit_length()
    return {x: es[0] for x, es in there.items() if len(es) == 1 and es[0] is not None and (x[1][0] != 'in' or x[1][2][0] == 'r' and x[1][2][1] >= n)}


def nexts(b, blocks):
    return [x for y in b.term[1:] for x in (y if isinstance(y, (list, tuple)) and y and isinstance(y[0], tuple) else [y]) if isinstance(x, tuple) and x in blocks]


# ---------------------------------------------------------------- what functions do with what their arguments point to

def events(w):
    """[(block, next blocks, [('r'|'w', argument, offset) | ('c', function, {its argument: (argument, offset)}) | ('x', argument)])]"""
    one, blocks = singles(w), {b.key: b for b in w.each()}
    arg = {('w', ('in', 0, ('r', i))): i for i in range(4)}
    changed = {x for b in w.each() for o in b.ops if o[0] == 'set' for x, _ in o[1]} | {x for b in w.each() for o in b.ops if o[0] == 'call' and len(o) > 4 for x in o[4].values()}
    arg = {x: i for x, i in arg.items() if x not in changed} | {x: -1 for x in arg if x in changed}

    def root(e):
        r, off = address(e, one.get)
        return (arg[r], off) if r in arg else None

    def look(e, ev, top=False):
        if not isinstance(e, tuple) or not e:
            return
        if e[0] == 'ld':
            if (r := root(e[2])):
                ev.append(('r', r[0], r[1]) if r[0] >= 0 else ('y',))
                if W4[e[1]] == 8:
                    ev.append(('r', r[0], r[1] + 4))
                return
        elif e in arg or e[0] == 'w' and e in one and root(e):
            if not top:
                ev.append(('x', arg[e] if e in arg else root(e)[0]))
            return
        elif e[0] == '+' and root(e):
            if not top:
                ev.append(('x', root(e)[0]))
            return
        for x in e[1:]:
            look(x, ev)
    out = []
    for b in w.each():
        ev = []
        for o in b.ops:
            if o[0] == 'set':
                for x, e in o[1]:
                    look(e, ev, x in one)
            elif o[0] == 'st':
                look(o[3], ev)
                if (r := root(o[2])):
                    ev.append(('w' if W4[o[1]] >= 4 else 'v', *r))
                    if W4[o[1]] == 8:
                        ev.append(('w', r[0], r[1] + 4))
                else:
                    look(o[2], ev)
            elif o[0] == 'copy':
                for k, e in (('r', o[3]), ('w', o[2])):
                    if (r := root(e)):
                        ev += [(k, r[0], r[1] + 4 * i) for i in range(o[1])]
                    else:
                        look(e, ev)
            elif o[0] == 'call':
                look(o[1], ev)
                gone = {}
                for j, e in enumerate(o[2]):
                    if (r := root(e)):
                        gone[j] = r
                    else:
                        look(e, ev)
                if gone:
                    ev.append(('c', o[1][1] & ~1 if o[1][0] == 'c' else 0, gone, [s32(e[1]) if e[0] == 'c' else None for e in o[2]]))
            else:
                for e in all_exprs(o):
                    look(e, ev)
        for e in conds(b):
            look(e, ev)
        out.append((b.key, nexts(b, blocks), ev))
    return out


HELP = {}


def solve(a, all_, done):
    """{argument: [offsets read before they are written, or None for anything; offsets surely written; offsets that may be written]}"""
    if a in done:
        return done[a]
    done[a] = {}                                                            # it calls itself: nothing is known
    bs = all_.get(a)
    if bs is None:
        return done[a]
    reads, wild, into = collections.defaultdict(set), set(), {bs[0][0]: set()} if bs else {}
    may = collections.defaultdict(set)
    todo, ends, by = [bs[0][0]] if bs else [], [], {b[0]: b for b in bs}
    turn = 0
    while todo:
        turn += 1
        if turn > 4000:
            wild |= {0, 1, 2, 3}
            break
        k = todo.pop()
        have = set(into[k])
        for e in by[k][2]:
            if e[0] == 'y':
                wild |= {0, 1, 2, 3}
            elif e[0] == 'x':
                wild |= {e[1]} if e[1] >= 0 else {0, 1, 2, 3}
            elif e[1] == -1:
                wild |= {0, 1, 2, 3}
            elif e[0] in ('r', 'v'):
                if e[0] == 'v':
                    may[e[1]].add(e[2] & ~3)
                if (e[1], e[2] & ~3) not in have:
                    reads[e[1]].add(e[2] & ~3)
            elif e[0] == 'w':
                have.add((e[1], e[2] & ~3))
                may[e[1]].add(e[2] & ~3)
            elif e[0] == 'c':
                what, new = HELP.get(e[1]), set()
                of = {} if what else solve(e[1], all_, done) if e[1] in all_ else {}
                for j, (i, off) in e[2].items():
                    if i < 0:
                        wild |= {0, 1, 2, 3}
                        continue
                    if what in ('copy', 'set', 'clear', 'set_eabi') and j < 2:
                        n = e[3][1 if what in ('clear', 'set_eabi') else 2] if len(e[3]) > (1 if what in ('clear', 'set_eabi') else 2) else None
                        if n is None or not 0 < n < 0x400:
                            wild.add(i)
                        elif j == 0:
                            new |= {(i, (off & ~3) + 4 * q) for q in range((n + 3) // 4)}
                            may[i] |= {(off & ~3) + 4 * q for q in range((n + 3) // 4)}
                        else:
                            reads[i] |= {x for q in range((n + 3) // 4) if (i, x := (off & ~3) + 4 * q) not in have}
                        continue
                    r = of.get(j)
                    if r is None or r[0] is None or off & 3:
                        wild.add(i)
                        continue
                    reads[i] |= {off + x for x in r[0] if (i, off + x) not in have}
                    new |= {(i, off + x) for x in r[1]}
                    may[i] |= {off + x for x in r[2]}
                have |= new
        if not by[k][1]:
            ends.append(k)
            into[('end', k)] = have
        for n in by[k][1]:
            if n not in into:
                into[n] = set(have)
                todo.append(n)
            elif not into[n] <= have:
                into[n] &= have
                todo.append(n)
    sure = None
    for k in set(ends):
        sure = into[('end', k)] if sure is None else sure & into[('end', k)]
    used = {i for b in bs for e in b[2] if e[0] in 'rwvx' for i in [e[1]]} | {i for b in bs for e in b[2] if e[0] == 'c' for i, _ in e[2].values()}
    done[a] = {i: [None if i in wild else sorted(reads[i]), sorted(x for j, x in sure or () if j == i), sorted(may[i])] for i in range(4) if i in used or not used or i in wild or True}
    return done[a]


def one_function(a):
    import translate as T
    from game import the_game
    game = the_game()
    try:
        return a, events(flow.Flow(game.at[a], game, SIGS[0]))
    except (Hard, KeyError, IndexError, ValueError, RecursionError):
        return a, None


SIGS = [None]


def begin():
    import translate as T
    SIGS[0] = T.program()


# ---------------------------------------------------------------- one function's stack

TOUCH = [None]


def touch():
    if TOUCH[0] is None:
        import translate as T
        p = T.AUTO + '/touch.json'
        TOUCH[0] = {int(a, 16): {int(i): x for i, x in v.items()} for a, v in json.load(open(p)).items()} if os.path.exists(p) else {}
    return TOUCH[0]


class Union:
    def __init__(self):
        self.up = {}

    def find(self, x):
        self.up.setdefault(x, x)
        while self.up[x] != x:
            self.up[x] = self.up[self.up[x]]
            x = self.up[x]
        return x

    def join(self, a, b):
        a, b = self.find(a), self.find(b)
        if a != b:
            self.up[max(a, b)] = min(a, b)


def pruned(w):
    """Without what nobody uses."""
    while True:
        used = set()
        for b in w.each():
            for o in b.ops:
                for e in [*flow.exprs(o), *(o[2:] if o[0] == 'copy' else ())]:
                    if isinstance(e, tuple):
                        used |= set(leaves(e, ('w',)))
            for e in b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []:
                used |= set(leaves(e, ('w',)))
        n = 0
        for b in w.each():
            new = []
            for o in b.ops:
                if o[0] == 'set':
                    keep = [(v, e) for v, e in o[1] if v in used and (v != e)]
                    n += len(keep) != len(o[1])
                    if not keep:
                        continue
                    o = ('set', keep)
                new.append(o)
            b.ops[:] = new
        if not n:
            return


def split(w):
    """Gives every variable on the stack a place of its own. True if anything changed."""
    regions = [(a, b) for a, b in w.regions if a < 0]
    if not regions or not touch():
        return False
    pruned(w)
    one, blocks = singles(w), {b.key: b for b in w.each()}
    of_word = {x: r for r in regions for x in range(r[0] & ~3, r[1], 4)}
    pins = set()                                                            # regions with something nobody can follow

    def root(e):
        r, off = address(e, one.get)
        return r[1] + off if r[0] == 'buf' and r[1] < 0 else None

    def region(off):
        return of_word.get(off & ~3)

    def pin(e):
        for x in flow.walk(e):
            if x[0] == 'buf' and x[1] < 0 and region(x[1]):
                pins.add(region(x[1]))

    def expanded(e):
        """With what values are set to, where that leads to the stack."""
        for x in set(leaves(e, ('w',))):
            if (r := root(x)) is not None and region(r):
                pins.add(region(r))

    also, held, typed = [], [], []                                                    # [(where an address is stored, whose, event)], [(event, block, offset, class)]

    def points_to(name, off):
        """How big the object is that a class has a pointer to at an offset."""
        d, at = w.db.classes.get(name), 0
        if not d:
            return 0
        for b, size in d['bases']:
            if at <= off < at + size:
                return points_to(b, off - at)
            at += size
        for f in d['fields']:
            if f[0] <= off < f[0] + f[3]:
                t = f[2]
                if t[0] == 'class':
                    return points_to(t[1], off - f[0])
                return w.db.size(t[1]) if t[0] in ('ptr', 'ref') and f[0] == off and t[1][0] == 'class' else 0
        return 0

    begin = {r for b in w.each() for o in b.ops if o[0] == 'call' for r in map(root, o[2]) if r is not None and region(r)}
    fresh = set()                                                           # (place, class) of objects that a constructor makes: who writes there next writes into the same one
    for b in w.each():
        for o in b.ops:
            if o[0] == 'call' and o[2] and (r := root(o[2][0])) is not None and region(r):
                try:
                    f = w.callee(o)
                except Exception:
                    f = None
                if f and f['kind'] == 'ctor':
                    fresh.add((r, f['cls']))
    parts_of_words = set()                                                  # where only a byte or a halfword is looked at or set
    evs = {}                                                                # block -> [(key, [words read], [words written], whether it is one object)]

    def reads_in(e, key, out, top=False):
        if not isinstance(e, tuple) or not e:
            return
        if e[0] == 'ld':
            r = root(e[2])
            if r is not None and region(r):
                ws = [x for x in range(r & ~3, r + W4[e[1]], 4) if x in of_word]
                out.append((key, ws, [], len(ws) > 1))
                if W4[e[1]] < 4:
                    parts_of_words.update((key, x) for x in ws)
                return
        elif e[0] == 'buf' or e[0] in ('w', '+') and root(e) is not None:
            if not (top and root(e) is not None) and (r := region(root(e) if root(e) is not None else e[1])):
                pins.add(r)
            return
        for x in e[1:]:
            reads_in(x, key, out)
    for b in w.each():
        ev = evs[b.key] = []
        for i, o in enumerate(b.ops):
            key = (w.order.index(b.key) if b.key in w.order else 0, i)
            if o[0] == 'set':
                for x, e in o[1]:
                    reads_in(e, key, ev, x in one)
            elif o[0] == 'st':
                r = root(o[3]) if o[1] == 'w' else None
                if r is not None:                                           # its address goes into another object
                    if region(r):
                        r2 = root(o[2])
                        if r2 is not None and region(r2):
                            held.append((r2, r, key + ('at',)))
                        else:
                            pins.add(region(r))
                else:
                    reads_in(o[3], key, ev)
                r = root(o[2])
                if r is not None and region(r):
                    ws = [x for x in range(r & ~3, r + W4[o[1]], 4) if x in of_word]
                    ev.append((key + ('to',), ws if W4[o[1]] < 4 else [], ws, len(ws) > 1))
                    if W4[o[1]] < 4:
                        parts_of_words.update((key + ('to',), x) for x in ws)
                else:
                    reads_in(o[2], key, ev)
            elif o[0] == 'copy':
                for e, k in ((o[3], 'from'), (o[2], 'to')):
                    r = root(e)
                    if r is not None and region(r):
                        ws = [x for x in range(r, r + 4 * o[1], 4) if x in of_word]
                        ev.append((key + (k,), ws if k == 'from' else [], ws if k == 'to' else [], True))
                    else:
                        reads_in(e, key, ev)
            elif o[0] == 'call':
                reads_in(o[1], key, ev)
                t = w.open(o[1]) if hasattr(w, 'value') else o[1]
                a = t[1] & ~1 if t[0] == 'c' else 0
                what, did = w.game.helpers.get(a), touch().get(a, {})
                try:
                    f = w.callee(o)
                except Exception:
                    f = None
                types = [t for _, t in w.wants(o, f)] if f else []
                after, same = [], {}
                for j, e in enumerate(o[2]):
                    r = root(e)
                    if r is None or not region(r):
                        reads_in(e, key, ev)
                        continue
                    n = None
                    if what in ('copy', 'set', 'clear', 'set_eabi') and j < 2:
                        k = 1 if what in ('clear', 'set_eabi') else 2
                        v = one.get(o[2][k], o[2][k]) if len(o[2]) > k else None
                        n = s32(v[1]) if v and v[0] == 'c' else None
                        if n is None or not 0 < n < 0x1000:
                            pins.add(region(r))
                            continue
                        ws = [x for x in range(r & ~3, r + n, 4) if x in of_word]
                        (after if j == 0 else ev).append((key + (j,), ws if j else [], [] if j else ws, True))
                        continue
                    t = types[j] if j < len(types) else None
                    size = w.db.size(t[1]) if t and t[0] in ('ptr', 'ref') and t[1][0] in ('class', 'array') else 0
                    d = did.get(j) if j < 4 and (j < (w.sigs.get(a, [15])[0] & 15).bit_length()) else None
                    if size:
                        end = min([x for x in begin if r < x < r + size and not (t[1][0] == 'class' and w.contains(t[1][1], x - r))], default=r + size)      # another thing begins there
                        if end < r + size and (d is None or d[0] is None or any(end - r <= x < size for x in (*d[0], *d[1], *d[2]))):
                            end = r + size                                  # ...at another time, for this one goes on
                        ws = set(range(r, end, 4))
                        if t[1][0] == 'class':
                            typed.append((key + (j,), b.key, r, size, t[1][1]))
                    elif d and d[0] is not None and (d[0] or d[1] or d[2]):
                        ws = {r + x for x in (*d[0], *d[1], *d[2])}
                        ws = set(range(min(ws), max(ws) + 4, 4))
                    else:
                        pins.add(region(r))
                        continue
                    if d and d[0] is not None:
                        ws |= {r + x for x in (*d[0], *d[1], *d[2])}
                    if any(x not in of_word for x in ws):
                        ws = {x for x in ws if x in of_word}
                    looks = d is None or d[0] is None or any(r + x in ws for x in (*d[0], *(x for x in d[2] if x not in d[1])))      # what it may set, or may not, is looked at
                    new = bool(f and f['kind'] == 'ctor' and not j and size and types[0][1] == ('class', f['cls']))      # a new object: what was there before is something else's
                    looks = (looks or bool(size) and (r, t[1][1]) in fresh) and not new
                    if looks:
                        ev.append((key + (j,), sorted(ws), [], True))
                    wr = sorted(x for x in ws if x - r in d[1] or x - r in d[2]) if looks and d and d[0] is not None else sorted(ws)
                    if r in same:                                           # a = a + b
                        also.append(((key + (j,), r & ~3), (same[r], r & ~3)))
                    same[r] = key + (j,)
                    if wr:
                        after.append((key + (j,), [], wr, True))            # it reads all before it writes any
                ev += after
            else:
                for e in all_exprs(o):
                    pin(e)
                    expanded(e)
        for e in conds(b):
            reads_in(e, (w.order.index(b.key) if b.key in w.order else 0, len(b.ops)), ev)
        if b.term[0] == 'switch' and isinstance(b.term[1], tuple):
            reads_in(b.term[1], (w.order.index(b.key) if b.key in w.order else 0, len(b.ops) + 1), ev)
    # What an object points to is looked at where that object is.
    for r2, r, at in held:
        size = max((points_to(name, r2 - lo) for _, _, lo, n, name in typed if lo <= r2 < lo + n), default=0)
        ws = [x for x in range(r, r + size, 4) if x in of_word]
        if not size or len(ws) * 4 < size:
            pins.add(region(r))
            continue
        for key, k, lo, n, name in typed:
            if lo <= r2 < lo + n and points_to(name, r2 - lo):
                i = next(i for i, e in enumerate(evs[k]) if e[0] == key)
                evs[k].insert(i, (key + ('to', r), ws, ws, True))
                also.append(((key + ('to', r), ws[0]), (at, ws[0])))
    # Which value of a word reaches where.
    u, into = Union(), {k: {} for k in blocks}
    todo = list(reversed(list(blocks)))
    out = {}

    def run(k, join):
        have = {x: set(d) for x, d in into[k].items()}
        for key, rs, ws, whole in evs[k]:
            for x in rs:
                if join:
                    for d in have.get(x, ()):
                        u.join((key, x), d)
            for x in ws:
                have[x] = {(key, x)}
            if join and whole and (rs or ws):
                first = min([*rs, *ws])
                for x in {*rs, *ws}:
                    u.join((key, x), (key, first))
        return have
    for turn in range(200):
        more = False
        for k in blocks:
            have = run(k, False)
            for n in nexts(blocks[k], blocks):
                for x, d in have.items():
                    if not d <= into[n].setdefault(x, set()):
                        into[n][x] |= d
                        more = True
        if not more:
            break
    else:
        return False
    for k in blocks:
        run(k, True)
    nodes = {}                                                              # (event, word): it exists
    used = set()
    for k in blocks:
        for key, rs, ws, whole in evs[k]:
            for x in {*rs, *ws}:
                nodes[key, x] = None
            if rs or whole:
                used |= {(key, x) for x in {*rs, *ws}}
    for a, b in also:
        nodes[b] = None
        used.add(b)
        u.join(a, b)
    for r in pins:
        ns = [n for n in nodes if of_word[n[1]] == r]
        for n in ns[1:]:
            u.join(ns[0], n)
    # What is only written belongs to the object that is written next to it.
    parts = collections.defaultdict(list)
    for n in nodes:
        parts[u.find(n)].append(n)
    spans, by_block = {r: (min(n[1] for n in ns), max(n[1] for n in ns)) for r, ns in parts.items()}, collections.defaultdict(list)
    for m in nodes:
        by_block[m[0][0]].append(m)
    for r in list(parts):
        if any(n in used for n in parts[r]):
            continue
        at = parts[r][0]
        me = u.find(at)
        near = min(((abs(m[0][1] - at[0][1]), m) for m in by_block[at[0][0]] if (k := u.find(m)) != me and spans[k][0] <= at[1] <= spans[k][1]), default=None)
        if near:
            a, b = spans.pop(u.find(near[1])), spans.pop(me)
            u.join(near[1], at)
            spans[u.find(at)] = min(a[0], b[0]), max(a[1], b[1])
    parts = collections.defaultdict(list)
    for n in nodes:
        parts[u.find(n)].append(n)
    objects = []
    for r, ns in parts.items():
        lo, hi = min(n[1] for n in ns), max(n[1] for n in ns) + 4
        pinned = [q for q in pins if any(of_word[n[1]] == q for n in ns)]
        for q in pinned:
            lo, hi = min(lo, q[0]), max(hi, q[1])
        alone = hi - lo == 4 and not pinned and not any(n in parts_of_words for n in ns) and not any(len(n[0]) > 2 and (n[0][2] != 'to' or len(n[0]) > 3) for n in ns)
        objects.append([min(n[0][:2] for n in ns), lo, hi, r, alone])
    objects.sort(key=lambda x: (x[4], x[0], x[1]))
    if not any(x[4] for x in objects) and sorted((lo, hi) for _, lo, hi, _, _ in objects) == sorted(regions):
        return False
    crowded = any(x[1] < y[2] and y[1] < x[2] for i, x in enumerate(objects) for y in objects[i + 1:])
    across = any(of_word[lo] != of_word.get(hi - 4) for _, lo, hi, _, _ in objects)
    if not crowded and not across:                                          # nothing shares a place
        return False
    placed, to = [], {}
    for first, lo, hi, r, alone in objects:
        if alone:
            to[r] = ('k', lo, first)
            continue
        shift = 0
        while any(lo - shift < b and a < hi - shift for a, b in placed):
            shift += 0x1000
        placed.append((lo - shift, hi - shift))
        to[r] = ('b', lo - shift, shift)
    names = {}

    def moved(key, off):
        """The new expression for an address."""
        t = to[u.find((key, off & ~3))]
        if t[0] == 'k':
            return None
        lo = t[1]
        return flow.plus(('buf', lo), off - t[2] - lo)

    def value(r):
        t = to[r]
        return ('w', ((w.order[t[2][0]], t[2][1], ('k', t[1]))))

    def back(e, key, top=False):
        """An expression with the new places."""
        if not isinstance(e, tuple) or not e or e[0] in ('c', 'dc', 'k'):
            return e
        if e[0] == 'ld':
            r = root(e[2])
            if r is not None and region(r):
                p = moved(key, r)
                if p is None:
                    v = value(u.find((key, r & ~3)))
                    if e[1] in ('w', 'f'):
                        return v if e[1] == 'w' else ('flt', v)
                    raise Hard('part of a word')
                return ('ld', e[1], p)
        elif e[0] == 'buf' or e[0] in ('w', '+') and root(e) is not None:
            r = root(e)
            q = region(r) if r is not None else None
            if not q or top:
                return e
            hit = next((n for n in nodes if of_word[n[1]] == q), None)      # a region that stays whole
            t = to[u.find(hit)] if hit else None
            if t and t[0] == 'k':
                raise Hard('the address of a value')
            return flow.plus(('buf', t[1]), r - t[2] - t[1]) if t else e
        return (e[0], *(back(x, key) if isinstance(x, tuple) else x for x in e[1:]))
    try:
        new = {}
        for b in w.each():
            n, at = w.order.index(b.key) if b.key in w.order else 0, []
            for i, o in enumerate(b.ops):
                key = (n, i)
                if o[0] == 'set':
                    at.append(('set', [(x, back(e, key, x in one)) for x, e in o[1]]))
                elif o[0] == 'st':
                    r, r3 = root(o[2]), root(o[3])
                    v = moved(key + ('at',), r3) if o[1] == 'w' and r3 is not None and (key + ('at',), r3 & ~3) in nodes else back(o[3], key)
                    if v is None:
                        raise Hard('the address of a value')
                    if r is not None and region(r):
                        p = moved(key + ('to',), r)
                        if p is None:
                            if o[1] not in ('w', 'f'):
                                return False
                            at.append(('set', [(value(u.find((key + ('to',), r & ~3))), v if o[1] == 'w' else flow.fold(('bits', v)))]))
                            continue
                        at.append(('st', o[1], p, v))
                    else:
                        at.append(('st', o[1], back(o[2], key), v))
                elif o[0] == 'copy':
                    s = [moved(key + (k,), root(e)) if root(e) is not None and region(root(e)) else back(e, key) for e, k in ((o[2], 'to'), (o[3], 'from'))]
                    at.append(('copy', o[1], *s))
                elif o[0] == 'call':
                    args = []
                    for j, e in enumerate(o[2]):
                        r = root(e)
                        if r is not None and region(r):
                            args.append(moved(key + (j,), r) if (key + (j,), r & ~3) in nodes else back(e, key))
                        else:
                            args.append(back(e, key))
                    at.append(('call', back(o[1], key), args, *o[3:]))
                else:
                    at.append(flow.mapped(o, lambda e: back(e, key)))
            cond = [back(e, (n, len(b.ops))) for e in conds(b)]
            term = ('switch', back(b.term[1], (n, len(b.ops) + 1)), *b.term[2:]) if b.term[0] == 'switch' and isinstance(b.term[1], tuple) else b.term
            new[b.key] = at, cond if isinstance(b.cond, list) else cond[0] if b.cond else b.cond, term
    except (Hard, KeyError):
        return False
    left = set()                                                            # what is only handed on: nobody here reads or writes it

    def mentions(e):
        if isinstance(e, (tuple, list)):
            if len(e) == 2 and e[0] == 'buf' and isinstance(e[1], int):
                if e[1] < 0 and not any(a <= e[1] < b for a, b in placed):
                    left.add(region(e[1]))
            else:
                for x in e:
                    mentions(x)
    for at, cond, term in new.values():
        mentions((at, cond, term))
    left.discard(None)
    if any(a < y and x < b for a, b in left for x, y in placed):
        return False
    spans = sorted([*placed, *left])

    def nearer(e):
        """What lies in the next one is said from there."""
        if isinstance(e, list):
            return [nearer(x) for x in e]
        if not isinstance(e, tuple):
            return e
        if len(e) == 3 and e[0] == '+' and isinstance(e[1], tuple) and e[1][0] == 'buf' and e[1][1] < 0 and isinstance(e[2], tuple) and e[2][0] == 'c':
            at = e[1][1] + ((e[2][1] ^ 1 << 31) - (1 << 31))
            own, to_ = (next(((a, b) for a, b in spans if a <= x < b), None) for x in (e[1][1], at))
            if own and to_ and own != to_:
                return flow.plus(('buf', to_[0]), at - to_[0])
        return tuple(nearer(x) for x in e)
    if left:
        new = {k: nearer(x) for k, x in new.items()}
    for b in w.each():
        b.ops, b.cond, b.term = new[b.key]
    w.regions = sorted([*placed, *left]) + [r for r in w.regions if r[0] >= 0]
    starts = {r[0] for r in regions}                                        # so that names given to a place find it
    for first, lo, hi, r, alone in objects:
        if lo in starts:
            w.was[value(r) if alone else ('buf', to[r][1])] = ('buf', lo)
    return True


if __name__ == '__main__':
    import translate as T
    from game import the_game
    game = the_game()
    HELP.update({a & ~1: what for a, what in game.helpers.items()})
    with multiprocessing.Pool(12, begin) as p:
        got = dict(p.imap_unordered(one_function, [a for a, f in game.at.items() if not f.thumb], 64))
    sys.setrecursionlimit(20000)
    all_, done = {a: e for a, e in got.items() if e is not None}, {}
    for a in all_:
        solve(a, all_, done)
    json.dump({f'{a:08X}': v for a, v in done.items() if v}, open(T.AUTO + '/touch.json', 'w'))
    known = [x for v in done.values() for x in v.values()]
    print(len(all_), 'functions,', sum(x[0] is not None for x in known), 'of', len(known), 'arguments followed')
