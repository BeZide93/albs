"""Puts short functions of the headers back that the compiler has taken apart wherever they are used."""
import collections
import re

import flow
import texts as library
from arm import c, plus
from flow import BIT
from translate import FLOATS

F32, U32 = ('float', 4), ('int', 4, False, 'u32')
GET_F32, GET_U32, SAFE_STRING = 0xD0000000, 0xD0000010, 0xD0000020                                   # what stands for their addresses, for they have none
METHOD = {'cls': 'sead::Random', 'fixed': [], 'static': False, 'virtual': False, 'kind': '', 'const': False, 'inline': True, 'variadic': False, 'file': 'System/Random.hpp'}
FUNCTIONS = {GET_F32: {**METHOD, 'm': '', 'name': 'getF32', 'ps': [], 'ret': F32}, GET_U32: {**METHOD, 'm': '', 'name': 'getU32', 'ps': [('max', U32)], 'ret': U32},
             SAFE_STRING: {**METHOD, 'm': '', 'cls': 'sead::SafeString', 'name': 'SafeString', 'kind': 'ctor', 'ps': [('text', ('ptr', ('int', 1, False, 'char')))], 'ret': ('void',),
                           'file': 'System/SafeString.hpp'}}

FUNCTIONS.update(library.functions())


def function(a, db):
    """The declaration of what stands for a function of a header."""
    if a >> 24 not in (0xD1, 0xD2, 0xD3):
        return FUNCTIONS.get(a)
    cls = db.table[(a & 0xFFFFFF) + 0x100000]
    db.instance(cls)
    with_text = 'Format' in cls and a >> 24 != 0xD3                         # D3: one without a text to begin with
    if a >> 24 == 0xD2:
        return {**METHOD, 'm': '', 'cls': cls, 'name': cls.split('::')[-1].split('<')[0], 'kind': 'ctor', 'ps': [('from', ('ref', ('class', 'sead::SafeString')))], 'fixed': [True], 'ret': ('void',),
                'file': 'System/SafeString.hpp'}
    return {**METHOD, 'm': '', 'cls': cls, 'name': cls.split('::')[-1].split('<')[0], 'kind': 'ctor', 'variadic': with_text, 'ps': [('format', ('ptr', ('int', 2, False, 'char16') if '::W' in cls else ('int', 1, False, 'char')))] * with_text, 'ret': ('void',), 'file': 'System/SafeString.hpp'}


