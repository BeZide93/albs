"""What the game says about its classes itself: each has an object (its run-time type information) made at first use, and a virtual
function that compares a given one with it and with its parents'. Finds them all: build/rtti.json has which class an object is of,
what its parents are, and which functions are such comparisons.

    rtti.py            finds them
    rtti.py ADDR...    shows them

(c) The authors of A Link Between Screens. MIT license."""
import collections
import concurrent.futures as cf
import functools
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from game import CONFIG, ROOT, the_game  # noqa: E402

GUARD = int(CONFIG.get('guard_acquire', '0'), 16)
OUT = ROOT + '/build/rtti2.json'
R0, R1 = ('w', ('in', 0, ('r', 0))), ('w', ('in', 0, ('r', 1)))


def whole(w, calls=True):
    """A function that says a value in full: what names were given on the way is followed back."""
    defs = collections.defaultdict(list)
    for k in w.order:
        for o in w.blocks[k].ops:
            if o[0] == 'set':
                for v, e in o[1]:
                    defs[v].append(e)
            elif o[0] == 'call' and len(o) > 4:
                for r, v in o[4].items():
                    defs[v].append(('call', o[1], tuple(o[2]), r) if calls else v)

    def full(e, n=0):
        if e[0] == 'w' and n < 40 and (es := defs.get(e)) and (len(es) == 1 or es[0][0] == 'c' and all(x == es[0] for x in es)):
            return e if es[0] == e else full(es[0], n + 1)
        return e if e[0] in ('c', 'w', 'buf', 'k', 'call') else (e[0], *(full(x, n + 1) if isinstance(x, tuple) else x for x in e[1:]))
    return full


def made(w):
    """The places where an object of this kind is made: [(block that asks, block that is told to, block that does, block after, guard, object, table)]."""
    full, out = whole(w), []
    for k in w.order:
        a = w.blocks[k]
        if a.term[0] != 'if' or not a.cond:
            continue
        for b_, j in ((a.term[2], a.term[3]), (a.term[3], a.term[2])):
            b = w.blocks.get(b_)
            if not b or b.term[0] != 'if':
                continue
            calls = [o for o in b.ops if o[0] == 'call']
            if len(calls) != 1 or calls[0][1][0] != 'c' or calls[0][1][1] & ~1 != GUARD or any(o[0] == 'st' for o in b.ops):
                continue
            guard = full(calls[0][2][0])
            if guard[0] != 'c' or j not in b.term[2:]:
                continue
            c_ = next((x for x in b.term[2:] if x != j), None)
            c = w.blocks.get(c_)
            if not c or c.term != ('go', j) or any(o[0] == 'call' for o in c.ops):
                continue
            st = [o for o in c.ops if o[0] == 'st']
            if len(st) != 1 or st[0][1] != 'w':
                continue
            at, table = full(st[0][2]), full(st[0][3])
            if at[0] == table[0] == 'c':
                out.append((k, b_, c_, j, guard[1], at[1], table[1]))
    return out


def fold(w, known_=None):
    """Takes them out of a function, for getRuntimeTypeInfoStatic() has them inside: [(object, block that comes after)]. known_: only these."""
    out = []
    for k, b, c, j, guard, at, table in made(w):
        if known_ is not None and at not in known_:
            continue
        others = [x for x in w.order if x not in (k, b, c) and {b, c} & set(w.blocks[x].next())]
        rest = [x for x in w.order if x not in (b, c)]
        gone = {v for x in (b, c) for v in sets(w.blocks[x])}               # nobody may lean on what these two leave behind
        if others or any(v in uses(w, x, x != k) for v in gone for x in rest):
            continue
        a = w.blocks[k]
        a.term, a.cond = ('go', j), []
        for x in (b, c):
            del w.blocks[x]
        w.order = [x for x in w.order if x not in (b, c)]
        out.append((at, j))
    return out


