"""The game's classes, worked out from its code: tables of virtual functions, who derives from whom, sizes, whose function is whose.

  classes.py                 works everything out again (build/classes.json; needs translate.py analyze)
  classes.py NAME|ADDRESS    one class: its line of parents, functions, fields with their types, and who derives from it
  classes.py --tree          all of them as a tree

A class without a known name is called C_<address of its table>. What is known by name is in config/names/ as _ZTV... (the
address of the table itself, two words after what the symbol stands for).
"""
import bisect
import collections
import concurrent.futures as cf
import functools
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import flow  # noqa: E402
import translate as T  # noqa: E402
from arm import Hard  # noqa: E402
from game import BSS_END, CONFIG, DATA_END, ROOT, RODATA, RODATA_END as DATA, the_game  # noqa: E402
from flow import walk  # noqa: E402

OUT = ROOT + '/build/classes.json'
STATES = ROOT + '/build/states.json'
PURE = int(CONFIG.get('pure_virtual', '0'), 16)                          # what an abstract function's place in a table has


def word(game, a):
    b = game.bytes(a, 4)
    return int.from_bytes(b, 'little') if len(b) == 4 else 0


def is_table(game, a):
    """Functions or nothing, after the two words that a table begins with."""
    ws = [w & ~1 if w != PURE else 0 for i in range(6) for w in [word(game, a + 4 * i)]]
    if ws[0] in game.at:
        return True
    n = next((i for i, w in enumerate(ws) if w), 9)
    return n < 6 and ws[n] in game.at and not word(game, a - 4) and (word(game, a - 8) == 0 or word(game, a - 8) >> 16 == 0xFFFF)


def split(e):
    """(what it is based on, offset) of an address."""
    if e[0] == '+' and e[2][0] == 'c':
        v = e[2][1]
        return e[1], (v ^ 1 << 31) - (1 << 31)
    return e, 0


def look(addrs):
    """{function: (tables it stores and calls it makes with its first argument, in order; sizes; fields; what is called on what)}."""
    game, sigs, out = the_game(), T.program(), {}
    for a in addrs:
        try:
            w = T.Writer(game.at[a], game, sigs)
        except (Hard, RecursionError):
            continue
        this = ('w', ('in', 0, ('r', 0)))
        ways = {this}                                                       # it, and what its parent's constructor returned
        for b in w.each():
            for o in b.ops:
                if o[0] == 'call' and o[1][0] == 'c' and o[2] and w.open(o[2][0]) in ways and ('r', 0) in o[4]:
                    v = o[4][('r', 0)]
                    if any(q[0] == 'st' and q[1] == 'w' and w.open(q[2]) == v and (t := w.open(q[3]))[0] == 'c' and RODATA <= t[1] < DATA_END and is_table(game, t[1]) for z in w.each() for q in z.ops):
                        ways.add(v)
        events, sizes, fields, made = [], [], collections.Counter(), {}

        def note(e):
            for x in walk(e):
                if x[0] == 'ld':
                    p, o = split(x[2])
                    if p in ways:
                        fields[(o, x[1], 'r')] += 1
        for b in w.each():
            for o in b.ops:
                if o[0] == 'call':
                    t, args = w.open(o[1]), [w.open(x) for x in o[2]]
                    for x in (t, *args):
                        note(x)
                    if t[0] == 'c' and args:
                        p, off = split(args[0])
                        if p in ways:
                            events.append(('call', off, t[1] & ~1))
                        if p in made and off == 0:
                            sizes.append((t[1] & ~1, made[p]))
                        elif p[0] == 'buf':
                            events.append(('local', off, t[1] & ~1))
                    if t[0] == 'c' and args and args[0][0] == 'c' and 4 <= args[0][1] < 0x40000 and ('r', 0) in o[4]:
                        made[o[4][('r', 0)]] = args[0][1], t[1] & ~1
                    continue
                for e in flow.exprs(o):
                    e = w.open(e)
                    note(e)
                    if o[0] == 'set' and e in made:
                        for v, x in o[1]:
                            if w.open(x) == e:
                                made[v] = made[e]
                if o[0] == 'st':
                    p, off = split(w.open(o[2]))
                    v = w.open(o[3])
                    if p in ways:
                        fields[(off, o[1], 'w')] += 1
                        if o[1] == 'w' and v[0] == 'c' and RODATA <= v[1] < DATA_END and not v[1] & 3 and is_table(game, v[1]):
                            events.append(('table', off, v[1]))
                    elif o[1] == 'w' and v[0] == 'c' and RODATA <= v[1] < DATA_END and not v[1] & 3 and is_table(game, v[1]):
                        events.append(('other', p[1] if p[0] == 'c' else off, v[1]))
        out[a] = events, sizes, sorted((o, s, k, n) for (o, s, k), n in fields.items() if -0x100 < o < 0x20000)
    return out