def constants(w):
    """What only waits on the stack: a constant that is stored once and read again, in a place whose address nobody else gets."""
    stores, loads, bad = collections.defaultdict(list), collections.defaultdict(list), set()

    def place(e):
        return e[1] if e[0] == 'buf' else e[1][1] + ((e[2][1] ^ 1 << 31) - (1 << 31)) if e[0] == '+' and e[1][0] == 'buf' and e[2][0] == 'c' else None

    def region(a):
        return next((r for r in w.regions if r[0] <= a < r[1]), None)

    def look(e):
        if e[0] == 'ld' and (p := place(e[2])) is not None:
            loads[p].append(e)
        elif e[0] == 'buf':
            bad.add(region(e[1]))
        else:
            for x in e[1:]:
                if isinstance(x, tuple):
                    look(x)
    for b in w.each():
        for o in b.ops:
            if o[0] == 'st' and (p := place(o[2])) is not None:
                stores[p].append(o)
                look(o[3])
            else:
                for e in flow.exprs(o):
                    look(e)
        for e in (b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else ()):
            look(e)

    def number(e, n=0):
        while e[0] == 'w' and n < 8:
            e, n = w.one(e) or ('?',), n + 1
        return e if e[0] == 'c' else None
    texts_ = {p for p, l in stores.items() for o in l if (v := number(o[3])) and v[1] in w.db.table}      # where an object's table goes
    known = {}
    for p, l in stores.items():
        if p - 4 in texts_ or p - 8 in texts_ or p in texts_ and p + 4 in stores and not all(e[1] == 'f' for e in loads[p]):
            continue
        if len(l) == 1 and l[0][1] in ('w', 'f') and all(e[1] in ('w', 'f') for e in loads[p]) and loads[p] and not any(0 < abs(q - p) < 4 for q in (*stores, *loads)):
            v = l[0][3]
            v = number(v[1]) if v[0] == 'flt' else number(v)
            if v and (region(p) not in bad or v[1] in w.db.table):          # no function that gets the address would put a table there
                known[p] = v
    if not known:
        return

    def put(e):
        return (known[p] if e[1] == 'w' else ('flt', known[p])) if e[0] == 'ld' and (p := place(e[2])) in known else None

    def as_word(o):
        """A table's address that went through a float register."""
        e = o[3]
        while e[0] == 'w' and (x := w.one(e)):
            e = library.swap(x, put)
        return ('st', 'w', o[2], e[1]) if o[1] == 'f' and e[0] == 'flt' and e[1][0] == 'c' and e[1][1] in w.db.table else o
    new = []
    for b in w.each():                                                      # all of them first: as_word() looks at the old ones
        new.append([('set', [(v, library.swap(e, put)) for v, e in o[1]]) if o[0] == 'set' else as_word(('st', o[1], library.swap(o[2], put), library.swap(o[3], put))) if o[0] == 'st' else
                 ('call', library.swap(o[1], put), [library.swap(e, put) for e in o[2]], *o[3:]) if o[0] == 'call' else o for o in b.ops if not (o[0] == 'st' and place(o[2]) in known)])
    for b, ops in zip(w.each(), new):
        b.ops = ops
        if b.cond:
            b.cond = [library.swap(e, put) for e in b.cond] if isinstance(b.cond, list) else library.swap(b.cond, put)
    w.scan()