def sets(b):
    """The values that a block makes."""
    return {v for o in b.ops for v in ([v for v, _ in o[1]] if o[0] == 'set' else list(o[4].values()) if o[0] == 'call' and len(o) > 4 else [])}


def exprs(b):
    """Everything that a block looks at."""
    import flow
    return [e for e in [e for o in b.ops for e in flow.exprs(o)] + list(b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []) if isinstance(e, tuple)]


def dominators(w):
    """{block: all blocks that are on every way to it}."""
    before = collections.defaultdict(list)
    for k in w.order:
        for x in w.blocks[k].next():
            before[x].append(k)
    every = set(w.order)
    dom = {k: {k} if k == w.order[0] else set(every) for k in w.order}
    changed = True
    while changed:
        changed = False
        for k in w.order[1:]:
            new = {k} | (set.intersection(*(dom[x] for x in before[k])) if before[k] else set())
            if new != dom[k]:
                dom[k], changed = new, True
    return dom, before


def casts(w, objects):
    """Where a function asks an object whether it is of a class and goes on with it if so: makes one value of it, ('cast', class's object, object)."""
    import flow
    zero, n, full, root, seen = ('c', 0), 0, None, None, None
    for j in list(w.order):
        a = w.blocks.get(j)
        if not a or a.term[0] != 'if':
            continue
        if seen != n:
            full, root, seen = whole(w, False), copies(w), n

        def asks(b):
            """(value that is compared with 0, block if it isn't 0, block if it is)."""
            t = b.cond if isinstance(b.cond, tuple) else tuple(b.cond or ())
            if len(t) != 5 or t[0] != 'cond' or t[1] not in ('eq', 'ne') or t[2] not in ('cmp', 's') or full(here(b, t[4])) != zero:
                return None
            yes, no = b.term[2:4] if t[1] == 'ne' else b.term[3:1:-1]
            return here(b, t[3]), yes, no

        def here(b, e):
            """What a value is at the end of a block, as far as the block says."""
            for o in reversed(b.ops):
                if o[0] == 'set' and e[0] == 'w' and e in (d := dict(o[1])):
                    e = d[e]
                elif o[0] == 'call' and len(o) > 4 and e in o[4].values():
                    return 'call', o[1], tuple(o[2]), next(r for r, v in o[4].items() if v == e)
            return e
        first = asks(a)
        if first and first[0][0] == 'call':                                 # it can't be NULL
            o, x = next(o for o in a.ops if o[0] == 'call' and first[0][3] in o[4] and here(a, o[4][first[0][3]]) == first[0]), first[0]
            i = a.ops.index(o)
            got = question([q for q in a.ops[:i + 1] if q[0] == 'call'], full, root)
            p, info, both = got or (zero, zero, [])
            h = a.ops.index(both[0]) if got else i
            if got and x[3] == ('r', 0) and info[1] in objects and all(q[0] == 'set' for q in a.ops[i + 1:] + a.ops[h + 1:i]) \
                    and not any(v in uses(w, k) for y in both for v in y[4].values() for k in w.order if k != j) and sum(1 for q in a.ops[i + 1:] for _, e in q[1] for z in flow.walk(e) if z in o[4].values()) == 1:
                q = ('w', (j, 1000 + n, ('r', 0)))
                n += 1
                a.ops = a.ops[:h] + a.ops[h + 1:i] + a.ops[i + 1:] + [('set', [(q, ('cast', info, p))])]
                a.term, a.cond = ('if', 'ne', first[1], first[2]), ('cond', 'ne', 'cmp', q, zero)
                settle(w, j, p, q, first[1], first[2], root)
            continue
        y = w.blocks.get(first[1]) if first else None
        if not y or y.term[0] != 'if' or first[1] == j:
            continue
        p, k = root(first[0]), first[1]
        calls = [o for o in y.ops if o[0] == 'call']
        if p[0] != 'w' or not calls or any(o[0] == 'st' for o in y.ops) or not (asked := question(calls, full, root)) or len(asked[2]) != len(calls):
            continue
        o, second, info = calls[-1], asks(y), asked[1]
        if not second or info[1] not in objects or asked[0] != p:
            continue
        got = second[0]
        if got[0] != 'call' or got[3] != ('r', 0) or got[1] != o[1] or second[2] != first[2]:
            continue
        dom, before = dominators(w)
        if before[k] != [j]:
            continue
        yes, no = second[1], first[2]
        # What the block that goes away has made, and who needs it.
        rest = [x for x in w.order if x != k]
        needed = set().union(*(uses(w, x, x != j) for x in rest))
        made_here = {v: e for q in y.ops if q[0] == 'set' for v, e in q[1]}
        lost = {v for v in made_here if v in needed} | {v for q in calls for v in q[4].values() if v in needed}
        already = {v: e for q in a.ops if q[0] == 'set' for v, e in q[1]}
        true = calls[-1][4].get(('r', 0))                                   # the answer itself goes on: that it is true is known
        true = true if true in lost and true not in made_here and not needs(w, no, true) else None
        lost.discard(true)
        if any(v not in made_here or made_here[v][0] != 'c' and made_here[v] != p or v in already and already[v] != made_here[v] for v in lost):
            continue
        a.ops = a.ops + [('set', [(v, made_here[v])]) for v in sorted(lost, key=str) if v not in already]
        q = ('w', (j, 1000 + n, ('r', 0)))
        n += 1
        a.ops.append(('set', [(q, ('cast', info, p))]))
        if true:
            a.ops.append(('set', [(true, ('c', 1))]))
        a.term, a.cond = ('if', 'ne', yes, no), ('cond', 'ne', 'cmp', q, zero)
        del w.blocks[k]
        w.order = [x for x in w.order if x != k]
        settle(w, j, p, q, yes, no, root)