def lines_of(addrs):
    """{function: the type numbers it compares its second argument with}: every class with run-time types has a function that knows
    its own and all its parents', in that order (sead's checkDerivedRuntimeTypeInfo)."""
    game, sigs, out = the_game(), T.program(), {}
    for a in addrs:
        try:
            w = T.Writer(game.at[a], game, sigs)
        except (Hard, RecursionError):
            continue
        ask, ids, on, made = [('w', ('in', 0, ('r', i))) for i in (0, 1)], [], None, []
        for b in w.each():
            for o in b.ops:
                if o[0] == 'call' and o[1][0] == 'c' and o[2] and w.open(o[2][-1]) in ask:
                    on = o[1][1] & ~1                                       # and what its parent's function knows
                if o[0] == 'st' and (x := w.open(o[2]))[0] == 'c' and DATA <= x[1] < BSS_END and w.open(o[3])[0] == 'c':
                    made.append(x[1])
            todo = [b.cond] if b.cond and not isinstance(b.cond, list) else [e for e in b.cond or []]
            while todo:
                k = todo.pop(0)
                if k[0] in ('&&', '||', 'sel'):
                    todo[:0] = [x for x in k[1:] if isinstance(x, tuple)]
                elif k[0] == 'cond':
                    x, y = w.open(k[3]), w.open(k[4])
                    x, y = (y, x) if y in ask else (x, y)
                    if x in ask and y[0] == 'c' and k[1] in ('eq', 'ne') and DATA <= y[1] < BSS_END and y[1] not in ids:
                        ids.append(y[1])
        if ids or made or on:
            out[a] = ids or made, on
    return out


def states(game):
    """{function: functions that use a table it is in}: states are pairs of member function pointers (function, 0) in constants."""
    refs = collections.defaultdict(set)
    for f in game.functions:
        b = game.bytes(f.addr, f.size)
        for i in range(0, len(b) - 3, 4):
            v = int.from_bytes(b[i:i + 4], 'little')
            if RODATA <= v < DATA_END and not v & 3:
                refs[v].add(f.addr)
    marks, out = sorted(refs), collections.defaultdict(set)
    for i, a in enumerate(marks):
        end = marks[i + 1] if i + 1 < len(marks) else DATA_END
        while a < end and word(game, a) in game.at and word(game, a + 4) == 0:
            out[word(game, a)] |= refs[marks[i]]
            a += 8
    return out


MAKE = int(CONFIG.get('make_actor', '0'), 16)                               # the constructor that registers an actor: this, create, number, name, ...


def profiles(addrs):
    game, sigs, out = the_game(), T.program(), []
    for a in addrs:
        try:
            w = T.Writer(game.at[a], game, sigs)
        except Hard:
            continue
        for b in w.each():
            mem = {}
            for o in b.ops:
                if o[0] == 'st':
                    mem[w.open(o[2])] = w.open(o[3])
                if o[0] == 'call' and o[1][0] == 'c' and o[1][1] & ~1 == MAKE:
                    x = [w.open(x) for x in o[2]]
                    n = x[2][1] if x[2][0] == 'c' else word(game, x[2][2][1]) if x[2][0] == 'ld' and x[2][2][0] == 'c' else None
                    s = mem.get(flow.plus(x[3], 4))
                    s = game.bytes(s[1], 64).split(b'\0')[0].decode('latin-1') if s and s[0] == 'c' else ''
                    out.append({'id': n, 'name': s, 'create': x[1][1] & ~1, 'profile': x[0][1], 'init': a})
    return out