def values(w):
    """What only waits on the stack, in a place whose address nobody gets: words that are stored and read again are variables."""
    import names
    loads, stores, bad = [], collections.defaultdict(list), set()           # loads: (block, index, offset, width); stores: {(block, index): (offset, size)}
    SIZE = {'w': 4, 'f': 4, 'h': 2, 'b': 1, 'd': 8}

    def place(e):
        return e[1] if e[0] == 'buf' else e[1][1] + ((e[2][1] ^ 1 << 31) - (1 << 31)) if e[0] == '+' and e[1][0] == 'buf' and e[2][0] == 'c' else None

    def region(a):
        return next((r for r in w.regions if r[0] <= a < r[1]), None)

    def look(e, at):
        if e[0] == 'ld' and (p := place(e[2])) is not None:
            loads.append((*at, p, e[1]))
        elif e[0] == 'buf':
            bad.add(region(e[1]))
        else:
            for x in e[1:]:
                if isinstance(x, tuple):
                    look(x, at)
    flow.preds(w.blocks)
    for b in w.each():
        for i, o in enumerate(b.ops):
            if o[0] == 'st' and (p := place(o[2])) is not None:
                stores[b.key].append((i, p, SIZE.get(o[1], 4), o[1]))
                look(o[3], (b.key, i))
            else:
                for e in flow.exprs(o):
                    look(e, (b.key, i))
        for e in (b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else ()):
            look(e, (b.key, len(b.ops)))
    good = {r for r in w.regions if r[0] < 0} - bad
    if not good:
        return
    from_, wide = {}, lambda k: {'w': 4, 'f': 4, 'd': 8}.get(k) or int(re.sub(r'\D', '', k) or 32) // 8
    for l in loads:
        b, i, p, k = l
        if region(p) not in good or l in from_:
            continue
        n, out, seen, todo = wide(k), set(), set(), [(b, i)]
        while todo and out is not None:
            b, i = todo.pop()
            for j, q, m, kind in reversed(stores.get(b, ())):
                if j < i and q < p + n and p < q + m:
                    if q != p or m < n or kind not in ('w', 'f') or k not in ('w', 'f') and kind != 'w' or n > 4:
                        out = None                                          # a part of something
                    else:
                        out.add((b, j))
                    break
            else:
                before = w.blocks[b].preds
                if not before:
                    out = None
                    break
                for x in before:
                    x = getattr(x, 'key', x)
                    if x not in seen:
                        seen.add(x)
                        todo.append((x, 1 << 30))
        from_[l] = out
    # Loads that share a store have the same variable.
    whole = {region(l[2]) for l in from_ if from_[l] is None}               # there the rest stays as it is, too
    group = {}

    def head(x):
        while group.get(x, x) != x:
            x = group[x]
        return x
    for l, out in from_.items():
        if region(l[2]) in whole:
            continue
        for s in out:
            group[head(s)] = head(l)
            group.setdefault(l, l)
    used = {s for out in from_.values() for s in out or ()}
    kinds, name, puts = collections.defaultdict(set), {}, {}
    for x in [*[l for l in from_ if region(l[2]) not in whole], *[s for s in used if head(s) != s]]:
        kinds[head(x)].add(x[3] if len(x) == 4 else w.blocks[x[0]].ops[x[1]][1])
    for n, h in enumerate(sorted(kinds)):
        v = name[h] = ('w', (h[0], 7000 + n, ('F' if kinds[h] == {'f'} else 'r', 0)))
        said = w.spoken.get(names.key(('buf', region(h[2])[0])))
        if said and sum(region(x[2]) == region(h[2]) for x in kinds) == 1:
            w.spoken[names.key(v)] = said
    alone = collections.defaultdict(list)
    for s in used:
        alone[head(s)].append(s)
    same = {}                                                               # what is stored once is what it was before
    for h, l in alone.items():
        e = w.blocks[l[0][0]].ops[l[0][1]][3]
        if len(l) == 1 and h in name and e[0] == 'w' and (len(w.defs.get(e, ())) == 1 or e[1][0] == 'in' and not w.defs.get(e)) and (e[1][2][0] in 'sF') == (name[h][1][2][0] == 'F'):
            same[h] = e
    for l in from_:
        if region(l[2]) not in whole:
            v = same.get(head(l)) or name[head(l)]
            real = name[head(l)][1][2][0] == 'F'
            n = 32 - 8 * wide(l[3])
            puts[l] = v if l[3] == ('f' if real else 'w') else ('flt', v) if l[3] == 'f' else ('&', v, c(0xFFFFFFFF >> n)) if l[3][0] == 'u' else ('>>', ('<<', v, c(n)), c(n))
    gone = {r for r in good if r not in whole}
    for b in w.each():
        new = []
        for i, o in enumerate(b.ops):
            put = lambda e: puts.get((b.key, i, p, e[1])) if e[0] == 'ld' and (p := place(e[2])) is not None else None
            if o[0] == 'st' and (p := place(o[2])) is not None and region(p) in gone:
                if (b.key, i) in used and head((b.key, i)) not in same:
                    v, e = name[head((b.key, i))], library.swap(o[3], put)
                    new.append(('set', [(v, e if v[1][2][0] == 'F' or o[1] == 'w' else e[1] if e[0] == 'flt' else ('bits', e))]))
                continue
            new.append(('set', [(v, library.swap(e, put)) for v, e in o[1]]) if o[0] == 'set' else ('st', o[1], library.swap(o[2], put), library.swap(o[3], put)) if o[0] == 'st' else
                       ('call', library.swap(o[1], put), [library.swap(e, put) for e in o[2]], *o[3:]) if o[0] == 'call' else
                       (o[0], o[1], library.swap(o[2], put), library.swap(o[3], put)) if o[0] == 'copy' else o)
        if b.cond:
            i = len(b.ops)
            put = lambda e: puts.get((b.key, i, p, e[1])) if e[0] == 'ld' and (p := place(e[2])) is not None else None
            b.cond = [library.swap(e, put) for e in b.cond] if isinstance(b.cond, list) else library.swap(b.cond, put)
        b.ops = new
    w.scan()


