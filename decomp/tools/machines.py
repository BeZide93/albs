"""The setup of an actor's state machine, which the compiler puts whole into every constructor: arrays for the functions of the
states, their names, and for each state a name and three pointers to members. Found in a function's operations and written as
initialize() and registerState() again (include/System/StateMachine.hpp).
"""
import re

import flow
from arm import M32, c, plus
from flow import leaves, rebuild
from game import CONFIG

HOW = {k: int(v, 16) if isinstance(v, str) else [int(x, 16) for x in v] for k, v in CONFIG.get('states', {}).items()}
KINDS = {0x18: 'enter', 0x1C: 'execute', 0x20: 'exit'}


def own_copy(w, o):
    """Whether a call is one of a machine's initialize()."""
    f = w.db.at.get(o[1][1] & ~1) if o[1][0] == 'c' else None
    return bool(f) and f['name'].startswith('initialize') and f['cls'].startswith('StateMachine<') and len(o[2]) > 2


def find(w):
    """[setup] in a Draft whose operations are still as the machine code has them."""
    from draft import linear, s32
    if not HOW:
        return []
    this = ('w', ('in', 0, ('r', 0)))
    blocks = [w.blocks[k] for k in w.order]
    ops = [(bi, i, o) for bi, b in enumerate(blocks) for i, o in enumerate(b.ops)]

    def one(x):
        ps = w.defs.get(x, ())
        if len(ps) != 1 or x[1][0] == 'in':
            return None
        b, i = w.at[ps[0]]
        o = b.ops[i]
        if o[0] == 'set':
            return dict(o[1]).get(x)
        if o[0] == 'call' and o[1][0] == 'c' and o[2] and o[4].get(('r', 0)) == x and ((f := w.db.at.get(o[1][1] & ~1)) and f['kind'] or o[1][1] & ~1 in flow.SAME):
            return o[2][0]                                                  # constructors give their object back
        return None

    whole = {}                                                              # value -> what it is made of

    def full(e, n=0):
        def step(x):
            if x[0] != 'w' or x == this or n > 300:
                return x
            if x not in whole:
                whole[x] = x                                                # one that comes from itself
                if (d := one(x)) is not None:
                    whole[x] = full(d, n + 1)
            return whole[x]
        return rebuild(e, step)

    def mine(e):
        """The offset of an address in the object, or None."""
        parts, off = linear(full(e))
        return s32(off) if parts == {this: 1} else None

    def number(e):
        e = full(e)
        if e[0] in ('bits', 'flt'):
            return number(e[1])
        if e[0] == 'c':
            return e[1]
        if e[0] == 'ld' and e[1] in ('w', 'f') and e[2][0] == 'c' and w.game.contains(e[2][1], 4):
            return w.game.u32(e[2][1])
        return None
    at = {mine(o[2][0]) for _, _, o in ops if o[0] == 'call' and o[1][0] == 'c' and o[1][1] & ~1 == HOW['constructor'] and o[2]} - {None}
    if w.cls:
        at |= {o for o, _, t, _ in w.db.fields(w.cls) if t[0] == 'class' and t[1].startswith('StateMachine')}
    out = []
    for m in sorted(at):
        s = {'at': m, 'num': None, 'names': {}, 'fns': {}, 'zero': []}
        start = end = None
        tables, buffers, texts, order, small = {}, {}, {}, 0, {}
        for n, (bi, i, o) in enumerate(ops):
            if o[0] in ('st', 'copy'):
                to = o[2]
                off = mine(to)
            if o[0] == 'st' and off is not None and m <= off < m + 0x24:
                v = full(o[3])
                if off == m + 6 and v[0] == 'c':
                    s['num'] = v[1] & 0xFF
                    s['zero'].append((bi, i))
                elif off == m + 0x14 and v == this:
                    start = n
                elif off - m in KINDS and start is None and v == c(0):
                    s['zero'].append((bi, i))
                elif off - m in KINDS and start is not None:
                    parts, d = linear(v)
                    tables[tuple(sorted(parts.items(), key=str)), d] = off - m
                continue
            if o[0] == 'st' and o[1] == 'b':
                small[full(to)] = number(o[3])
            if o[0] == 'call' and own_copy(w, o) and mine(o[2][0]) == m and full(o[2][1]) == this and small.get(full(o[2][2])):       # not put in here: a function of its own
                start, s['num'] = n, small[full(o[2][2])]
                continue
            if start is None:
                continue
            if o[0] == 'call' and o[1][0] == 'c' and o[1][1] & ~1 == HOW['name'] and len(o[2]) > 2 and mine(o[2][0]) == m:
                k, q = number(o[2][1]), full(o[2][2])
                if k is None or plus(q, 4) not in texts:
                    return out
                s['names'][k] = texts[plus(q, 4)]
                end = n
            if o[0] == 'st' and o[1] == 'w':
                p, v = full(to), number(o[3])
                if v is not None and (t := w.game.text(v)) and p[0] in ('+', 'buf'):
                    texts[p] = t
                    if t.startswith('cState'):
                        s.setdefault('order', []).append(t)
            if o[0] == 'st' and o[1] in ('w', 'f') or o[0] == 'copy':
                parts, off = linear(full(to))
                hit = None
                for q, k in ((q, k) for q, k in parts.items() if k == 1 and q[0] == 'ld' and q[1] == 'w' and len(parts) == 1):
                    r = mine(q[2])
                    if r is not None and r - m in KINDS:
                        hit = r - m, s32(off)
                if not hit:
                    for (ps, d), k in tables.items():
                        if k == 0x18 and dict(ps) == parts or dict(ps) == parts and k != 0x1C:
                            hit = k, s32(off - d & M32)
                if not hit or hit[1] < 0:
                    continue
                if o[0] == 'copy':
                    src = full(o[3])
                    vs = [w.game.u32(src[1] + 4 * j) for j in range(o[1])] if src[0] == 'c' and w.game.contains(src[1], 4 * o[1]) else None
                else:
                    vs = [number(o[3])]
                if vs is None or None in vs:
                    continue
                for j, v in enumerate(vs):
                    s['fns'][hit[0], (hit[1] + 4 * j) // 8, (hit[1] + 4 * j) % 8] = v
                end = n
        if start is None or end is None or not s['num']:
            continue
        if not s['names']:
            s['names'] = dict(enumerate(s.get('order', [])))
        rows = []
        for k, name in list(s['names'].items()):
            fs = {}
            for t, kind in KINDS.items():
                p = s['fns'].get((t, k, 0)), s['fns'].get((t, k, 4))
                fs[kind] = None if None in p else p
            rows.append((k, name, fs))
        s.update(rows=rows, start=ops[start][:2], end=ops[end][:2])
        out.append(s)
    w.full = full
    return out


def put(w, s, lines):
    """Lines in place of the operations of a setup. False if something in between is needed elsewhere."""
    blocks = [w.blocks[k] for k in w.order]
    (sb, si), (eb, ei) = s['start'], s['end']
    keys = w.order[sb:eb + 1]
    to = lambda b: [x for x in b.term[1:] if x in w.blocks] if b.term[0] in ('go', 'if') else None
    for b in blocks[sb:eb]:
        if to(b) is None or any(x not in keys[1:] for x in to(b)):
            return False
    for b in blocks[sb + 1:eb + 1]:
        if any((p.key if isinstance(p, flow.Block) else p) not in keys for p in b.preds):
            return False
    inside = [o for j, b in enumerate(blocks[sb:eb + 1]) for i, o in enumerate(b.ops) if (j or i >= si) and (j < eb - sb or i <= ei)]
    outside = [o for j, b in enumerate(blocks) for i, o in enumerate(b.ops) if not ((sb, si) <= (j, i) <= (eb, ei))]
    used = {x for o in outside for e in flow.exprs(o) for x in leaves(e, ('w', 'buf'))}
    for j, b in enumerate(blocks):
        if not sb <= j < eb and b.cond:
            used |= {x for e in (b.cond if isinstance(b.cond, list) else [b.cond]) for x in leaves(e, ('w', 'buf'))}
    this, m = ('w', ('in', 0, ('r', 0))), s['at']
    from draft import linear, s32
    # What is only put aside for later: read from the function's own memory after the setup.
    conds = [e for j, b in enumerate(blocks) if not sb <= j < eb and b.cond for e in (b.cond if isinstance(b.cond, list) else [b.cond])]
    kept_in = set()
    for x in (x for e in [e for o in outside for e in flow.exprs(o)] + conds for x in flow.walk(e) if x[0] == 'ld'):
        parts, off = linear(w.full(x[2]))
        kept_in |= {p[1] + s32(off) for p in parts if p[0] == 'buf' and len(parts) == 1}
    keep = set()
    for n, o in enumerate(inside):
        if o[0] in ('st', 'copy'):
            parts, off = linear(w.full(o[2]))
            off = s32(off)
            if parts == {this: 1} and not m <= off < m + 0x24:
                keep.add(n)
            elif len(parts) == 1 and next(iter(parts))[0] == 'buf' and (next(iter(parts))[1] + off) in kept_in:
                keep.add(n)
        elif o[0] == 'call':
            a = o[1][1] & ~1 if o[1][0] == 'c' else None
            if a is not None and a not in HOW['calls'] and a != HOW['name'] and not own_copy(w, o):
                return False
        elif o[0] != 'set':
            return False
    while True:
        need = used | {x for n in keep for e in flow.exprs(inside[n]) for x in leaves(e, ('w',))}
        more = set()
        for n, o in enumerate(inside):
            if o[0] == 'set' and n not in keep and any(v in need for v, _ in o[1]):
                more.add(n)
            elif o[0] == 'call' and any(v in need for v in o[4].values()):
                return False
        if not more:
            break
        keep |= more
    for n in keep:                                                          # what changes in a loop can't stay behind
        if inside[n][0] == 'set' and any(len(w.defs.get(v, ())) > 1 for v, _ in inside[n][1]):
            return False
    zero = {(b, i) for b, i in s['zero'] if (b, i) < (sb, si)}
    for b, i in zero:
        blocks[b].ops[i] = ('set', [])
    new = []
    for x in lines:
        a = 0xE0000000 + 4 * len(w.said)
        w.said[a] = x
        new.append(('call', c(a), [], 0, {}))
    first, last = blocks[sb], blocks[eb]
    first.ops = first.ops[:si] + [inside[n] for n in sorted(keep)] + new + last.ops[ei + 1:]
    if last is not first:
        first.term, first.cond = last.term, last.cond
        for k in keys[1:]:
            del w.blocks[k]
        flow.preds(w.blocks)
        w.order = [k for k in w.order if k in w.blocks]
    w.scan()
    return True


def rewrite(w):
    """Puts all setups of a constructor back into words."""
    if not w.me or not HOW:
        return
    for s in reversed(find(w)):
        hit = next(((n, t) for o, n, t, _ in w.db.fields(w.cls) if o == s['at'] and t[0] == 'class' and t[1].startswith('StateMachine<')), None) if w.cls else None
        if not hit:
            continue
        name, owner = hit[0], hit[1][1][len('StateMachine<'):-1]
        lines = [f'{name}.initialize(this, {s["num"]})']
        for k, text, fs in s['rows']:
            ps = []
            for kind in KINDS.values():
                p = member(w, owner, fs[kind])
                if p is None:
                    break
                ps.append(p)
            else:
                lines.append(f'{name}.registerState({w.db.states.get(owner, {}).get(k, k)}, "{text}", {", ".join(ps)})')
                continue
            break
        else:
            put(w, s, lines)


def member(w, owner, pair):
    """&Class::function for a pointer to a member."""
    if pair is None:
        return None
    a, adj = pair
    if adj & 1:                                                             # by its place in the table
        slots = w.db.slots(owner)
        return f'&{slots[a // 4][1]}::{slots[a // 4][0]}' if adj == 1 and a // 4 < len(slots) and not slots[a // 4][2] else None
    if not a:
        return 'NULL'
    f = w.db.at.get(a & ~1)
    if adj or not f or f['static'] or f['kind'] or not w.db.derives(owner, f['cls']):
        return None
    return f'&{f["cls"]}::{f["name"]}'
