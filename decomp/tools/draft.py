"""A first version of the source, in the words of our headers: classes, fields, methods, strings.

  draft.py ADDRESS...                 functions as C++, to read or to start from
  draft.py CLASS|TABLE                all functions of a class
  draft.py ... --into FILE            writes them to a file (in build/drafts/: with a header of all made-up classes, to check them)

The better the headers, the better the drafts: give a field its type and name, a function its declaration and its line in
config/names/, and draft again. What is left as field<T>(p, 0x1C) or func_00123456 has no declaration yet.
"""
import collections
import functools
import json
import os
import re
import struct
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import arm  # noqa: E402
import angletext  # noqa: E402
import arraytext  # noqa: E402
import classes  # noqa: E402
import decl  # noqa: E402
import flow  # noqa: E402
import idioms  # noqa: E402
import machines  # noqa: E402
import names  # noqa: E402
import repair  # noqa: E402
import rtti  # noqa: E402
import spots  # noqa: E402
import translate as T  # noqa: E402
from arm import M32, Hard, c, floated  # noqa: E402
from flow import BIT, fold, leaves, rebuild, walk  # noqa: E402
from game import BASE, BSS_END, CONFIG, ROOT, RODATA, RODATA_END, TEXT_END, the_game  # noqa: E402

S32, U32, F32, BOOL = ('int', 4, True, 's32'), ('int', 4, False, 'u32'), ('float', 4), ('int', 1, False, 'bool')
VECTOR3 = ('class', 'sead::Vector3f')
BUFFERED = 'sead::BufferedSafeString',                                     # text: the wide one works on the same address type
NEW_SIZES = {}                                                              # {class: how much room is made for one, where that isn't its size}
MADE = '// made: '                                                      # where a parent or a member was made, while a constructor is being written
ARRAYS = {k: {int(CONFIG[v], 16) for v in vs if CONFIG.get(v)} for k, vs in (('ctor', ('vec_ctor', 'vec_ctor_stub')), ('dtor', ('vec_dtor',)))}      # what makes or unmakes an array of objects
INTS = {'w': S32, 'u8': ('int', 1, False, 'u8'), 's8': ('int', 1, True, 's8'), 'u16': ('int', 2, False, 'u16'), 's16': ('int', 2, True, 's16'), 'f': F32, 'd': ('float', 8)}
SIZE = {'w': 4, 'f': 4, 'd': 8, 'u8': 1, 's8': 1, 'u16': 2, 's16': 2}
s32 = lambda v: (v ^ 1 << 31) - (1 << 31)


def linear(e):
    """An address as {part: how often} and a constant."""
    parts, const = collections.OrderedDict(), 0

    def add(e, n):
        nonlocal const
        k = e[0]
        if k == 'c':
            const += n * e[1]
        elif k == '+':
            add(e[1], n)
            add(e[2], n)
        elif k == '-' and len(e) == 3:
            add(e[1], n)
            add(e[2], -n)
        elif k == '<<' and e[2][0] == 'c' and e[2][1] < 32:
            add(e[1], n << e[2][1])
        elif k == '*' and e[2][0] == 'c':
            add(e[1], n * e[2][1])
        else:
            parts[e] = parts.get(e, 0) + n
    add(e, 1)
    return {p: s32(n & M32) for p, n in parts.items() if n & M32}, const & M32


@functools.lru_cache(None)
def policies():
    """How the translator had to go about the functions that didn't come out right at once."""
    return {int(a, 16): v[2] for a, v in T.results().items() if v[2]}


def literal(t):
    """A string as it stands in the source. The game's Japanese is in Shift-JIS."""
    if t.isascii():
        return json.dumps(t)
    out = []
    for c in t:
        out.append(json.dumps(c)[1:-1] if c.isascii() else ''.join(f'\\{b:03o}' for b in c.encode('cp932')))
    return f'"{"".join(out)}" /* {t} */'


def refer(s, n):
    """A line that has a reference for a pointer, as it has to be."""
    out = []
    for i, x in enumerate(re.split(r'("(?:[^"\\]|\\.)*")', s)):
        if not i & 1:
            x = re.sub(rf'(?<![\w.>]){n}->', f'{n}.', x)
            x = re.sub(rf'(?<![\w)\]])( ?)\*{n}\b(?!\s*\[|\.)', rf'\1{n}\0', x)
            x = re.sub(rf'(?<![\w.>&]){n}\b(?![\w.(\0])', f'&{n}', x).replace(f'&{n}[', f'(&{n})[').replace('\0', '')
        out.append(x)
    return ''.join(out)


def plain_refs(s):
    """*&f(...) is f(...), and (&f(...))->x is f(...).x, for functions that return a reference."""
    s = re.sub(r'(?<![\w)\]])\*&(?=[\w:>.\-]+\()', '', s)
    at = 0
    while (i := s.find('(&', at)) >= 0:
        at, j, deep = i + 2, i, 0
        while j < len(s):
            deep += {'(': 1, ')': -1}.get(s[j], 0)
            if not deep:
                break
            j += 1
        inner = s[i + 2:j]
        if s[j:j + 3] == ')->' and re.fullmatch(r'[\w:>.\-]+\(.*\)', inner) and (i == 0 or not re.match(r'\w', s[i - 1])):
            s, at = s[:i] + inner + '.' + s[j + 3:], i
    return s


@functools.lru_cache(None)
def info_of():
    """{the object that says what a class is: the class}."""
    k = classes.known()
    second = {u for x in k['classes'].values() for u in x['second'].values()}     # a class that is only known as another's second table has no name
    return {int(k['types'][u], 16): t for t, u in rtti.said_by(k).items() if t in k['classes'] and t not in second}


KEEPER = ('w', ('in', 0, ('r', 1)))


class Outline:
    """How deep each line of a function is, and its labels and jumps."""

    def __init__(self, lines):
        self.lines, self.deep, self.labels, self.jumps = lines, [], [], collections.defaultdict(list)
        for i, s in enumerate(lines):
            m = re.match(r'\s*(L\w+):;', s)
            if m:
                self.labels.append((i, m[1]))
            for x in re.findall(r'\bgoto (L\w+);', s) if 'goto' in s else ():
                self.jumps[x].append(i)
            self.deep.append(None if m or not s.strip() else len(s) - len(s.lstrip()))

    def end(self, i, depth):
        """The first line after a line that is less deep."""
        for j in range(i + 1, len(self.deep)):
            if self.deep[j] is not None and self.deep[j] < depth:
                return j
        return len(self.deep)

    def jumped(self, i, depth):
        for j in range(i - 1, -1, -1):
            if self.deep[j] is not None and self.deep[j] < depth:
                if re.match(r'\s*(case |default:)', self.lines[j]):
                    return True
                break
        if not self.labels:
            return False
        end = self.end(i, depth)
        return any(g < i or g >= end for j, x in self.labels if i < j < end for g in self.jumps[x])