@functools.lru_cache(None)
def places():
    """{type object: where in the table of its class the function is that says whether an object is of a class}."""
    import classes
    k = classes.known()
    return {int(o, 16): 4 * k['classes'][t].get('says_at', 0) for t, o in k['types'].items() if t in k['classes']}


def copies(w):
    """A function that says what a value is a copy of."""
    defs = collections.defaultdict(list)
    for k in w.order:
        for o in w.blocks[k].ops:
            for v, e in o[1] if o[0] == 'set' else [(v, v) for v in o[4].values()] if o[0] == 'call' and len(o) > 4 else ():
                defs[v].append(e)

    def root(e):
        for _ in range(40):
            if e[0] != 'w' or len(es := defs.get(e, ())) != 1 or es[0][0] != 'w' or es[0] == e:
                break
            e = es[0]
        return e
    return root


def question(calls, full, root):
    """(object, class's object, the calls) if the last of these calls asks an object whether it is of a class, else None."""
    o = calls[-1]
    if len(o[2]) < 2 or (info := full(o[2][1]))[0] != 'c':
        return None
    p = root(o[2][0])
    if not known().get('older'):
        return (p, info, [o]) if p[0] == 'w' and full(o[1]) in looked(full(p), info[1]) else None
    if len(calls) < 2 or p[0] != 'w' or calls[-2][4].get(('r', 0)) is None or root(calls[-2][4]['r', 0]) != p or not calls[-2][2]:
        return None
    x = root(calls[-2][2][0])                                               # the older kind: its own object is asked
    return (x, info, [calls[-2], o]) if x[0] == 'w' and full(calls[-2][1]) in looked(full(x), info[1]) and full(o[1]) in looked(full(p), 0) else None


def looked(p, info):
    """The function of an object's table that says whether it is of a class."""
    at = places().get(info, 0)
    return (('ld', 'w', ('+', ('ld', 'w', p), ('c', at))),) + ((('ld', 'w', ('ld', 'w', p)),) if not at else ())