def registered(jobs):
    if not MAKE:
        return []
    game = the_game()
    who = [f.addr for f in game.functions if not f.thumb and any(
        w >> 24 & 15 in (10, 11) and w >> 28 < 15 and f.addr + i + 8 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000) * 4 == MAKE
        for i in range(0, f.size - 3, 4) for w in [word(game, f.addr + i)])]
    with cf.ProcessPoolExecutor(jobs) as ex:
        return sorted((x for r in ex.map(profiles, [who[i::jobs * 2] for i in range(jobs * 2)]) for x in r), key=lambda x: x['id'] or 0)


def units_of(game, of, stated):
    """Where a function's source goes: its class; without one, that of the functions on both sides of it, or of what uses it."""
    fs = [f.addr for f in game.functions]
    unit = dict(of)
    calls = collections.defaultdict(set)
    for f in game.functions:
        if not f.thumb:
            for i in range(0, f.size - 3, 4):
                w = word(game, f.addr + i)
                if w >> 24 & 15 in (10, 11) and w >> 28 < 15:
                    t = f.addr + i + 8 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000) * 4
                    if t in game.at and t != f.addr:
                        calls[t].add(f.addr)
    for _ in range(4):
        new = {}
        for i, a in enumerate(fs):
            if a in unit:
                continue
            by = {unit.get(x) for x in calls.get(a, ())} | {unit.get(x) for x in stated.get(a, ())}
            l = next((unit[x] for x in reversed(fs[max(0, i - 4):i]) if x in unit), None)
            r = next((unit[x] for x in fs[i + 1:i + 5] if x in unit), None)
            if len(by) == 1 and None not in by:
                new[a] = by.pop()
            elif l is not None and (l == r or l in by):
                new[a] = l
            elif r is not None and r in by:
                new[a] = r
        if not new:
            break
        unit.update(new)
    return unit