def randoms(w):
    """A number from 0 to 1, a number below another: getU32() and what is done with its result right away."""
    source = next((a for a, f in w.db.at.items() if f['cls'] == 'sead::Random' and f['name'] == 'getU32'), None)
    if source is None or w.f.addr == source:
        return

    def once(v):
        return len(w.defs.get(v, ())) == 1 and len(w.uses.get(v, ())) == 1

    def number(e):
        if e[0] == 'w' and len(w.defs.get(e, ())) == 1:
            b, i = w.at[w.defs[e][0]]
            return next((number(x) for v, x in b.ops[i][1] if v == e), e) if b.ops[i][0] == 'set' else e
        return e

    def kind(e, cur, now):
        """What an expression makes of the number so far: 'u' it is still the same, 'f' as a float, ('F',) from 0 to 1, ('U', max) below another."""
        if e == cur:
            return now
        if e[0] in ('flt', 'bits', 'u2f'):
            return {'u': 'f' if e[0] == 'u2f' else 'u'}.get(kind(e[1], cur, now)) if now == 'u' else None
        pair = e if e[0] == 'f*' else e[1] if e[0] == 'hi' and e[1][0] == 'umul' else None
        for a, b in ((pair[1], pair[2]), (pair[2], pair[1])) if pair else ():
            k = kind(a, cur, now)
            if k == 'f' and e[0] == 'f*' and number(b) == ('flt', c(0x2F800000)):
                return 'F',
            if k == 'u' and e[0] == 'hi':
                return 'U', b
        return None

    for b in w.each():
        for i, o in enumerate(b.ops):
            if o[0] != 'call' or o[1] != c(source):
                continue
            cur, now, gone, made = o[4].get(('r', 0)), 'u', [], set()
            for j in range(i + 1, len(b.ops)):
                if cur is None or not once(cur):
                    break
                q = b.ops[j]
                if q[0] != 'set' or not any(cur in flow.walk(e) for _, e in q[1]):
                    if any(cur in flow.walk(e) for e in flow.exprs(q) if isinstance(e, tuple)):
                        break
                    made |= {v for v, _ in q[1]} if q[0] == 'set' else set(q[4].values()) if q[0] == 'call' else set()
                    continue
                used = [(v, e) for v, e in q[1] if w.uses.get(v)]
                k = kind(used[0][1], cur, now) if len(used) == 1 else None
                if k is None:
                    break
                gone.append(j)
                if isinstance(k, str):
                    cur, now = used[0][0], k
                    continue
                if k[0] == 'U' and any(x[0] == 'ld' or x[0] == 'w' and x in made for x in flow.walk(k[1])):
                    break
                call, reg = (GET_F32, ('s', 0)) if k[0] == 'F' else (GET_U32, ('r', 0))
                b.ops[i] = ('call', c(call), [o[2][0], *k[1:]], BIT[reg], {reg: used[0][0]})
                for x in gone:
                    b.ops[x] = ('set', [])
                break
    w.scan()