def settle(w, j, p, q, yes, no, root):
    """Has the rest of a function go on with the cast object q instead of the object p that it was made of."""
    import flow
    zero = ('c', 0)
    dom, before = dominators(w)
    same = {v for x in w.order for o in w.blocks[x].ops if o[0] == 'set' for v, e in o[1] if root(v) == p} - {q} | {p}
    defs = collections.defaultdict(list)
    for x in w.order:
        for i, o in enumerate(w.blocks[x].ops):
            for v in ([v for v, _ in o[1]] if o[0] == 'set' else list(o[4].values()) if o[0] == 'call' and len(o) > 4 else []):
                defs[v].append((x, i))

    def put(x, who):
        b = w.blocks[x]
        sub = lambda e: flow.rebuild(e, lambda z: q if z in who else z)
        b.ops = [flow.mapped(o, sub) if o[0] != 'set' else ('set', [(v, sub(e)) for v, e in o[1]]) for o in b.ops]
        if b.cond:
            b.cond = [sub(e) for e in b.cond] if isinstance(b.cond, list) else sub(b.cond)
    if before[yes] == [j]:
        fixed = {v for v in same if len(defs[v]) < 2 or all(yes not in dom[x] for x, _ in defs[v])}
        for x in w.order:
            if yes in dom[x]:
                put(x, fixed)
    if before[no] != [j]:
        return
    b, out = w.blocks[no], []                                               # there it is NULL
    for o in b.ops:
        if o[0] == 'set' and len(o[1]) == 1 and o[1][0][1] == zero:
            v = o[1][0][0]
            after = [x for x in w.order if later(w, no, x) and v in uses(w, x)]
            if v in same and len(defs[v]) == 2 and all(j in dom[x] and x != j for x in after):
                for x in after:
                    put(x, {v})
                continue
            others = [d for d in defs[v] if d[0] != no]
            if others and all(w.blocks[x].ops[i][0] == 'set' and dict(w.blocks[x].ops[i][1])[v] == q for x, i in others):
                o = ('set', [(v, q)])
        out.append(o)
    b.ops = out
    a = w.blocks[j]
    if not out and b.term == ('go', yes):                                   # nothing is left that is different there
        a.term, a.cond = ('go', yes), []
        del w.blocks[no]
        w.order = [x for x in w.order if x != no]


def later(w, a, b):
    seen, todo = set(), [a]
    while todo:
        k = todo.pop()
        for x in w.blocks[k].next():
            if x == b:
                return True
            if x not in seen:
                seen.add(x)
                todo.append(x)
    return False


def uses(w, k, cond=True):
    """The values that a block needs from before. cond: whether where it goes on depends on some, too."""
    import flow
    b, out, own = w.blocks[k], set(), set()
    for o in b.ops:
        es = [e for v, e in o[1] if not (v[1][2] == ('F', 1) and e[0] == 'cond')] if o[0] == 'set' else flow.exprs(o)       # a carry that a test leaves alone
        out |= {x for e in es if isinstance(e, tuple) for x in flow.walk(e) if x[0] == 'w'} - own
        own |= {v for v, _ in o[1]} if o[0] == 'set' else set(o[4].values()) if o[0] == 'call' and len(o) > 4 else set()
    if cond:
        out |= {x for e in (b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []) if isinstance(e, tuple) for x in flow.walk(e) if x[0] == 'w'} - own
    return out


def needs(w, k, v):
    """Whether something from block k on needs a value from before."""
    work, seen = [k], set()
    while work:
        if (x := work.pop()) in seen or x not in w.blocks:
            continue
        seen.add(x)
        if v in uses(w, x):
            return True
        b = w.blocks[x]
        if not any(v in ([z for z, _ in o[1]] if o[0] == 'set' else list(o[4].values()) if o[0] == 'call' and len(o) > 4 else ()) for o in b.ops):
            work += [t for t in b.term[1:] if t in w.blocks]
    return False