def main_analysis(jobs):
    game = the_game()
    fs = [f.addr for f in game.functions if not f.thumb]
    all_ = {}
    with cf.ProcessPoolExecutor(jobs) as ex:
        for r in ex.map(look, [fs[i::jobs * 4] for i in range(jobs * 4)]):
            all_.update(r)
    tables = {t for ev, _, _ in all_.values() for k, _, t in ev if k in ('table', 'other')}
    slots = {}
    # The tables of virtual functions lie together; before them come arrays of functions that only look like some.
    sure = [t for ev, _, _ in all_.values() for k, off, t in ev if k == 'table' and off == 0 and not word(game, t - 4) and not word(game, t - 8)
            and sum(word(game, t + 4 * i) & ~1 in game.at for i in range(8)) > 1]
    first = min((t for t in sure if sum(t <= x < t + 0x1000 for x in set(sure)) > 15), default=0) - 0x100
    # Many small classes that share a function, each with a table of its own (3D Land's nerves), may lie among the strings before them.
    alike = collections.Counter((i, word(game, t + 4 * i)) for t in tables if t < first for i in (1, 2) if word(game, t + 4 * i) & ~1 in game.at)
    small = {t for t in tables if t < first and any(alike[i, word(game, t + 4 * i)] > 15 for i in (1, 2))}
    objects = {}
    for ev, _, _ in all_.values():
        for k, off, t in ev:
            if k == 'other' and t in small and 0 < off and not off & 3:
                objects[off] = t
    tables = {t for t in tables if t >= first or t in small}
    keep = tables
    all_ = {a: ([e for e in ev if e[0] not in ('table', 'other') or e[2] in keep], *rest) for a, (ev, *rest) in all_.items()}
    order = sorted(tables)
    for t, nxt in zip(order, order[1:] + [DATA_END]):                       # 0: a function that nothing uses, or an abstract one
        a, s, pure = t, [], 0
        while a < nxt - 8 or a == t:
            v = word(game, a)
            if v and v == PURE:                                             # an abstract one: belongs to the table even at its end
                v, pure = 0, len(s) + 1
            if v and v & ~1 not in game.at:
                break
            s.append(v & ~1)
            a += 4
        while len(s) > pure and not s[-1]:
            s.pop()
        slots[t] = s
    # A constructor stores its own table last, after its parent's constructor; a destructor stores it first.
    own, parent, role = {}, {}, {}

    def installs(a, seen=()):
        """The tables that a function leaves in its first argument, in the order they get there."""
        out = []
        for k, off, t in all_.get(a, ((), (), ()))[0]:
            if k == 'table' and off == 0:
                out.append(t)
            elif k == 'call' and off == 0 and t in all_ and t not in seen and len(seen) < 12:
                out += installs(t, (*seen, a))
        return [t for i, t in enumerate(out) if t not in out[:i]] if out else out
    votes = collections.defaultdict(collections.Counter)
    for a, (ev, _, _) in all_.items():
        mine = [i for i, (k, off, t) in enumerate(ev) if k == 'table' and off == 0]
        if not mine:
            continue
        chain = installs(a)
        before = [k for k, off, _ in ev[:mine[0]] if k == 'call' and off == 0]
        in_slots = any(a in slots[t] for t in chain[:1])
        dtor = in_slots or not before and len(chain) > 1 and any(k == 'call' and off == 0 for k, off, _ in ev[mine[-1]:]) and ev[mine[0]][2] == chain[0] and any(a in s for s in slots.values())
        c = ev[mine[0]][2] if dtor else ev[mine[-1]][2]
        role[a] = 'dtor' if dtor else 'ctor'
        own[a] = c
        line = chain if dtor else chain[::-1]
        if c in line:
            line = line[line.index(c):]
        for x, y in zip(line, line[1:]):
            if len(slots[y]) <= len(slots[x]) + 2:
                votes[x][y] += 1
    for x, v in votes.items():
        for y, _ in v.most_common():
            p, ok = y, True
            while p is not None and ok:
                ok, p = p != x, parent.get(p)
            if ok:
                parent[x] = y
                break
    line = lambda t: [t] + (line(parent[t]) if parent.get(t) is not None else [])
    # What the game itself says about parents counts most.
    first = sorted({s[0] for s in slots.values() if s and s[0]})
    ids = {}
    with cf.ProcessPoolExecutor(jobs) as ex:
        for r in ex.map(lines_of, [first[i::jobs * 2] for i in range(jobs * 2)]):
            ids.update(r)
    more = {on for _, on in ids.values() if on and on not in ids and on in game.at}
    ids.update(lines_of(more))
    full = lambda f, n=0: [*ids[f][0], *(x for x in (full(ids[f][1], n + 1) if ids[f][1] in ids and n < 20 else []) if x not in ids[f][0])]
    ids = {f: x for f in ids if (x := full(f))}
    who = collections.defaultdict(list)
    for t, s in slots.items():
        if s and s[0] in ids:
            who[ids[s[0]][0]].append(t)
    exact = set()
    for t, s in slots.items():
        chain = ids.get(s[0]) if s else None
        if not chain:
            continue
        exact.add(t)
        if len(who[chain[0]]) > 1 and parent.get(t) in who[chain[0]]:       # derived without types of its own
            continue
        up = next((who[i] for i in chain[1:] if who.get(i)), None)
        if up is None:
            parent.pop(t, None)
        elif parent.get(t) not in up:
            parent[t] = max(up, key=lambda y: sum(1 for a, b in zip(s, slots[y]) if a and a == b))
    # A parent whose table nobody uses, because it is never made by itself: it goes by the function that all its children have.
    kins = {alike_[1] for alike_, n in alike.items() if n > 15}
    for x in kins:
        kin = [t for t in small if x in slots[t]]
        i = slots[kin[0]].index(x) if kin else 0
        slots[x] = [0] * i + [x]
        parent.update({t: x for t in kin})
    # A destructor ends with its parent's.
    for a, r in role.items():
        c = own[a]
        for k, off, t in all_[a][0]:
            if k == 'call' and off == 0 and role.get(t) == r and c not in parent and own[t] != c and c not in line(own[t]):
                parent[c] = own[t]
    # Where no constructor tells: the class that most of its functions are from.
    kids, likely = collections.Counter(parent.values()), set()
    roots = [t for t, n in kids.items() if n > 1]
    for t, s in slots.items():
        if t not in parent and t not in roots and t not in exact:
            best = max(roots, key=lambda y: (sum(1 for a, b in zip(s, slots[y]) if a and a == b), -len(slots[y])), default=None)
            same = sum(1 for a, b in zip(s, slots[best]) if a and a == b) if best else 0
            if same >= 4 and same * 5 >= 2 * sum(1 for x in slots[best] if x) and len(slots[best]) <= len(s) + 4 and t not in line(best):
                parent[t] = best
                likely.add(t)

    def common(x, y):
        a = line(x)
        return next((t for t in line(y) if t in a), None)
    for t, s in slots.items():                                              # no constructor is ever in a table
        for f in s:
            if role.get(f) == 'ctor':
                role[f] = 'dtor'
    # Destructors with nothing to do but call their parent's; and those that only other destructors call.
    for _ in range(12):
        n = len(role)
        for t, s in slots.items():
            for i, f in enumerate(s):
                if f and f not in role and any(i < len(slots[p]) and role.get(slots[p][i]) == 'dtor' for p in line(t)[1:]):
                    role[f], own[f] = 'dtor', t
        if len(role) == n:
            break
    for t, s in slots.items():
        for i, f in enumerate(s):
            if f and own.get(f) != t and role.get(f) == 'dtor' and f in own and t in line(own[f]):
                own[f] = t
    # What a destructor calls last for the whole object, and what has the same place in a table that comes before, is its parent's.
    for _ in range(6):
        n = len(role)
        for t, s in slots.items():
            for i, f in enumerate(s):
                if role.get(f) != 'dtor' or f not in all_:
                    continue
                ev = [e for e in all_[f][0] if e[0] == 'call']
                if ev and ev[-1][1] == 0 and (u := ev[-1][2]) not in role and (p := next((p for p in line(t)[1:] if i < len(slots[p]) and slots[p][i] == u), None)) is not None:
                    role[u], own[u] = 'dtor', p
        if len(role) == n:
            break
    # The first function of a table that only goes on to a destructor is one, of a class that derives from the other's.
    for t, s in slots.items():
        f = s[0] if s else 0
        if f and f not in role and f in all_ and game.at[f].size <= 12 and [e[:2] for e in all_[f][0]] == [('call', 0)]:
            u = all_[f][0][0][2]
            if role.get(u) == 'dtor' and u in own and own[u] != t and t not in line(own[u]) and parent.get(t) in (None, own[u], *line(own[u])):
                role[f], own[f], parent[t] = 'dtor', t, own[u]
    # An empty one with its parent's inside only sets the parent's table: it belongs to the class that has it in its table.
    holders = collections.defaultdict(set)
    for t, s in slots.items():
        if not word(game, t - 8):
            for f in s:
                if role.get(f) == 'dtor':
                    holders[f].add(t)
    for f, ts in holders.items():
        top = [t for t in ts if not ts.intersection(line(t)[1:])]
        if len(top) == 1 and own.get(f) not in ts and own.get(f) in line(top[0]):
            own[f] = top[0]
    callers = collections.defaultdict(set)
    for a, (ev, ss, _) in all_.items():
        for k, off, t in ev:
            if k == 'call':
                callers[t].add(a)
        for t, _ in ss:
            callers[t].add(None)
    for _ in range(4):
        for f, r in list(role.items()):
            rs = {role.get(a) for a in callers[f]}
            if r == 'ctor' and 'dtor' in rs and 'ctor' not in rs and None not in callers[f]:
                role[f] = 'dtor'
    # Whose function is whose: in a table (the first class in the line that has it there), or called with such an object.
    of = dict(own)
    for t, s in slots.items():
        for i, f in enumerate(s):
            best = t
            for p in line(t)[1:]:
                if i < len(slots[p]) and slots[p][i] == f:
                    best = p
            if not f:
                continue
            if f not in of or role.get(f) is None and of[f] != best:
                c = common(of[f], best) if f in of else best
                of[f] = c if c is not None else of[f]
    fixed, stated = set(of), states(game)
    for _ in range(12):
        seen = collections.defaultdict(list)
        for a, (ev, _, _) in all_.items():
            if a in of:
                for k, off, t in ev:
                    if k == 'call' and off == 0 and t not in fixed:
                        seen[t].append(of[a])
        new = {}
        for f, cs in seen.items():
            c = cs[0]
            for x in cs[1:]:
                c = common(c, x) if c is not None else None
            if c is not None:
                new[f] = c
        for f, users in stated.items():                                     # a state's functions: who puts its table to use
            cs = {of[u] for u in users if u in of}
            c = functools.reduce(lambda x, y: common(x, y) if x is not None else None, cs) if cs else None
            if c is not None and f not in fixed:
                new[f] = c
        if all(of.get(f) == c for f, c in new.items()):
            break
        of = {**{f: c for f, c in of.items() if f in fixed}, **new}
    size = {}
    for a, (_, ss, _) in all_.items():
        for f, (n, _) in ss:
            if role.get(f) == 'ctor':
                size[own[f]] = max(n, size.get(own[f], 0))
    fields = collections.defaultdict(collections.Counter)
    for f, c in of.items():
        for o, s, k, n in all_.get(f, ((), (), ()))[2]:
            fields[c][f'{o:X} {({"u8": "b", "u16": "h"}.get(s, s) if k == "w" else s)}'] += n  # b, h: stored, signed or not
    actors = registered(jobs)
    for x in actors:
        ev, ss, _ = all_.get(x['create'], ((), (), ()))
        t = [t for k, off, t in ev if k == 'other' and off == 0 and len(slots.get(t, ())) > 8]
        by = [own[f] for f, _ in ss if f in own]
        x['table'] = t[-1] if t else by[-1] if by else None
        x['size'] = ss[0][1][0] if ss else None
        if x['table'] and x['size']:
            size[x['table']] = x['size']
    # Tables of second parents and objects that are members, by where they lie; and how far the constructors reach.
    also, parts, ends, known_parts = collections.defaultdict(dict), collections.defaultdict(dict), collections.Counter(), collections.defaultdict(dict)
    for a, r in role.items():
        ev, _, fs_ = all_[a]
        c = own[a]
        for k, off, t in ev:
            if k == 'table' and off > 0:
                also[c].setdefault(off, t)
                if r == 'ctor':
                    also[c][off] = t
            elif k == 'call' and off > 0 and t not in own and re.search(r'(\w+)::~?\1\b', game.name_of(t)):
                known_parts[c].setdefault(off, t)                           # a class with a header but without a table
            elif k == 'call' and off > 0 and t in of and role.get(t) and of[t] != c:
                parts[c].setdefault(off, of[t])
        if r == 'ctor':
            ends[c] = max([ends[c]] + [o + {'w': 4, 'f': 4, 'd': 8, 'u8': 1, 's8': 1}.get(s, 2) for o, s, k, _ in fs_ if k == 'w'])
    # A table says where it lies in its object: tables that don't lie at the start of one belong to second parents, the rest to members.
    second = collections.defaultdict(dict)
    for c, ts in also.items():
        for off, t in ts.items():
            if word(game, t - 8) == -off & 0xFFFFFFFF:
                second[c][off] = t
            elif not word(game, t - 8) and t in slots:
                parts[c].setdefault(off, t)
    first_of = sorted(t for t in slots if not word(game, t - 8))
    for t in slots:                                                         # it follows its class's first table
        top = -word(game, t - 8) & 0xFFFFFFFF
        if 0 < top < 0x10000 and not top & 3 and (i := bisect.bisect_left(first_of, t)):
            second[first_of[i - 1]].setdefault(top, t)
    # Whose table that would be without this class: the one that its constructor or destructor calls for that part.
    votes = collections.defaultdict(collections.Counter)
    for a, (ev, _, _) in all_.items():
        if role.get(a) and a in own:
            for k, off, t in ev:
                if k == 'call' and off in second.get(own[a], ()) and role.get(t) == role[a] and t in own and own[t] != own[a]:
                    votes[own[a], off][own[t]] += 1
    seconds = {k: v.most_common(1)[0][0] for k, v in votes.items()}
    for t, ts in second.items():                                            # the second table tells how long the first one is
        n = (min(ts.values()) - 8 - t) // 4
        if len(slots[t]) < n < len(slots[t]) + 40:
            slots[t] += [0] * (n - len(slots[t]))
    # A function that a second parent's table has, too, is there twice: once for the object, once for the address of that part of it.
    kept, pairs = T.results(), {}

    def shape(a):
        x = kept.get(f'{a:08X}')
        return re.sub(r'-?\b(0x)?[0-9A-F]+\b|[-+ ]|auto_\w+', '', x[3]) if x and x[3] else None
    for t, ts in second.items():
        for u in ts.values():
            for f in slots.get(u, ()):
                if f and f not in pairs and (s := shape(f)):
                    same = [g for g in slots.get(t, ()) if g and g != f and shape(g) == s]
                    if len(same) == 1:
                        pairs[f] = same[0]
    # Destructors that are a part of their children's.
    inside, whole = collections.Counter(), collections.Counter()
    for a, r in role.items():
        if r != 'dtor':
            continue
        c, up = own[a], line(own[a])[1:]
        calls = [own[t] for k, off, t in all_[a][0] if k == 'call' and off == 0 and role.get(t) == 'dtor' and own[t] in up]
        stop = up.index(calls[-1]) if calls else max([up.index(t) + 1 for k, off, t in all_[a][0] if k == 'table' and off == 0 and t in up] or [0])
        inside.update(up[:stop])
        if game.at[a].size <= 4 and word(game, a) == 0xE12FFF1E:            # nothing in it, so nobody calls it
            inside[c] += 1000
        if calls:
            whole[calls[-1]] += 1
        for k, off, t in all_[a][0]:                                        # members, too
            m = parts[c].get(off)
            if k == 'call' and off > 0 and role.get(t) == 'dtor' and m is not None:
                if m == own[t]:
                    whole[m] += 1
                elif own[t] in line(m):
                    inside.update(line(m)[:line(m).index(own[t])])
    for f in [f for f, c in of.items() if (c in small or c in kins) and f not in slots[c]]:        # nerves call nothing of their own: it only looks like it
        del of[f]
        role.pop(f, None)
    unit = units_of(game, of, stated)
    with open(OUT, 'w') as f:
        json.dump({'classes': {f'{t:08X}': {'slots': [f'{x:08X}' for x in s], 'parent': f'{parent[t]:08X}' if parent.get(t) is not None else None, 'size': size.get(t), 'likely': t in likely, 'end': ends[t],
                                            'also': {f'{o:X}': f'{x:08X}' for o, x in sorted(also[t].items())}, 'parts': {f'{o:X}': f'{x:08X}' for o, x in sorted(parts[t].items())},
                                            'second': {f'{o:X}': f'{x:08X}' for o, x in sorted(second[t].items())}, 'members': {f'{o:X}': f'{x:08X}' for o, x in sorted(known_parts[t].items())}, 'seconds': {f'{o:X}': f'{x:08X}' for (c, o), x in sorted(seconds.items()) if c == t}, 'inside': inside[t] >= max(whole[t], 1),
                                            'fields': dict(fields[t])} for t, s in slots.items()},
                   'of': {f'{f:08X}': f'{c:08X}' for f, c in sorted(of.items())}, 'role': {f'{f:08X}': r for f, r in role.items()}, 'unit': {f'{f:08X}': f'{t:08X}' for f, t in sorted(unit.items())},
                   'objects': {f'{o:08X}': f'{t:08X}' for o, t in sorted(objects.items())},
                   'pairs': {f'{f:08X}': f'{g:08X}' for f, g in pairs.items()},
                   'actors': [{k: f'{v:08X}' if k in ('table', 'create', 'profile', 'init') and v else v for k, v in x.items()} for x in actors]}, f)
    print(len(slots), 'tables,', sum(1 for t in slots if parent.get(t) is not None), 'with a parent', f'({len(exact)} with types that say so, {len(likely)} by likeness),', len(size), 'with a size,', len(of), 'functions that belong to a class,', len(unit), 'with a place,', len(actors), 'actors,', sum(1 for x in actors if x['table']), 'with their class')