def strings(w):
    """f(SafeString(text)): a text object made on the stack for a call. What is in it when the call comes is looked up along every way there."""
    table = next((t for t, n in w.db.table.items() if n == 'sead::SafeString'), None)
    if table is None:
        return
    flow.preds(w.blocks)
    where = lambda e: (e[1], 0) if e[0] == 'buf' else (e[1][1], e[2][1]) if e[0] == '+' and e[1][0] == 'buf' and e[2][0] == 'c' else None

    def full(e, n=0):
        x = w.one(e) if e[0] == 'w' else None
        return full(x, n + 1) if x and x[0] in ('w', 'c', 'buf', '+') and n < 8 else e
    spots, words = collections.defaultdict(list), 0                         # offset on the stack -> what touches it: (block, index, how, which operand)
    blocks = {}
    for b in w.each():
        blocks[b.key] = b
        for i, o in enumerate(b.ops):
            es = [o[2], o[3]] if o[0] in ('st', 'copy') else [e for _, e in o[1]] if o[0] == 'set' else [o[1], *o[2]] if o[0] == 'call' else list(o[2]) if o[0] == 'raw' else []
            for j, e in enumerate(es):
                e = full(e)
                p = where(e)
                if p and o[0] != 'set':
                    spots[p[0] + p[1]].append((b.key, i, 'st' if o[0] == 'st' and j == 0 else 'arg' if o[0] == 'call' and j else '?', j))
                    words += o[0] == 'st' and o[1] == 'w' and j == 0 and full(o[3]) == c(table)
                elif not p:
                    for x in flow.walk(e):
                        if x[0] == 'ld' and (q := where(full(x[2]))):
                            spots[q[0] + q[1]].append((b.key, i, '?', j))
    if not words:
        return
    n, changed, extra = 0, {}, collections.defaultdict(list)                # changed: (block, index) -> operation; extra: what comes before one

    flowing = lambda e: e[1][2][0] in 'sD' if e[0] == 'w' else e[0] in FLOATS

    def only_looks(o, j):
        """Whether a call leaves the text object that it gets alone."""
        f = w.callee(o)
        if not f:
            return False
        i = sum(1 for a in o[2][:j - 1] if not flowing(a))                  # which of the whole numbers and addresses
        ps = [('ptr', ('class', f['cls']))] * (not f['static']) + [t for _, t in f['ps']]
        if f['ret'][0] == 'class' and w.db.size(f['ret']) > 4 or any(t[0] == 'class' or t[1:2] == (8,) for t in ps):
            return False
        t = next(iter([t for t in ps if t[0] != 'float'][i:]), None)
        return bool(t) and t[0] in ('ptr', 'ref') and t[1] == ('class', 'sead::SafeString')
    for at in sorted(spots):
        here = [(b, i, k, how, j) for k in (0, 4) for b, i, how, j in spots.get(at + k, ())]
        args = [x for x in here if x[3] == 'arg' and x[2] == 0]
        if not args or not any(x[3] == 'st' and x[2] == 0 and full(blocks[x[0]].ops[x[1]][3]) == c(table) for x in here):
            continue
        by = collections.defaultdict(list)
        for x in sorted(here, key=lambda x: (x[1], x[2])):
            by[x[0]].append(x)

        def defs(b, i, k):
            """The operations that a word of the object may come from, or None."""
            out, seen, todo = set(), set(), [(b, i)]
            while todo:
                b, i = todo.pop()
                for x in reversed(by.get(b, ())):
                    if x[1] >= i:
                        continue
                    o = blocks[b].ops[x[1]]
                    if x[3] == 'st' and x[2] == k:
                        if o[1] != 'w':
                            return None
                        out.add((b, x[1]))
                        break
                    if x[3] == 'arg' and (x[2] != 0 or not only_looks(o, x[4])) or x[3] == '?' and o[0] != 'set':
                        return None
                else:
                    before = blocks[b].preds
                    if not before:
                        return None
                    for p in before:
                        p = getattr(p, 'key', p)
                        if p not in seen:
                            seen.add(p)
                            todo.append((p, 1 << 30))
            return out
        done = set()
        for b, i, _, _, j in args:
            o = blocks[b].ops[i]
            if not only_looks(o, j):
                continue
            head, top = defs(b, i, 0), defs(b, i, 4)
            if not head or not top or any(full(blocks[x].ops[y][3]) != c(table) for x, y in head):
                continue
            values = {blocks[x].ops[y][3] for x, y in top}
            v = next(iter(values))
            if len(values) > 1 or not (full(v)[0] in ('c', 'buf') or v[0] == 'w' and len(w.defs.get(v, ())) + (v[1][0] == 'in') == 1):
                v = ('w', (b, 5000 + n, ('r', 0)))
                n += 1
                for x, y in top:
                    extra[x, y].append(('set', [(v, blocks[x].ops[y][3])]))
            elif full(v)[0] == 'c':
                v = full(v)
            o = changed.get((b, i), o)
            changed[b, i] = ('call', o[1], [('str', v) if q == j - 1 else a for q, a in enumerate(o[2])], *o[3:])
            done.add((b, i, j))
        if not done:
            continue

        def needed(b, i, k):
            """Whether anything still looks at what is stored there."""
            seen, todo = set(), [(b, i)]
            while todo:
                b, i = todo.pop()
                for x in by.get(b, ()):
                    if x[1] <= i or (x[0], x[1], x[4]) in done:
                        continue
                    if x[3] == 'st' and x[2] == k or x[3] == 'arg' and x[2] == 0 and x[4] == 1 and (f := w.callee(blocks[b].ops[x[1]])) and f['kind'] == 'ctor':
                        break
                    if x[3] != 'st' and (x[2] == k or x[2] == 0 and x[3] == 'arg'):
                        return True
                else:
                    for p in blocks[b].next():
                        if p not in seen and p in blocks:
                            seen.add(p)
                            todo.append((p, -1))
            return False
        for b, i, k, how, _ in here:
            if how == 'st' and blocks[b].ops[i][1] == 'w' and not needed(b, i, k):
                changed[b, i] = ('set', [])
    for b in w.each():
        new = []
        for i, o in enumerate(b.ops):
            new += extra.get((b.key, i), []) + [changed.get((b.key, i), o)]
        b.ops = [o for o in new if o != ('set', [])]
    w.scan()