def chain(w, objects):
    """The objects that a function compares its argument with, in this order, and the function that it asks after: None if it does anything else."""
    full, at, out, seen, asked = whole(w), w.order[0], [], set(), set()      # asked: the register that its argument is in

    def ends(k, n=0):
        """What comes back from here: ('is', number) or ('asks', function)."""
        b = w.blocks[k]
        calls = [o for o in b.ops if o[0] == 'call']
        if any(o[0] == 'st' for o in b.ops) or len(calls) > 1 or n > 6:
            return None
        if calls:
            o = calls[0]
            if o[1][0] != 'c' or not o[2] or full(o[2][-1]) not in asked:
                return None
            return 'asks', o[1][1] & ~1
        if b.term[0] == 'go':
            return ends(b.term[1], n + 1)
        return ('is',) if b.term[0] == 'ret' else None
    while at not in seen:
        seen.add(at)
        b = w.blocks[at]
        if any(o[0] in ('st', 'call') for o in b.ops) and b.term[0] == 'if':
            return None
        if b.term[0] == 'go' and not any(o[0] == 'call' for o in b.ops):
            at = b.term[1]
            continue
        if b.term[0] != 'if':
            end = ends(at)
            return (out, end[1] if end[0] == 'asks' else 0, asked == {R0}) if end and out else None
        c = b.cond if isinstance(b.cond, tuple) else tuple(b.cond)
        if c[0] != 'cond' or c[1] not in ('eq', 'ne') or c[2] != 'cmp':
            return None
        x, y = full(c[3]), full(c[4])
        x, y = (x, y) if x[0] == 'c' else (y, x)
        if x[0] != 'c' or y not in (asked or (R0, R1)) or x[1] not in objects:
            return None
        asked.add(y)
        out.append(x[1])
        yes, no = (b.term[2], b.term[3]) if c[1] == 'eq' else (b.term[3], b.term[2])
        if ends(yes) != ('is',):
            return None
        at = no
    return None


def one(a):
    import flow
    import translate as T
    game = the_game()
    try:
        w = flow.Flow(game.at[a], game, T.program())
        found = made(w)
        if not found:
            return a, None, None
        objects = {o: (g, t) for _, _, _, _, g, o, t in found}
        fold(w)
        return a, objects, chain(w, objects)
    except (flow.Hard, KeyError, IndexError, RecursionError) as x:
        return a, None, repr(x)[:80]


def find():
    import check
    import classes
    game, k = the_game(), classes.known(False)
    who = [f.addr for f in game.functions if not f.thumb and GUARD in {x & ~1 for x in check.called(f.addr)}]
    with cf.ProcessPoolExecutor(16) as ex:
        got = list(ex.map(one, who, chunksize=16))
    objects, chains, bad, alone = {}, {}, {}, set()
    for a, o, c in got:
        objects.update(o or {})
        if c and isinstance(c, tuple):
            chains[a] = c[:2]
            alone |= {a} if c[2] else set()
        elif c:
            bad[a] = c
    for a, (vs, then) in list(chains.items()):                              # the last part may be the parent's own function
        n = 0
        while then in chains and n < 20:
            vs, then, n = vs + chains[then][0], chains[then][1], n + 1
        chains[a] = vs, then
    cs, of = k['classes'], {}
    for a in {int(s, 16) for c in cs.values() for s in c['slots'][:3]} - chains.keys() - {0}:
        if a in game.at and game.at[a].size <= 16 and len(to := {x & ~1 for x in check.called(a)} & chains.keys()) == 1:       # only asks the parent
            chains[a] = chains[min(to)]
    if not chains:
        return older(got, objects, bad)
    places = {}                                                             # behind the destructor of some
    for t, c in cs.items():
        i = next((i for i, s in enumerate(c['slots'][:3]) if int(s, 16) in chains), None)
        if i is None:
            continue
        a, up = int(c['slots'][i], 16), cs.get(c['parent'])
        if i:
            places[t] = i
        if game.at[a].size > 16 and not (up and len(up['slots']) > i and int(up['slots'][i], 16) == a):
            of.setdefault(chains[a][0][0], []).append(t)
    parent, tables = {}, collections.defaultdict(collections.Counter)
    for vs, then in chains.values():
        for x, y in zip(vs, vs[1:] + [None]):
            if y or not then:
                parent.setdefault(x, set()).add(y)
                tables[objects[x][1]][y] += 1
    for x, (g, t) in objects.items():                                       # all children of one parent have objects of one kind
        if x not in parent and len(tables.get(t, ())) == 1:
            parent[x] = set(tables[t])
    return {'places': places, 'objects': {f'{o:08X}': {'guard': f'{g:08X}', 'table': f'{t:08X}', 'classes': of.get(o, []), 'parent': [f'{p:08X}' if p else '' for p in parent.get(o, ())]} for o, (g, t) in sorted(objects.items())},
            'checks': {f'{a:08X}': [f'{x:08X}' for x in vs] + ([f'-{then:08X}'] if then else []) for a, (vs, then) in sorted(chains.items())}, 'alone': [f'{a:08X}' for a in sorted(alone)], 'bad': {f'{a:08X}': b for a, b in bad.items()}}