@functools.lru_cache(None)
def known(whole=True):
    k = json.load(open(OUT)) if os.path.exists(OUT) else {'classes': {}, 'of': {}, 'role': {}, 'actors': []}
    k['states'] = json.load(open(STATES)) if os.path.exists(STATES) else {}
    import names
    for t, up in names.parents().items():                                   # what somebody said
        if t in k['classes'] and up in k['classes'] and k['classes'][t]['parent'] != up:
            k['classes'][t]['parent'] = up
            n = len(k['classes'][t]['slots'])                               # no parent has more functions than its child
            k['classes'][up]['slots'] = k['classes'][up]['slots'][:n]
    slots = {f for c in k['classes'].values() for f in c['slots']}
    for f, (c, *_) in k['states'].items():                                  # a state's function belongs to who has the state
        if c and f not in slots:
            k['of'][f] = k['unit'][f] = c
    if whole:
        import rtti
        rtti.join(k)
    return k


@functools.lru_cache(None)
def actor_names():
    """{table: the name that its actors have in common}: the game's own list of actors names them."""
    by = collections.defaultdict(list)
    for a in known()['actors']:
        if a['table'] and a['name']:
            by[a['table']].append(a['name'])
    out, taken = {}, set()
    for t, ns in sorted(by.items(), key=lambda x: (len(x[1]), x[0])):
        n = ns[0]
        if len(ns) > 1:
            n = os.path.commonprefix(ns)
            n = re.sub(r'(?<=[a-z0-9])[A-Z]$', '', n) if any(len(x) > len(n) and x[len(n)].islower() for x in ns) else n
            n = n if len(n) > 5 else ns[0]
        n = re.sub(r'\W', '', n)
        while n in taken:
            n += '_'
        taken.add(n)
        out[t] = n
    return out