def texts(w):
    """new (place) SafeString(text): the two words of a text object that something else has inside, or that is a variable."""
    table = next((t for t, n in w.db.table.items() if n == 'sead::SafeString'), None)
    if table is None or w.me and w.me['kind'] == 'ctor' and w.me['cls'].startswith('sead::'):
        return

    def full(e, n=0):
        x = w.one(e) if e[0] == 'w' and n < 8 else None
        if x and x[0] in ('w', 'c', 'buf', '+'):
            return full(x, n + 1)
        return plus(full(e[1], n + 1), e[2][1]) if e[0] == '+' and e[2][0] == 'c' and e[1][0] == 'w' else e
    for b in w.each():
        stores = {}                                                         # address -> index of the last store there, while nothing else happened
        for i, o in enumerate(b.ops):
            if o[0] == 'set':
                if any(x[0] == 'ld' for _, e in o[1] for x in flow.walk(e)):
                    stores = {a: j for a, j in stores.items() if a[0] == 'c' and all(x[2][0] == 'c' and x[2] != a and x[2] != plus(a, 4) for _, e in o[1] for x in flow.walk(e) if x[0] == 'ld')}
                continue
            if o[0] != 'st':
                stores = {}
                continue
            a = full(o[2])
            if o[1] != 'w':
                stores = {}
                continue
            for first in (a, plus(a, -4)):
                j = stores.get(plus(first, 4) if first == a else first)
                head, text = (i, j) if first == a else (j, i)
                if j is not None and full(b.ops[head][3]) == c(table) and (first == a or full(b.ops[j][3]) == c(table)):
                    b.ops[i] = ('call', c(SAFE_STRING), [b.ops[head][2], b.ops[text][3]], 0, {})
                    b.ops[j] = ('set', [])
                    stores = {x: y for x, y in stores.items() if y != j}
                    break
            else:
                stores[a] = i
    for b in w.each():
        b.ops = [o for o in b.ops if o != ('set', [])]
    w.scan()


