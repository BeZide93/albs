"""The library's functions for texts (include/System/SafeString.hpp), which the compiler puts whole into those that use them:
found in a function's flow and written as calls again.
"""
import collections

import flow
from arm import c, plus

LIMIT = 0x40000
CSTR, LENGTH, COPY, APPEND, EQUAL, LENGTH_OF = (0xD0000030 + 4 * i for i in range(6))      # what stands for their addresses, for they have none
SKIP = ('set', [])


def swap(e, f):
    """An expression with some of its parts replaced, from outside in."""
    x = f(e)
    return x if x is not None else flow.fold((e[0], *(swap(y, f) if isinstance(y, tuple) else y for y in e[1:]))) if e[0] not in ('w', 'c', 'buf', 'r', 's', 'k') else e


def functions():
    """{what stands for its address: a function's declaration}"""
    out = {}
    for d, w, ch in ((0, '', ('int', 1, False, 'char')), (0x100, 'W', ('int', 2, False, 'char16'))):
        text, a = f'sead::{w}SafeString', {'m': '', 'fixed': [], 'static': False, 'virtual': False, 'kind': '', 'const': False, 'inline': True, 'variadic': False, 'file': 'System/SafeString.hpp'}
        other = [('other', ('ref', ('class', text)))]
        out.update({CSTR + d: {**a, 'cls': text, 'name': 'cstr', 'ps': [], 'ret': ('ptr', ch)},
                    LENGTH + d: {**a, 'cls': text, 'name': 'calcLength', 'ps': [], 'ret': ('int', 4, True, 's32')},
                    LENGTH_OF + d: {**a, 'cls': text, 'name': 'calcLength', 'static': True, 'ps': [('string', ('ptr', ch))], 'ret': ('int', 4, True, 's32')},
                    COPY + d: {**a, 'cls': f'sead::{w}BufferedSafeString', 'name': 'copy', 'ps': other, 'fixed': [True], 'ret': ('void',)},
                    APPEND + d: {**a, 'cls': f'sead::{w}BufferedSafeString', 'name': 'append', 'ps': other, 'fixed': [True], 'ret': ('void',)},
                    EQUAL + d: {**a, 'cls': text, 'name': 'isEqual', 'ps': other, 'fixed': [True], 'ret': ('int', 1, False, 'bool')}})
    return out