def older(got, objects, bad):
    """The older kind: a class only says which object is its own, and that one compares a given one with itself and its parent's."""
    import classes
    game, cs = the_game(), classes.known(False)['classes']
    says = {a: next(iter(o)) for a, o, _ in got if o and len(o) == 1 and game.at[a].size <= 80}
    parent, derives = {}, {}
    for x, (g, t) in objects.items():
        f = game.at.get(game.u32(t))
        up = [w for w in game.words(f) if w in objects] if f else []
        parent[x] = [f'{up[0]:08X}' if up else '']
        if f:
            derives[f'{f.addr:08X}'] = parent[x][0]
    places, of = {}, {}
    for t, c in cs.items():
        i = next((i for i, s in enumerate(c['slots'][:3]) if int(s, 16) in says), None)
        if i is None:
            continue
        a, up = int(c['slots'][i], 16), cs.get(c['parent'])
        if i:
            places[t] = i
        if not (up and len(up['slots']) > i and int(up['slots'][i], 16) == a):
            of.setdefault(says[a], []).append(t)
    return {'older': True, 'places': places, 'says': {f'{a:08X}': f'{o:08X}' for a, o in sorted(says.items())}, 'derives': derives,
            'objects': {f'{o:08X}': {'guard': f'{g:08X}', 'table': f'{t:08X}', 'classes': of.get(o, []), 'parent': parent[o]} for o, (g, t) in sorted(objects.items())},
            'checks': {}, 'alone': [], 'bad': {f'{a:08X}': b for a, b in bad.items()}}


def new():
    return {'slots': [], 'parent': None, 'size': None, 'likely': False, 'end': 0, 'also': {}, 'parts': {}, 'second': {}, 'members': {}, 'seconds': {}, 'inside': False, 'fields': {}, 'hidden': True}