def copied_strings(w, tables, value):
    """FixedSafeString<N> name(from); on the stack: its pointer, its size, the end, the parent's table, the copy, its own table."""
    names_ = {t: n for t, n in w.db.table.items()}
    changed = False
    for b in w.each():
        for i, o in enumerate(b.ops):
            if o[0] != 'call' or o[1] != c(library.COPY) or not isinstance(p := value(o[2][0]), tuple):
                continue
            at, before, after = p[1], [(b, j) for j in range(i)], [(b, j) for j in range(i + 1, len(b.ops))]
            x = b
            while len(before) < 60 and len(x.preds) == 1 and (y := w.blocks[x.preds[0] if not hasattr(x.preds[0], 'key') else x.preds[0].key]).term[0] == 'go' and y is not b:
                x, before = y, [(y, j) for j in range(len(y.ops))] + before
            x = b
            while len(after) < 60 and x.term[0] == 'go' and len((y := w.blocks[x.term[1]]).preds) == 1 and y is not b:
                x, after = y, after + [(y, j) for j in range(len(y.ops))]
            own = None
            for x, j in after:
                q = x.ops[j]
                if q[0] == 'st' and value(q[2]) == p:
                    own = (x, j) if value(q[3]) in tables and 'SafeStringBase<' not in names_[value(q[3])] else None
                    break
                if q[0] not in ('set', 'st'):
                    break
            if not own:
                continue
            v = value(own[0].ops[own[1]][3])
            n, one = tables[v], 2 if '::W' in names_[v] else 1
            ch, seen = 'u16' if one == 2 else 'u8', {}
            for x, j in reversed(before):
                q = x.ops[j]
                if q[0] not in ('set', 'st'):
                    break
                if q[0] != 'st' or not isinstance(r := value(q[2], at, n), tuple):
                    continue
                k, put = r[1] - at, value(q[3], at, n)
                part = 'text' if (q[1], k, put) == ('w', 4, ('at', at + 12)) else 'size' if (q[1], k, put) == ('w', 8, n) else 'end' if (q[1], k, put) == (ch, 12 + (n - 1) * one, 0) else \
                    'begin' if (q[1], k, put) == (ch, 12, 0) else 'parent' if q[1] == 'w' and not k and 'FixedSafeStringBase<' in names_.get(put, '') else None
                if part and part not in seen:
                    seen[part] = x, j
            size = 12 + (n * one + 3 & ~3)
            if not {'text', 'size', 'end'} <= set(seen):
                continue
            if at > -0x1000:
                w.solid[at] = size
            if (at, at + size) not in w.regions or 'Format' in names_[v] or one == 2:
                continue
            for x, j in [*seen.values(), own]:
                x.ops[j] = ('set', [])
            b.ops[i] = ('call', c(0xD2000000 + v - 0x100000), [('buf', at), o[2][1]], 0, {})
            changed = True
    if changed:
        for b in w.each():
            b.ops = [o for o in b.ops if o != ('set', [])]
        w.scan()