class Finder:
    def __init__(self, w):
        self.w = w
        self.ends = {a for a, f in w.db.at.items() if f['name'] == 'assureTermination' and f['cls'].startswith('sead::')}
        self.tables = {t for t, n in w.db.table.items() if 'SafeString' in n}

    def full(self, e, n=0):
        """A value as far as it is known: through variables that are set once."""
        if e[0] == 'w' and n < 12:
            x = self.w.one(e)
            return self.full(x, n + 1) if x and x[0] in ('w', 'c', 'buf', '+', 'ld') else e
        if e[0] == '+' and n < 12:
            a, b = self.full(e[1], n + 1), self.full(e[2], n + 1)
            if a[0] == 'c':
                a, b = b, a
            return plus(a, b[1]) if b[0] == 'c' else ('+', a, b)
        if e[0] == 'ld' and n < 12:
            return 'ld', e[1], self.full(e[2], n + 1)
        return e

    def test(self, b):
        """(condition, left, right) that a block ends with."""
        if b.term[0] != 'if' or not b.ops or b.ops[-1][0] != 'set':
            return None
        s = {v[1][2]: e for v, e in b.ops[-1][1] if v[1][2][0] == 'F'}
        return (b.term[1], s[('F', 0)], s[('F', 1)]) if len(b.ops[-1][1]) == 2 and ('F', 0) in s and ('F', 1) in s else None

    def ending(self, o):
        """The object, if this asks a text to end itself."""
        if o[0] != 'call' or not o[2]:
            return None
        t = self.full(o[1])
        if t[0] == 'c' and t[1] & ~1 in self.ends or t[0] == 'ld' and t[2][0] == 'c' and t[2][1] - 8 in self.tables:
            return self.full(o[2][0])
        x = self.full(o[2][0])
        return x if t == ('ld', 'w', plus(('ld', 'w', x), 8)) else None

    def length(self, h):
        """The loop that counts a text's characters, from its head: (before, blocks, after, count, text, size of a character)."""
        w, t = self.w, self.test(h)
        if not t or t[0] not in ('eq', 'ne') or self.full(t[2]) != c(0) or any(o[0] != 'set' for o in h.ops):
            return None
        ch = self.known(t[1])
        if ch[0] != 'ld' or ch[1] not in ('u8', 's8', 'u16'):
            return None
        done, step = h.term[2:] if t[0] == 'eq' else h.term[:1:-1]
        s = w.blocks[step]
        u = self.test(s)
        if not u or u[0] not in ('le', 'gt') or self.full(u[2]) != c(LIMIT) or len(s.ops) != 2:
            return None
        again, over = s.term[2:] if u[0] == 'le' else s.term[:1:-1]
        i, wide = u[1], ch[1] == 'u16'
        if again != h.key or s.ops[0] != ('set', [(i, ('+', i, c(1)))]):
            return None
        at = self.known(ch[2])
        step = ('<<', i, c(1)) if wide else i
        p = next((x for x in at[1:] if x != step), None) if at[0] == '+' and step in at[1:] else None
        if p is None:
            return None
        zero, l = w.blocks[over], w.blocks[done]
        v = self.test(l)
        if v and v[0] in ('le', 'gt') and v[1] == i and self.full(v[2]) == c(LIMIT) and len(l.ops) == 1:
            after, z = l.term[2:] if v[0] == 'le' else l.term[:1:-1]
            if z != over:
                return None
        else:
            return None
        before = [b for b in h.preds if b is not s]
        if len(before) != 1 or len(zero.ops) != 1 or zero.term != ('go', after) or zero.ops[0][0] != 'set' or zero.ops[0][1][0][0] != i or self.full(zero.ops[0][1][0][1]) != c(0):
            return None
        return before[0], [h, s, l, zero], after, i, p, wide

    def known(self, e):
        """The expression behind a variable that is set once, and nothing deeper."""
        while e[0] == 'w' and (x := self.w.one(e)):
            e = x
        return e

    def equal(self, h):
        """The loop that compares two texts, from its head: (before, blocks, both, yes, no)."""
        w, t = self.w, self.test(h)
        if not t or t[0] not in ('eq', 'ne') or any(o[0] != 'set' for o in h.ops):
            return None
        x, y = self.known(t[1]), self.known(t[2])
        if x[0] != 'ld' or y[0] != 'ld' or x[1] not in ('u8', 's8') or x[2][0] != '+' or y[2][0] != '+':
            return None
        no, on = h.term[2:] if t[0] == 'ne' else h.term[:1:-1]
        m = w.blocks[on]
        u = self.test(m)
        if not u or u[0] not in ('eq', 'ne') or self.full(u[2]) != c(0) or self.known(u[1]) not in (x, y) or any(o[0] != 'set' for o in m.ops):
            return None
        yes, step = m.term[2:] if u[0] == 'eq' else m.term[:1:-1]
        s = w.blocks[step]
        v = self.test(s)
        if not v or v[0] not in ('le', 'gt') or self.full(v[2]) != c(LIMIT) or len(s.ops) != 2:
            return None
        again, over = s.term[2:] if v[0] == 'le' else s.term[:1:-1]
        i = v[1]
        if again != h.key or over != no or s.ops[0] != ('set', [(i, ('+', i, c(1)))]) or i not in x[2][1:] or i not in y[2][1:]:
            return None
        both = [next(a for a in e[2][1:] if a != i) for e in (x, y)]
        before = [b for b in h.preds if b is not s]
        return (before[0], [h, m, s], both, yes, no) if len(before) == 1 else None

    def quiet(self, b, i, j):
        """Nothing between two operations of a block changes memory that isn't on the stack."""
        return all(o[0] == 'set' or o[0] == 'st' and self.full(o[2])[0] == 'buf' or o == SKIP for o in b.ops[i + 1:j])

    def asked(self, b, p, end):
        """(index, object) of the call after which a text was read whose characters start at p."""
        e = self.full(p)
        if e[0] != 'ld' or e[1] != 'w':
            return None
        for i in range(end - 1, -1, -1):
            o = b.ops[i]
            if o[0] == 'set' or o == SKIP:
                continue
            if o[0] == 'st' and self.full(o[2]) != e[2]:
                continue
            x = self.ending(o)
            return (i, x, o[2][0]) if x is not None and plus(x, 4) == e[2] else None
        return None

    def rewrite(self):
        w, some = self.w, True
        while some:
            some = False
            for h in list(w.each()):
                if h.key not in w.blocks:
                    continue
                if hit := self.length(h):
                    b, gone, after, i, p, wide = hit
                    k = next((k for k in range(len(b.ops) - 1, -1, -1) if b.ops[k][0] == 'set' and any(x == i for x, _ in b.ops[k][1])), None)
                    if k is None or b.term[0] != 'go' or self.full(dict(b.ops[k][1])[i]) != c(0) or any(o[0] in ('call', 'raw') for o in b.ops[k + 1:]):
                        continue
                    asked = self.asked(b, p, len(b.ops))
                    b.ops[k] = ('set', [x for x in b.ops[k][1] if x[0] != i])
                    if asked:
                        b.ops[asked[0]] = SKIP
                        new = ('call', c(LENGTH + 0x100 * wide), [asked[2]], 1, {('r', 0): i})
                    else:
                        new = ('call', c(LENGTH_OF + 0x100 * wide), [p], 1, {('r', 0): i})
                    b.ops.append(new)
                    b.term, b.cond = ('go', after), None
                    self.leave(gone)
                    some = True
                elif hit := self.equal(h):
                    b, gone, (p, q), yes, no = hit
                    if self.same(b, gone, p, q, yes, no):
                        some = True
        self.copies()
        self.appends()
        self.asks()
        for b in w.each():
            b.ops = [o for o in b.ops if o != SKIP]
        w.scan()

    def leave(self, gone):
        w = self.w
        seen, todo = {w.order[0]}, [w.order[0]]                             # only what is still come to
        while todo:
            for k in w.blocks[todo.pop()].next():
                if k not in seen:
                    seen.add(k)
                    todo.append(k)
        for k in [k for k in w.blocks if k not in seen]:
            del w.blocks[k]
        flow.preds(w.blocks)
        w.order = [k for k in w.order if k in w.blocks]
        w.scan()

    def same(self, b, gone, p, q, yes, no):
        """a.isEqual(b), with the question in front whether both are one."""
        w = self.w
        if b.term != ('go', gone[0].key) or len(b.preds) != 1 or any(o[0] != 'set' for o in b.ops):
            return False
        f = b.preds[0]
        t = self.test(f)
        if not t or t[0] not in ('eq', 'ne') or f.term[2 if t[0] == 'eq' else 3] != yes or f.term[3 if t[0] == 'eq' else 2] != b.key:
            return False
        x, y = self.full(t[1]), self.full(t[2])
        if {x, y} != {self.full(p), self.full(q)} or x[0] != 'ld' or y[0] != 'ld':
            return False
        calls = []
        for i in range(len(f.ops) - 2, -1, -1):
            o = f.ops[i]
            if (e := self.ending(o)) is not None:
                calls.append((i, e, o))
                if len(calls) == 3:
                    break
            elif o[0] not in ('set', 'st') and o != SKIP or o[0] == 'st' and self.full(o[2])[0] != 'buf' and self.full(o[2])[0] != '+':
                return False
        if len(calls) != 3 or {plus(e, 4) for _, e, _ in calls[:2]} != {x[2], y[2]} or calls[2][1] not in (calls[0][1], calls[1][1]):
            return False
        r = calls[0][2][4][('r', 0)]
        for i, _, _ in calls:
            f.ops[i] = SKIP
        one, two = (o for _, _, o in sorted(calls[:2], key=lambda x: x[1] != calls[2][1]))      # the first call is for the object itself
        ask = f.ops.pop()
        f.ops.append(('call', c(EQUAL), [one[2][0], two[2][0]], 1, {('r', 0): r}))
        f.ops.append(('set', [(v, r if v[1][2] == ('F', 0) else c(0)) for v, _ in ask[1]]))
        f.term = ('if', 'ne', yes, no)
        flag = {v[1][2]: v for v, _ in ask[1]}
        f.cond = ('cond', 'ne', 'cmp', flag[('F', 0)], flag[('F', 1)])
        self.leave([b, *gone])
        return True

    def copies(self):
        """to.copy(from) and to.append(from): what is done with a length right after it has been counted."""
        w = self.w
        for b in list(w.each()):
            if b.key not in w.blocks or not b.ops or b.ops[-1][0] != 'call' or b.ops[-1][1] != c(LENGTH) or b.term[0] != 'go':
                continue
            source, n = b.ops[-1][2][0], b.ops[-1][4][('r', 0)]
            j = w.blocks[b.term[1]]
            if len(j.preds) != 1:
                continue
            t = self.test(j)                                                # if (size <= n) n = size - 1;
            if not t or any(o[0] != 'set' for o in j.ops) or n not in t[1:]:
                continue
            size = t[2] if t[1] == n else t[1]
            less = {'le': t[2] == n, 'ge': t[1] == n, 'gt': None, 'lt': None}.get(t[0])
            if not less:
                continue
            cut, on = w.blocks[j.term[2]], w.blocks[j.term[3]]
            if cut.term != ('go', on.key) or len(cut.ops) != 1 or cut.ops[0] != ('set', [(n, ('+', size, c(0xFFFFFFFF)))]) or len(on.preds) != 2:
                continue
            full = self.full(size)
            if full[0] == 'ld' and full[1] == 'w':                          # nothing is in it yet
                to = plus(full[2], -8)
            elif full[0] == 'c':
                to = None
            else:
                continue
            k = [i for i, o in enumerate(on.ops) if o[0] not in ('set',)][:3]
            if len(k) < 3 or self.ending(on.ops[k[0]]) != self.full(source):
                continue
            m, z = on.ops[k[1]], on.ops[k[2]]
            if m[0] != 'call' or m[1][0] != 'c' or w.game.helpers.get(m[1][1] & ~1) != 'copy' or len(m[2]) != 3 or self.known(m[2][2]) != n:
                continue
            start = self.full(m[2][0])
            if to is None:
                to = plus(start, -12)
                if (to[0] != 'buf' or w.solid.get(to[1]) != 12 + (full[1] + 3 & ~3)):
                    continue
            elif start != ('ld', 'w', plus(to, 4)) and not (start == plus(to, 12) and to[0] == 'buf'):
                continue
            if self.full(m[2][1]) != ('ld', 'w', plus(self.full(source), 4)) or z[0] != 'st' or z[1] != 'u8' or self.full(z[3]) != c(0) or self.full(z[2]) != self.full(('+', m[2][0], n)):
                continue
            after = [on.ops[k[2] + 1:], *(x.ops for x in w.each() if x not in (b, j, cut, on))]
            if any(n in flow.leaves(e, ('w',)) for ops in after for o in ops for e in flow.exprs(o)):
                continue
            b.ops[-1] = ('call', c(COPY), [to, source], 0, {})
            for i in range(len(b.ops) - 2, -1, -1):                         # right after it was made: with that text from the start
                o = b.ops[i]
                if o[0] == 'call' and o[1][0] == 'c' and o[1][1] >> 24 == 0xD1 and o[2] == [to]:
                    b.ops[i], b.ops[-1] = SKIP, ('call', c(o[1][1] + 0x1000000), [to, source], 0, {})
                    break
                if o[0] != 'set' and not (o[0] == 'call' and o[1][0] == 'c' and o[1][1] >> 28 == 13):
                    break
            rest = [o for o in j.ops[:-1] + on.ops[:k[2]] if o[0] == 'set'] + on.ops[k[2] + 1:]
            on.ops = rest
            b.term = ('go', on.key)
            self.leave([j, cut])

    def appends(self):
        """to.append(from) and to.append(character)."""
        w = self.w
        at = lambda k: w.blocks[k]
        for b in list(w.each()):
            if b.key not in w.blocks or not b.ops or b.ops[-1][0] != 'call' or b.ops[-1][1] != c(LENGTH) or b.term[0] != 'go':
                continue
            to, end = self.full(b.ops[-1][2][0]), b.ops[-1][4][('r', 0)]
            # if (at < 0) at = 0;
            j = at(b.term[1])
            t = self.test(j)
            if len(j.preds) != 1 or not t:
                continue
            here = {end} | {v for o in j.ops if o[0] == 'set' for v, e in o[1] if self.full(e) == end}
            if t[0] in ('lt', 'ge') and self.full(t[2]) == c(0) and t[1] in here:
                zero, on = (at(j.term[2]), at(j.term[3])) if t[0] == 'lt' else (at(j.term[3]), at(j.term[2]))
                if len(zero.ops) != 1 or zero.term != ('go', on.key) or zero.ops[0][0] != 'set' or len(zero.ops[0][1]) != 1 or self.full(zero.ops[0][1][0][1]) != c(0) or len(on.preds) != 2:
                    continue
                start, blocks = zero.ops[0][1][0][0], [j, zero, on]
            else:
                start, on, blocks = None, j, [j]
            if start is None or not on.ops or on.ops[-1][0] != 'call' or on.ops[-1][1] != c(LENGTH) or on.term[0] != 'go' or any(o[0] not in ('set',) for o in j.ops + on.ops[:-1]):
                continue
            source, n = on.ops[-1][2][0], on.ops[-1][4][('r', 0)]
            k = at(on.term[1])
            t = self.test(k)                                                # if (room <= n) n = room - 1;
            if not t or len(k.preds) != 1 or t[0] not in ('le', 'ge') or any(o[0] != 'set' for o in k.ops):
                continue
            room = t[1] if t[0] == 'le' else t[2]
            size = self.known(room)
            if (t[2] if t[0] == 'le' else t[1]) != n or size[0] != '-' or size[2] != start or self.full(size[1]) != ('ld', 'w', plus(to, 8)):
                continue
            cut, go = at(k.term[2]), at(k.term[3])
            if len(cut.ops) != 1 or cut.ops[0] != ('set', [(n, ('+', room, c(0xFFFFFFFF)))]) or cut.term != ('go', go.key) or len(go.preds) != 2:
                continue
            t = self.test(go)                                               # if (n > 0)
            if not t or t[0] not in ('gt', 'le') or t[1] != n or self.full(t[2]) != c(0) or len(go.ops) != 1:
                continue
            do, out = (at(go.term[2]), go.term[3]) if t[0] == 'gt' else (at(go.term[3]), go.term[2])
            t = self.test(do)
            calls = [o for o in do.ops if o[0] != 'set']
            if not t or len(do.preds) != 1 or len(calls) != 2 or self.ending(calls[0]) != self.full(source):
                continue
            m = calls[1]
            if m[1][0] != 'c' or w.game.helpers.get(m[1][1] & ~1) != 'copy' or len(m[2]) != 3 or self.known(m[2][2]) != n or self.full(m[2][1]) != ('ld', 'w', plus(self.full(source), 4)):
                continue
            base = self.known(m[2][0])
            if base[0] != '+' or start not in base[1:] or self.full(next(x for x in base[1:] if x != start)) != ('ld', 'w', plus(to, 4)):
                continue
            if t[0] not in ('gt', 'le') or self.full(t[2]) != end or self.known(t[1]) not in (('+', start, n), ('+', n, start)):
                continue
            last, away = (at(do.term[2]), do.term[3]) if t[0] == 'gt' else (at(do.term[3]), do.term[2])
            if away != out or last.term != ('go', out) or [o[0] for o in last.ops if o[0] != 'set'] != ['st'] or len(last.preds) != 1:
                continue
            z = last.ops[-1]
            if z[0] != 'st' or z[1] != 'u8' or self.full(z[3]) != c(0):
                continue
            gone = [j, *blocks[1:], k, cut, go, do, last]
            inside = {v for x in gone for o in x.ops for v in ([v for v, _ in o[1]] if o[0] == 'set' else o[4].values() if o[0] == 'call' else ())} | {end}
            if any(v in inside for x in w.each() if x not in gone and x is not b for o in x.ops for e in flow.exprs(o) for v in flow.leaves(e, ('w',))):
                continue                                                    # something that was worked out in between is needed later
            moved = [o for x in (j, on) for o in x.ops if o[0] == 'set' and any(v in flow.leaves(source, ('w',)) for v, _ in o[1])]
            b.ops[-1:] = [*moved, ('call', c(APPEND), [b.ops[-1][2][0], source], 0, {})]
            b.term = ('go', out)
            self.leave(gone)

    def asks(self):
        """cstr(): a text that is asked to end itself, and then for its first character."""
        w = self.w
        for b in w.each():
            for i, o in enumerate(b.ops):
                if o[0] != 'call' or (x := self.ending(o)) is None:
                    continue
                r, want, some = o[4].get(('r', 0)), ('ld', 'w', plus(x, 4)), False
                if r is None or w.uses.get(r):
                    continue

                def put(e):
                    return r if e[0] == 'ld' and e[1] == 'w' and self.full(e) == want else None
                for j in range(i + 1, len(b.ops)):
                    q = b.ops[j]
                    if q[0] == 'set':
                        new = ('set', [(v, swap(e, put)) for v, e in q[1]])
                    elif q[0] == 'st':
                        new = ('st', q[1], swap(q[2], put), swap(q[3], put))
                    elif q[0] == 'call':
                        new = ('call', swap(q[1], put), [swap(e, put) for e in q[2]], *q[3:])
                    else:
                        break
                    if new != q:
                        b.ops[j], some = new, True
                    if q[0] == 'call' or q[0] == 'st' and self.full(q[2])[0] != 'buf' and self.full(q[2]) == want[2]:
                        break
                if some:
                    b.ops[i] = ('call', c(CSTR + (0x100 if self.wide(o) else 0)), [o[2][0]], 1, {('r', 0): r})

    def wide(self, o):
        return False


def rewrite(w):
    Finder(w).rewrite()