def name(t):
    """What a class is called."""
    game, t = the_game(), int(t, 16) if isinstance(t, str) else t
    for a in (t, t - 8):
        n = game.label.get(a, '')
        if n.startswith('_ZTV'):
            return demangled(n)
    import names
    return names.classes().get(f'C_{t:08X}') or actor_names().get(f'{t:08X}') or f'C_{t:08X}'


@functools.lru_cache(None)
def demangled(n):
    m = n[4:]
    if m[0] == 'N':
        out, m = [], m[1:]
        while m and m[0].isdigit():
            i = 0
            while m[i].isdigit():
                i += 1
            k = int(m[:i])
            out.append(m[i:i + k])
            m = m[i + k:]
            if m.startswith('ILi'):                                         # a number is all that a template of ours has
                out[-1] += f'<{int(m[3:m.index("E")])}>'
                m = m[m.index('E') + 2:]
        return '::'.join(out)
    i = 0
    while i < len(m) and m[i].isdigit():
        i += 1
    return m[i:]


def member(f):
    """'Class slot 0x10' for a function that belongs to a class, or ''."""
    k = known()
    c = k['of'].get(f'{f:08X}')
    if not c:
        return ''
    s = k['classes'][c]['slots']
    r = k['role'].get(f'{f:08X}')
    at = [f'{4 * i:02X}' for i, x in enumerate(s) if int(x, 16) == f]
    return name(c) + (f' {r}' if r else '') + (f' v{at[0]}' if at else '')