def fixed_strings(w, again=False):
    """FixedSafeString<N> name; on the stack. w.solid: {where they begin: how big they are}, for the next time that the stack is divided."""
    tables = {t: int(n.split('<')[1][:-1]) for t, n in w.db.table.items() if 'FixedSafeString' in n and '<' in n}
    w.solid = w.solid if again else {}
    makers = {a for a, f in w.db.at.items() if f['name'] == 'formatV' and f['cls'].startswith('sead::')}
    parent = {a for a, f in w.db.at.items() if f['kind'] == 'ctor' and f['cls'] in ('sead::BufferedSafeString', 'sead::WBufferedSafeString')}

    def value(e, at=None, size=0, n=0):
        """A place on the stack as ('at', offset), a number as itself. at: where a string is whose first words are known by now."""
        if n > 12:
            return None
        go = lambda x: value(x, at, size, n + 1)
        if e[0] == 'c':
            return (e[1] ^ 1 << 31) - (1 << 31)
        if e[0] == 'buf':
            return 'at', e[1]
        if e[0] == 'w':
            x = w.one(e)
            return go(x) if x else None
        if e[0] in ('+', '-') and len(e) == 3:
            a, b = go(e[1]), go(e[2])
            if e[0] == '-':
                b = -b if isinstance(b, int) else None
            if isinstance(a, int):
                a, b = b, a
            return None if a is None or not isinstance(b, int) else a + b if isinstance(a, int) else ('at', a[1] + b)
        if e[0] == 'ld' and e[1] == 'w' and at is not None:
            return {('at', at + 4): ('at', at + 12), ('at', at + 8): size}.get(go(e[2]))
        return None

    def simple(e, b, i, n=0):
        """A format that asks for nothing more, as an expression."""
        if n > 8:
            return None
        if e[0] == 'c':
            s = w.game.bytes(e[1], 256) if 0x100000 <= e[1] < 0x7F0000 else b''
            return e if s and b'%' not in s.split(b'\0\0' if s[1:2] == b'\0' else b'\0')[0] else None
        if e[0] == 'w':
            x = w.one(e)
            if x and x[0] in ('w', 'c', 'ld', '?'):
                r = simple(x, b, i, n + 1)
                return e if r and x[0] == '?' else r
            ds = w.defs.get(e, ())
            vs = [x for k, j in (w.at[d] for d in ds) if k.ops[j][0] == 'set' for t, x in k.ops[j][1] if t == e]
            return e if len(vs) == len(ds) > 1 and all(simple(x, b, i, n + 1) for x in vs) else None
        if e[0] == '?':
            return e if all(simple(x, b, i, n + 1) for x in e[2:]) else None
        if e[0] == 'ld' and e[1] == 'w' and isinstance(p := value(e[2]), tuple):
            for q in reversed(b.ops[:i]):
                if q[0] == 'st' and q[1] == 'w' and value(q[2]) == p:
                    return simple(q[3], b, i, n + 1)
        return None
    if again:
        return copied_strings(w, tables, value)
    for b in w.each():
        for i, o in enumerate(b.ops):
            if o[0] != 'st' or o[1] != 'w' or (v := value(o[3])) not in tables or not isinstance(p := value(o[2]), tuple):
                continue
            at, n, seen, one = p[1], tables[v], {'table': i}, 2 if '::W' in w.db.table[v] else 1
            if at < 0 and (at > -0x1000 or not at % 4):                     # one object, whatever follows (a variable that shares its place has 1000 added)
                w.solid.setdefault(at if at > -0x1000 else -(-at & 0xFFF), 12 + n * one + 3 & ~3)
            ch = 'u16' if one == 2 else 'u8'
            for j in range(max(0, i - 16), min(len(b.ops), i + 17)):
                q = b.ops[j]
                if q[0] == 'call' and q[1][0] == 'c' and q[1][1] & ~1 in parent and [value(x) for x in q[2][:3]] == [('at', at), ('at', at + 12), n]:
                    seen.update(text=j, size=j, end=j)                      # the parent's constructor, called
                    continue
                if q[0] != 'st' or not isinstance(p := value(q[2], at, n), tuple):
                    continue
                part = {('w', 4, ('at', at + 12)): 'text', ('w', 8, n): 'size', (ch, 12 + (n - 1) * one, 0): 'end', (ch, 12, 0): 'begin'}.get((q[1], p[1] - at, value(q[3], at, n)))
                if part:
                    seen[part] = j
            if len(seen) < 5 or any(b.ops[j][0] == 'call' and j != seen['text'] for j in range(min(seen.values()), max(seen.values()))):
                continue
            given, code = [], 0xD1000000
            if 'Format' in w.db.table[v]:                    # made from a text right after
                j = next((j for j in range(max(seen.values()), len(b.ops)) if b.ops[j][0] == 'call'), None)
                q = b.ops[j] if j else None
                if not q or q[1][0] != 'c' or q[1][1] & ~1 not in makers or len(q[2]) != 3 or value(q[2][0]) != ('at', at) or not (text := simple(q[2][1], b, j)):
                    code = 0xD3000000
                else:
                    given, home = [text], value(q[2][2])
                    seen['call'] = j
                    for m in range(j):                                      # where the text was for the function that takes any number of arguments
                        if home and b.ops[m][0] == 'st' and b.ops[m][1] == 'w' and value(b.ops[m][2]) == ('at', home[1] - 4):
                            seen['home'] = m
            w.solid[at] = 12 + (n * one + 3 & ~3)
            if (at, at + w.solid[at]) not in w.regions:
                continue
            for j in seen.values():
                b.ops[j] = ('set', [])
            b.ops[max(seen.values())] = ('call', c(code + v - 0x100000), [('buf', at), *given], 0, {})
    for b in w.each():
        b.ops = [o for o in b.ops if o != ('set', [])]
    w.scan()