class Draft(T.Writer):
    def __init__(self, f, game, sigs, db, policy=None, style='', ends=()):
        self.db, self.style, self.apart = db, style, style != 'plain'
        self.me = db.at.get(f.addr) if style != 'plain' else None           # plain: not a member, so nothing is the compiler's business
        self.cls = self.me['cls'] if self.me and not self.me['static'] else None
        self.extern, self.globals, self.said = {}, {}, {}
        self.spoken = names.locals_().get(f.addr, {}) if style != 'plain' else {}
        self.ends, self.wish, self.solid, self.need, self.least = dict(ends), {}, {}, {}, {}
        self.mentioned = set()
        self.host = db.hosts.get(f.addr) if style != 'plain' else None      # whom a nerve belongs to: it asks its keeper
        super().__init__(f, game, sigs, policies().get(f.addr, '') if policy is None else policy)

    apart_spots = True                                                      # whether variables that share a place on the stack get their own

    # ---- what the compiler spread out

    def prepare(self):
        early = {k: v for k, v in {'value': {}, 'vt': {}, 'kinds': {}, 'whole_ones': set(), 'asfloat': set(), 'bt': {}}.items() if not hasattr(self, k)}     # nothing is known yet
        self.__dict__.update(early)
        self.prepare_()
        for k in early:
            del self.__dict__[k]

    def prepare_(self):
        if self.me and self.me.get('shift'):                                # called through a second parent's table
            this, by = ('w', ('in', 0, ('r', 0))), self.me['shift']
            self.replace(lambda x: arm.plus(x, by) if x == this else x)
        if self.me and self.me['kind'] == 'dtor':
            if self.f.addr in self.db.deletes:
                self.freeing_part()
            self.parents_part()
            self.members_part()
        if self.me and not self.me['kind'] and self.me['ret'] == ('void',):  # what somebody says gives nothing back: a call at the end stays a call
            for b in self.each():
                if b.term[0] == 'ret':
                    b.cond = []
        self.lost_results()
        self.infos, self.said = {}, {}
        if self.style != 'plain':
            asked = rtti.fold(self, info_of())
            self.infos = {o: classes.name(info_of()[o]) for o, _ in asked}
            rtti.casts(self, self.infos)
            for o, k in asked:                                              # asked for early, or for nothing
                b = self.blocks.get(k)
                if b and not any(x == c(o) for e in rtti.exprs(b) for x in flow.walk(e)):
                    a = 0xE0000000 + 4 * len(self.said)
                    self.said[a] = f'{self.infos[o]}::getRuntimeTypeInfoStatic()'
                    b.ops.insert(0, ('call', c(a), [], 0, {}))
        self.scan()
        machines.rewrite(self)
        if self.style != 'plain':
            idioms.randoms(self)
        self.pointers_to_members()
        self.joined()
        self.scan()
        if self.style != 'plain':
            self.minus_ones()
            self.unused()
            self.scan()
        self.was, self.passed_on = {}, {}
        if self.style != 'plain' and self.apart_spots and 'whole' not in self.policy:
            spots.split(self)
            self.scan()
            given, self.spoken = self.spoken, dict(self.spoken)
            for new, old in self.was.items():                               # a place's name is that of all that was there
                if (n := given.get(names.key(old))) and names.key(new) not in given:
                    m, i = n, 1
                    while m in self.spoken.values() and (i > 1 or any(self.spoken.get(names.key(x)) == m for x in self.was)):
                        i += 1
                        m = f'{n}{i}'
                    self.spoken[names.key(new)] = m
                    self.passed_on[names.key(new)] = n, new
        self.same_everywhere()
        self.early_tables()
        if self.style != 'plain':
            idioms.constants(self)
            idioms.values(self)
            idioms.fixed_strings(self)
            idioms.library.rewrite(self)
            idioms.fixed_strings(self, True)
            self.unused()
        idioms.strings(self)
        if self.style != 'plain':
            idioms.texts(self)
        self.unused()

    def minus_ones(self, real=None):
        """A byte or a halfword of -1 in an object that has nothing else in that word: the compiler stores all of it, with what a register happens to hold."""
        real = (self.sig[0] & 15).bit_length() if real is None else real    # how many arguments there are

        def of(e):
            for _ in range(6):
                if e[0] != 'w' or len(d := self.defs.get(e, ())) != 1:
                    break
                b, i = self.at[d[0]]
                if b.ops[i][0] != 'set':
                    break
                e = next(v for w, v in b.ops[i][1] if w == e)
            return e

        def stacked(e):
            """Something of the function's own: the rest of the word is then never a part of the value (seen in all 85 places of the game)."""
            while e[0] == '+' and e[2][0] == 'c':
                e = of(e[1])
            return e[0] == 'buf'

        def lost(e):
            if e[0] != 'w' or e[1][2][0] != 'r':
                return False
            d = self.defs.get(e, ())
            if not d:
                return e[1][0] != 'in' or e[1][2][1] >= real
            b, i = self.at[d[0]]
            return len(d) == 1 and b.ops[i][0] == 'call' and e[1][2][1] in (2, 3, 12)
        for b in self.each():
            for i, o in enumerate(b.ops):
                if o[0] != 'st' or o[1] != 'w' or (v := of(o[3]))[0] != '|' or len(v) != 3:
                    continue
                for x, y in ((of(v[1]), of(v[2])), (of(v[2]), of(v[1]))):
                    if y == c(0xFF) and (lost(x) or stacked(of(o[2])) and x[0] in ('w', '+', 'c', 'buf')):
                        b.ops[i] = ('st', 's8', o[2], c(0xFFFFFFFF))
                        break
                    low = c(0xFFFFFFFF) if y == c(0xFFFF) else y[1] if y[0] == 'u16' else None      # half of the word, and what the rest of it comes from
                    rest = x[1] if x[0] == '&' and fold(of(x[2])) == c(0xFFFF0000) else z[1] if x[0] == '<<' and x[2] == c(16) and (z := of(x[1]))[0] == '>>u' and z[2] == c(16) else x if y == c(0xFFFF) and lost(x) else None
                    if low is not None and rest is not None and (of(low) == c(0xFFFFFFFF) or lost(of(rest))):
                        b.ops[i] = ('st', 's16', o[2], low)
                        break

    def lost_results(self):
        """What a call leaves in a register and nobody looks at does not change the value that has this register elsewhere."""
        defs = collections.Counter(w for b in self.each() for o in b.ops for w in ([w for w, _ in o[1]] if o[0] == 'set' else o[4].values() if o[0] == 'call' else o[3] if o[0] == 'raw' else ()))
        calls = [(b, i) for b in self.each() for i, o in enumerate(b.ops) if o[0] == 'call' and any(w[1][0] == 'in' or defs[w] > 1 for w in o[4].values())]
        if not calls:
            return
        mine = {w for b, i in calls for w in b.ops[i][4].values() if w[1][0] == 'in' or defs[w] > 1}
        words = lambda e: {w for w in flow.leaves(e, ('w',)) if w in mine}
        steps = {}                                                          # block -> [(what an operation sets, what it uses)], from its end
        for b in self.each():
            s = [(set(), {w for e in (b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []) for w in words(e)})]
            for o in reversed(b.ops):
                sets = [w for w, _ in o[1]] if o[0] == 'set' else list(o[4].values()) if o[0] == 'call' else o[3] if o[0] == 'raw' else []
                s.append((set(sets), {w for e in [*flow.exprs(o), *(o[2:] if o[0] == 'copy' else ())] for w in words(e)}))
            steps[b.key] = s
        used = {w for b in self.each() for e in [e for o in b.ops for e in [*flow.exprs(o), *(o[2:] if o[0] == 'copy' else ())]] + (b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []) for w in flow.leaves(e, ('w',))}
        nexts = lambda t: [x for y in t[1:] for x in (y if isinstance(y, (list, tuple)) and y and isinstance(y[0], tuple) else [y]) if x in steps]
        live, more = {k: set() for k in steps}, True
        while more:
            more = False
            for b in reversed(list(self.each())):
                now = set().union(*(live[x] for x in nexts(b.term)))
                for sets, uses in steps[b.key]:
                    now = now - sets | uses
                if now != live[b.key]:
                    live[b.key], more = now, True
        for b, i in calls:
            now = set().union(*(live[x] for x in nexts(b.term)))
            for sets, uses in steps[b.key][:len(b.ops) - i]:
                now = now - sets | uses
            o = b.ops[i]
            left = {r: w for r, w in o[4].items() if w not in mine or w in now}
            if o[1][0] != 'c' and left.get(('r', 0)) in used and any(r[0] == 's' and w in used for r, w in left.items()):       # one of the two: what is looked at first
                for x in b.ops[i + 1:]:
                    look = {w for e in [*flow.exprs(x), *(x[2:] if x[0] == 'copy' else ())] for w in flow.leaves(e, ('w',))}
                    if left['r', 0] in look or any(w in look for r, w in left.items() if r[0] == 's'):
                        break
                else:
                    look = {left['r', 0]}
                left = {r: w for r, w in left.items() if (r[0] == 'r') == (left['r', 0] in look)}
            b.ops[i] = (*o[:4], left, *o[5:])

    def replace(self, f):
        sub = lambda e: rebuild(e, f)
        for b in self.each():
            b.ops = [flow.mapped(o, sub) if o[0] != 'set' else ('set', [(w, sub(e)) for w, e in o[1]]) for o in b.ops]
            if b.cond:
                b.cond = [sub(e) for e in b.cond] if isinstance(b.cond, list) else sub(b.cond)

    def freeing_part(self):
        """A destructor that frees the object at its end: the compiler's own work, too."""
        free = int(CONFIG['free'], 16)
        for b in self.each():
            if b.term[0] != 'ret':
                continue
            for i in range(len(b.ops) - 1, -1, -1):
                o = b.ops[i]
                if o[0] == 'call':
                    if o[1][0] == 'c' and o[1][1] & ~1 == free:
                        del b.ops[i]
                        b.cond = []
                    break
                if o[0] != 'set':
                    break

    def within(self, e, n=0):
        """An address inside this object, by what the functions give back that return their object."""
        if e[0] == '+' and e[2][0] == 'c':
            return arm.plus(self.within(e[1], n + 1), s32(e[2][1]))
        if e[0] != 'w' or n > 30 or e == ('w', ('in', 0, ('r', 0))) or len(self.defs.get(e, ())) != 1:
            return e
        b, i = self.at[self.defs[e][0]]
        o = b.ops[i]
        if o[0] == 'set':
            return self.within(dict(o[1])[e], n + 1)
        if o[0] == 'call' and o[1][0] == 'c' and o[1][1] & ~1 in flow.SAME and o[2] and o[4].get(('r', 0)) == e:
            return self.within(o[2][0], n + 1)
        return e

    def table_set(self, o):
        v = self.within(o[3]) if o[0] == 'st' and o[1] == 'w' else None
        return v[1] if v and v[0] == 'c' and RODATA <= v[1] < BSS_END and classes.is_table(self.game, v[1]) else None

    def members_part(self):
        """A destructor that has its members' inside: they are calls of those again."""
        this, kinds = ('w', ('in', 0, ('r', 0))), unmade_tables()
        self.scan()
        for b in self.each():
            i = 0
            while i < len(b.ops):
                to = self.within(b.ops[i][2]) if b.ops[i][0] == 'st' else this
                a = kinds.get(self.table_set(b.ops[i])) if to != this and to[0] == '+' and to[1] == this and to[2][0] == 'c' else None
                hit = self.member(s32(to[2][1]), cls=self.db.at[a]['cls']) if a else None
                rest = direct_calls(a) if hit else []
                at, j = [], i + 1
                while rest and j < len(b.ops) and len(at) < len(rest):
                    o = b.ops[j]
                    if o[0] != 'set':
                        if o[0] != 'call' or o[1] != ('c', rest[len(at)]) or not o[2] or self.within(o[2][0]) != to:
                            break
                        at.append(j)
                    j += 1
                if rest and len(at) == len(rest):
                    last = b.ops[at[-1]]
                    b.ops[at[-1]] = ('call', ('c', a), (to,), *last[3:])
                    for x in reversed([i, *at[:-1]]):
                        del b.ops[x]
                    self.scan()
                else:
                    i += 1

    def parents_part(self):
        """A destructor that has its parent's inside: what comes after the parent's table is the parent's own business."""
        self.scan()
        this = ('w', ('in', 0, ('r', 0)))
        mine, cut = self.db.classes[self.cls].get('table'), False
        mine, cuts = int(mine, 16) if isinstance(mine, str) else mine or next((t for t, n in self.db.table.items() if n == self.cls), None), []

        full, table = self.within, self.table_set
        for b in self.each():
            for i, o in enumerate(b.ops):
                if (t := table(o)) and t != mine and full(o[2]) == this:
                    n = i
                    while n and (b.ops[n - 1][0] == 'set' or table(b.ops[n - 1])):
                        n -= 1
                    cuts.append((b, n))
                    break
        for b, n in cuts:
            b.ops, b.term, b.cond, cut = b.ops[:n], ('ret',), [], True
        if cut:
            seen, todo = set(), [self.order[0]]
            while todo:
                k = todo.pop()
                if k not in seen:
                    seen.add(k)
                    todo += self.blocks[k].next()
            for k in list(self.blocks):
                if k not in seen:
                    del self.blocks[k]
            self.order = [k for k in self.order if k in self.blocks]
            flow.preds(self.blocks)

    def unused(self):
        """What is computed for nothing now."""
        while True:
            self.scan()
            gone = {w for w in self.defs if not self.uses.get(w) and w[1][0] != 'in'}
            changed = False
            for b in self.each():
                ops = [('set', [(w, e) for w, e in o[1] if w not in gone]) if o[0] == 'set' else o for o in b.ops]
                ops = [o for o in ops if o != ('set', [])]
                changed |= len(ops) != len(b.ops) or any(len(x[1]) != len(y[1]) for x, y in zip(ops, b.ops) if x[0] == y[0] == 'set')
                b.ops = ops
            if not changed:
                break

    def root(self, e):
        """What a copy of a copy is a copy of."""
        for _ in range(20):
            x = self.one(e) if e[0] == 'w' else None
            if not x or x[0] != 'w':
                break
            e = x
        return e

    def one(self, w):
        """The expression of a value that is set once."""
        ps = self.defs.get(w, ())
        if len(ps) != 1 or w[1][0] == 'in':
            return None
        b, i = self.at[ps[0]]
        return dict(b.ops[i][1]).get(w) if b.ops[i][0] == 'set' else None

    def deep(self, e, n=0):
        """A value with everything that is set once put in."""
        return rebuild(e, lambda x: self.deep(d, n + 1) if n < 12 and x[0] == 'w' and (d := self.one(x)) is not None else x)

    def pointers_to_members(self):
        """(object->*table[i])(): loads the pair, moves the object by half of the second word and looks the function up if it is odd."""
        shift = lambda e: e[0] in ('>>', 'asr') and e[2] == c(1)
        for b in list(self.each()):
            for n, o in enumerate(b.ops):
                if o[0] != 'call' or o[1][0] != 'w' or not o[2]:
                    continue
                t = self.deep(o[1])
                late = t[0] == 'ld' and t[1] == 'w' and t[2][0] == 'w'      # the function is read after the test, from either place
                w, first, second = t[2] if late else t, None, None
                if w[0] != 'w' or len(self.defs.get(w, ())) != 2:
                    continue
                moved = self.deep(o[2][0])
                for p in self.defs[w]:
                    x, i = self.at[p]
                    e = dict(x.ops[i][1]).get(w) if x.ops[i][0] == 'set' else None
                    if e is None:
                        break
                    d = self.deep(e)
                    if not late and d[0] == 'ld' and d[1] == 'w' and d[2] in (('+', w, ('ld', 'w', moved)), ('+', ('ld', 'w', moved), w)):
                        second = x
                    elif late and d in (('+', ('ld', 'w', w), ('ld', 'w', moved)), ('+', ('ld', 'w', moved), ('ld', 'w', w))):
                        second = x
                    elif late:
                        first = x, i, e
                    elif d[0] == 'ld' and d[1] == 'w':
                        while e[0] == 'w':
                            e = self.one(e)
                        first = x, i, e[2]                                  # as it was computed: what lies in memory may have changed since
                if not first or not second or len(second.preds) != 1:
                    continue
                a = next(iter(second.preds))
                a = a if isinstance(a, flow.Block) else self.blocks[a]
                if a.term[0] != 'if' or second.term[0] != 'go' or any(q[0] != 'set' for q in second.ops):
                    continue
                m = o[2][0]
                while m is not None and m[0] == 'w':
                    m = self.one(m)
                if not m or m[0] != '+':
                    continue
                obj = m[1] if shift(self.deep(m[2])) else m[2] if shift(self.deep(m[1])) else None
                to = second.term[1]
                if obj is None or to not in (a.term[2], a.term[3]):
                    continue
                b.ops[n] = ('call', ('pmf', first[2]), [obj, *o[2][1:]], *o[3:])
                a.term, a.cond = ('go', to), None
                del self.blocks[second.key]
                if not any(w in leaves(e, ('w',)) for q in self.blocks.values() for e in [e for p in q.ops for e in flow.exprs(p)] + (q.cond if isinstance(q.cond, list) else [q.cond] if q.cond else [])
                           if (o[1] not in (v for p in q.ops if p[0] == 'set' for v, _ in p[1]) or not late)):
                    first[0].ops[first[1]] = ('set', [(v, e) for v, e in first[0].ops[first[1]][1] if v != w])
                flow.preds(self.blocks)
                self.order = [k for k in self.order if k in self.blocks]
                break

    def same_everywhere(self):
        """A value that is the same argument wherever it is set is that argument."""
        put = {}
        for w, ps in self.defs.items():
            if w[1][0] == 'in':
                continue
            es = {self.root(dict(b.ops[i][1]).get(w)) if b.ops[i][0] == 'set' else self.given_back(b.ops[i], w) for b, i in (self.at[p] for p in ps)}
            if len(es) == 1 and (e := es.pop()) and e[0] == 'w' and e[1][0] == 'in' and not self.defs.get(e):
                put[w] = e
        if not put:
            return
        sub = lambda e: rebuild(e, lambda x: put.get(x, x))
        for b in self.each():
            b.ops = [flow.mapped(o, sub) if o[0] != 'set' else ('set', [(w, sub(e)) for w, e in o[1] if w not in put]) for o in b.ops]
            b.ops = [(*o[:4], {r: w for r, w in o[4].items() if w not in put}, *o[5:]) if o[0] == 'call' and any(w in put for w in o[4].values()) else o for o in b.ops]
            if b.cond:
                b.cond = [sub(e) for e in b.cond] if isinstance(b.cond, list) else sub(b.cond)
        self.scan()

    def given_back(self, o, w):
        """A constructor returns its object."""
        f = self.db.at.get(o[1][1] & ~1) if o[0] == 'call' and o[1][0] == 'c' and o[2] and o[4].get(('r', 0)) == w else None
        return self.root(o[2][0]) if f and f['kind'] in ('ctor', 'dtor') else None

    def early_tables(self):
        """The function of a virtual call, looked up long before the call."""
        for b in self.each():
            for n, o in enumerate(b.ops):
                if o[0] == 'call' and o[1][0] == 'w' and o[2] and (e := self.one(o[1])) and e[0] == 'ld':
                    a = e[2][1] if e[2][0] == '+' and e[2][2][0] == 'c' else e[2]
                    off = e[2][2] if a is not e[2] else None
                    t = self.one(a) if a[0] == 'w' else a
                    if t and t[0] == 'ld' and self.root(t[2]) == self.root(o[2][0]):
                        b.ops[n] = ('call', ('ld', 'w', ('+', t, off) if off else t), *o[2:])
        self.scan()

    # ---- types of values

    def types(self):
        super().types()
        self.vt, self.bt, self.steps = {}, {}, {}
        self.this, self.moves = None, False
        self.outputs = []
        if self.me:
            self.arguments()
        for _ in range(6):
            if not self.infer():
                break
        n = len(self.asfloat)
        self.floats()                                                       # now that it is known what the places in memory are
        if len(self.asfloat) > n:
            self.vt = {w: t for w, t in self.vt.items() if w not in self.asfloat}
            self.infer()
        if self.style != 'plain':
            self.scalars()
        for w, t in list(self.vt.items()):                                  # a narrow type only if nothing else is ever put in
            if t[0] == 'int' and t[1] < 4 and w[1][0] != 'in':
                for p in self.defs.get(w, ()):
                    b, i = self.at[p]
                    e = self.open(dict(b.ops[i][1]).get(w)) if b.ops[i][0] == 'set' else None
                    if e is None and t[3:] == ('bool',) and b.ops[i][0] == 'call':
                        continue
                    if not e or e[0] not in (('ld', 'c') if t[3:] == ('bool',) else ('ld',)) or e[0] == 'ld' and (SIZE[e[1]] != t[1] or t[3:] != ('bool',) and INTS[e[1]][2] != t[2]) or e[0] == 'c' and e[1] > 1:
                        del self.vt[w]
                        break
        self.call_names()

    def stacked(self, off):
        n = self.names.get(('w', ('in', 0, ('k', off)))) or getattr(self, 'slots_', {}).get(('k', off), ('',))[0] or (self.param(('k', off)) if ('k', off) in self.params else '')
        t = getattr(self, 'slots_', {}).get(('k', off), (0, None))[1]
        return '0' if not n else f'(s32){n}' if t and t[0] == 'ptr' else f'bits({n})' if t and t[0] == 'float' else n

    def arguments(self):
        """The parameters' types and names, from the declaration."""
        r, s, k = 0, 0, 0
        ps = [(n, t) for n, t in self.me['ps']]
        if self.cls:
            ps = [('this', ('ptr', ('class', self.cls)))] + ps
        ret = self.me['ret']
        if ret[0] == 'class' and self.db.size(ret) > 4:
            ps.insert(0, ('result', ('ptr', ret)))
        self.slots_ = {}
        for i, (n, t) in enumerate(ps):
            if t[0] == 'float' and t[1] == 4:
                reg, s = ('s', s), s + 1
            else:
                size = max((self.db.size(t) + 3) // 4, 1) if t[0] == 'class' else 2 if t[0] == 'int' and t[1] == 8 or t[0] == 'float' else 1
                if size == 2 and t[0] != 'class':
                    r = r + 1 & ~1
                reg = ('r', r) if r < 4 else ('k', 4 * (r - 4))
                r += size
            self.slots_[reg] = n or f'a{i}', t
        for w in list(self.names):
            if w[1][0] == 'in' and w[1][2] in self.slots_:
                n, t = self.slots_[w[1][2]]
                self.names[w] = n
                self.vt[w] = t
                if n == 'this':
                    self.this = w

    def counts(self, w, size):
        """Whether a variable is a number: it becomes one, or goes up by steps that nothing of such a size has."""
        if w not in self.steps:
            self.steps[w] = s = set()
            for p in self.defs.get(w, ()):
                b, i = self.at[p]
                e = dict(b.ops[i][1]).get(w) if b.ops[i][0] == 'set' else None
                if e and e[0] == 'c' and 0 < e[1] < 0x10000:
                    s.add(None)
                elif e and e[0] in '+-' and len(e) == 3 and e[2][0] == 'c' and self.root(e[1]) == self.root(w):
                    s.add(s32(e[2][1]))
        return any(n is None or size and n % size for n in self.steps[w])

    def whole_texts(self):
        """Strings with a buffer of their own that the constructor's code, put in here, leaves in pieces: where its buffer begins (12 behind it),
        how big it is, and maybe its table. The pieces become one again."""
        at, tops, sizes, tables = lambda e: (lambda q, n: next(iter(q))[1] + s32(n) if len(q) == 1 and next(iter(q))[0] == 'buf' and next(iter(q.values())) == 1 else None)(*linear(self.open(e))), set(), {}, {}
        for b in self.each():
            for o in b.ops:
                if o[0] == 'st' and o[1] == 'w' and (x := at(o[2])) is not None:
                    v = self.open(o[3])
                    if v[0] == 'c':
                        if 6 <= v[1] <= 1024:
                            sizes.setdefault(x - 8, v[1])
                        elif RODATA <= v[1] < BSS_END and (m := re.fullmatch(r'sead::(W?)F(?:ixed|ormatFixed)SafeString(?:Base)?<(\d+)>', classes.name(f'{v[1]:08X}'))):
                            tables[x] = m[1], int(m[2])
                    elif at(o[3]) == x + 8:
                        tops.add(x - 4)
        ends, far = dict(self.regions), {}
        for b in self.each():                                               # an array that is written on behind the end of its first piece
            for o in b.ops:
                if o[0] == 'st' and (q := linear(self.open(o[2]))) and len(q[0]) == 1 and next(iter(q[0]))[0] == 'buf' and next(iter(q[0].values())) == 1:
                    x, n = next(iter(q[0]))[1], s32(q[1])
                    if x < 0 and ends.get(x) is not None and 0 <= n < ends[x] - x:
                        self.least[x] = max(self.least.get(x, 0), n + {'w': 4, 'f': 4, 'u8': 1, 's8': 1, 'u16': 2, 's16': 2}.get(o[1], 1))
                    if x < 0 and ends.get(x) is not None and x + n >= ends[x] and n < 0x1000:
                        far[x] = max(far.get(x, 0), n + 4 & ~3)
        for x, n in far.items():
            end = x
            for a, b in sorted(self.regions):
                if a == end < x + n:
                    end = b
            if end >= x + n and not any(x <= a < x + n for a in self.bt):
                self.wish[x] = max(self.wish.get(x, 0), n)
        for x in tops & set(sizes):
            wide, n = tables.get(x, ('', sizes[x]))
            size, end = 12 + (2 * n if wide else n) + 3 & ~3, x
            if n != sizes[x] or not wide and n & n - 1:
                continue
            for a, b in sorted(self.regions):
                if a == end < x + size:
                    end = b
            if end >= x + size and end != next((b for a, b in self.regions if a == x), None) and not any(x < a < x + size for a in self.bt):
                self.wish[x] = max(self.wish.get(x, 0), size)

    def infer(self):
        """Values get the type of what is put in them. True if that changed anything."""
        changed = False
        if not self.wished:
            self.wished = True
            self.whole_texts()

        def give(w, t):
            nonlocal changed
            if not t or t[0] in ('void', 'class', 'array') or w in self.value or w[1][0] == 'in' and w in self.vt:
                return
            if t[0] == 'float' and self.kind(w) == 'i' and w not in self.asfloat or t[0] != 'float' and self.kind(w) in 'fd':
                return
            t = ('ptr', t[1]) if t[0] == 'ref' else t
            if t[0] == 'ptr' and self.counts(w, self.db.size(t[1]) if t[1][0] == 'class' else 1):
                return
            old = self.vt.get(w)
            if old == t or old and old[0] == 'ptr' and t[0] != 'ptr':
                return
            if t[0] == 'int' and t[1] < 4 and len(self.defs.get(w, ())) > 1 and not all(self.narrow(e, t) for e in self.values_of(w)):
                return                                                      # something bigger is put in it elsewhere
            if old and old[0] == 'ptr' and old[1][0] == 'class' and t[1][0] == 'class':
                if self.db.derives(t[1][1], old[1][1]):
                    return
                if not self.db.derives(old[1][1], t[1][1]):
                    return
            elif old and old[0] == 'ptr':
                return
            self.vt[w] = t
            changed = True
        for b in self.each():
            for o in b.ops:
                if o[0] == 'set':
                    for w, e in o[1]:
                        if e != c(0):
                            give(w, self.typ(e))
                elif o[0] == 'call':
                    f = self.callee(o)
                    if f:
                        ret = ('ptr', ('class', f['cls'])) if f['kind'] == 'ctor' else F32 if f['ret'][0] == 'other' and f['ret'][1][0] == 'F' else f['ret']
                        for r, w in o[4].items():
                            if r in (('r', 0), ('s', 0)):
                                give(w, ret)
                        for a, t in self.wants(o, f):
                            a = self.open(a)
                            if t[0] in ('ptr', 'ref') and a[0] == 'w' and a not in self.vt:
                                give(a, t)
                            if t[0] in ('ptr', 'ref') and a[0] == 'buf' and t[1][0] == 'class':
                                self.need[a[1]] = max(self.need.get(a[1], 0), self.db.size(t[1]) or 0)
                            if t[0] in ('ptr', 'ref') and a[0] == 'buf' and a[1] not in self.bt and self.fits(a[1], t[1]) and t[1][0] == 'class' and self.db.size(t[1]) and self.db.can_declare(t[1][1]):
                                self.bt[a[1]] = t[1]
                                changed = True
                            elif t[0] in ('ptr', 'ref') and a[0] == 'buf' and a[1] not in self.bt and t[1][0] == 'class' and (z := self.db.size(t[1])):
                                if self.wish.get(a[1], 0) < z and z != next((y - x for x, y in self.regions if x == a[1]), z) and self.room(a[1], z, t[1][1]):
                                    self.wish[a[1]] = z + 3 & ~3
                        if f['name'] in ('memcpy', '__aeabi_memcpy4') or f.get('m') == 'memcpy':
                            changed |= self.like(*[self.open(x) for x in o[2][:3]])
                    elif self.open(o[1])[0] == 'c' and self.game.helpers.get(self.open(o[1])[1] & ~1) == 'copy' and len(o[2]) > 2:
                        changed |= self.like(*[self.open(x) for x in o[2][:3]])
                    else:
                        self.made(o)
                elif o[0] == 'st' and o[1] == 'w' and (v := self.open(o[3]))[0] == 'buf' and v[1] not in self.bt and (hit := self.place_of(self.open(o[2]), 4)):
                    changed |= self.lies(v[1], hit[1])                      # a field that points to one
                elif o[0] == 'copy' and o[1] == 3:
                    x, y = self.open(o[2]), self.open(o[3])
                    for x, y in ((x, y), (y, x)):
                        if x[0] == 'buf' and x[1] not in self.bt and (self.typ(y) == ('ptr', VECTOR3) or (hit := self.place_of(y, 0, VECTOR3)) and hit[1] == VECTOR3):
                            changed |= self.lies(x[1], ('ptr', VECTOR3))
        return changed

    def at_buffer(self, a):
        t = self.bt.get(a)
        return ('&' if t and t[0] != 'array' else '') + self.buffer(a)

    def scalars(self):
        """Numbers and pointers on the stack whose address goes somewhere, and arrays of them."""
        WIDTH = {'w': 4, 'f': 4, 'h': 2, 'b': 1}
        used, asked = collections.defaultdict(set), collections.defaultdict(set)      # what is done there: (offset, width, kind, store?, by index?); what functions want there
        kinds = collections.defaultdict(set)
        ends = dict(self.regions)

        def at(e):
            parts, const = linear(self.open(e))
            bs = [p for p in parts if p[0] == 'buf']
            return (bs[0][1], s32(const), len(parts) > 1, [n for p, n in parts.items() if p != bs[0]]) if len(bs) == 1 and parts[bs[0]] == 1 else None

        def look(e):
            if e[0] == 'ld' and (p := at(e[2])):
                used[p[0]].add((p[1], WIDTH.get(e[1]) or int(re.sub(r'\D', '', e[1]) or 32) // 8, e[1], p[2], tuple(p[3])))
                return
            if e[0] == 'buf':
                asked[e[1]].add(None)
            for x in e[1:]:
                if isinstance(x, tuple):
                    look(x)
        for b in self.each():
            for o in b.ops:
                if o[0] == 'st' and (p := at(o[2])):
                    used[p[0]].add((p[1], WIDTH.get(o[1], 8), o[1], p[2], tuple(p[3])))
                    kinds[p[0]].add(self.typ(o[3]) or self.typ(self.open(o[3])))
                    look(self.open(o[3]))
                elif o[0] == 'call':
                    f, wanted = self.callee(o), {}
                    for a, t in self.wants(o, f) if f else ():
                        a = self.open(a)
                        if a[0] == 'buf' and t[0] in ('ptr', 'ref'):
                            asked[a[1]].add(t[1])
                            wanted[a] = t
                    for e in o[2]:
                        if (e := self.open(e)) not in wanted:
                            look(e)
                else:
                    for e in flow.exprs(o) + list(o[2:] if o[0] == 'copy' else ()):
                        look(self.open(e))
            for e in b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []:
                look(self.open(e))
        for a, end in ends.items():
            if a >= 0 or a in self.bt or end is None or any(a < x < end for x in self.bt):
                continue
            us, ts = used.get(a, set()), {t for t in asked.get(a, ()) if t}
            if not us and not ts or any(t[0] not in ('int', 'float', 'enum', 'ptr') for t in ts) or len(ts) > 1:
                continue
            t, size = next(iter(ts), None), end - a
            z = self.db.size(t) if t else next(iter(us))[1]
            if z not in (1, 2, 4) or any(u[1] != z or u[0] % z or u[0] < 0 or u[0] >= size or any(n % z for n in u[4]) for u in us):
                continue
            if not t:
                k = {u[2] for u in us}
                v = kinds.get(a, set()) - {None}
                t = F32 if k == {'f'} else ('int', z, any(x[0] == 's' for x in k), {1: 'su'['s8' not in k] + '8', 2: 'su'['s16' not in k] + '16'}[z]) if z < 4 else next(iter(v)) if len(v) == 1 and next(iter(v))[0] in ('ptr', 'enum') and self.db.size(next(iter(v))) == 4 and len(kinds[a]) == 1 else S32
            many = any(u[0] or u[3] for u in us)
            if not many and (size <= 4 or z == 4 and size <= 4):
                self.bt[a] = t
            elif many and z == 4 and (any(u[3] for u in us) or ts) and size % z == 0:
                self.bt[a] = 'array', t, size // z

    def like(self, to, by, n):
        """Something on the stack is copied from or to an object: it is one, too, or the parent that is as big as what is copied."""
        if n[0] != 'c':
            return False
        for x, y in ((to, by), (by, to)):
            t = self.bt.get(y[1]) if y[0] == 'buf' else (self.typ(y) or (None, None))[1] if y[0] == 'w' else None
            if x[0] != 'buf' or x[1] in self.bt or not t or t[0] != 'class':
                continue
            for b in [t[1], *self.db.bases(t[1])]:
                if self.db.size(('class', b)) == n[1] + 3 & ~3:
                    return self.lies(x[1], ('ptr', ('class', b)))
        return False

    def lies(self, at, t):
        """Something on the stack is what somebody points to."""
        if t[0] in ('ptr', 'ref') and t[1][0] == 'class' and self.fits(at, t[1]) and self.db.can_declare(t[1][1]):
            self.bt[at] = t[1]
            return True
        return False

    def values_of(self, w):
        """What a value is set to, in all places; None for what a call gives."""
        for p in self.defs.get(w, ()):
            b, i = self.at[p]
            yield next((e for x, e in b.ops[i][1] if x == w), None) if b.ops[i][0] == 'set' else None

    def narrow(self, e, t):
        """Whether something surely fits into a small type."""
        if e is None or e[0] == 'w':
            return True
        e = self.open(e)
        low, high = (-1 << 8 * t[1] - 1, (1 << 8 * t[1] - 1) - 1) if t[2] else (0, (1 << 8 * t[1]) - 1)
        if e[0] == 'c':
            return low <= s32(e[1] & 0xFFFFFFFF) <= high
        return not (e[0] == 'ld' and e[1] == 'w' and not ((q := self.typ(e)) and q[0] == 'int' and q[1] <= t[1]))

    def contains(self, name, off):
        """Whether a class has an object (or an array of them) at an offset."""
        d = self.db.classes.get(name)
        if not d:
            return False
        at = 0
        for b, size in d['bases']:
            if at <= off < at + size:
                return self.contains(b, off - at)
            at += size
        for f in d['fields']:
            if f[0] <= off < f[0] + f[3]:
                t, k = f[2], off - f[0]
                while t[0] == 'array':
                    t = t[1]
                    k %= self.db.size(t) or 1
                return t[0] == 'class' and (not k or self.contains(t[1], k))
        return False

    def room(self, at, size, name):
        """Whether something so big can lie there: in one piece of the stack, or in several that touch and that nothing else is known about."""
        given = {x[1] for b in self.each() for o in b.ops if o[0] == 'call' for x in (self.open(e) for e in o[2]) if x[0] == 'buf'}
        if any(at < x < at + size and not self.contains(name, x - at) for x in given):
            return False                                                    # another thing begins there
        end = at
        for a, b in sorted(self.regions):
            if a == end and (a == at or a not in self.bt):
                end = b
                if end >= at + size:
                    return end <= 0 or at >= 0
        return False

    def fits(self, at, t):
        """Whether something on the stack can be of a type, by what lies around it."""
        size = self.db.size(t)
        end = next((b for a, b in self.regions if a == at), None)
        if end is None or not size or end - at < size:
            return False
        if self.touched is None:
            self.touched = set()
            for b in self.each():
                for e in [x for o in b.ops for x in flow.exprs(o)] + (b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []):
                    for x in walk(e):
                        if x[0] == '+' and x[1][0] == 'buf' and x[2][0] == 'c':
                            self.touched.add(x[1][1] + s32(x[2][1]))
        return end - at - size < 8 and not any(at + size <= x < end for x in self.touched)

    touched = None
    wished = False

    def made(self, o):
        pass

    def callee(self, o):
        """The declaration of what a call calls."""
        t = self.open(o[1])
        if t[0] == 'c':
            if t[1] >> 8 == 0xD00000 and o[2] and (y := self.typ(self.open(o[2][0]))) and y[0] in ('ptr', 'ref') and y[1][0] == 'class' and self.db.derives(y[1][1], 'sead::WSafeString'):
                return idioms.function(t[1] | 0x100, self.db) or idioms.function(t[1], self.db)
            return self.db.unmakers.get(t[1] & ~1) or self.db.at.get(t[1] & ~1) or (idioms.function(t[1], self.db) if t[1] >> 28 == 13 else None)
        v = self.virtual(t, [self.open(a) for a in o[2]])
        return v and v[1]

    def virtual(self, t, args):
        """(slot, declaration or None, class) if a call goes through the table of its first argument."""
        if t[0] != 'ld' or not args:
            return None
        a, off = (t[2][1], t[2][2][1]) if t[2][0] == '+' and t[2][2][0] == 'c' else (t[2], 0)
        if a[0] != 'ld':
            return None
        obj, where = args[0], 0
        if a[2] != obj:
            return None
        ty = self.typ(obj)
        if ty and ty[0] == 'ptr' and ty[1][0] == 'class':
            slots = self.db.slots(ty[1][1])
            if off // 4 < len(slots):
                n, owner, kind, ps = slots[off // 4]
                f = next((g for g in self.db_methods(owner) if g['name'] == n and (kind in ('dtor', 'delete') or [p[1] for p in g['ps']] == list(ps))), None)
                return off, f, owner
        return off, None, None

    @functools.lru_cache(None)
    def db_methods(self, owner):
        return [f for f in self.db.everything if f['cls'] == owner]

    def wants(self, o, f):
        """[(argument, the type its parameter has)], without the place for a struct that comes back."""
        ps = [t for _, t in f['ps']]
        if f['name'] in ('change', 'changeTo') and f['cls'][:13] == 'StateMachine<' and f['cls'][13:-1] in self.db.states:       # a state by its name
            ps = [('enum', f['cls'][13:-1] + '::State', 4)]
        if not f['static']:
            ps.insert(0, ('ptr', ('class', f['cls'])))
        if f['ret'][0] == 'class' and self.db.size(f['ret']) > 4:
            ps.insert(0, ('ptr', f['ret']))
        kinds = [self.etype(a) for a in o[2]]
        ints, floats = [a for a, k in zip(o[2], kinds) if k not in 'fd'], [a for a, k in zip(o[2], kinds) if k in 'fd']
        if f['variadic'] and len(ps) < len(o[2]):
            return [(a, t) for a, t in zip(o[2], ps)] + self.extras(o[2][len(ps):], kinds[len(ps):], o[2][len(ps) - 1])
        out, i, j, r = [], 0, 0, 0
        for t in ps:
            if t[0] == 'float' and t[1] == 4:
                if j < len(floats):
                    out.append((floats[j], t))
                j += 1
                continue
            n = max((self.db.size(t) + 3) // 4, 1) if t[0] == 'class' else 2 if t[0] == 'int' and t[1] == 8 or t[0] == 'float' else 1
            if i < len(ints):
                out.append((ints[i], t))
            i += n
        return out

    def extras(self, args, kinds, form):
        """[(argument, type)] of what follows a format text."""
        form = self.open(form)
        what = self.game.placeholders(form[1]) if form[0] == 'c' else None
        if what is None or sum(1 + (k != 'w') for k in what) != len(args):
            what = 'w' * len(args)
        out, i = [], 0
        for k in what:
            e = args[i]
            if k != 'w':
                lo, hi = self.open(e), self.open(args[i + 1])
                if lo[0] in ('lo', 'dlo') and hi[0] == lo[0].replace('lo', 'hi') and lo[1] == hi[1]:
                    e = lo[1]
                elif lo[0] == hi[0] == 'c' and k == 'd':
                    e = 'dc', (hi[1] & M32) << 32 | lo[1] & M32
                elif lo[0] == hi[0] == 'ld' and lo[1] == hi[1] == 'w' and k == 'd' and self.open(hi[2]) == self.open(flow.plus(lo[2], 4)):
                    e = 'ld', 'd', lo[2]
                else:
                    e = 'mkd' if k == 'd' else 'join', lo, hi
                out.append((e, ('float', 8) if k == 'd' else ('int', 8, True, 's64')))
                i += 2
                continue
            t = self.typ(e)
            out.append((e, F32 if kinds[i] in 'fd' else t if t and t[0] == 'ptr' and t[1][0] == 'int' and t[1][1] < 4 else S32))
            i += 1
        return out

    def typ(self, e):
        k = e[0]
        if k == 'w':
            v = self.value.get(e)
            if e in self.vt and not (v is not None and v[0] == 'call'):
                return self.vt[e]
            if v is None:
                return F32 if self.kind(e) == 'f' else None
            if v[0] == 'call':
                f = self.callee(v[1])
                return (('ptr', ('class', f['cls'])) if f['kind'] == 'ctor' else ('ptr', f['ret'][1]) if f['ret'][0] == 'ref' else F32 if f['ret'][0] == 'other' and f['ret'][1] in ('F2', 'F3', 'F4') else f['ret']) if f else None
            return self.typ(v)
        if k == 'ld':
            if self.host and e[1] == 'w' and self.open(e[2]) == KEEPER:
                return 'ptr', ('class', self.host)
            hit = self.place_of(self.open(e[2]), SIZE[e[1]])
            return (hit[1] if hit else None) or (INTS[e[1]] if e[1] != 'w' else None)
        if k == 'c':
            v = e[1]
            if v in self.infos:
                return 'ptr', ('class', 'sead::RuntimeTypeInfo::Interface')
            if v in self.db.vars:
                n, t, _ = self.db.vars[v]
                return 'ptr', t[1] if t[0] == 'array' else t
            if BASE < v < RODATA and v not in self.game.at and self.text_at(v):
                return 'ptr', ('int', 1, False, 'char')
            return None
        if k == 'buf':
            return ('ptr', self.bt[e[1]]) if e[1] in self.bt else None
        if k == 'cast':
            return 'ptr', ('class', self.infos[e[1][1]])
        if k == 'sel':
            return self.typ(e[2]) if e[2][0] != 'c' else self.typ(e[3]) if e[3][0] != 'c' else None
        if k in ('+', '-'):
            hit = self.place_of(self.open(e), 0)
            return ('ptr', hit[1][1] if hit[1][0] == 'array' else hit[1]) if hit and hit[1] else None
        if k in T.FLOATS or k == 'flt':
            return F32
        return INTS.get(k)

    def numbers(self):
        """The values that are calculated or compared with as numbers are: no addresses."""
        def of(e):
            for x in flow.walk(e):
                k = x[0]
                if k in ('*', '/', '%', '/u', '%u', '<<', '>>', '<<r', 'neg', 'not', 'i2f', 'u2f', 'smul', 'umul') or k in ('|', '^'):
                    yield from (y for y in x[1:] if isinstance(y, tuple))
                elif k == '&' and x[2][0] == 'c' and x[2][1] not in (1, 2, 3, M32 - 3):
                    yield x[1]
                elif k == 'cond' and x[2] == 'cmp' and x[4][0] == 'c' and not BASE <= x[4][1] < BSS_END:
                    if x[4][1] or x[1] in ('lt', 'ge', 'gt', 'le'):
                        yield x[3]
        for b in self.each():
            for e in [e for o in b.ops for e in flow.exprs(o)] + (b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []):
                yield from of(self.open(e))

    # ---- where an address points

    def uses_var(self, v):
        if v in self.db.made_vars:
            n, t, _ = self.db.vars[v]
            self.globals[v] = 'made', n, decl.text(t, n)

    def text_at(self, v):
        t = self.game.text(v) or self.game.japanese(v)
        if t and len(t) == 3 and not v & 3 and int.from_bytes(self.game.bytes(v, 4), 'little') & ~1 in self.game.at:         # a table of functions
            return None
        return t if t and len(t) > 1 and (v - 1 < BASE or self.game.bytes(v - 1, 1) in (b'\0',) or not v & 3) else None

    def sure_text_at(self, v):
        """A string where one is asked for, however short: it begins on a word between the functions, and zeros fill its last word."""
        if v & 3 or not BASE < v < TEXT_END or v in self.game.at:
            return None
        s = self.game.bytes(v, min(400, TEXT_END - v)).split(b'\0')[0]
        if any(self.game.bytes(v + len(s), 4 - (len(s) & 3))):
            return None
        try:
            t = s.decode('cp932')
        except UnicodeDecodeError:
            return None
        return t if all(x.isprintable() or x in '\r\n\t\u3000' for x in t) and '*/' not in t and not any('\uff61' <= x <= '\uff9f' for x in t) else None

    def wide_text_at(self, v):
        t = self.game.wide_text(v)
        return 'L' + json.dumps(t) if t is not None and not v & 3 else None

    def place_of(self, a, size, want=None):
        """(text, type) of what lies at an address, in our declarations' words; or None."""
        parts, const = linear(a)
        best = None
        for p, n in parts.items():
            if n != 1:
                continue
            t = self.typ(p)
            if t and t[0] in ('ptr', 'ref') and t[1][0] != 'void':
                best = p, t[1]
                if t[1][0] == 'class':
                    break
        rest = dict(parts)
        if best:
            p, t = best
            del rest[p]
            return self.inside(p, t, s32(const), rest, size, want)
        if RODATA <= const < BSS_END:
            import bisect
            starts = self.db.var_starts
            i = bisect.bisect_right(starts, const) - 1
            if i >= 0:
                n, t, sz = self.db.vars[starts[i]]
                if const - starts[i] < max(sz, 1):
                    self.uses_var(starts[i])
                    return self.walk_type(n, t, const - starts[i], rest, size, want)
        return None

    def inside(self, p, t, off, rest, size, want):
        """The same for an offset from a pointer."""
        whole = self.db.size(t)
        me = p == self.this and not self.moves
        if p[0] == 'buf' and t[0] != 'class':
            return self.walk_type(self.buffer(p[1]), t, off, rest, size, want) if t[0] == 'array' or not off and not rest else None
        if t[3:] in (('char',), ('char16',)) and getattr(self, 'left', False) and not off % whole and all(n % whole == 0 for n in rest.values()):       # written to: no constant after all
            s = f'(({decl.text(("ptr", t))}){self.raw(p, 14)})'.replace('(const ', '(')
            i = self.index(rest, whole, off // whole)
            return (f'{s}[{i}]' if i != '0' else f'*{s}'), t
        if not off and not rest and t[0] != 'class' and (size in (0, whole)):
            return f'*{self.raw(p, 14)}', t
        if t[0] == 'class' and (off < 0 or off >= whole) and not (rest and any(n % whole == 0 for n in rest.values())):
            return None                                                     # a part of a class that isn't known yet
        if whole and (off < 0 or off >= whole or any(n % whole == 0 for n in rest.values())) and (t[0] != 'class' or not me):
            index = {q: n for q, n in rest.items() if n % whole == 0}
            if off % whole == 0 or index and 0 <= off < whole or off >= 0:
                i, off = off // whole, off % whole
                left = {q: n for q, n in rest.items() if n % whole}
                s = self.index(index, whole, i)
                return self.walk_type(f'{self.raw(p, 15)}[{s}]', t, off, left, size, want)
        if t[0] == 'class':
            if not off and not rest and size == 0 and not (want and want != t):
                return f'*{self.raw(p, 14)}', t
            return self.walk_type('' if me else self.buffer(p[1]) if p[0] == 'buf' else self.raw(p, 15) + '->', t, off, rest, size, want)
        return self.walk_type(f'*{self.raw(p, 14)}', t, off, rest, size, want)

    def index(self, parts, size, extra):
        s = [self.x(q, 12) if n == size else f'{self.x(q, 13)} * {n // size}' for q, n in parts.items()]
        out = ' + '.join(s) if s else ''
        return (f'{out} {"-" if extra < 0 else "+"} {abs(extra)}' if out else str(extra)) if extra or not out else out

    def walk_type(self, text, t, off, rest, size, want):
        """Follows fields and array elements down to the offset. text ends with -> while no field has been named."""
        for _ in range(12):
            if t[0] == 'class':
                if want and t == want and not off and not rest:
                    return text, t
                b = self.db.second(t[1]).get(off)
                if b and not rest and size == 0 and want in (None, ('class', b)):
                    return f'(({b}&){"*this" if not text else "*" + text[:-2] if text.endswith("->") else text})', ('class', b)
                if not off and not rest and size == 0 and not want and text and not text.endswith('->'):
                    return text, t
                fs = [f for f in self.db.fields(t[1]) if f[0] <= off < f[0] + max(f[3], 1)]
                if not fs:
                    return (text, t) if not off and not rest and size == 0 and text else None
                fits = [f for f in fs if f[0] == off and self.db.size(f[2]) == size]
                o, n, ty, _ = fits[0] if fits else max(fs, key=lambda f: (f[0], -f[3]))
                self.last = t[1], o
                text = f'{text}{n}' if not text or text.endswith('->') else f'{text}.{n}'
                t, off = ty, off - o
                continue
            if t[0] == 'array':
                if want and t == want and not off and not rest:
                    return text, t
                es = self.db.size(t[1])
                if not es:
                    return None
                if not off and not rest and size == 0 and not (want and want == t[1]):
                    return text, t
                index = {q: n for q, n in rest.items() if n % es == 0}
                rest = {q: n for q, n in rest.items() if n % es}
                text, t, off = f'{text}[{self.index(index, es, off // es)}]', t[1], off % es
                continue
            if off or rest:
                return None
            return (text, t) if size in (0, self.db.size(t)) else None
        return None

    # ---- text

    def float_place(self, a):
        t = self.typ(('ld', 'w', self.open(a))) if hasattr(self, 'vt') else None
        return bool(t) and t[0] == 'float'

    def is_pointer(self, e):
        """Whether the text of a value is a pointer (or an array, a string, a function) to the compiler."""
        e = self.open(e)
        k = e[0]
        if k == 'cast':
            return True
        if k == 'w':
            if e in self.asfloat:
                return False
            v = self.value.get(e)
            if v is not None and v[0] == 'call':
                f = self.callee(v[1])
                return bool(f) and (f['kind'] == 'ctor' or f['ret'][0] in ('ptr', 'ref', 'array'))
            t = self.vt.get(e)
            return bool(t) and t[0] in ('ptr', 'ref', 'array') or t is not None and t[0] == 'other'
        if k == 'ld':
            hit = self.place_of(e[2], SIZE[e[1]]) if e[1] == 'w' else None
            return bool(hit) and (hit[1][0] == 'ptr' or hit[1][0] == 'other')
        if k == 'c':
            return not re.fullmatch(r'-?(0x)?[0-9A-F]+', self.num(e[1]))
        if k == 'buf':
            return True
        if k == 'sel':
            return self.is_pointer(e[2]) or self.is_pointer(e[3])
        if k in ('+', '-') and len(e) == 3 and self.etype(e) == 'i':
            return self.place_of(e, 0) is not None or any((t := self.typ(p)) and t[0] in ('ptr', 'ref') for p, n in linear(e)[0].items() if n == 1)
        return False

    def raw(self, e, need=0):
        """The text of a value as it is; x() makes a number of a pointer."""
        s, p = self.text(e)
        return f'({s})' if p < need else s

    def x(self, e, need=0):
        if self.is_pointer(e):
            return f'((s32){self.raw(e, 14)})' if need > 14 else f'(s32){self.raw(e, 14)}'
        return self.raw(e, need)

    def mem(self, size, a):
        a = fold(a)
        hit = self.place_of(a, SIZE[size])
        if self.host and a == KEEPER and size == 'w' and hit:
            return f'({self.host}*){hit[0]}', 14
        if hit and hit[1][0] not in ('class', 'array'):
            s, t = hit
            p = 14 if s[0] == '*' else 15
            if size == 'f' and t[0] != 'float':
                return (f'flt({"(s32)" if t[0] in ("ptr", "other") else ""}{s})', 15) if not getattr(self, 'left', False) else (f'(f32&){s}', 14)
            if size == 'w' and t[0] == 'float':
                return (f'bits({s})', 15) if not getattr(self, 'left', False) else (f'(s32&){s}', 14)
            if t[0] == 'int' and size in ('u8', 's8', 'u16', 's16') and t[3] != 'bool' and t[2] != (size[0] == 's') and not getattr(self, 'left', False):
                return f'({size}){s}', 14
            return s, p
        parts, const = linear(a)
        ct = T.CTYPE[size]
        if not parts and not BASE <= const < BSS_END:                       # the console's own memory
            return f'(*({ct}*)0x{const:X})', 15
        if not parts:
            return self.unknown(const, size), 15
        if RODATA <= const < BSS_END:
            es = SIZE[size]
            if all(n % es == 0 for n in parts.values()):
                n = self.unknown(const, size, True)
                return f'{n}[{self.index(parts, es, 0)}]', 15
            return f'field<{ct}>(&{self.unknown(const, "u8")}, {self.sum_(parts, 0)})', 15
        base = next((p for p, n in parts.items() if n == 1 and (t := self.typ(p)) and t[0] == 'ptr'), None) or next((p for p, n in parts.items() if n == 1), None)
        if base is None:
            return f'*({ct}*)({self.x(a)})', 14
        rest = {p: n for p, n in parts.items() if p != base}
        b = self.at_buffer(base[1]) if base[0] == 'buf' else 'this' if base == self.this else self.raw(base)
        return f'field<{ct}>({b}, {self.sum_(rest, const)})', 15

    def sum_(self, parts, const):
        s = [self.x(q, 12) if n == 1 else f'{self.x(q, 13)} * {n}' if n > 0 else f'-{self.x(q, 14)}' + (f' * {-n}' if n != -1 else '') for q, n in parts.items()]
        v = s32(const)
        return re.sub(r' \+ -', ' - ', ' + '.join(s + ([hex(v).replace('0x', '0x').upper().replace('0X', '0x')] if v or not s else [])))

    def unknown(self, a, size, array=False):
        """A variable that no header has: declared at the top of the file."""
        n = self.game.name_of(a)
        ty = T.CTYPE[size]
        old = self.globals.get(a)
        if old and old[0] != ty:
            return f'({ty}&){old[1]}' if not array else f'(({ty}*)&{old[1]})'
        self.globals[a] = ty, n, array or bool(old and old[2])
        return n if array or not (old and old[2]) else n + '[0]'

    def num(self, v, wide=False):
        v &= M32
        g = self.game
        if v in self.db.vars:
            n, t, _ = self.db.vars[v]
            self.uses_var(v)
            return n if t[0] == 'array' else '&' + n
        if v & ~1 in g.at and v & ~1 >= BASE + 0x100:
            f = self.db.at.get(v & ~1)
            if f and (f['kind'] or f['cls'] and not f['static']):
                n = f'func_{v & ~1:08X}'
            else:
                n = self.function_name(v & ~1)
            if f and f.get('made'):
                self.extern[f'{n}({decl.types(f)})'] = decl.prototype(f['ret'], n, decl.types(f))
            elif not f or n.startswith('func_'):
                self.extern.setdefault(n, ('void', []))
            if f and not n.startswith('func_') and self.db.overloaded(f):
                return f'({decl.text(f["ret"], f"(*)({decl.types(f)})")})&{n}'
            return '&' + n
        if BASE < v < BSS_END and (t := self.text_at(v)) and (v < TEXT_END or re.fullmatch(r'[\x20-\x7e]{3,}', t)):
            return literal(t)
        if RODATA <= v < BSS_END:
            if v not in self.globals:
                self.globals[v] = 'u8', g.name_of(v), True
            return ('&' if not self.globals[v][2] else '') + self.globals[v][1]
        return self.digits(v)

    @staticmethod
    def digits(v, wide=False):
        s = s32(v & M32)
        if s <= -0x100000:
            return f'(s32)0x{v:X}'
        return str(s) if -10 < s < 10 or 0 < s <= 4096 and not s & s - 1 and s < 256 else f'-0x{-s:X}' if -0x100000 < s < 0 else f'0x{v:X}'

    def function_name(self, a):
        f = self.db.at.get(a)
        if f:
            return f'{f["cls"]}::{f["name"]}' if f['cls'] else f['name']
        return self.game.name_of(a)

    def flag(self, o):
        """Notes for tools/flags.py what is passed on as true or false, but isn't known to be that."""
        t = self.typ(o)
        if t and t[3:] == ('bool',):
            return
        if o[0] == 'w' and o[1][0] == 'in' and (hit := getattr(self, 'slots_', {}).get(o[1][2])):
            FLAGS.add(('param', f'{self.f.addr:08X}', hit[0]))
        elif o[0] == 'ld' and SIZE[o[1]] == 1:
            self.last = None
            hit = self.place_of(self.open(o[2]), 1)
            if hit and self.last:
                FLAGS.add(('field', *self.last))
            elif hit and (m := re.fullmatch(r'data_([0-9A-F]{8})', hit[0])):
                FLAGS.add(('var', m[1], ''))

    def conv(self, e, t):
        """The text of a value for a place that has a type."""
        t = t or S32
        if FLAGS is not None and t[3:] == ('bool',):
            self.flag(self.open(e))
        elif FLAGS is not None and (t[0] == 'int' and t[1] < 4 or t[0] == 'enum' and self.db.size(t) < 4):
            o = self.open(e)
            if o[0] == 'w' and o[1][0] == 'in' and (hit := getattr(self, 'slots_', {}).get(o[1][2])) and (self.typ(o) or S32)[0] == 'int' and (self.typ(o) or S32)[1] == 4:
                FLAGS.add(('narrow', f'{self.f.addr:08X}', f'{hit[0]} {t[3] if t[0] == "int" else t[1]}'))
        if t[0] == 'float':
            return self.fl(e)
        if self.etype(e) in 'fd' and t[0] != 'float':
            return f'bits({self.fl(e)})'
        o = self.open(e)
        if t[0] in ('ptr', 'ref'):
            if o == c(0):
                return 'NULL' if t[0] == 'ptr' else f'*({decl.text(("ptr", t[1]))})NULL'
            star = '*' if t[0] == 'ref' else ''
            want = t[1]
            if o[0] == 'str':
                s = self.conv(o[1], ('ptr', ('int', 1, False, 'char')))
                return s if want == ('class', 'sead::SafeString') and star else f'{star}({decl.text(("ptr", want))})&(const sead::SafeString&)sead::SafeString({s})'
            if o[0] == 'sel' and want == ('void',) and star == '' and self.typ(o[2]) != self.typ(o[3]) and o[2] != c(0) != o[3]:       # one type for both
                s = [self.conv(x, t) for x in o[2:4]]
                return f'{(lambda q: q[0] if q[1] > 3 else "(" + q[0] + ")")(self.condition(o[1]))} ? ' + ' : '.join(x if x.startswith('(void*)') else f'(void*){x}' if re.fullmatch(r'&?[\w.>\[\]-]+', x) else f'(void*)({x})' for x in s)
            if o[0] == 'c' and want[3:] == ('char16',) and (s := self.wide_text_at(o[1])):
                return s
            if o[0] == 'c' and want[3:] == ('char',) and (s := self.text_at(o[1]) or self.sure_text_at(o[1])) is not None:
                return star + literal(s)
            have = self.typ(o)
            if o[0] == 'sel' and not (have and have[0] == 'ptr' and have[1] == want):
                two = [self.conv(x, ("ptr", want)) for x in o[2:4]]
                of = [self.db.vars[x[1]][1] if x[0] == 'c' and x[1] in self.db.vars else want for x in o[2:4]]
                if of[0] != of[1] and want not in of and two[0][0] == '&':                 # objects of two classes: as their parent
                    two[0] = f'({decl.text(("ptr", want))}){two[0]}'
                s = f'{(lambda q: q[0] if q[1] > 3 else "(" + q[0] + ")")(self.condition(o[1]))} ? {two[0]} : {two[1]}'
                return f'*({s})' if star else s
            if have and have[0] in ('ptr', 'ref') and self.is_pointer(o):
                if have[1] == want or want[0] == 'void' and have[1][3:] not in (('char',), ('char16',)) or have[1][0] == want[0] == 'class' and self.db.begins(have[1][1], want[1]):
                    if o[0] == 'buf':
                        return self.buffer(o[1]) if star else self.at_buffer(o[1])
                    if o[0] in ('w', 'ld', 'sel', 'cast') or o[0] == 'c' and o[1] not in self.db.vars:
                        return star + ('this' if o == self.this else self.raw(o, 14 if star else 0))
            if want[0] != 'void':
                hit = self.place_of(o, 0, want) if o[0] in ('+', '-', 'w', 'ld', 'c') else None
                if hit and hit[1] == want or hit and hit[1][0] == want[0] == 'class' and self.db.begins(hit[1][1], want[1]):
                    s = '*' + hit[0][:-2] if hit[0][-2:] == '->' else hit[0]
                    return s if star else s[1:] if s[0] == '*' else '&' + s
                if hit and hit[1][0] == 'array' and hit[1][1] == want:
                    return hit[0] if not star else f'{hit[0]}[0]'
            elif o[0] == 'buf' and o[1] not in self.bt:
                return self.buffer(o[1])
            elif o[0] in ('+', '-') and self.is_pointer(o) and self.text(o)[0].startswith(('&', '(u8*)')) and not (have and have[1][3:] == ('char',)):
                return self.raw(o)
            other = have and have[0] == 'ptr' and have[1][0] == want[0] == 'class' and (self.db.derives(have[1][1], want[1]) or self.db.derives(want[1], have[1][1])) and not (self.db.begins(have[1][1], want[1]) or self.db.begins(want[1], have[1][1]))
            return f'{star}({decl.text(("ptr", want))}){"(void*)" * bool(other)}{self.raw(o, 14)}'      # no step to the place of a second parent
        if t[0] == 'enum':
            if o[0] == 'c':
                v = str(s32(o[1]))
                return self.db.enums.get(t[1], {}).get(v) or (v if t[1].endswith('::State') else f'({t[1]}){v}')
            have = self.typ(o)
            if t[1].endswith('::State'):
                return self.x(o)
            v = self.value.get(o) if o[0] == 'w' else None
            if v and v[0] == 'call':                                        # what it gives back counts, not what it is used as
                have = (self.callee(v[1]) or {'ret': S32})['ret']
            return self.raw(o) if have and have[:2] == t[:2] else f'({t[1]}){self.x(o, 14)}'
        if t[3:] == ('bool',) and o[0] == 'c' and o[1] < 2:
            return 'true' if o[1] else 'false'
        if t == ('other', 'va_list', 4):
            return self.raw(o) if o[0] == 'w' and o[1][0] == 'in' and t in [x for _, x in (self.me or {}).get('ps', ())] else f'args_at({self.raw(o)})'
        if t[0] == 'other':
            return f'({t[1]}){self.raw(o, 14)}'
        if t[0] == 'class':
            hit = self.place_of(o, 0, t) if o[0] in ('+', 'w') else None
            return hit[0] if hit else f'*({t[1]}*){self.raw(o, 14)}'
        return self.x(o)

    def plain(self, e, need=0):
        """The text of a value for a place that has none: addresses in our words where that is possible."""
        o = self.open(e)
        if o == self.this:
            return 'this'
        if o[0] == 'buf':
            return self.at_buffer(o[1])
        if o[0] in ('+', '-') and (hit := self.place_of(o, 0)):
            s = hit[0]
            s = s if hit[1][0] == 'array' else s[1:] if s[0] == '*' else '&' + s
            return f'({s})' if need > 14 else s
        return self.raw(o, need)

    def text(self, e):
        k = e[0]
        if k == 'w':
            if e == self.this:
                return 'this', 15
            v = self.value.get(e)
            if v is None:
                return f'bits({self.names[e]})' if e in self.asfloat else self.names[e], 15
            if v[0] != 'call':
                return self.text(self.open(v))
            f = self.callee(v[1])
            if f and f['ret'][0] == 'ref' and not (s := self.calltext(v[1])[0]).startswith(('func_', '((', 'vcall<')):
                return '&' + s, 14
            return self.calltext(v[1])[0] + ('.v[0]' if f and f['ret'][1:2] and f['ret'][1] in ('F2', 'F3', 'F4') else ''), 15
        if k == 'c':
            if e[1] in self.infos:
                return f'{self.infos[e[1]]}::getRuntimeTypeInfoStatic()', 15
            s = self.num(e[1], True)
            return s, 15 if s[0] not in '-(&' else 14
        if k == 'buf':
            return (s := self.at_buffer(e[1])), 14 if s[0] == '&' else 15
        if k == '&' and e[2][0] == 'c' and s32(e[2][1]) < -1 and (e[2][1] ^ M32).bit_count() < 9:
            return f'{self.x(e[1], 8)} & ~{self.digits(e[2][1] ^ M32)}', 8
        if k == 'cast':
            return f'sead::DynamicCast<{self.infos[e[1][1]]}>({self.object(e[2], self.infos[e[1][1]])})', 15
        if k == 'str':
            return f'(s32)&(const sead::SafeString&)sead::SafeString({self.conv(e[1], ("ptr", ("int", 1, False, "char")))})', 14
        if k == 'sel' and self.is_pointer(e):
            t = self.typ(e)
            t = t if t and t[0] == 'ptr' else ('ptr', ('void',))
            s = [self.conv(e[2], t), self.conv(e[3], t)]
            if t == ('ptr', ('void',)) and any(x.startswith('(u8*)') for x in s):       # one type for both
                s = [x if x.startswith('(u8*)') or x == 'NULL' else f'(u8*)({x})' if re.search('[-+?]', x) else f'(u8*){x}' for x in s]
            return f'{(lambda q: q[0] if q[1] > 3 else "(" + q[0] + ")")(self.condition(e[1]))} ? {s[0]} : {s[1]}', 3
        if k in ('+', '-') and len(e) == 3 and self.etype(e) == 'i':
            hit = self.place_of(e, 0)
            if hit:
                s = hit[0]
                return (s, 15) if hit[1][0] == 'array' else (s[1:], 15) if s[0] == '*' else ('&' + s, 14)
            parts, const = linear(e)
            for p in parts:
                t = self.typ(p)
                if t and t[0] in ('ptr', 'ref'):
                    e = rebuild(e, lambda y: y)
                    return f'(u8*){self.raw(p, 14)} + {self.sum_({q: n for q, n in parts.items() if q != p}, const)}' if parts[p] == 1 else super().text(e)[0], 12
        if k == '+' and e[2][0] == 'c' and RODATA <= -e[2][1] & M32 < BSS_END:
            return f'{self.x(e[1], 12)} - {self.x(c(-e[2][1] & M32), 13)}', 12
        if k == '+' and e[2][0] == 'c' and self.is_pointer(e[2]):
            return f'{self.x(e[1], 12)} + {self.x(e[2], 13)}', 12
        if k in ('bits',) and e[1][0] != 'flt' and self.etype(e[1]) in 'fd':
            return f'bits({self.fl(e[1])})', 15
        return super().text(e)

    def unsigned(self, e):
        if e[0] in ('w', 'ld') and (t := self.typ(e)) and t[0] == 'int' and t[1] == 4 and not t[2]:
            return True
        return super().unsigned(e)

    def signed(self, e, need=0):
        return f'(s32){self.x(e, 14)}' if self.unsigned(e) else self.x(e, need)

    def u(self, e, need=11):
        t = self.typ(e)
        if e[0] == 'c' and e[1] < 1 << 31 or t and (t[0] == 'int' and not t[2] or t[0] == 'ptr') or self.unsigned(e):
            return self.x(e, need)
        return f'(u32){self.x(e, 14)}'

    def condition(self, k):
        if k[0] in ('&&', '||'):
            some = [y for y in k[1:] if self.truth(y) is None]              # what the compiler carries along although it knows it
            if len(some) == len(k) - 1:
                return super().condition(k)
            if (t := self.truth(k)) is not None:
                return ('true' if t else 'false'), 16
            return self.condition(some[0] if len(some) == 1 else (k[0], *some))
        _, cc, kind, a, b = k
        a, b = self.open(a), self.open(b)
        if a[0] == 'c' and b[0] == 'bits' and kind == 'cmp' and (o := {'eq': 'eq', 'ne': 'ne', 'gt': 'lt', 'lt': 'gt', 'ge': 'le', 'le': 'ge'}.get(cc)):
            a, b, cc = b, a, o
        zero = b == c(0) or kind == 's' and cc in ('eq', 'ne')
        t = self.typ(a)
        if cc in ('hi', 'ls') and zero and kind == 'cmp':
            cc = 'ne' if cc == 'hi' else 'eq'
        if cc in ('eq', 'ne') and zero and kind in ('cmp', 's') and self.etype(a) not in 'fd':
            if a[0] == 'cast':
                return ('!' if cc == 'eq' else '') + f'sead::IsDerivedFrom<{self.infos[a[1][1]]}>({self.object(a[2], self.infos[a[1][1]])})', 14 if cc == 'eq' else 15
            if t and (t[0] == 'ptr' or t[3:] == ('bool',)):
                return ('!' if cc == 'eq' else '') + self.raw(a, 14 if cc == 'eq' else 6), 14 if cc == 'eq' else self.text(a)[1]
        if kind == 'cmp' and b[0] == 'c' and (than := self.float_limit(cc, b[1])):
            if a[0] == 'bits' or a in self.asfloat:
                return f'{self.fl(a[1], 11) if a[0] == "bits" else self.names[a]} {than} {self.fl(("flt", b), 11)}', 10
            if a[0] == 'ld' and t and t[0] == 'float':
                return f'{self.mem("f", a[2])[0]} {than} {self.fl(("flt", b), 11)}', 10
        v = c(-b[1] & 0xFFFFFFFF) if kind == 'cmn' and b[0] == 'c' else b
        if t and t[0] == 'enum' and b[0] == 'c' and (kind in ('cmp', 'cmn') or zero) and (cc in ('eq', 'ne') or cc in ('gt', 'lt', 'ge', 'le') and str(s32(v[1])) in self.db.enums.get(t[1], ())):
            return f'{self.x(a, 10)} {T.CMP[cc]} {self.conv(v, t)}', 9 if cc in ('eq', 'ne') else 10
        q = self.typ(b)
        if kind == 'cmp' and cc in ('eq', 'ne', 'cs', 'cc', 'hi', 'ls') and t and q and t[0] == q[0] == 'ptr' and self.is_pointer(a) and self.is_pointer(b):
            if t == q or cc in ('eq', 'ne') and t[1][0] == q[1][0] == 'class' and (self.db.begins(t[1][1], q[1][1]) or self.db.begins(q[1][1], t[1][1])):
                return f'{self.raw(a, 11)} {T.CMP[cc]} {self.raw(b, 11)}', 9 if cc in ('eq', 'ne') else 10
            if cc not in ('eq', 'ne'):
                return f'(u32){self.raw(a, 14)} {T.CMP[cc]} (u32){self.raw(b, 14)}', 10
        if kind == 'cmp' and cc in ('eq', 'ne', 'cs', 'cc', 'hi', 'ls') and bool(t and t[0] == 'ptr') != bool(q and q[0] == 'ptr') and not zero:
            return f'(u32){self.x(a, 14)} {T.CMP[cc]} (u32){self.x(b, 14)}', 10
        return super().condition(('cond', cc, kind, a, b))

    def truth(self, k):
        """True or False for a condition that is always the same, else None."""
        if k[0] in ('&&', '||'):
            ts, end = [self.truth(y) for y in k[1:]], k[0] == '||'
            return end if end in ts else None if None in ts else not end
        _, cc, kind, a, b = k
        a, b = self.open(a), self.open(b)
        if kind not in ('cmp', 's') or a[0] != 'c' or b[0] != 'c' or kind == 's' and b != c(0):
            return None
        u, v = a[1] & 0xFFFFFFFF, b[1] & 0xFFFFFFFF
        x, y = s32(u), s32(v)
        return {'eq': u == v, 'ne': u != v, 'gt': x > y, 'le': x <= y, 'ge': x >= y, 'lt': x < y}.get(cc) if kind == 's' else \
            {'eq': u == v, 'ne': u != v, 'gt': x > y, 'le': x <= y, 'ge': x >= y, 'lt': x < y, 'hi': u > v, 'ls': u <= v, 'cs': u >= v, 'cc': u < v}.get(cc)

    def cast_line(self, m):
        """The same variable goes on as the cast object."""
        t = next((self.vt.get(w) for w, n in self.names.items() if n == m[2]), None)
        s = f'sead::DynamicCast<{m[1]}>({re.search(chr(92) + "(((?:" + chr(92) + "(" + chr(92) + "w+" + chr(92) + "*" + chr(92) + "))?" + m[2] + ")" + chr(92) + ")" + chr(92) + ")", m[0])[1]})'
        return f'{m[2]} = {s if t and t[0] == "ptr" and t[1][0] == "class" and (t[1][1] == m[1] or self.db.derives(m[1], t[1][1])) else f"({decl.text(t)}){s}"};' if t else m[0]

    def object(self, e, c):
        """An object to ask what it is: as something that says it."""
        t, first = self.typ(e), self.db.teller(c)
        if t and t[0] == 'ptr' and t[1][0] == 'class' and self.db.derives(t[1][1], first) and self.db.teller(t[1][1]) == first:
            return self.raw(e)
        return self.conv(e, ('ptr', ('class', first)))

    def calltext(self, o):
        _, t, args, res, regs = o
        t = self.open(t)
        args = [self.open(a) for a in args]
        f = self.callee(o)
        if t[0] == 'c' and t[1] in self.said:
            return self.said[t[1]], 15
        if t[0] == 'c':
            a = t[1] & ~1
            what = self.game.helpers.get(a)
            if what in T.CALLED:
                to = [('ptr', ('void',))] * (2 if what == 'copy' else 1) + [S32, S32]
                return f'{"__aeabi_memclr" if what == "clear" else T.CALLED[what]}({", ".join(self.conv(x, t) for x, t in zip(args, to))})', 15
            if f and not (f['ret'] == ('void',) and self.got(o) and f['kind'] != 'ctor') and not (('r', 1) in self.got(o) and self.db.size(f['ret']) < 8):
                if s := self.known_call(o, f, args):
                    return s, 15
            kinds = [self.etype(x) for x in args]
            sig = self.sigs.get(a)
            n = f'func_{a:08X}' if f and f['cls'] else self.game.name_of(a) or f'func_{a:08X}'
            ret = self.rtype(sig[2] if sig else sum(BIT[r] for r in self.got(o)))
            address, ps, r = T.pointers().get(a, 0), [], 0
            for k in kinds:
                ps.append('f32' if k == 'f' else 'f64' if k == 'd' else 'void*' if r < 4 and address >> r & 1 else 's32')
                r += k not in 'fd'
            if f and not f['cls'] and (ret, ps) != (decl.text(f['ret']), [decl.text(t) for _, t in f['ps']]):       # declared in another way
                n = f['name']
                if f.get('made'):
                    self.extern[f'{n}({decl.types(f)})'] = decl.prototype(f['ret'], n, decl.types(f))
                which = f'({decl.text(f["ret"], f"(*)({decl.types(f)})")})' if self.db.overloaded(f) else ''
                n = f'(({ret} (*)({", ".join(ps)})){which}&{n})'
            else:
                self.extern[f'{n}({", ".join(ps)})'] = ret, ps
            s = [self.fl(x) if k in 'fd' else self.conv(x, ('ptr', ('void',)) if p == 'void*' else S32) for x, k, p in zip(args, kinds, ps)]
            return f'{n}({", ".join(s)})', 15
        v = self.virtual(t, args)
        if v:
            off, f, owner = v
            if f and not (f['ret'] == ('void',) and self.got(o)):
                return self.known_call(o, f, args), 15
            obj = self.raw(args[0], 15)
            r = self.rtype(sum(BIT[r] for r in self.got(o)))
            return f'vcall<{r}>({", ".join([obj, f"0x{off:X}"] + [self.fl(x) if self.etype(x) in "fd" else self.x(x) for x in args[1:]])})', 15
        if t[0] == 'pmf':
            obj = 'this' if args[0] == self.this else self.raw(args[0], 15)
            where = self.place_of(t[1], 8) or self.place_of(t[1], 0)
            p = where[0] if where and '[' in where[0] else f'(*(Member*)({self.plain(t[1])}))'
            r = self.rtype(sum(BIT[r] for r in self.got(o)))
            if p[0] == '(' or where[1][0] in ('array', 'int') or not self.is_pointer(args[0]):
                return f'pcall<{r}>({", ".join([obj, self.conv(t[1], ("ptr", ("void",)))] + [self.fl(x) if self.etype(x) in "fd" else self.x(x) for x in args[1:]])})', 15
            return f'({obj}->*{p})({", ".join(self.fl(a) if self.etype(a) in "fd" else self.plain(a) for a in args[1:])})', 15
        r = self.rtype(sum(BIT[r] for r in self.got(o)))
        kinds = [self.etype(a) for a in args]
        return f'(({r} (*)({", ".join("f32" if k == "f" else "s32" for k, a in zip(kinds, args))})){self.raw(t, 14)})' \
               f'({", ".join(self.fl(a) if k in "fd" else self.x(a) for a, k in zip(args, kinds))})', 15

    def behind(self, on, f):
        """Whether a class or one between it and the function's has another function with that name."""
        while on and on != f['cls'] and self.db.derives(on, f['cls']):
            if any(g['name'] == f['name'] for g in self.db.of_class.get(on, ())):
                return True
            on = self.db.classes[on]['bases'][0][0]
        return False

    def case(self, v, e):
        t = self.typ(self.open(e))
        return self.db.enums.get(t[1], {}).get(str(v), v) if t and t[0] == 'enum' else v

    def known_call(self, o, f, args):
        pairs = self.wants(('call', o[1], args), f)
        s = [(self.open(a), t) for a, t in pairs]
        back = None
        if f['ret'][0] == 'class' and self.db.size(f['ret']) > 4:
            back, s = s[0][0], s[1:]
        whole = [t for _, t in f['ps']]
        if f['static'] and not f.get('variadic') and len(s) > len(whole):   # more than its declaration has
            return None
        name = f['name']
        if f.get('made'):
            ps = decl.types(f) if len(whole) == len(f['ps']) else ', '.join(decl.text(t) for t in whole)
            self.extern[f'{name}({ps})'] = decl.prototype(f['ret'], name, ps)
        if not f['static']:
            if not s:                                                       # a function that doesn't look at its object
                s = [(self.this or c(0), ('ptr', ('class', f['cls'])))]
            obj, want = s[0]
            s = s[1:]
            have = self.typ(obj)
            if f['kind'] == 'ctor':
                args = [self.conv(a, t) for a, t in s]
                if f['cls'] in BUFFERED:                                    # it writes there
                    args[0] = '(char*)' + args[0].removeprefix('(const char*)')
                return f'new ({self.conv(obj, ("ptr", ("void",)))}) {f["cls"]}({", ".join(args)})'
            direct = (f['virtual'] or f['kind'] == 'dtor' and any(x[2] == 'dtor' for x in self.db.slots(f['cls']))) and self.open(o[1])[0] == 'c'
            on = self.cls if obj == self.this else have[1][1] if (have := self.typ(obj)) and have[0] == 'ptr' and have[1][0] == 'class' else None
            direct = direct or self.open(o[1])[0] == 'c' and not f['kind'] and self.behind(on, f)
            if obj == c(0):
                head = f'(({f["cls"]}*)NULL)->' + (f['cls'] + '::' if direct else '')
            elif obj == self.this and not self.moves:
                own = f'{f["cls"]}::' if direct and f['cls'] != self.cls else ''
                head = own if self.db.begins(self.cls, f['cls']) else f'(({f["cls"]}*){"(void*)" * self.db.derives(self.cls, f["cls"])}this)->'
            else:
                e = self.conv(obj, want)
                if f['kind'] == 'dtor' and (not have or have[1] != want[1]):
                    e = f'(({f["cls"]}*){e})'
                head = f'({e})->' if ' ? ' in e else e[1:] + '.' if e[0] == '&' else f'({e})->' if e[0] in '(*' else e + '->'
                if direct and not (f['kind'] == 'dtor' and head[-1] == '.'):
                    head += f['cls'] + '::'
            name = head + name
        elif f['cls']:
            name = f'{f["cls"]}::{name}'
        given = [self.conv(a, t) for a, t in s]
        if self.db.overloaded(f):                                           # a text would go to the one that takes a text
            given = [f'sead::SafeString({x})' if self.open(a)[0] == 'str' and t == ('ref', ('class', 'sead::SafeString')) and x[0] != '*' else x for x, (a, t) in zip(given, s)]
        if f.get('made') or f['cls'] in self.db.made:
            given = [f'(sead::Vector3f*){x}' if x == '&sead::Vector3f::zero' else x for x in given]
        if self.me and f['virtual'] and f['name'] == self.me['name'] and self.open(o[1])[0] == 'c' and len(given) < len(whole) == len(self.me['ps']):
            given += [n for n, _ in self.me['ps'][len(given):]]
        given += ['0.0f' if t[0] == 'float' else 'NULL' if t[0] == 'ptr' else '0' for t in whole[len(given):]]     # what the function called doesn't look at
        if f['kind'] == 'dtor' and name[0] == '~':
            name = f'this->{f["cls"]}::{name}'
        out = f'{name}({", ".join(given)})'
        if back is not None:
            return f'{self.plain(back) if back[0] != "buf" else self.buffer(back[1])} = {out}' if back[0] == 'buf' else f'*{self.raw(back, 14)} = {out}'
        return out

    # ---- statements

    def result(self, b):
        return re.sub(r'^return F[234]\{(.*)\};$', r'return pack(\1);', self.result_(b))

    def result_(self, b):
        rs = b.cond or []
        ret = self.me['ret'] if self.me else None
        if self.me and (self.me['kind'] or ret[0] == 'void'):
            return 'return;'
        if not rs and ret:                                                  # others with this slot give something back
            return 'return 0.0f;' if ret[0] == 'float' else 'return NULL;' if ret[0] == 'ptr' else 'return 0;' if ret[0] == 'int' else 'return;'
        if rs and ret and ret[0] != 'void' and not (ret[0] == 'class' and self.db.size(ret) > 4):
            es = [self.open(e) for e in rs]
            if ret[0] == 'int' and ret[1] == 8 or ret[0] == 'float' and self.etype(es[0]) not in 'fd' or ret[0] != 'float' and self.etype(es[0]) in 'fd':
                return super().result(b)
            return f'return {self.conv(es[0], ret)};'
        return super().result(b)

    def declares(self, o, got):
        m = super().declares(o, got)
        return m & ~2 if m & 3 == 3 and ('r', 1) not in got and (f := self.callee(o)) and self.db.size(f['ret']) < 8 else m

    def returned(self, o, s, w):
        """A call's result for the variable that keeps it."""
        f, t = self.callee(o), self.vt.get(w)
        ptr = bool(f) and (f['kind'] == 'ctor' or f['ret'][0] in ('ptr', 'ref'))
        if f and f['ret'][0] == 'ref' and not s.startswith(('func_', '((', 'vcall<')):
            s = '&' + s
        if t and t[0] == 'ptr':
            have = ('ptr', ('class', f['cls'])) if f and f['kind'] == 'ctor' else ('ptr', f['ret'][1]) if ptr else None
            return s if have == t else f'({decl.text(t)}){s}'
        if t and t[0] == 'enum' and not (f and f['ret'][:2] == t[:2]):
            return f'({t[1]}){s}'
        return f'(s32){s}' if ptr and w not in self.asfloat else s

    def cast(self, w, s):
        t = self.vt.get(w)
        return f'({decl.text(t)}){s}' if t and t[0] in ('ptr', 'enum') else s

    def assign(self, w, s):
        s = super().assign(w, s)
        return re.sub(r'^(\w+) \+= 1;$', r'\1++;', re.sub(r'^(\w+) -= 1;$', r'\1--;', s))

    def value_text(self, w, e):
        if w in self.asfloat or self.kind(w) in 'fd':
            return super().value_text(w, e)
        return self.conv(e, self.vt.get(w) or S32)

    def statements(self, b):
        out, ops = [], b.ops
        for o in ops:
            if o[0] == 'st':
                a, v = self.open(o[2]), self.open(o[3])
                if self.hidden(o, a, v):
                    continue
                size = o[1]
                if v[0] in ('u8', 's8') and size == 'u8' or v[0] in ('u16', 's16') and size == 'u16':
                    v = v[1]
                if size == 'f' and v[0] == 'flt' and not (v[1][0] == 'c' and floated(v[1][1])) and v[1] not in self.asfloat:
                    size, v = 'w', v[1]
                if size == 'w' and v[0] == 'bits':
                    size, v = 'f', v[1]
                hit = self.place_of(a, SIZE[size])
                if hit and hit[1][0] == 'float' and size == 'w' and not (v[0] == 'c' and 0 < v[1] < 0x800000):
                    size, v = 'f', ('ld', 'f', v[2]) if v[0] == 'ld' and v[1] == 'w' and (not (of := self.place_of(self.open(v[2]), 4)) or of[1][0] == 'float') else ('flt', v)
                self.left = True
                p = self.mem(size, a)[0]
                self.left = False
                s = self.fl(v) if size in 'fd' else self.conv(v, hit[1] if hit and not (hit[1][0] == 'float' and size == 'w') else INTS[size])
                m = re.match(re.escape(p) + r' ([+\-*&|^]|<<) (.*)$', s)
                line = f'{p} {m[1]}= {m[2]};' if m and not re.search(r' [+\-*&|^?<>=]', m[2]) else f'{p} = {s};'
                out.append(re.sub(r'^(\*.*) ([+-])= 1;$', r'(\1)\2\2;', line) if line[0] == '*' else re.sub(r'^(.*) \+= 1;$', r'\1++;', re.sub(r'^(.*) -= 1;$', r'\1--;', line)))
            elif o[0] == 'copy':
                to, of = self.open(o[2]), self.open(o[3])
                n = 4 * o[1]
                p, q = self.struct(to, n), self.struct(of, n)
                out.append(f'{p[0]} = {q[0]};' if p and q and p[1] == q[1] else f'copy<{o[1]}>({self.conv(to, ("ptr", ("void",)))}, {self.conv(of, ("ptr", ("void",)))});')
            elif o[0] == 'call' and self.hidden_call(o):
                out.append(MADE + f'{linear(self.open(o[2][0]))[1]:X}')
            else:
                keep, b.ops = b.ops, [o]
                out += super().statements(b)
                b.ops = keep
        return self.vectors(out)

    def struct(self, a, n):
        """What has n bytes at an address."""
        if a[0] == 'buf' and a[1] in self.bt and self.db.size(self.bt[a[1]]) == n:
            return self.buffer(a[1]), self.bt[a[1]]
        t = self.typ(a)
        if a[0] != '+' and t and t[0] == 'ptr' and self.db.size(t[1]) == n:
            return ('*' + self.raw(a, 14), t[1])
        for name, d in self.db.classes.items():
            if d['size'] == n and (hit := self.place_of(a, 0, ('class', name))) and hit[1] == ('class', name):
                return hit
        return None

    def vectors(self, lines):
        """a.x = b.x; a.y = b.y; a.z = b.z; is a = b. And what a constructor does to a string of its class is the string's own constructor."""
        if self.me and self.me['kind'] == 'ctor':
            for m in [m for s in lines if (m := re.fullmatch(r'(m\w+(?:\[\d+\])?)\.mStringTop = &\1\.mBuffer\[0\];', s))]:
                x = re.escape(m[1])
                hit = [next((i for i, s in enumerate(lines) if re.fullmatch(p, s)), -1) for p in (
                    re.escape(m[0]), rf'{x}\.mBufferSize = \w+;', rf'(?:\(\(char\*\){x}\.mStringTop\)|{x}\.mBuffer)\[\w+\] = 0;', rf'(?:\*\(\(char\*\){x}\.mStringTop\)|{x}\.mBuffer\[0\]) = 0;')]
                if -1 not in hit:
                    lines = [s for i, s in enumerate(lines) if i not in hit]
        out = []
        for s in lines:
            out.append(s)
            if len(out) >= 3:
                m = [re.fullmatch(r'(.+)\.([xyz]) = (?!-)(.+)\.([xyz]);', x) for x in out[-3:]]
                if all(m) and len({x[1] for x in m}) == len({x[3] for x in m}) == 1 and [x[2] for x in m] == [x[4] for x in m] == ['x', 'y', 'z']:
                    out[-3:] = [f'{m[0][1]} = {m[0][3]};']
        return out

    def hidden(self, o, a, v):
        """The tables of virtual functions that constructors and destructors set: the compiler's business."""
        if not self.me or not self.me['kind'] or o[1] != 'w' or v[0] != 'c' or not RODATA <= v[1] < BSS_END:
            return False
        parts, off = linear(a)
        if list(parts) != [self.this]:
            return False
        if not classes.is_table(self.game, v[1]):                           # of a parent that can't be made: nothing else is ever put there
            return v[1] % 4 == 0 and v[1] < RODATA_END and (not off and bool(self.db.classes[self.cls].get('table')) or off in self.db.second(self.cls))
        return not off or off in self.db.second(self.cls) or self.member(off, v[1])

    def member(self, off, table=None, cls=None):
        """Whether an object of a class lies at an offset, so that the compiler makes and unmakes it."""
        for o, _, t, _ in self.db.classes[self.cls]['fields']:
            if t[0] == 'array' and t[1][0] == 'class' and o <= off < o + self.db.size(t) and not (off - o) % self.db.size(t[1]):
                o, t = off, t[1]
            if o == off and t[0] == 'class':
                if cls:
                    return self.db.derives(t[1], cls)
                for c in (t[1], *self.db.bases(t[1])) if t[1] in self.db.classes else ():       # or its parent's, on the way
                    have = self.db.classes[c].get('table') or next((a for a, n in self.db.table.items() if n == c), None)
                    if have and (int(have, 16) if isinstance(have, str) else have) == table:
                        return True
                return 'FixedSafeString<' in t[1] and 'FixedSafeStringBase<' in classes.name(f'{table:08X}')
        return False

    def hidden_call(self, o):
        """A constructor calls its parent's and its members' constructors first, a destructor theirs last."""
        f = self.callee(o)
        if self.me and self.me['kind'] and o[1][0] == 'c' and o[1][1] & ~1 in ARRAYS.get(self.me['kind'], ()) and len(o[2]) == 4:
            return self.member_array(*(self.open(a) for a in o[2]))
        if not self.me or not self.me['kind'] or not f or f['kind'] != self.me['kind'] or not o[2]:
            return False
        parts, const = linear(self.open(o[2][0]))
        if list(parts) != [self.this]:
            return False
        if const and const not in self.db.second(self.cls) and not self.member(const, cls=f['cls']):
            return False
        if f['kind'] == 'dtor' and const and not self.at_the_end(o):
            return False
        args = ', '.join(self.conv(self.open(a), t) for a, t in self.wants(o, f)[1:])
        if not const and f['cls'] in self.db.bases(self.cls):
            up = self.db.classes[self.cls]['bases'][0][0]
            if up != f['cls'] and FLAGS is not None:
                FLAGS.add(('passes', up, f['cls'], self.ctor_at(f), self.f.addr))
            if args:
                self.inits.insert(0, f'{up if any(g is f for g in getattr(self.db, "passes", {}).get(up, ())) else f["cls"]}({args})')
        elif args:
            hit = self.place_of(self.open(o[2][0]), 0, ('class', f['cls']))
            self.inits.append(f'{hit[0] if hit and hit[0][0] not in "(*" else f["cls"] if not const or const in self.db.second(self.cls) else hex(const)}({args})')
        return True

    def ctor_at(self, f):
        return next((a for a, g in self.db.at.items() if g is f), 0)

    def member_array(self, at, by, size, count):
        """Whether a call makes or unmakes all objects of an array inside this one: the compiler does that itself."""
        parts, const = linear(at)
        f = (self.db.unmakers.get(by[1] & ~1) or self.db.at.get(by[1] & ~1)) if by[0] == 'c' else None
        if f and f['kind'] != 'ctor' and by[1] & ~1 in __import__('check').empty_ones() and self.me['kind'] == 'ctor':       # one that does nothing: no class has it in our headers
            return list(parts) == [self.this] and any(o == const and t[0] == 'array' and size == c(self.db.size(t[1])) and count == c(t[2]) for o, _, t, _ in self.db.fields(self.cls))
        return bool(f) and list(parts) == [self.this] and f['kind'] == self.me['kind'] and not f['ps'] and any(
            o == const and t[0] == 'array' and t[1] == ('class', f['cls']) and count == c(t[2]) for o, _, t, _ in self.db.fields(self.cls))

    def at_the_end(self, o):
        """Whether nothing but other members' destructors comes after a call."""
        for b in self.each():
            i = next((i for i, x in enumerate(b.ops) if x is o), None)
            if i is None:
                continue
            for x in b.ops[i + 1:]:
                if x[0] == 'set':
                    continue
                f = self.callee(x) if x[0] == 'call' and x[2] else None
                if not f or f['kind'] != 'dtor' or list(linear(self.open(x[2][0]))[0]) != [self.this]:
                    return False
            return b.term[0] == 'ret'
        return False

    # ---- names

    def sorted_out(self):
        """A name was given to a place that several objects of different classes share: it is only the name of one kind."""
        kind = lambda a: (t := self.bt.get(a)) and t[0] == 'class' and t[1] or ''
        words = lambda t: [x.lower() for x in re.findall(r'[A-Z][a-z]+', t.split('::')[-1].split('<')[0])]
        likely = lambda n, t: sum(x in n.lower() for x in words(t)) + (t.startswith('sead::Vector') and bool(re.search(r'pos|dir|offset|vel|cent|axis|scale|point|from|to[A-Z]|vec|size|diff', n, re.I)))
        starts = {names.key(('buf', a)): a for a, _ in self.regions if a < 0}
        for k, n in list(self.spoken.items()):                              # a name from when the places were divided in another way
            if re.fullmatch(r'b[0-9a-f]{4,}', k) and (k not in starts or not likely(n, kind(starts[k]))):
                free = [a for x, a in starts.items() if x not in self.spoken and -a & 0xFFF == int(k[1:], 16) & 0xFFF]
                free.sort(key=lambda a: -likely(n, kind(a)))
                if free and (len(free) == 1 and k not in starts or likely(n, kind(free[0])) > (likely(n, kind(free[1])) if len(free) > 1 else 0) or k not in starts and len(free) > 1 and likely(n, kind(free[0])) > likely(n, kind(free[1]))):
                    self.spoken = {x: m for x, m in self.spoken.items() if x != k}
                    self.spoken[names.key(('buf', free[0]))] = n
        groups = collections.defaultdict(list)
        for k, (n, new) in getattr(self, 'passed_on', {}).items():
            t = self.bt.get(new[1]) if new[0] == 'buf' else self.vt.get(new)
            groups[n].append((k, t[1] if t and t[0] == 'class' else '' if t is None else t[0]))
        used = set(self.spoken.values()) | set(self.names.values())
        for n, ks in groups.items():
            kinds = list(dict.fromkeys(t for _, t in ks if t))
            if len(kinds) < 2 or not any(t[:1].isupper() or '::' in t for t in kinds):
                continue
            best = max(kinds, key=lambda t: (likely(n, t), -kinds.index(t)))
            i = 1
            for k, t in ks:
                if t == best or not t:
                    m, i = n if i == 1 else f'{n}{i}', i + 1
                elif '::' in t or t[:1].isupper():
                    x = t.split('::')[-1].split('<')[0]
                    x = m0 = {'Vector3f': 'vector', 'Vector2f': 'vector', 'SafeString': 'string'}.get(x, x[0].lower() + x[1:])
                    j = 2
                    while x in used:
                        x, j = f'{m0}{j}', j + 1
                    m = x
                else:
                    continue
                self.spoken[k] = m
                used.add(m)
        for off, _ in sorted(self.regions, reverse=True) if self.style != 'plain' else ():         # and what nobody has named yet is called after its class
            t, k = self.bt.get(off), names.key(('buf', off))
            if off < 0 and t and t[0] == 'class' and k not in self.spoken and not re.match(r'[A-Z]_[0-9A-F]{8}', t[1]):
                x = t[1].split('::')[-1].split('<')[0]
                x = m0 = {'Vector3f': 'vector', 'Vector2f': 'vector', 'Vector4f': 'vector', 'Matrix34f': 'matrix', 'Matrix33f': 'matrix', 'SafeString': 'string', 'FixedSafeString': 'string', 'FormatFixedSafeString': 'string',
                          'WFixedSafeString': 'text', 'Color4f': 'color', 'HandleELink': 'effect'}.get(x, x[0].lower() + x[1:])
                j = 2
                while x in used:
                    x, j = f'{m0}{j}', j + 1
                self.spoken = {**self.spoken, k: x}
                used.add(x)

    def call_names(self):
        """Names for the values: what they are read from, or what they are."""
        self.sorted_out()
        taken = {n for n, _ in getattr(self, 'slots_', {}).values()} | {'this'} | self.db.words() | ({f[1] for f in self.db.fields(self.cls)} if self.cls else set()) | {n for w, n in self.names.items() if w[1][0] == 'in'}
        for k in sorted(k for k in self.spoken if re.fullmatch(r'b-?[0-9a-f]+', k)):       # places on the stack: each a name of its own, and no value has it
            n, i = self.spoken[k], 2
            while self.spoken[k] in taken:
                self.spoken = {**self.spoken, k: f'{n}{i}'}
                i += 1
            taken.add(self.spoken[k])
        places = {n for k, n in self.spoken.items() if re.fullmatch(r'b-?[0-9a-f]+', k)}
        taken |= {self.buffer(x) for x, _ in self.regions if x < 0} | {self.param(r) for r in self.params}
        count = collections.Counter()
        loops = iter('ijkmn')
        for w in sorted((w for w in self.names if w[1][0] != 'in' and w not in self.value), key=lambda w: min(self.defs.get(w) or [0])):
            es = [e for p in self.defs.get(w, ()) for v, e in (self.at[p][0].ops[self.at[p][1]][1] if self.at[p][0].ops[self.at[p][1]][0] == 'set' else []) if v == w]
            n = None
            step = any(e[0] in '+-' and len(e) == 3 and e[1] == w and e[2][0] == 'c' and s32(e[2][1]) in (1, -1) for e in es)
            t = self.vt.get(w)
            if step and any(e[0] == 'c' for e in es):
                n = next(loops, None)
            for e in es if not n else ():
                if e[0] in ('u8', 's8', 'u16', 's16', 'bits', 'flt'):
                    e = e[1]
                if e[0] == 'ld' and (hit := self.place_of(self.open(e[2]), SIZE[e[1]])):
                    n = re.sub(r'\[.*?\]', '', hit[0]).split('.')[-1].split('->')[-1].lstrip('*')
                    n = n[1].lower() + n[2:] if re.match(r'm[A-Z]', n) else n if not n.startswith('unk') and not re.fullmatch(r'b-?[0-9a-f]+', n) else None
                if n:
                    break
            if not n:
                for p in self.defs.get(w, ()):
                    o = self.at[p][0].ops[self.at[p][1]]
                    if o[0] == 'call' and (f := self.callee(o)):
                        n = f['name']
                        n = n[3].lower() + n[4:] if re.match(r'get[A-Z]', n) else f['cls'][:1].lower() + f['cls'][1:] if f['kind'] == 'ctor' else None
            if not n or n.startswith('data_'):
                n = None
                if t and t[0] == 'ptr' and t[1][0] == 'class':
                    n = t[1][1].split('::')[-1].split('<')[0]
                    n = n[0].lower() + n[1:]
            n = n if n and re.fullmatch(r'[a-z]\w*', n) and not re.fullmatch(r'(int|float|this|new|delete|default|switch|s32|u32|f32|bool|char)', n) else \
                'x' if self.kind(w) in 'fd' or w in self.asfloat else 'p' if t and t[0] == 'ptr' else 'v'
            m = n
            while m in taken:
                count[n] += 1
                m = f'{n}{count[n] + 1}'
            taken.add(m)
            self.names[w] = m
        if self.spoken:                                                     # what somebody called them
            mine = {'this'} | {n for n, _ in (self.me or {}).get('ps', ())}   # an argument has its name from the declaration
            taken = {n for n, _ in getattr(self, 'slots_', {}).values()} | mine | self.db.words() | places | {n for w, n in self.names.items() if names.key(w) not in self.spoken}
            for w in self.names:
                if (w[1][0] != 'in' or self.names[w] not in mine) and (n := self.spoken.get(names.key(w))):
                    while n in taken:
                        n += '_'
                    self.names[w] = n

    def buffer(self, off):
        if off < 0:
            self.mentioned.add(off)
        return self.spoken.get(names.key(('buf', off))) or T.Writer.buffer(off)

    # ---- the whole function

    def write(self):
        self.called, self.declared, self.temps, self.assigned, self.inits = {}, [], 0, set(), []
        self.waiting, self.placed, self.active, self.now = set(), set(), set(), 0
        self.body = {b.key: self.statements(b) for b in self.each()}
        self.active.add(self.order[0])
        tree = self.structure()
        if tree is None:
            tree = self.flat()
        tree = self.counted(T.tidy(tree, self.labels))
        ret = self.me['ret'] if self.me else {'void': ('void',), 's32': S32, 'f32': F32}.get(self.rtype(self.sig[2]))
        if self.me and self.me['kind'] or ret == ('void',):
            tree = self.counted(T.tidy(T.drop_return([s if s != 'return this;' else 'return;' for s in tree]), self.labels))
        lines = self.lines(tree, 1)
        lines = [re.sub(r'\((\w+)::State\)(\d+)', r'\2', s) for s in lines]
        lines = self.executes(lines)
        for c in ({self.cls, *self.db.bases(self.cls)} & set(self.db.states) if self.cls else ()):
            own = self.db.states[c]
            lines = [re.sub(rf'\b{c}::(cState_)', r'\1', s) for s in lines]
            if c == self.cls:
                lines = [re.sub(r'(\bmStateMachine\.m(?:Prev)?State (?:==|!=) )(\d+|0x[0-9A-F]+)\b(?!\.)', lambda m: m[1] + own.get(int(m[2], 0), m[2]), s) for s in lines]
        lines = [re.sub(r'if \(!sead::IsDerivedFrom<(\w+)>\((?:\(\w+\*\))?(\w+)\)\) \2 = NULL;', lambda m: self.cast_line(m), s) for s in lines]
        text = '\n'.join(lines)
        first = []
        for a, b in self.regions:
            if a < 0 and not re.search(rf'\b{self.buffer(a)}\b', text):
                continue
            if a < 0 and a in self.bt and self.objects(lines, self.buffer(a), self.bt[a]):
                text = '\n'.join(lines)
                if re.search(rf'^ +[\w:<>]+ {self.buffer(a)}(\(|;)', '\n'.join(lines), re.M):
                    continue
                first.append(f'    s32 {self.buffer(a)}[{(b - a + 3) // 4}];')
            elif a < 0:
                first.append(f'    {decl.text(self.bt[a], self.buffer(a))};' if a in self.bt else f'    s32 {self.buffer(a)}[{(b - a + 3) // 4}];')
            else:
                first.append(f'    s32 args[] = {{ {", ".join(self.stacked(4 * i) for i in range(b // 4))} }};')
        params = {n for n, _ in getattr(self, 'slots_', {}).values()} | {self.param(r) for r in self.params}
        shown = []
        there = set(re.findall(r'\w+', text))
        for w, n in self.names.items():
            if n not in params and w[1][0] != 'temp' and n in there and w not in self.value:
                t = F32 if w in self.asfloat or self.kind(w) == 'f' else ('float', 8) if self.kind(w) == 'd' else self.vt.get(w) or S32
                shown.append((n, decl.text(t, n)))
        first += self.place_declarations(lines, shown)
        first += [f'    {t} {n};' for t, n in self.declared]
        if self.style != 'plain':
            self.children(lines)
            self.news(first, lines)
        if self.me and self.me['ret'][0] == 'class' and self.db.size(self.me['ret']) > 4 and not self.me['kind']:      # made in the caller's room for it
            lines[:] = [re.sub(r'\breturn;$', 'return result;', re.sub(r'(?<![\w.>&*])result\b(?![.\w])', '&result', re.sub(r'\*result\b', 'result', s.replace('result->', 'result.')))) if
                        re.search(r'\bresult\b|\breturn;$', s) else s for s in '\n'.join(lines).split('\n')]
            lines += ['    return result;'] * (not lines[-1].startswith('    return'))
            first.insert(0, f'    {decl.text(self.me["ret"], "result")};')
        text = '\n'.join(first + lines)
        for r in self.params if self.me else ():                            # what the declaration leaves out: seen at once, and it compiles
            if r not in self.slots_ and self.param(r) not in {n for n, _ in self.slots_.values()} and re.search(rf'(?<![\w.>]){self.param(r)}\b', text):
                first.insert(0, f'    {"f32" if r[0] == "s" else "s32"} {self.param(r)};                                                 // the declaration lacks this one')
        if self.me:
            f = self.me
            ps = decl.parameters(f)
            head = f'{f["cls"]}::{f["name"]}({ps})' if f['cls'] else f'{f["name"]}({ps})'
            if not f['kind']:
                head = decl.text(f['ret'], head) + (' const' if f['const'] else '')
            self.initialized(lines)
            if self.inits:
                self.handed_up(first, lines)
                head += '\n    : ' + ', '.join(self.inits)
                for n, t in f['ps']:
                    if t[0] == 'ref':
                        head = head.split('\n')[0] + '\n' + refer(head.split('\n')[1], n)
        else:
            ps = [decl.text(self.vt.get(w := ('w', ('in', 0, r))) or (F32 if r[0] == 's' else S32), self.param(r)) for r in self.params]
            head = f'{self.rtype(self.sig[2])} {self.game.name_of(self.f.addr) or f"func_{self.f.addr:08X}"}({", ".join(ps)})'
        if self.me and not self.me['cls'] and '::' in self.me['name']:      # a function of a namespace has to be declared inside it
            self.extern[f'{self.me["name"]}({decl.types(self.me)})'] = decl.prototype(self.me['ret'], self.me['name'], decl.parameters(self.me))
        lines = first + lines
        lines = [plain_refs(s) for s in lines]
        if self.style != 'plain':
            lines = angletext.rewrite(arraytext.rewrite('\n'.join(lines).split('\n')))
        for n, t in self.me['ps'] if self.me else ():
            if t == ('other', 'va_list', 4):
                lines = [re.sub(rf'\(s32\){n}\b', f'*(s32*)&{n}', s) for s in lines]
            if t[0] == 'ref':
                lines = [refer(s, n) for s in '\n'.join(lines).split('\n')]
        return [head, '{'] + lines + ['}']

    def children(self, lines):
        """new (p) Parent(...) and then the table of a child, put in by the compiler: the child is made, whose short constructor stands in its header."""
        i = -1
        while (i := i + 1) < len(lines):
            m = re.fullmatch(r'( *)new \((?:\([^()]*\))?(\w+)\) ([\w:<>]+)\((.*)\);', lines[i])
            if not m:
                continue
            stores = {}
            for j in range(i + 1, len(lines)):
                w = re.fullmatch(rf'{m[1]}field<\w+>\({m[2]}, ((?:0x)?[0-9A-F]+)\) = ([^;]*);', lines[j])
                if w:
                    stores.setdefault(int(w[1], 0), (j, w[2]))
                elif not re.fullmatch(rf'{m[1]}\S.*;', lines[j]) or re.search(rf'\b{m[2]}\b|\w\(', lines[j]):
                    break
            made = child_made(self.db, m[3], split_args(m[4]), {o: v for o, (_, v) in stores.items()})
            if not made:
                continue
            name, gone = made
            lines[i] = f'{m[1]}new ({m[2]}) {name}({m[4]});'
            for j in sorted((stores[o][0] for o in gone), reverse=True):
                del lines[j]
            if i and i + 1 < len(lines) and lines[i - 1] == f'{m[1][4:]}if ({m[2]}) {{' and lines[i + 1] == m[1][4:] + '}':
                lines[i - 1:i + 2] = [f'{m[1][4:]}if ({m[2]}) {lines[i].strip()}']

    def news(self, first, lines):
        """p = operator new(size); if (p) new (p) X(...); is p = new X(...);"""
        text = '\n'.join(lines) + '\n'
        made = r'(?P<i> +)(?P<t>[\w:<>]+\*+ )?(?P<p>\w+) = (?:\([\w:<>]+\*+\))?operator new\((?P<n>\w+)(?P<h>, .*)?\);\n'
        ctor = r'new \((?P=p)\) (?P<k>[\w:<>]+)\((?P<a>.*)\);\n'
        shapes = [made + r'(?P=i)if \((?P=p)\) (?:(?P=p) = \(void\*\))?' + ctor,
                  made + r'(?P=i)if \(!(?P=p)\) \{\n +(?P<q>\w+) = NULL;\n(?P=i)\} else \{\n +' + ctor + r' +(?P=q) = (?P=p);\n(?P=i)\}\n',
                  made + r'(?P=i)if \(!(?P=p)\) return(?P<r> .*)?;\n(?P=i)' + ctor + r'(?:(?P=i)return (?P<l>.*);\n)?$']
        for shape in shapes:
            at = 0
            while m := re.compile(shape, re.M if shape is not shapes[2] else 0).search(text, at):
                at = m.end()
                g, k = m.groupdict(), m['k']
                if self.db.size(('class', k)) != int(m['n'], 0):
                    NEW_SIZES.setdefault(k, set()).add(int(m['n'], 0))
                    continue
                q, new = g.get('q') or m['p'], f'new {"(" + m["h"][2:] + ") " if m["h"] else ""}{k}({m["a"]})'      # in a heap of its own
                uses = lambda n: len(re.findall(rf'(?<![\w.>]){n}\b', text)) + sum(bool(re.search(rf' {n};$', s)) for s in first)
                if shape is shapes[2]:
                    if uses(m['p']) != 4 + bool(g['l']) + (g['r'] is not None and m['p'] in g['r']) - 0 and g['l']:
                        pass
                    if bool(g['r']) != bool(g['l']) or g['l'] and not re.fullmatch(rf'(?:\([\w:<>*]+\))?{m["p"]}', g['l']) or g['r'] and not re.fullmatch(rf' (?:NULL|0|(?:\([\w:<>*]+\))?{m["p"]})', g['r']):
                        continue
                    text = text[:m.start()] + m['i'] + (f'return {g["l"][:-len(m["p"])]}{new};\n' if g['l'] else f'{new};\n')
                    first[:] = [s for s in first if not (s.endswith(f' {m["p"]};') and uses(m['p']) == 1)]
                    break
                rest = text[m.end():]
                line = rest.split('\n')[0]
                sure = q == m['p'] and m['t'] or any(re.fullmatch(rf' +[\w:<>]+\*+ {q};', s) for s in first)
                once = len(re.findall(rf'(?<![\w.>]){q} = ', text)) == 1 + (1 if g.get('q') else 0) + ('(void*)new' in m[0])
                here = 1 + len(re.findall(rf'(?<![\w.>]){q}\b', line))
                total = len(re.findall(rf'(?<![\w.>]){q}\b', text)) - len(re.findall(rf'(?<![\w.>]){q}\b', m[0])) + 1
                hit = re.fullmatch(rf'({m["i"]}.* = |{m["i"]}return )(\([\w:<>]+\*?\))?{q};', line)
                if sure and once and total == here == 2 and hit and '(' not in re.sub(r'\bfield<[^()]*>\(', '', hit[1]):
                    t = hit[2] or ''                                        # used once, right away
                    if t[-2:] == '*)' and self.db.classes.get(t[1:-2]) and self.db.derives(k, t[1:-2]):
                        t = ''
                    text = text[:m.start()] + f'{hit[1]}{t}{new};' + rest[len(line):]
                    first[:] = [s for s in first if not re.fullmatch(rf' +[\w:<>]+\*+ {q};', s)]
                    at = m.start()
                    continue
                if q == m['p'] and m['t'] and not re.search(rf'(?<![\w.>]){q}\b', rest):       # nobody looks at it
                    text = text[:m.start()] + f'{m["i"]}{new};\n' + rest
                    at = m.start()
                    continue
                if sure and once:
                    for i, s in enumerate(first):
                        if re.fullmatch(rf' +[\w:<>]+\*+ {q};', s):
                            first[i] = f'    {k}* {q};'
                    text = text[:m.start()] + (f'{m["i"]}{k}* {q} = {new};\n' if q == m['p'] and m['t'] else f'{m["i"]}{q} = {new};\n') + re.sub(rf'\({re.escape(k)}\*\){q}\b', q, rest)
                else:
                    text = text[:m.start()] + (f'{m["i"]}{m["t"] or ""}{q} = {new};\n' if q == m['p'] else f'{m["i"]}{q} = {new};\n') + rest
                if q != m['p'] and not re.search(rf'(?<![\w.>]){m["p"]}\b', text):
                    first[:] = [s for s in first if not re.fullmatch(rf' +[\w:<>]+\*+ {m["p"]};', s)]
                at = m.start()
        lines[:] = text[:-1].split('\n')

    def initialized(self, lines):
        """What a constructor puts into its members before the last of them that has a constructor is made: with the initializers, when the order counts."""
        spots = {i: int(s.split(MADE)[1], 16) for i, s in enumerate(lines) if MADE in s}
        last = max((i for i, at in spots.items() if at), default=-1)
        kept = [i for i in range(len(lines)) if i not in spots]
        if last < 0 or self.me['kind'] != 'ctor':
            lines[:] = [lines[i] for i in kept]
            return
        order = {f[1]: f[0] for f in self.db.classes[self.cls]['fields'] if f[2][0] not in ('class', 'array')}
        calls = lambda s: re.search(r'[\w>]\(', re.sub(r'\bfield<[^()]*>\(|\b(?:bits|flt|sizeof)\(', ' ', s))
        moved, gone, text = {}, set(), dict(enumerate(lines))
        for i in range(last):
            if i in spots or not calls(text[i]):
                continue
            m = re.fullmatch(r'    [\w:<>]+\*? (\w+) = (.*);', text[i])
            if m and i + 1 < last and i + 1 not in spots and len(re.findall(rf'\b{m[1]}\b', '\n'.join(lines))) == 2 and re.search(rf'[(, ]{m[1]}[),;]', text[i + 1]):
                text[i + 1] = re.sub(rf'\b{m[1]}\b', lambda _: m[2], text[i + 1])          # a value on its way into a member
                gone.add(i)
                continue
            m = re.fullmatch(r'    (\w+) = (.*);', text[i])
            if not m or m[1] not in order or any((at < order[m[1]]) != (j < i) for j, at in spots.items() if at):
                moved = None
                break
            moved[i] = m
        while moved:                                                        # and what these look at
            more = {}
            for j in range(last):
                m = re.fullmatch(r'    (\w+)(?:\.\w+)* = (.*);', text[j]) if j not in spots and j not in moved and j not in gone else None
                if m and any(j < i and re.search(rf'\b{m[1]}\b', x[2]) for i, x in moved.items()):
                    m = re.fullmatch(r'    (\w+) = (.*);', text[j])
                    if not m or m[1] not in order or any((at < order[m[1]]) != (k < j) for k, at in spots.items() if at):
                        moved = None
                        break
                    more[j] = m
            if not more:
                break
            moved.update(more)
        if moved and not any(re.search(rf'(?<![\w.>]){n}\b', x[2]) for x in moved.values() for n in re.findall(r'^    [\w:<>*]+ (\w+)(?: = .*)?;', '\n'.join(lines), re.M)):
            places = {f[1]: f[0] for f in self.db.classes[self.cls]['fields']}
            of = lambda s: places.get(s.split('(')[0], -1)
            self.inits = sorted([*self.inits, *(f'{m[1]}({m[2]})' for m in moved.values())], key=of)
            kept = [i for i in kept if i not in moved and i not in gone]
        lines[:] = [lines[i] for i in kept]

    def handed_up(self, first, lines):
        """What a constructor fills in only to hand it to its parent's constructor is written there."""
        for d in [s for s in first if re.fullmatch(r'    [\w:]+ \w+;', s)]:
            c, b = d.strip(' ;').split(' ')
            hits = [i for i, s in enumerate(self.inits) if re.search(rf'\b{b}\b', s)]
            if len(hits) != 1 or len(re.findall(rf'\b{b}\b', self.inits[hits[0]])) != 1 or f'&{b}' not in self.inits[hits[0]] or c not in self.db.classes or self.db.classes[c]['bases']:
                continue
            sets = [(i, m) for i, s in enumerate(lines) if (m := re.fullmatch(rf'    {b}\.(\w+) = (-?(?:0x)?[\w.]+);', s))]
            order = [f[1] for f in self.db.fields(c)]
            if len(sets) != sum(bool(re.search(rf'\b{b}\b', s)) for s in lines) or any(m[1] not in order for _, m in sets) or len({m[1] for _, m in sets}) != len(sets):
                continue
            fill = ', '.join(f'.{m[1]} = {m[2]}' for _, m in sorted(sets, key=lambda x: order.index(x[1][1])))
            self.inits[hits[0]] = self.inits[hits[0]].replace(f'&{b}', f'handedUp(({c}){{{fill}}})')
            gone = {i for i, _ in sets}
            lines[:] = [s for i, s in enumerate(lines) if i not in gone]
            first.remove(d)

    def objects(self, lines, b, t):
        """An object with a constructor: declared where it is made, if it goes at the function's end; else it is made by hand in room for it."""
        if t[0] != 'class' or not any(f['kind'] in ('ctor', 'dtor') for f in self.db.functions_of(t[1])):
            return False
        c = t[1]
        mine = rf'(?<!->)(?<![\w.]){b}\b'                                   # neither in a string nor somebody's member
        hits = [i for i, s in enumerate(lines) if any(re.search(mine, x) for x in re.split(r'"(?:[^"\\]|\\.)*"', s))]
        made = [i for i in hits if re.match(rf'\s*new \(&{b}\) ', lines[i])]
        gone = [i for i in hits if re.fullmatch(rf'\s*{b}\.~\w+\(\);', lines[i])]
        has = any(f['kind'] == 'dtor' for f in self.db.functions_of(c))
        if not made and not gone and (c in getattr(self.db, 'plain', ()) and not has or not any(f['kind'] == 'ctor' for f in self.db.functions_of(c))):
            return False
        m = re.fullmatch(rf'    new \(&{b}\) {re.escape(c)}\((.*)\);', lines[hits[0]]) if hits else None
        if m and len(made) == 1 and len(gone) == has and not self.jumped(lines, hits[0], 4) and \
                (not has or gone[0] == hits[-1] and lines[gone[0]].startswith('    ' + b) and all(re.fullmatch(r'    return.*;', s) for s in lines[gone[0] + 1:])):
            if has:
                del lines[gone[0]]
            lines[hits[0]] = f'    {c} {b}({m[1]});' if m[1] else f'    {c} {b};'
            return True
        if made and not gone and not has and self.in_blocks(lines, b, c, hits, made):
            return True
        if made and gone and has and self.in_scopes(lines, b, c, hits, made, set(gone)):
            return True
        for i in hits:
            s = re.sub(rf'(?<!&)\b{b}\.~', f'(({c}*){b})->{c}::~', lines[i]) if any(x[2] == 'dtor' for x in self.db.slots(c)) else lines[i]
            s = re.sub(rf'(?<!&)\b{b}\.', f'(({c}*){b})->', s)
            s = re.sub(rf'&{b}\.', f'&(({c}*){b})->', s)
            s = re.sub(rf'&{b}\b', f'(({c}*){b})', s)
            lines[i] = ''.join(x if x[:1] == '"' else re.sub(rf'(?<!\*\)){mine}', f'(*({c}*){b})', x) for x in re.split(r'("(?:[^"\\]|\\.)*")', s))
        return True

    def executes(self, lines):
        """mStateMachine.execute(): the state's function, its timer, its effects."""
        s = '\n'.join(lines)
        if '.mExecute[' not in s and '->mExecute[' not in s:
            return lines
        call = r'\n( *)\((?P<m>[^\n]*?)mOwner->\*(?P=m)mExecute\[(?P=m)mState\]\)\(\);'
        events, timer = r'\n *(?:EventPlayer\* )?(?P<e>\w+) = (?P=m)mEvents;', r'\n *(?:[su]32 )?(?P<v>\w+) = (?:\([su]32\))?(?P=m)mTimer \+ 1;'
        store, tell = r'\n *(?P=m)mTimer = (?P=v);', r'\n *(?:if \((?P=e)\) |if \(!(?P=e)\) return;\n *)(?P=e)->update\(true, \(f32\)(?:\(u32\))?(?P=v)\);'
        for order in (events + timer + store, timer + events + store, timer + store + events):
            at = 0
            while m := re.compile(call + order + tell).search(s, at):
                rest = re.sub(r'\n *(?:s32|u32|EventPlayer\*) \w+;', '', s[:m.start()] + s[m.end():])
                if re.search(rf'(?<![\w>.])(?:{m["e"]}|{m["v"]})\b', rest):   # one of the two is used again
                    at = m.end()
                    continue
                s = s[:m.start()] + f'\n{m[1]}{m["m"]}execute();' + s[m.end():]
        return s.split('\n')

    def in_blocks(self, lines, b, c, hits, made):
        """Declares an object in every block that makes one, each with a name of its own where several are in one block."""
        deep = lambda s: len(s) - len(s.lstrip())
        label = lambda s: re.match(r'\s*L\w+:;', s)
        spans, n = [], 0
        for i in made:
            depth = deep(lines[i])
            end = next((j for j in range(i + 1, len(lines)) if lines[j].strip() and deep(lines[j]) < depth and not label(lines[j])), len(lines))
            if not re.match(r'\s*new ', lines[i]) or self.jumped(lines, i, depth) or not re.fullmatch(rf'\s*new \(&{b}\) {re.escape(c)}\(.*\);', lines[i]):
                return False
            spans.append([i, end])
        for x, y in zip(spans, spans[1:]):
            if y[0] < x[1]:                                                 # another one in its place
                if deep(lines[y[0]]) != deep(lines[x[0]]):
                    return False
                x[1] = y[0]
        if any(not any(i <= h < e for i, e in spans) for h in hits):
            return False
        seen = {}
        for i, e in spans:
            opener = next((j for j in range(i - 1, -1, -1) if lines[j].strip() and deep(lines[j]) < deep(lines[i]) and not label(lines[j])), -1)
            seen[opener] = seen.get(opener, 0) + 1
            m = b if seen[opener] == 1 else f'{b}_{seen[opener]}'
            if m != b:
                self.kept_names.add(m)
            for j in range(i + 1, e):
                lines[j] = re.sub(rf'\b{b}\b', m, lines[j])
            args = re.fullmatch(rf'(\s*)new \(&{b}\) {re.escape(c)}\((.*)\);', lines[i])
            lines[i] = f'{args[1]}{c} {m}({args[2]});' if args[2] else f'{args[1]}{c} {m};'
        return True

    def in_scopes(self, lines, b, c, hits, made, gone):
        """The same for objects that end where their block does, or in a block of their own."""
        deep = lambda s: len(s) - len(s.lstrip())
        plans = []
        for i in made:
            m = re.fullmatch(rf'(\s*)new \(&{b}\) {re.escape(c)}\((.*)\);', lines[i])
            if not m or self.jumped(lines, i, len(m[1])):
                return False
            depth = len(m[1])
            end = next((j for j in range(i + 1, len(lines)) if lines[j].strip() and (deep(lines[j]) < depth or j in made)), len(lines))
            last = next((j for j in range(i + 1, end) if j in gone and deep(lines[j]) == depth), None)
            stop = last if last is not None else end
            ways = [j for j in gone if i < j < stop]                        # where it is left before that
            for j in range(i + 1, stop):
                s = lines[j].strip()
                if re.match(r'L\w+:;', s) or re.search(r'\bgoto \w+;', s):
                    return False
                if re.search(r'\breturn\b', s) and j - 1 not in ways or re.search(r'\b(break|continue);', s) and j - 1 in ways:
                    return False
            if any(not re.match(r'return\b', lines[j + 1].strip()) for j in ways):
                return False
            if last is None:                                                # every way out returns
                if not ways or not re.match(r'return\b', next(x for x in reversed(lines[i:stop]) if x.strip()).strip()) and lines[stop - 1].strip() != '}':
                    return False
                if deep(next(x for x in reversed(lines[i:stop]) if x.strip())) != depth or not re.match(r'return\b', lines[stop - 1].strip()):
                    return False
            plans.append((i, stop, last, ways, m[1], m[2]))
        if any(not any(i <= h <= e for i, e, *_ in plans) for h in hits):
            return False
        for i, stop, last, ways, pad, args in reversed(plans):
            after = lines[stop + 1:] if last is not None else []
            nxt = next((x for x in after if x.strip()), '}')
            bare = last is None or deep(nxt) < len(pad) and not re.match(r'\s*L\w+:;', nxt) or re.fullmatch(r'return(?: \w+)?;', nxt.strip()) and deep(nxt) == len(pad)
            before = next((x for x in reversed(lines[:i]) if x.strip()), '')
            if bare and any(re.match(rf'{pad}{re.escape(c)} {b}\b', x) for x in lines[:i]):
                bare = False
            body = [f'{pad}{c} {b}({args});' if args else f'{pad}{c} {b};'] + [lines[j] for j in range(i + 1, stop) if j not in ways]
            if not bare:
                body = [pad + '{'] + ['    ' + x if x.strip() else x for x in '\n'.join(body).split('\n')] + [pad + '}']
            lines[i:stop + 1 if last is not None else stop] = body
        return True

    kept_names = set()

    @staticmethod
    def jumped(lines, i, depth):
        """Whether something jumps over a line to a place where what it declares would still be known."""
        return Outline(lines).jumped(i, depth)

    def place_declarations(self, lines, shown):
        """Declares each value where it is set first, if that is at the function's own level or in front of its only use; the rest up front."""
        up, where = [], collections.defaultdict(list)
        for i, s in enumerate(lines):
            for n in set(re.findall(r'\w+', s)):
                where[n].append(i)
        outline = Outline(lines)
        for n, d in shown:
            hits = where[n]
            i = hits[0]
            depth = len(lines[i]) - len(lines[i].lstrip())
            m = re.match(rf'\s*{n} = ', lines[i])
            inside = m and outline.end(i, depth) > hits[-1]
            f = re.match(rf'(\s*for \(){n} = (.*)', lines[i])
            if inside and self.style != 'flat' and not outline.jumped(i, depth):
                lines[i] = ' ' * depth + d + lines[i][depth + len(n):]
            elif f and all(len(s) - len(s.lstrip()) > depth for s in lines[i + 1:hits[-1] + 1]):
                lines[i] = f'{f[1]}{d} = {f[2]}'
            else:
                up.append(d)
        return [f'    {d};' for d in up]


@functools.lru_cache(1)
def database():
    return decl.database()


LOCALS = {}                                                                 # {function: {local variable: what config/types calls it}} of the last drafts


BODIES = os.environ.get('BODIES') or ROOT + '/config/bodies'


@functools.lru_cache(1)
def bodies():
    """{address: file} of the functions that somebody wrote by hand: config/bodies/00ABCDEF.cpp."""
    return {int(n[:8], 16): f'{BODIES}/{n}' for n in os.listdir(BODIES) if re.fullmatch(r'[0-9A-F]{8}\.cpp', n)} if os.path.isdir(BODIES) else {}


def by_hand(a, db, policy):
    """The same three for one written by hand. What it uses is declared by  extern  lines at the top of its file, or as the drafts declare it."""
    text, fs, vs = open(bodies()[a], encoding='utf-8').read().strip('\n'), {}, {}
    for style in ('', 'flat', 'plain'):
        try:
            _, f, v = draft(a, db, policy, style, False)
        except Exception:  # noqa: BLE001
            continue
        for n, x in f.items():
            fs.setdefault(n, x)
        for x, t in v.items():
            vs.setdefault(x, t)
    lines, own = text.split('\n'), {}
    known = {n: x for x, n in ((x, v[0]) for x, v in db.vars.items())}
    while lines and (not lines[0].strip() or lines[0].startswith('extern ')):
        s = lines.pop(0).strip()
        if s:
            m = re.search(r'(\w+)(\(.*\)|(?:\[\w*\])*);$', s)
            n = m[1]
            if m[2][:1] == '(':
                fs = {k: x for k, x in fs.items() if k.split('(')[0] != n}
                fs[n] = s[:-1]
            else:
                x = known.get(n) or int(re.search(r'([0-9A-F]{8})', n)[1], 16)
                own[x] = ('made', x, s[len('extern '):-1])
    words = set(re.findall(r'\w+', '\n'.join(lines)))
    for f in db.at.values():
        if not f['cls'] and not f.get('file') and f['name'].split('::')[-1] in words and not any(k.split('(')[0].split('::')[-1] == f['name'].split('::')[-1] for k in fs):
            fs[f'{f["name"]}({decl.types(f)})'] = decl.prototype(f['ret'], f['name'], decl.parameters(f))
    for x, (n, t, *_) in db.vars.items():
        if n in words and n[:5] != 'data_':
            vs.setdefault(x, ('made', x, decl.text(t, n)))
    vs = {x: v for x, v in vs.items() if (re.findall(r'\w+', v[2].split('[')[0])[-1] if v[0] == 'made' else v[1].split('::')[-1]) in words}
    return lines, {n: x for n, x in fs.items() if n.split('(')[0].split('::')[-1] in words}, {**vs, **own}


def said_first(lines):
    """What a constructor hands to its parents and members can't wait for the lines of its body."""
    head, _, inits = lines[0].partition('\n    : ')
    if not inits:
        return lines
    body = '\n'.join(lines[1:])
    params = head[head.find('('):]
    for _ in range(6):
        for n in sorted(set(re.findall(r'(?<![\w.>:"])[a-z]\w*(?![\w(]|::)', re.sub(r'"(?:[^"\\]|\\.)*"', '""', inits)))):
            if re.search(rf'\b{n}\b', params):
                continue
            sets = re.findall(rf'^ *(?:[\w:<>*& ]+? [*&]*)?{n} = (.*);$', body, re.M)
            if len(sets) == 1 and '\n' not in sets[0] and not re.search(rf'(?<![\w.>]){n}\b', sets[0]):
                e = sets[0] if re.fullmatch(r'[\w:.]+|[\w:.>-]+\(\)', sets[0]) else f'({sets[0]})'
                inits = re.sub(rf'(?<![\w.>:"]){n}\b(?!\()', lambda m: e, inits)
                if not re.search(rf'(?<![\w.>]){n}\b', re.sub(rf'^ *(?:[\w:<>*& ]+? [*&]*)?{n}(?: = .*)?;$', '', body, flags=re.M)):
                    body = re.sub(rf'^ *(?:[\w:<>*& ]+? [*&]*)?{n}(?: = .*)?;\n', '', body, flags=re.M)
                break
        else:
            break
    return [f'{head}\n    : {inits}', *body.split('\n')]


def draft(a, db=None, policy=None, style='', hand=True):
    """(lines, declarations of functions, variables) of a function."""
    game = the_game()
    if hand and a in bodies():
        return by_hand(a, db or database(), policy)
    if (f := (db or database()).at.get(a)) and f.get('template') and style != 'plain':    # its code is in a header
        ps = f['ps']
        import check
        if check.from_tables()['functions'].get(check.cxx.norm(f'{f["cls"]}::{f["name"]}({", ".join(decl.text(t) for _, t in ps)})'.replace('s32', 'int').replace('u8', 'unsigned char')), a) != a:
            ret = decl.text(f['ret'], f'func_{a:08X}')                      # a second copy of it
            return [f'__attribute__((flatten)) {ret}({f["cls"]}* self, {decl.parameters({**f, "ps": ps})})', '{', f'    {"return " * (f["ret"] != ("void",))}self->{f["name"]}({", ".join(n for n, _ in ps)});', '}'], {}, {}
        return [decl.text(f['ret'], '').rstrip().join(['template ', ' ']) * (not f['kind']) + 'template ' * bool(f['kind']) + f'{f["cls"]}::{f["name"]}({decl.parameters({**f, "ps": ps})});'], {}, {}
    if f and f.get('asks') and style != 'plain':
        return [f'__attribute__((flatten)) bool func_{a:08X}(const sead::RuntimeTypeInfo::Interface* typeInfo)', '{',
                f'    return ((const {f["asks"]}*)NULL)->{f["asks"]}::checkDerivedRuntimeTypeInfo(typeInfo);', '}'], {}, {}
    if f and 'derives' in f and style != 'plain':
        info = f'sead::RuntimeTypeInfo::Derive<{f["derives"]}>' if f['derives'] else 'sead::RuntimeTypeInfo::Root'
        return [f'__attribute__((flatten)) bool func_{a:08X}(const {info}* typeInfo, const sead::RuntimeTypeInfo::Interface* other)', '{',
                f'    return typeInfo->{info}::isDerived(other);', '}'], {}, {}
    if f and f['name'] == 'getRuntimeTypeInfo' and style != 'plain':
        return [f'__attribute__((flatten)) const sead::RuntimeTypeInfo::Interface* func_{a:08X}(const {f["cls"]}* object)', '{',
                f'    return object->{f["cls"]}::getRuntimeTypeInfo();', '}'], {}, {}
    if f and f['name'] == 'checkDerivedRuntimeTypeInfo' and style != 'plain':
        return [f'__attribute__((flatten)) bool func_{a:08X}(const {f["cls"]}* object, const sead::RuntimeTypeInfo::Interface* typeInfo)', '{',
                f'    return object->{f["cls"]}::checkDerivedRuntimeTypeInfo(typeInfo);', '}'], {}, {}
    if f and f['inline'] and f['kind'] == 'ctor' and f['cls'] in BUFFERED and style != 'plain':
        return [f'__attribute__((flatten)) void func_{a:08X}(void* object, char* buffer, s32 size)', '{', f'    new (object) {f["cls"]}(buffer, size);', '}'], {}, {}
    said = f and style != 'plain' and stands_inside(db or database(), f)    # names.py's  inside  lines
    if said and f['kind'] == 'ctor':
        ps = decl.parameters(f)
        return [f'__attribute__((flatten)) void func_{a:08X}(void* object{", " * bool(ps)}{ps})', '{', f'    new (object) {f["cls"]}({", ".join(n for n, _ in f["ps"])});', '}'], {}, {}
    if said and f['kind'] == 'dtor':
        return [f'__attribute__((flatten)) void func_{a:08X}({f["cls"]}* object)', '{', f'    object->{f["cls"]}::~{re.sub("<.*", "", f["cls"]).split("::")[-1]}();', '}'], {}, {}
    if f and (said or f['inline'] and f['cls'] and not f.get('made')) and not f['kind'] and not f['static'] and not f['virtual'] and style != 'plain':     # this one, too
        ret, ps = decl.text(f['ret'], f'({f["cls"]}::*in_header_{a:08X})({decl.parameters(f)})'), ' const' * f['const']
        return [f'{ret}{ps} = &{f["cls"]}::{f["name"]};'], {}, {}
    rooms, policy = policy == 'rooms', None if policy == 'rooms' else policy
    db, Draft.apart_spots = db or database(), not rooms
    sigs = signatures(db) if style != 'plain' else T.program()
    w, ends = Draft(game.at[a], game, sigs, db, policy, style), {}
    for _ in range(3):
        for x, z in w.wish.items():                                         # never cut shorter than what is written there
            w.wish[x] = max(z, w.least.get(x, 0) + 3 & ~3)
        more = {x: x + z for x, z in w.wish.items() if x < 0 and ends.get(x) != x + z and (z + 3 >= w.need.get(x, 0) or os.environ.get("OLDWISH"))} | {x: x + z for x, z in w.solid.items() if x < 0 and ends.get(x) != x + z}
        if rooms or not more or style == 'plain' or 'whole' in w.policy:
            break
        ends |= more
        w = Draft(game.at[a], game, sigs, db, policy, style, ends)
    lines = w.write()
    if style != 'plain' and w.this and any(re.search(r'(?:^\s*|\) |else )this(\+\+|--| (?:[-+*/|&^]|<<|>>)?= )', s) for s in lines):     # its register is used for something else later: then every field says of what
        w = Draft(game.at[a], game, sigs, db, policy, style, ends)
        w.moves = True
        lines = w.write()
    lost = [x for x in w.mentioned if not any(x == p for p, _ in w.regions) and re.search(rf'(?<![\w.>]){w.buffer(x)}\b', '\n'.join(lines))]
    if lost and ends:                                                       # places of a buffer that was cut too short
        whole = Draft(game.at[a], game, sigs, db, policy, style).regions
        less = {x: e for x, e in ends.items() if not any(p <= x < q and p <= y < q for y in lost for p, q in whole)}
        if less != ends:
            w = Draft(game.at[a], game, sigs, db, policy, style, less)
            lines = w.write()
    lines = said_first(lines)
    for n in {m[1] for s in lines for m in [re.match(r'\s*&(\w+) = ', s)] if m}:                           # a reference that later is something else
        t = next((t for x, t in w.me['ps'] if x == n and t[0] == 'ref'), None) if w.me else None
        if t:
            p = 'const ' * (t[1] in (('class', 'sead::SafeString'), ('class', 'sead::WSafeString'))) + decl.text(('ptr', t[1]))
            lines = [lines[0]] + [re.sub(rf'(?<![\w.>]){n}\b(?!\()', f'(*{n}_)', re.sub(rf'(?<![\w.>]){n}\.', f'{n}_->', re.sub(rf'&{n}\b(?!\.)', f'{n}_', re.sub(rf'^(\s*)&{n} = \*(.*);$', rf'\1{n}_ = \2;', re.sub(rf'^(\s*)&{n} = (?!\*)(.*);$', rf'\1{n}_ = ({p})(\2);', s))))) for s in lines[1:]]
            lines.insert(lines.index('{') + 1, f'    {p} {n}_ = &{n};')
    if any(re.search(r'(?:^\s*|\) |else )this(\+\+|--| (?:[-+*/|&^]|<<|>>)?= )', s) for s in lines):                          # its register is used for something else, too
        lines = [lines[0]] + [re.sub(r'(?<![\w.>])this\b', 'self', s) for s in lines[1:]]
        lines.insert(lines.index('{') + 1, f'    {w.cls}* self = this;')
    lines = [re.sub(r'( = |\? |: |return )&sead::Vector3f::zero\b', r'\1(sead::Vector3f*)&sead::Vector3f::zero', s) for s in lines]
    hidden = {m['name'] for c in ([w.cls, *db.bases(w.cls)] if w.me and w.cls in db.classes else ()) for m in db.of_class.get(c, ())}
    for n in {k.split('(')[0] for k in w.extern} & hidden:                   # its class has one with that name
        lines = [re.sub(rf'(?<![\w.>:]){n}\(', f'::{n}(', s) for s in lines]
    if w.me and re.match('nn::', w.me['cls'] or w.me['name']):              # a namespace has the name of the macro
        lines = [re.sub(r'(?<![\w:])svc<', '::svc<', s) for s in lines]
    if w.me and w.me['ret'][0] in ('kind', 'enum'):
        lines = [re.sub(r'^(.*\breturn )((?!\().* \? .* : .*);$', rf'\1({decl.text(w.me["ret"], "").strip()})(\2);', s) for s in lines]
    lines = [re.sub(r'(->\*[\w.>-]*?[eE]xecute\[[^\]]*\]+\))\(.+\);$', r'\1();', re.sub(r'(->\*[\w.>-]*?[eE]xit\[[^\]]*\]+\)\([^(),]+), .+\);$', r'\1);', s)) for s in lines]
    lines = [re.sub(r'^(\s*)sead::Vector3f::zero(\.\w+ [-+*/]?= )', r'\1((sead::Vector3f&)sead::Vector3f::zero)\2', s) for s in lines]
    LOCALS[a] = {n: names.key(x) for x, n in w.names.items() if x[1][0] != 'in' or n not in {'this', *(m for m, _ in (w.me or {}).get('ps', ()))}} | {w.buffer(x): names.key(('buf', x)) for x, _ in w.regions if x < 0}
    if many := '|'.join(n for t, n, array in w.globals.values() if array and t != 'made'):
        lines = [re.sub(rf'(^\s*|[)}}] |else )({many})(?= (?:[-+*/&|^]|<<|>>)?= )', r'\1\2[0]', s) for s in lines]
    if style != 'plain' and w.me and w.me['ret'][:1] == ('int',) and w.me['ret'][1:2] == (1,) and w.me['ret'][-1] == 'bool':
        lines = [re.sub(r'\b([pv]call)<[su]32>', r'\1<bool>', s, count=1) if (m := re.search(r'\breturn [pv]call<[su]32>(\(.*\));$', s)) and one_call(m[1]) else s for s in lines]
    for i in range(len(lines) - 1, 0, -1):                                    # what no way leads to
        m = re.match(r'( +)return\b.*;$', lines[i - 1])
        if m and re.match(m[1] + r'(?!case\b|default\b)[^\s}#].*;$', lines[i]) and not re.match(r' *\w+:;?$', lines[i]):
            del lines[i]
    if style != 'plain':                                                    # true or false at the end, but an address before
        text = '\n'.join(lines)
        for n in {m[1] for s in lines for m in [re.match(r'\s+bool (\w+)(?: = .*)?;$', s)] if m}:
            if re.search(rf'\bfield<[^>]*>\({n},', text):
                lines = [re.sub(rf'^(\s+)bool (?={n}\b)', r'\1s32 ', s) for s in lines]
    if style != 'plain':
        lines = repair.again(a, lines)
    return lines, w.extern, w.globals


def one_call(s):
    """Whether the parenthesis at the start is closed only at the end."""
    n = 0
    for i, x in enumerate(s):
        n += (x == '(') - (x == ')')
        if not n:
            return i == len(s) - 1
    return False


FLAGS = None                                                                   # a set for tools/flags.py


def join(to, more):
    """Declarations of functions from several places: one that says what comes back is better than one that doesn't."""
    for n, x in more.items():
        if n not in to or isinstance(x, tuple) and isinstance(to[n], tuple) and to[n][0] == 'void':
            to[n] = x


def externs(functions, variables):
    out = []
    known = {n.split('(')[0] for n in functions if '(' in n}
    for n, x in sorted(functions.items()):
        n, plain = n.split('(')[0], '(' not in n
        if plain and n in known and isinstance(x, tuple):
            continue
        if isinstance(x, str):
            out.append(x + ';' * (x[-1:] != '}'))
            continue
        ret, ps = x
        if re.fullmatch(r'func_[0-9A-F]{8}', n):
            out.append(f'{ret} {n}({", ".join(ps)});')
    for a, (t, n, array) in sorted(variables.items()):
        out.append(f'extern {array};' if t == 'made' else f'extern {t} {n}{"[]" if array else ""};')
    return out


@functools.lru_cache(2)
def signatures(db):
    """What every function takes and gives back: what the code shows, and what its declaration says beyond that. A function that only
    passes something on doesn't look at it, and one whose result nobody uses seems to have none."""
    out = dict(T.program())
    for a, f in db.at.items():
        s = out.get(a)
        if s and f['kind'] and not s[0] & BIT[('r', 0)]:                    # one that doesn't look at its object: still which one it is
            out[a] = [s[0] | BIT[('r', 0)], *s[1:]]
        if not s or f['kind'] or f.get('made') and not f.get('said'):
            continue
        ps = [t for _, t in f['ps']]
        big = f['ret'][0] == 'class' and db.size(f['ret']) > 4
        if not f.get('variadic') and not any(t[0] in ('class', 'array') and db.size(t) != 4 or t[0] == 'float' and t[1] == 8 for t in ps) and not big:
            ints, floats, stack, mask = 0 if f['static'] else 1, 0, 0, 0 if f['static'] else 1
            for t in ps:
                if t[0] == 'float':
                    if floats < 16:
                        mask |= BIT[('s', floats)]
                        floats += 1
                    else:
                        stack += 1
                    continue
                n = 2 if t[0] == 'int' and t[1] == 8 else 1
                ints += ints & 1 if n == 2 and ints < 4 else 0
                for _ in range(n):
                    if ints < 4:
                        mask |= BIT[('r', ints)]
                        ints += 1
                    else:
                        stack += 1 + (stack & 1 if n == 2 and not _ else 0)
            s = [s[0] | mask, max(s[1], stack), *s[2:]]
        t = f['ret']
        if not s[2] and t != ('void',) and not big:
            s = [s[0], s[1], BIT[('s', 0)] if t[0] == 'float' else 3 if t[0] == 'int' and t[1] == 8 else 1, *s[3:]]
        out[a] = s
    return out


def everything(db, path):
    """All classes that no header has, with the destructors that are a part of their children's."""
    decl.everything(db, path)
    fs, vs, text = {}, {}, []
    for a, f in sorted(db.at.items()):
        if f['kind'] == 'dtor' and a not in db.same and f['cls'] in db.made and db.classes[f['cls']].get('inside'):
            try:
                lines, x, v = draft(a, db)
            except (Hard, RecursionError):
                continue
            join(fs, x)
            vs.update(v)
            text += ['', f'#ifndef OWN_{a:08X}', 'inline ' + lines[0], *lines[1:], '#endif']
    # The variables by names of their own: a file that comes after may know more about them.
    own = [re.sub(r'\bdata_([0-9A-F]{8})\b(.*);$', r'own_\1\2 __asm__("data_\1");', s) for s in externs({}, vs)]
    text = [re.sub(r'\bdata_([0-9A-F]{8})\b', r'own_\1', s) for s in text]
    with open(path, 'a', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(['', *externs(fs, {}), *own, *text]) + '\n')


@functools.lru_cache(None)
def unmade_tables():
    """{table of a class: its destructor}."""
    db, out = database(), {}
    ds = {f['cls']: a for a, f in db.at.items() if f['kind'] == 'dtor' and not f.get('shift') and a in the_game().at and a not in db.deletes}
    for n, d in db.classes.items():
        have = d.get('table') or next((a for a, m in db.table.items() if m == n), None)
        if have and n in ds:
            out[int(have, 16) if isinstance(have, str) else have] = ds[n]
    return out


@functools.lru_cache(None)
def direct_calls(a):
    """What a function without branches calls, in the order of its calls; [] for others."""
    import check
    out, f = [], the_game().at[a]
    for x in range(a, a + f.size, 4):
        w = the_game().u32(x)
        if w >> 24 == 0xEB:
            out.append(x + 8 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000) * 4)
        elif w >> 25 == 0x75 or w & 0x0FFFFFF0 == 0x012FFF30:
            out.append(x + 8 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000) * 4) if w >> 25 == 0x75 else out.append(None)
        elif w >> 25 & 7 == 5:
            return []
    return [] if None in out else out


def parents_own(db, a):
    """The constructors or destructors of all parents of the class that a constructor or destructor belongs to."""
    f = db.at.get(a)
    if not f or f['kind'] not in ('ctor', 'dtor'):
        return []
    ups = set(db.bases(f['cls'])) | {b for n in [f['cls'], *db.bases(f['cls'])] for b in db.second(n).values()}
    for _, _, t, _ in db.classes.get(f['cls'], {}).get('fields', ()):       # and of its members
        t = t[1] if t[0] == 'array' else t
        if t[0] == 'class' and t[1] in db.classes:
            ups |= {t[1], *db.bases(t[1])}
    return sorted(x for x, g in db.at.items() if g['kind'] == f['kind'] and g['cls'] in ups and x in the_game().at)


def split_args(s):
    """Arguments, at the commas outside of all brackets."""
    out, depth, word = [], 0, ''
    for c in s:
        depth += (c in '([{') - (c in ')]}')
        if c == ',' and not depth:
            out.append(word.strip())
            word = ''
        else:
            word += c
    return out + [word.strip()] * bool(word.strip())


def child_made(db, parent, args, stores):
    """Which child's short constructor makes a parent with these arguments and stores these things then: (its class, the offsets of its stores), or None."""
    w = re.fullmatch(r'\(s32\)data_([0-9A-F]{8})', stores.get(0, ''))
    c = w and db.table.get(int(w[1], 16)) or w and next((n for n, d in db.classes.items() if d.get('table') == w[1]), None)
    if not c or c == parent or parent not in db.bases(c):
        return None
    import classes
    known = classes.known()['classes'].get(w[1], {})
    others = {int(o, 16): u for k in ('also', 'second') for o, u in known.get(k, {}).items()}
    tables = {0} | {o for o, v in stores.items() if others.get(o) and v == f'(s32)data_{others[o]}'}
    if len(tables) <= sum(o in stores for o in others):                     # a second parent's table is missing
        return None
    for f in getattr(db, 'passes', {}).get(c, ()):
        if len(f['ps']) == len(args):
            return c, tables
    fields = {f[1]: f[0] for f in db.fields(c)}
    number = lambda v: {'NULL': 0, 'false': 0, 'true': 1}[v] if v in ('NULL', 'false', 'true') else int(v, 0) if re.fullmatch(r'-?(0x[0-9A-Fa-f]+|\d+)', v) else \
        struct.unpack('<i', struct.pack('<f', float(v[:-1])))[0] if re.fullmatch(r'-?[\d.]+(e-?\d+)?f', v) else v
    last = re.sub('<.*', '', c).split('::')[-1]
    for s in getattr(db, 'insides', {}).get(c, ()):
        m = re.fullmatch(rf'(?:explicit )?{last}\((.*?)\) : (.*) \{{\}}', s)
        inits = [re.fullmatch(r'([\w:<>]+)\((.*)\)', x) for x in split_args(m[2])] if m else []
        if not inits or not all(inits) or inits[0][1].split('::')[-1] != parent.split('::')[-1]:
            continue
        names, to = [re.search(r'(\w+)$', x.split(' = ')[0])[1] for x in split_args(m[1])], split_args(inits[0][2])
        if len(to) != len(args) or [x for x in to if x in names] != names or any(x not in names and number(x) != number(y) for x, y in zip(to, args)):
            continue
        its = {fields.get(x[1]): x[2] for x in inits[1:]}
        if None not in its and all(o in stores and number(stores[o]) == number(v or '0') for o, v in its.items()):
            return c, tables | set(its)
    return None


def stands_inside(db, f):
    """Whether a class's header has a function whole because somebody said so."""
    if not hasattr(db, 'inside_headings'):
        db.inside_headings = {(c, decl.heading(x)) for c, xs in getattr(db, 'insides', {}).items() for x in xs}
    return (f['cls'], decl.heading_of(f)) in db.inside_headings


def insides(db, a):
    """What a header has whole and the game may call, or the other way around."""
    out = [int(CONFIG[k], 16) for k in ('vec_ctor', 'vec_dtor', 'vec_dtor_inner') if CONFIG.get(k)] + [int(x, 16) for x in CONFIG.get('inside', ())]
    return out + [x for x, f in db.at.items() if (f['cls'].startswith(('StateMachine<', 'sead::FixedSafeString<')) or f['inline'] and (f['cls'] == 'StateMachineBase' or f['kind'] in ('ctor', 'dtor'))) and x in the_game().at]


def explained(note, others, game):
    """Whether a difference is only a call of something that one of the two has inside."""
    m = re.search(r'the game calls (\S+), ours (\S+)$', note)
    return bool(m) and any((game.name_of(x) or f'func_{x:08X}') in m.groups() for x in others)


def helpers_once(lines, have):
    """The lines of a function written by hand without the helpers in front of it that stand in the file already."""
    out, part, deep = [], [], 0
    for s in [*lines, None]:
        if s is None or not s and not deep:
            part = [x for x in part if not (x in have and re.match(r'enum \{.*\};', x))]
            text = '\n'.join(x for x in part if not x.startswith('//'))
            if part and not (text in have and re.match(r'(static|struct|class|enum|inline|typedef|template)\b', text)):
                out += [*([''] if out else []), *part]
            have.update(x for x in part if re.match(r'enum \{.*\};', x))
            have.add(text)
            part = []
        else:
            part.append(s)
            deep += s.count('{') - s.count('}')
    return out


def opened(db, a, entry, sig, o, name, takes, runs, grade, note):
    """(grade, note) of a function when those that one of the two may have inside run, too."""
    import check
    game = the_game()
    whole, ups, calls = insides(db, a), parents_own(db, a), {x & ~1 for x in check.called(a)}
    ours = {x & ~1 for x in check.called_by_ours(o, entry)}
    given = {int(x, 16) for x in CONFIG.get('inside', ())}         # too big to be tried without being told
    first = [x for x in whole if x in calls or x in given & ours]
    alone = list(first)
    if any(x not in db.at or not db.at[x]['cls'] for x in first):             # a constructor of arrays: the elements', too
        first += [x for x in whole if x not in first and x in db.at and db.at[x]['kind'] == 'ctor']
    until, tried = time.process_time() + (30 if grade == 'WRONG' else 6), []      # the others show no difference as they are
    leaves = [x for x in sorted(calls | ours) if x in game.at and game.at[x].size <= 256 and not check.called(x) and x not in first]
    gone = [x for x in sorted(calls ^ ours) if x in game.at and x not in first]      # one of the two calls them, the other one has them inside
    for more, others in ((alone, whole), (first + gone, whole), (first, whole), (first + [x for x in ups if x in calls], whole + ups), (first + leaves, whole), *((first + [x], whole) for x in leaves)):
        for _ in range(8):
            g, n_ = '', ''
            if more and set(more) not in tried and time.process_time() < until:
                tried.append(set(more))
                check.run_always(more=more)
                g, n_, _ = check.test_with(game.at[a], entry, sig, o, runs, name, takes, 4)
            m = re.search(r'the game calls (\S+), ours (\S+)$', n_ or note)
            now = [x for x in others if x not in more and (game.name_of(x) or f'func_{x:08X}') in m.groups()] if m and (g or grade) == 'WRONG' else []
            if not now:
                break
            more = more + now
        if g and T.ORDER.index(g) < T.ORDER.index(grade):
            grade, note = g, n_ + ' (with what is inside one of the two)'
        elif g == grade == 'WRONG' and explained(note, others, game):         # that was no difference; this one is
            note = n_ + ' (with what is inside one of the two)'
        if grade not in T.RETRY:
            break
    check.run_always()
    return grade, note


def attempt(addrs, policy, tag, style=''):
    """{address: (grade, note, text)}: drafts compiled together with the classes of build/drafts/all.hpp and run next to the game's functions."""
    import abi
    import check
    check.SIZES.update((n, d['size']) for n, d in database().classes.items() if d['size'])
    check.VIRTUAL.update(f['name'] for f in database().at.values() if f['virtual'] and not f['kind'])
    check.CONSTRUCTORS.update(a for a, f in database().at.items() if f['kind'] in ('ctor', 'dtor'))
    db, game, out, left, how, why = database(), the_game(), {}, {}, {}, {}
    if policy == 'plain':
        policy, style = '', 'plain'
    for a in addrs:
        if a in db.thunks:
            out[a] = 'thunk', f'the compiler\'s own way to {db.thunks[a]:08X}', ''
            continue
        try:
            left[a] = draft(a, db, policy or None, style)
        except (Hard, RecursionError) as x:
            out[a] = 'hard', str(x)[:150], ''
        except Exception as x:  # noqa: BLE001
            import traceback
            at = traceback.extract_tb(x.__traceback__)[-1]
            out[a] = 'error', f'{type(x).__name__} {x} in {at.name}:{at.lineno}'[:150], ''
    flags = check.FLAGS + check.INCLUDE + ['-w', '-ferror-limit=0', '-I', DRAFTS]
    path, obj = f'{T.AUTO}/tmp/{tag}.cpp', f'{T.AUTO}/tmp/{tag}.o'
    rounds, tries, rows = 7, 0, {}
    while rounds:
        rounds -= 1
        if not left:
            return out
        fs, vs = {}, {}
        for _, f, v in left.values():
            join(fs, f)
            vs.update(v)
        arrays = {n for _, _, v in left.values() for t, n, array in v.values() if array and t != 'made'}
        for a, (ls, f, v) in left.items():                                  # what is an array for one is one for all
            for x, (t, n, array) in list(v.items()):
                if n in arrays and not array:
                    left[a] = ls, f, v = [re.sub(rf'\b{n}\b(?!\[)', f'{n}[0]', s) for s in '\n'.join(ls).split('\n')], f, {**v, x: (t, n, True)}
        vs = {k: x for _, _, v in left.values() for k, x in v.items()}
        head = [*(f'#define OWN_{x:08X}' for x in sorted({db.same.get(a, a) for a in left})), '#include "all.hpp"', '#include "Raw.hpp"', *externs(fs, vs)]
        lines, whose = list(head), [0] * len(head)
        once, helpers = set(), set()
        for a, (ls, _, _) in left.items():
            if db.same.get(a, a) in once:                                   # another copy of the same
                continue
            once.add(db.same.get(a, a))
            ls = '\n'.join(ls).split('\n')
            if a in bodies():
                ls = helpers_once(ls, helpers)
            lines += ls
            whose += [a] * len(ls)
        with open(path, 'w', encoding='utf-8', newline='\n') as f:
            f.write('\n'.join(lines) + '\n')
        text, code, err = check.ir_of(path, False, flags)
        if not code:
            break
        if style != 'plain' and tries < 12:                                 # what a cast or the like puts right
            by = {}
            for n, col, msg, notes in repair.errors(err, tag):
                if whose[n - 1] and whose[n - 1] in left and how.get(whose[n - 1], style) != 'plain':
                    by.setdefault(whose[n - 1], []).append((n - 1 - whose.index(whose[n - 1]), col, msg, notes))
            done = 0
            for a, es in by.items():
                if (r := repair.repair(left[a][0], es)):
                    left[a] = r[0], *left[a][1:]
                    rows.setdefault(a, []).extend(r[1])
                    done += 1
            if done:
                tries += 1
                rounds += 1
                continue
        wrong = {whose[int(m[1]) - 1]: f'{m[2]} | {lines[int(m[1]) - 1].strip()}' for m in re.finditer(rf'{re.escape(tag)}\.cpp:(\d+):\d+: (?:fatal )?error: (.*)', err)}
        wrong.pop(0, None)
        if not wrong:                                                       # in the headers, because of what one does
            e = next((x.split('error: ')[-1] for x in err.split('\n') if 'error:' in x), '')
            wrong = {whose[int(n) - 1]: f'{e} | {lines[int(n) - 1].strip()}' for n in re.findall(rf'{re.escape(tag)}\.cpp:(\d+):\d+: note: .*(?:required|requested) here', err)}
            wrong.pop(0, None)
        if not wrong:
            return {**out, **{a: ('error', next((x for x in err.split('\n') if 'error:' in x), err)[-300:], '') for a in left}}
        for a, e in wrong.items():
            for x in [x for x in left if db.same.get(x, x) == db.same.get(a, a)]:
                text = left.pop(x)[0]
                rows.pop(x, None)
                why.setdefault(x, e)
                how[x] = {style: 'flat', 'flat': 'plain'}.get(how.get(x, style)) if style != 'plain' else None
                if how[x] == 'flat' and 'cannot jump' not in e:
                    how[x] = 'plain'
                try:
                    if not how[x]:
                        raise Hard('')
                    left[x] = draft(x, db, policy or None, how[x])
                except (Hard, RecursionError):
                    out[x] = 'error', e, '\n'.join(text)
    else:
        return {**out, **{a: ('error', 'does not compile', '') for a in left}}
    for a, r in rows.items():
        repair.keep(a, r)
    sigs = abi.demangled(abi.signatures(text), check.FILT)
    for opaque, strict in ((True, False), (False, False), (True, True)):
        todo = [a for a in left if a not in out or out[a][0] in T.RETRY]
        if strict:                                                          # a bool is 0 or 1: the memory made up here has other values, too
            todo = [a for a in todo if out[a][0] in ('WRONG', 'partial', 'untested')]
            flags = [f if not f.startswith('-fno-strict-bool') else '-fstrict-bool' for f in flags]
            text, code, err = check.ir_of(path, False, flags) if todo else (text, 0, '')
        if not todo:
            break
        code, err = check.build(text, obj, opaque, flags)
        if code:
            return {**{a: ('error', err[:200], '') for a in todo}, **out}
        o = check.Obj(obj)
        o.sane = check.sane_version(path, opaque, list(flags))
        takes, names = check.load_world(o, sigs), {}
        for n in o.functions():
            f = check.target_of(n)
            if f and n in sigs:
                names.setdefault(f.addr, n)
        for a in todo:
            t = '\n'.join(left[a][0])
            if a not in names and db.same.get(a) in names:                  # one of several copies
                names[a] = names[db.same[a]]
            if a not in names and a in db.at and (b := next((b for b in names if db.same.get(b) == a or a in db.deletes and b in db.deletes and all(db.at[a][k] == db.at[b][k] for k in ('cls', 'name'))), None)):
                names[a] = names[b]
            if a not in names and (f := db.at.get(a)) and (f.get('shift') or a in db.same):
                out[a] = 'thunk', "the compiler's own way to the real one", t
                continue
            if a not in names:
                out[a] = 'error', 'no function with its address', t
                continue
            T.note_down('start', f'{a:08X}', policy, t)
            try:
                grade, note, _ = check.test_with(game.at[a], o.functions()[names[a]][0], sigs[names[a]], o, T.RUNS, names[a], takes, 2.5)
                if grade == 'untested':
                    grade, note, _ = check.test_with(game.at[a], o.functions()[names[a]][0], sigs[names[a]], o, 600, names[a], takes, 4, longer=2)
                for kind, what in enumerate(('bool', 'u8', 's8', 'u16', 's16'), 1):      # what a call through a pointer returns may be of a narrow type
                    if grade != 'WRONG' or not check.engine().stubCalled():
                        break
                    check.engine().stubKind(kind)
                    g, n_, _ = check.test_with(game.at[a], o.functions()[names[a]][0], sigs[names[a]], o, T.RUNS, names[a], takes, 2.5)
                    if g != 'untested' and T.ORDER.index(g) < T.ORDER.index(grade):
                        grade, note = g, n_ + f', calls through pointers return {what}'
                        break
                    check.engine().stubKind(0)
                if grade in ('WRONG', 'untested', 'partial'):           # one of the two may have another function inside: then that runs, too
                    grade, note = opened(db, a, o.functions()[names[a]][0], sigs[names[a]], o, names[a], takes, T.RUNS, grade, note)
            except Exception as x:  # noqa: BLE001
                grade, note = 'untested', repr(x)[:150]
            check.engine().stubKind(0)
            if how.get(a):
                note = f'{how[a]}: {note} | did not compile: {why.get(a, "")[:200]}'
            if a not in out or T.ORDER.index(grade) < T.ORDER.index(out[a][0]):
                out[a] = grade, note, t
            if grade not in T.RETRY:
                T.note_down('done', f'{a:08X}', grade, note, policy, t)
    return out


DRAFTS = os.environ.get('DRAFTS') or ROOT + '/build/drafts'


def run(addrs, jobs=20, size=8, to=DRAFTS + '/results.json'):
    """Checks drafts; what came out is in build/drafts/results.json."""
    out = T.translate(addrs, jobs, size, say=len(addrs) > 2000)
    have = json.load(open(to, encoding='utf-8')) if os.path.exists(to) else {}
    have.update({f'{a:08X}': v for a, v in out.items()})
    with open(to, 'w', encoding='utf-8') as f:
        json.dump(have, f)
    auto, worse = T.results(), 0
    for a, v in sorted(out.items()):
        was = auto.get(f'{a:08X}', ('?',))[0]
        if v[0] in (*T.RETRY, 'crash') and was not in (*T.RETRY, 'crash'):
            worse += 1
            print(f'{a:08X} [{the_game().at[a].size if a in the_game().at else "no function"}] {v[0]} (was {was}): {v[1][:170]}')
    plain = sum(' | typed: ' in v[1] or v[1].startswith('plain:') for v in out.values())
    print(collections.Counter(v[0] for v in out.values()).most_common(), f'- {plain} only without types, {worse} worse than the translation')


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    T.HOW.update(attempt=attempt, policies=['', 'rooms', 'whole', 'plain'], script=os.path.abspath(__file__), tag='d' if 'DRAFTS' not in os.environ else 'e')
    say = sys.argv[1:]
    if say[:1] == ['--batch']:
        return T.main()
    if say[:1] in (['--check'], ['--sample'], ['--all'], ['--again']):
        import random
        everything(database(), DRAFTS + '/all.hpp')
        import check
        with open(DRAFTS + '/h.cpp', 'w') as f:
            f.write('#include "all.hpp"\n')
        r = subprocess.run([check.CLANG, *check.FLAGS, *check.INCLUDE, '-w', '-fsyntax-only', DRAFTS + '/h.cpp'], capture_output=True, text=True, encoding='utf-8')
        if r.returncode:
            return print('\n'.join(s for s in r.stderr.splitlines() if 'error' in s))
        fs = [f.addr for f in the_game().functions if not f.thumb]
        if say[0] == '--check':
            fs = [int(x, 16) for x in (open(say[1][1:]).read().split() if say[1][:1] == '@' else say[1:])]
        elif say[0] == '--sample':
            fs = sorted(random.Random(int(say[2])).sample(fs, int(say[1])))
        elif say[0] == '--again':
            fs = [int(a, 16) for a, v in json.load(open(DRAFTS + '/results.json', encoding='utf-8')).items() if v[0] in (*T.RETRY, 'crash')]
        return run(fs)
    into = say.pop(say.index('--into') + 1) if '--into' in say else None
    rest = [x for x in say if not x.startswith('--')]
    db = database()
    for e in db.errors[:10]:
        print('//', e)
    todo = []
    for x in rest:
        c = next((n for n, d in db.classes.items() if n == x or d.get('table') == x.upper().zfill(8)), None)
        if c:
            todo += sorted(a for a, f in db.at.items() if f['cls'] == c and not f['inline'] and a in the_game().at)
        else:
            todo.append(int(x, 16))
    fs, vs, text = {}, {}, []
    for a in todo:
        try:
            lines, f, v = draft(a, db)
        except (Hard, RecursionError) as e:
            lines, f, v = [f'// {a:08X}: no draft: {e}'], {}, {}
        join(fs, f)
        vs.update(v)
        text += lines + ['']
    out = '\n'.join(externs(fs, vs)) + '\n\n' if '--quiet' not in say else ''
    out += '\n'.join(text)
    if into:
        with open(into, 'w', encoding='utf-8', newline='\n') as f:
            up = '../' * into.replace('\\', '/').partition('/drafts/')[2].count('/')
            f.write(f'#include "{up}all.hpp"\n#include "Raw.hpp"\n\n' + out if '/drafts/' in into else out)
    else:
        print(out)


if __name__ == '__main__':
    main()