def join(k):
    """Adds to the classes what they say about themselves: which have no table of their own (nobody makes one that is only that), and whose
    objects are whose. k['types'] is {class: its object}, k['copies'] {class: its comparisons, which are all the same}."""
    r, cs = known(), k['classes']
    for t, i in r.get('places', {}).items():
        if t in cs:
            cs[t]['says_at'] = i
    k['types'], k['copies'], k['alone'] = {}, {}, {}
    objects = r['objects']
    if not objects:
        return
    below = collections.Counter(c['parent'] for c in cs.values())

    def owner(o):
        """Whose an object is that several have: the parent of the others, if one is that much of a parent; else nobody's here."""
        ts = sorted(objects[o]['classes'], key=lambda t: -below[t])
        if len(ts) > 1 and below[ts[0]] >= 3 * max(below[ts[1]], 1):
            for t in ts[1:]:
                cs[t]['parent'] = ts[0]
            return ts[0]
        return ts[0] if len(ts) == 1 else o
    who = {o: owner(o) for o in objects}
    k['types'] = {t: o for o, t in who.items()}
    kids = collections.defaultdict(list)
    for o, v in objects.items():
        for p in v['parent']:
            kids[p].append(o)
    first = {vs[0]: a for a, vs in r['checks'].items() if a not in r['alone']}

    def above(t):
        """The nearest parent that says what it is."""
        t = cs[t]['parent']
        while t and t not in k['types']:
            t = cs[t]['parent']
        return t

    def says(t):
        """The object that a class without one of its own is compared with: its parent's."""
        i = cs[t].get('says_at', 0)
        if len(cs[t]['slots']) <= i:
            return None
        return r['says'].get(cs[t]['slots'][i]) if r.get('older') else r['checks'].get(cs[t]['slots'][i], [None])[0]

    def depth(o, n=0):
        p = (objects[o]['parent'] or [''])[0]
        return n if not p or n > 30 else depth(p, n + 1)
    for o in sorted((o for o, t in who.items() if o == t), key=depth):      # those without a table, parents first
        v = objects[o]
        up = who.get((v['parent'] or [''])[0])
        below = [who[x] for x in kids[o] if who[x] in cs] + v['classes']
        up = up if up in cs else None
        at = cs[up].get('says_at', 0) if up else r.get('places', {}).get(o, 0)
        slots = list(cs[up]['slots']) if up else ['00000000'] * (at + 2)
        common = list(zip(*(cs[x]['slots'] for x in below)))
        for i, fs in enumerate(common):
            if len(set(fs)) == 1 and len(fs) > 1 and i < len(slots):
                slots[i] = fs[0]
        if o in first:
            slots[at] = first[o]
            k['of'][first[o]] = k['unit'][first[o]] = o
        cs[o] = {**new(), 'slots': slots, 'parent': up, 'says_at': at}
        for x in below:
            t = x                                                           # under those of its parents that don't say what they are
            while (p := cs[t]['parent']) and p not in k['types'] and p != o and says(p) in (None, o):
                t = p
            if p == up or p and p != o and p not in k['types'] and says(p) == (v['parent'] or [''])[0]:
                if p != up:                                                 # one of the parent's that is nearer
                    cs[o]['parent'], cs[o]['slots'] = p, cs[p]['slots'][:at] + slots[at:at + 1] + cs[p]['slots'][at + 1:]
                cs[t]['parent'] = o
        cs[o]['slots'] = cs[o]['slots'] + ['00000000'] * (CONFIG.get('slots', {}).get(o, 0) - len(cs[o]['slots']))     # "slots" in config/game.json: functions of its own that all its children have
    for t, o in k['types'].items() if r.get('older') else ():               # a parent that nothing else has told
        q, x, n = who.get((objects[o]['parent'] or [''])[0]), t, 0
        while x in cs and cs[x]['parent'] and x != q and n < 30:
            x, n = cs[x]['parent'], n + 1
        if x in cs and q in cs and x != q and not cs[x]['parent'] and (x == t or x not in k['types']):
            cs[x]['parent'] = q
    # Objects of one kind (with one table) are of classes with one parent, those of another kind are not.
    kinds, users = collections.defaultdict(list), collections.defaultdict(list)
    for t, o in k['types'].items():
        if t in cs and objects[o]['parent'] and int(objects[o]['table'], 16):
            kinds[objects[o]['table']].append(t)
    for table, ts in kinds.items():
        if objects[k['types'][ts[0]]]['parent'] != ['']:
            up = collections.Counter(cs[t]['parent'] for t in ts).most_common(1)[0][0]
            for t in ts:
                cs[t]['parent'] = up
            users[up].append(table)
    for up, tables in users.items():
        for table in sorted(tables, key=lambda x: -len(kinds[x]))[1:]:       # one between that doesn't say what it is
            cs[table] = {**new(), 'slots': list(cs[up]['slots']), 'parent': up, 'says_at': cs[up].get('says_at', 0)}
            for t in kinds[table]:
                cs[t]['parent'] = table
    whose = {a: who[vs[0]] for a, vs in r['checks'].items() if who.get(vs[0]) in cs}
    k['alone'] = {a: whose[a] for a in r['alone'] if a in whose}            # those that get no object
    for a, t in whose.items():                                              # a function per class; the others are copies
        k['of'][a] = k['unit'][a] = t
        if a not in k['alone']:
            k['copies'].setdefault(t, []).append(a)
    for a, o in r.get('says', {}).items():
        if who.get(o) in cs:
            k['of'][a] = k['unit'][a] = who[o]
    for t, c in cs.items():
        i = c.get('says_at', 0)
        if t not in k['types'] and len(c['slots']) > i and c['slots'][i] in whose:
            o = whose[c['slots'][i]]
            c['slots'][i] = cs[o]['slots'][i]
    for t, up in CONFIG.get('parents', {}).items():                         # one whose own words name another class than its parent
        cs[t]['parent'] = up