def line_of(c):
    k, out = known()['classes'], []
    while c:
        out.append(c)
        c = k[c]['parent']
    return out


def show(what):
    k, game = known(), the_game()
    cs = k['classes']
    c = next((t for t in cs if t == what.upper().replace('C_', '').zfill(8) or name(t) == what), None)
    if not c:
        f = k['of'].get(what.upper().zfill(8))
        if not f:
            return print('not a class or a function of one')
        c = f
    line = line_of(c)
    print(' : '.join(f'{name(x)}' + (f' ({cs[x]["size"]:#x})' if cs[x]['size'] else '') for x in line))
    kids = [x for x in cs if cs[x]['parent'] == c]
    if kids:
        print('derived:', ', '.join(name(x) for x in kids[:40]) + (f' and {len(kids) - 40} more' if len(kids) > 40 else ''))
    p = cs[line[1]]['slots'] if len(line) > 1 else []
    print('virtual:', ', '.join(f'v{4 * i:02X} {game.name_of(int(x, 16)) or x}' + ('' if i >= len(p) or p[i] != x else ' (parent)') for i, x in enumerate(cs[c]['slots']) if int(x, 16)))
    print('functions:', ', '.join(f'{game.name_of(int(f, 16))}' + (f' {k["role"][f]}' if f in k['role'] else '') for f, t in k['of'].items() if t == c))
    for x in line:
        at = collections.defaultdict(list)
        for key, n in cs[x]['fields'].items():
            o, s = key.split()
            at[int(o, 16) if o[0] != '-' else -int(o[1:], 16)].append((s, n))
        print(f'fields used by {name(x)}:', ', '.join(f'{o:X} {"/".join(s for s, _ in v)}' for o, v in sorted(at.items())))


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    a = sys.argv[1:]
    if not a:
        return main_analysis(16)
    if a[0] == '--tree':
        cs = known()['classes']
        kids = collections.defaultdict(list)
        for t, c in cs.items():
            kids[c['parent']].append(t)

        def down(t, d):
            print('  ' * d + name(t), f'{len(cs[t]["slots"])} virtual', f'{cs[t]["size"]:#x}' if cs[t]['size'] else '')
            for x in kids[t]:
                down(x, d + 1)
        for t in kids[None]:
            down(t, 0)
        return None
    return show(a[0])


if __name__ == '__main__':
    main()