def base(k, t):
    """The class that a class names as its parent when it says what it is: '' if it has none."""
    p = (known()['objects'][k['types'][t]]['parent'] or [None])[0]
    if t in CONFIG.get('parents', {}):
        return next(c for c, o in k['types'].items() if o == p)
    return p if p == '' else k['classes'][t]['parent'] or ''


def said_by(k):
    """{class: the table that says what it is}: its own, or its second one when only a later parent has such functions."""
    out = {t: t for t in k['types']}
    for t, c in k['classes'].items():
        for u in c['second'].values():
            if u in out and t not in out and u in k['classes'] and k['classes'][u]['parent']:
                del out[u]
                out[t] = u
    return out


@functools.lru_cache(None)
def symbols():
    """[(address, the compiler's name)] of the objects, for the checker."""
    import classes
    import cxx
    k, out = classes.known(), []
    for t, u in said_by(k).items():
        if t not in k['classes']:
            continue
        o = k['types'][u]
        n = cxx.table(classes.name(t))[4:]                                  # with N and E around it when it is in a namespace
        n = n[1:-1] if n[0] == 'N' else n
        v = known()['objects'][o]
        out.append((int(o, 16), f'_ZZN{n}24getRuntimeTypeInfoStaticEvE8typeInfo'))
        out.append((int(v['guard'], 16), f'_ZGVZN{n}24getRuntimeTypeInfoStaticEvE8typeInfo'))
        p = base(k, u)
        inner = re.sub(r'^N4sead', 'NS_', cxx.table(classes.name(p))[4:]) if p else ''
        out.append((int(v['table'], 16) - 8, f'_ZTVN4sead15RuntimeTypeInfo6DeriveI{inner}EE' if p else '_ZTVN4sead15RuntimeTypeInfo4RootE'))
    return out


@functools.lru_cache(None)
def known():
    if not os.path.exists(OUT):
        return {'objects': {}, 'checks': {}, 'alone': []}
    with open(OUT, encoding='utf-8') as f:
        return json.load(f)


if __name__ == '__main__':
    if len(sys.argv) > 1:
        for a in sys.argv[1:]:
            print(one(int(a, 16)))
    else:
        r = find()
        with open(OUT, 'w', encoding='utf-8') as f:
            json.dump(r, f)
        o = r['objects']
        print(f'{len(o)} objects, {len(r["checks"])} comparisons, {len(r["bad"])} functions not read;',
              collections.Counter(min(len(v['classes']), 2) for v in o.values()), 'classes each;', collections.Counter(len(v['parent']) for v in o.values()), 'parents each')
