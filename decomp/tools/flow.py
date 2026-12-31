"""From a function's instructions to blocks of operations with named values: control flow, the stack, arguments, data flow.

translate.py writes C++ from what comes out here. arm.py says what the operations look like.
"""
import collections

from game import BASE, RODATA, the_game  # noqa: E402
from arm import CONDS, FA, FB, GA, GB, HA, HB, M32, SP, Hard, c, decode, plus

ALL = [('r', i) for i in range(4)] + [('s', i) for i in range(16)]             # what holds arguments and results
BIT = {r: 1 << i for i, r in enumerate(ALL)}
CLOBBER = ALL + [('r', 12), ('r', 14)] + [('D', i) for i in range(8)] + [FA, FB, GA, GB, HA, HB]
NOP = 0xE1A00000


def flags_of(cond):
    """The states of N, Z, C, V in which a condition holds."""
    out = 0
    for i in range(16):
        n, z, cy, v = i >> 3 & 1, i >> 2 & 1, i >> 1 & 1, i & 1
        k = CONDS.index(cond)
        x = [z, cy, n, v, cy and not z, n == v, n == v and not z, True][k >> 1]
        out |= bool(x) ^ (k & 1 and k < 14) and 1 << i
    return out


HOLDS = {x: flags_of(x) for x in CONDS[:15]}


def inverse(cond):
    return CONDS[CONDS.index(cond) ^ 1]


def leaves(e, kinds=('r', 's', 'D', 'F', 'G', 'w')):
    if e[0] in kinds:
        yield e
    elif e[0] not in ('c', 'dc', 'sp', 'buf'):
        for x in e[1:]:
            if isinstance(x, tuple):
                yield from leaves(x, kinds)


def rebuild(e, sub):
    """The expression with its leaves replaced, and folded."""
    k = e[0]
    if k in ('r', 's', 'D', 'F', 'G', 'w', 'k', 'cy', 'sp'):
        return sub(e)
    if k in ('c', 'dc', 'buf', 'tls', 'fpscr'):
        return e
    return fold((k, *(rebuild(x, sub) if isinstance(x, tuple) else x for x in e[1:])))


def fold(e):
    k = e[0]
    if k == 'ld' and e[2][0] == 'c' and BASE <= e[2][1] < RODATA and e[1] != 'd':          # a constant between the functions, where a neighbor has it too
        v = ('c', int.from_bytes(the_game().bytes(e[2][1], int(e[1][1:]) // 8 if e[1][1:] else 4), 'little', signed=e[1][0] == 's') & M32)
        return v if e[1] != 'f' else ('flt', v)
    if k == '+':
        a, b = e[1], e[2]
        if a[0] == 'c' and b[0] != 'c':
            a, b = b, a
        if b[0] == 'neg':
            return fold(('-', a, b[1]))
        if b[0] == 'c':
            if a[0] == 'sp':
                return 'sp', a[1] + (b[1] ^ 1 << 31) - (1 << 31)
            return plus(a, b[1])
        if a[0] == '+' and a[2][0] == 'c':                          # constants to the outside
            return plus(fold(('+', a[1], b)), a[2][1])
        if b[0] == '+' and b[2][0] == 'c':
            return plus(fold(('+', a, b[1])), b[2][1])
        return '+', a, b
    if k == '-':
        a, b = e[1], e[2]
        if b[0] == 'c':
            return fold(('+', a, c(-b[1])))
        if a == c(0):
            return 'neg', b
        if a[0] == '+' and a[2][0] == 'c':
            return plus(('-', a[1], b), a[2][1])
        if a[0] == '<<' and a[1] == b and a[2][0] == 'c':
            return '*', b, c((1 << a[2][1]) - 1)
    if k in ('<<', '>>', '>>u') and e[2] == c(0):
        return e[1]
    if k == '<<' and e[1][0] == 'c':
        return c(e[1][1] << e[2][1])
    if k == '+' and e[2][0] == '<<' and e[2][1] == e[1]:
        return '*', e[1], c((1 << e[2][2][1]) + 1)
    if k == '>>u' and e[1][0] == '<<' and e[1][2] == e[2]:
        return {24: ('u8', e[1][1]), 16: ('u16', e[1][1])}.get(e[2][1], ('&', e[1][1], c((1 << 32 - e[2][1]) - 1)))
    if k == '>>' and e[1][0] == '<<' and e[1][2] == e[2] and e[2][1] in (16, 24):
        return {24: 's8', 16: 's16'}[e[2][1]], e[1][1]
    if k in ('u8', 'u16') and e[1][0] == 'ld' and e[1][1] in ('u8', k):
        return e[1]
    if k in ('s8', 's16') and e[1][0] == 'ld' and e[1][1] == k:
        return e[1]
    if k == 'u8' and e[1][0] == 'u8' or k == 'u16' and e[1][0] in ('u8', 'u16') or k == 's8' and e[1][0] == 's8' or k == 's16' and e[1][0] in ('s8', 's16', 'u8'):
        return e[1]
    if k == '&' and e[2] == c(255):
        return fold(('u8', e[1]))
    if k == '&' and e[2] == c(65535):
        return fold(('u16', e[1]))
    if k == '|' and e[1][0] == '|' and e[1][2][0] == 'c' and e[2][0] == 'c':
        return '|', e[1][1], c(e[1][2][1] | e[2][1])
    if k == '|' and e[1][0] == 'c' and e[2][0] == 'c':
        return c(e[1][1] | e[2][1])
    if k == '&' and e[1][0] == '&' and e[1][2][0] == 'c' and e[2][0] == 'c':
        return '&', e[1][1], c(e[1][2][1] & e[2][1])
    if k == '&' and e[2][0] == 'not' and e[2][1][0] == 'c':
        return fold(('&', e[1], c(~e[2][1][1])))
    if k == 'not' and e[1][0] == 'c':
        return c(~e[1][1])
    if k == 'bits':
        if e[1][0] == 'flt':
            return e[1][1]
        if e[1][0] == 'ld' and e[1][1] == 'f':
            return 'ld', 'w', e[1][2]
    if k == 'flt':
        if e[1][0] == 'bits':
            return e[1][1]
        if e[1][0] == 'ld' and e[1][1] == 'w':
            return 'ld', 'f', e[1][2]
    if k == 'dlo' and e[1][0] == 'mkd':
        return e[1][1]
    if k == 'dhi' and e[1][0] == 'mkd':
        return e[1][2]
    if k in ('lo', 'hi') and e[1][0] == 'join':
        return e[1][1 if k == 'lo' else 2]
    if k == 'cond' and e[1] in ('cs', 'cc') and e[2] == 'known':
        return e[3]
    if k == '*' and e[1][0] == 'c' and e[2][0] != 'c':
        return '*', e[2], e[1]
    return e


class Block:
    __slots__ = ('key', 'ops', 'term', 'preds', 'flags', 'stmts', 'cond', 'sp')

    def __init__(self, key):
        self.key, self.ops, self.term, self.preds, self.flags, self.stmts, self.cond, self.sp = key, [], None, [], None, None, None, None

    def next(self):
        t = self.term
        return [t[1]] if t[0] == 'go' else [t[2], t[3]] if t[0] == 'if' else [*dict.fromkeys(t[2] + [t[3]])] if t[0] == 'switch' else []

    def retarget(self, old, new):
        t = self.term
        f = lambda x: new if x == old else x
        self.term = ('go', f(t[1])) if t[0] == 'go' else ('if', t[1], f(t[2]), f(t[3])) if t[0] == 'if' else ('switch', t[1], [f(x) for x in t[2]], f(t[3])) if t[0] == 'switch' else t


def ops_of(f, game):
    """{index: (condition, operations)} of what can be reached, and where the switches go."""
    words, out, tables, todo = game.words(f), {}, {}, [0]
    n = len(words)
    word = lambda a: game.u32(a) if game.contains(a, 4) and (f.addr <= a < f.addr + f.size or a >= game.rodata) else None
    while todo:
        i = todo.pop()
        while i not in out:
            if not 0 <= i < n:
                break
            w, pc = words[i], f.addr + 4 * i
            cond, ops = (lambda t: t if t else ('al', []))(decode(w, pc, word) if w & 0x0FFF0FF0 != 0x01A00000 or w >> 12 & 15 != w & 15 else None)     # mov r0, r0 does nothing
            last = ops[-1] if ops else ('',)
            if last[0] == 'jump' and i and words[i - 1] & 0x0FFFFFFF == 0x01A0E00F and last[1][0] != 'c':
                ops = ops[:-1] + [('call', last[1])]                    # mov lr, pc; bx r
                last = ops[-1]
            out[i] = cond, ops
            if last[0] == 'jump':
                e = last[1]
                t = (e[1] - f.addr) // 4 if e[0] == 'c' else None
                if t is not None and 0 <= t < n and not (t == 0 and n < 2):
                    todo.append(t)
                elif (e[0] == '+' or e[0] == 'ld' and e[2][0] == '+') and cond in ('ls', 'cc', 'lo'):
                    a = e if e[0] == '+' else e[2]
                    pick = next((x for x in a[1:] if x[0] == '<<' and x[2] == c(2)), None)
                    m = next((words[j] & 0xFFF for j in range(i - 1, max(i - 14, -1), -1) if words[j] & 0x0FF00000 == 0x03500000 and pick and ('r', words[j] >> 16 & 15) == pick[1]), None)
                    if pick is None or m is None or not any(x == c(pc + 8) for x in a[1:]):
                        raise Hard('a jump somewhere')
                    m += cond == 'ls'
                    tables[i] = pick[1], [(words[i + 2 + j] - f.addr) // 4 if e[0] == 'ld' else i + 2 + j for j in range(m)]
                    if any(not 0 <= t < n for t in tables[i][1]):
                        raise Hard('a switch that leaves the function')
                    todo += tables[i][1]
            if last[0] in ('jump', 'ret') and cond == 'al':
                break
            i += 1
    return out, tables


def split_fl(ops):
    """What is compared becomes values, so that it goes the way of every other value."""
    out = []
    for o in ops:
        if o[0] == 'set' and len(o[1]) == 3 and o[1][1][0] == FA:           # what an instruction calculates and compares at once
            (rd, e), (_, a), (_, b) = o[1]
            if a == e:
                out += [('set', [(rd, e), (FB, b)]), ('set', [(FA, rd)])]
                continue
            if a == rd and b[0] == 'c':
                out += [('set', [(rd, e)]), ('set', [(FA, plus(rd, b[1] if e == fold(('-', a, b)) or e == ('-', a, b) else -b[1])), (FB, b)])]
                continue
        if o[0] == 'fl' and len(o) == 4:
            out += [('set', [(FA, o[2]), (FB, o[3])]), ('fl', o[1])] if o[1] != 'f' else [('fl', 'f')]
        else:
            out.append(o)
    return out


def gather(code, leaders):
    """The compiler mixes instructions of an if with ones that always run. Those go first where that changes nothing."""
    plain = lambda ops: ops and all(o[0] in ('set', 'st') for o in ops)
    uses = lambda ops: {r for o in ops for e in exprs(o) for r in leaves(e)}
    defs = lambda ops: {q for o in ops for r in defs_of(o) for q in (r, *alias(r))}
    writes = lambda ops: any(o[0] == 'st' for o in ops)
    reads = lambda ops: any(x[0] == 'ld' for o in ops for e in exprs(o) for x in walk(e))
    for start in sorted(code):
        if start not in code or code[start][0] in ('al', None):
            continue
        i = start
        for _ in range(8):
            cond, held = code[i][0], []
            j = i
            while j in code and code[j][0] == cond and plain(code[j][1]) and (j == i or j not in leaders):
                held += code[j][1]
                j += 1
            k = j
            while k in code and k - j < 6 and code[k][0] == 'al' and plain(code[k][1]) and k not in leaders:
                k += 1
            if j == i or k == j or k not in code or k in leaders or code[k][0] not in (cond, inverse(cond)):
                break
            between = [o for x in range(j, k) for o in code[x][1]]
            if defs(between) & (uses(held) | defs(held)) or uses(between) & defs(held) or writes(between) and (reads(held) or writes(held)) or writes(held) and reads(between):
                break
            moved = [code[x] for x in (*range(j, k), *range(i, j))]
            for x, y in zip(range(i, k), moved):
                code[x] = y
            i += k - j


def by_stack(blocks):
    """What is read or written through a register that holds an address on the stack is on the stack."""
    for b in blocks.values():
        i = 0
        while i < len(b.ops):
            o = b.ops[i]
            i += 1
            if o[0] != 'set' or len(o[1]) != 1 or o[1][0][0][0] != 'r':
                continue
            r, e = o[1][0]
            if e != SP and not (e[0] == '+' and e[1] == SP and e[2][0] == 'c'):
                continue
            off, done, over, new, hit = 0 if e == SP else e[2][1], None, False, [], False
            for x in b.ops[i:]:
                if over:
                    new.append(x)
                    continue
                if x[0] == 'sp':
                    off -= x[1]
                    new.append(x)
                    continue
                if x[0] == 'call' and r[1] < 4:
                    over, done = True, False
                    new.append(x)
                    continue
                here = off

                def sub(y):
                    if y[0] == 'ld' and (y[2] == r or y[2][0] == '+' and y[2][1] == r and y[2][2][0] == 'c'):
                        return ('ld', y[1], plus(SP, (0 if y[2] == r else y[2][2][1]) + here & M32))
                    return y if y[0] in ('r', 's', 'c') else (y[0], *(sub(z) if isinstance(z, tuple) else z for z in y[1:]))
                if x[0] == 'set':
                    y = 'set', [(d, sub(v)) for d, v in x[1]]
                elif x[0] == 'st':
                    a = x[2]
                    y = 'st', x[1], plus(SP, (0 if a == r else a[2][1]) + here & M32) if a == r or a[0] == '+' and a[1] == r and a[2][0] == 'c' else sub(a), sub(x[3])
                else:
                    y = x
                hit = hit or y != x
                if any(r in leaves(v) for v in exprs(y)) and done is None:
                    done = False                                            # the address itself is needed too
                new.append(y)
                if r in defs_of(x):
                    over, done = True, done is None and x[0] != 'call'
            if done:
                b.ops[i - 1:] = new
                i -= 1
            elif hit:
                b.ops[i:] = new
    return blocks


def blocks_of(f, game):
    """{key: Block}: keys are (index, 0), and (index, 1) for what is only done under a condition."""
    code, tables = ops_of(f, game)
    n = f.size // 4
    leaders = {0} | {t for _, ts in tables.values() for t in ts}
    for i, (cond, ops) in code.items():
        if ops and ops[-1][0] in ('jump', 'ret'):
            leaders.add(i + 1)
            e = ops[-1]
            if e[0] == 'jump' and e[1][0] == 'c' and 0 <= (e[1][1] - f.addr) // 4 < n:
                leaders.add((e[1][1] - f.addr) // 4)
    gather(code, leaders)
    order, segments = sorted(code), []
    for i in order:                                                         # stretches under the same condition
        cond, ops = code[i]
        new = i in leaders or i - 1 not in code or not segments or segments[-1][1] != cond or segments[-1][3]
        if new:
            segments.append([i, cond, [], False])
        s = segments[-1]
        s[2].append(i)
        s[3] = cond != 'al' and any(o[0] in ('fl', 'call') for o in ops)     # after that the same condition means something else
    blocks = {}
    beyond = ('end', 0)

    def after(i):
        return (i + 1, 0) if i + 1 in code else beyond
    for i, cond, ins, _ in segments:
        body = Block((i, 0) if cond == 'al' else (i, 1))
        nxt = after(ins[-1])
        body.term = ('go', nxt)
        for j in ins:
            for o in split_fl(code[j][1]):
                if o[0] == 'jump':
                    e = o[1]
                    t = (e[1] - f.addr) // 4 if e[0] == 'c' else None
                    if j in tables:
                        r, ts = tables[j]
                        body.term = ('switch', r, [(t, 0) for t in ts], None)
                    elif t is not None and 0 <= t < n and not (t == 0 and n < 2):
                        body.term = ('go', (t, 0))
                    else:
                        body.ops.append(('call', e))
                        body.term = ('ret',)
                elif o[0] == 'ret':
                    body.term = ('ret',)
                else:
                    body.ops.append(o)
        if cond == 'al':
            blocks[body.key] = body
            continue
        test = Block((i, 0))
        blocks[test.key] = test
        if body.term[0] == 'switch':
            test.ops, test.term = body.ops, ('switch', body.term[1], body.term[2], nxt)
            continue
        if not body.ops and body.term[0] == 'go':
            test.term = ('if', cond, body.term[1], nxt)
            continue
        test.term = ('if', cond, body.key, nxt)
        blocks[body.key] = body
    if any(beyond in b.next() for b in blocks.values()):
        b = blocks[beyond] = Block(beyond)
        last = code.get(n - 1)
        if last and not (last[1] and last[1][-1][0] == 'call'):             # the linker left out a jump to the next function
            b.ops = [('call', c(f.addr + f.size))]
        b.term = ('ret',)
    return by_stack(blocks)


def preds(blocks):
    for b in blocks.values():
        b.preds = []
    for b in blocks.values():
        for t in b.next():
            blocks[t].preds.append(b)


def reach(blocks, entry=(0, 0)):
    """The blocks that can still be reached, in reverse postorder."""
    seen, out = set(), []

    def visit(k):
        stack = [(k, iter(blocks[k].next()[::-1]))]
        seen.add(k)
        while stack:
            key, it = stack[-1]
            t = next(it, None)
            if t is None:
                out.append(key)
                stack.pop()
            elif t not in seen:
                seen.add(t)
                stack.append((t, iter(blocks[t].next()[::-1])))
    visit(entry)
    for k in list(blocks):
        if k not in seen:
            del blocks[k]
    preds(blocks)
    return out[::-1]


def changes_flags(b):
    return any(o[0] in ('fl', 'call') for o in b.ops)


def thread(blocks):
    """Tests whose result is known from where they are reached from: conditional instructions in a row."""
    EVERY = 0xFFFF
    for _ in range(12):
        order, changed = reach(blocks), False
        at = {k: 0 for k in order}
        at[order[0]] = EVERY

        def edge(b, t):
            s = EVERY if changes_flags(b) else at[b.key]
            if b.term[0] == 'if' and b.term[2] != b.term[3]:
                s &= HOLDS[b.term[1]] if t == b.term[2] else EVERY & ~HOLDS[b.term[1]]
            return s
        todo = list(order)
        while todo:
            b = blocks[todo.pop(0)]
            for t in b.next():
                s = at[t] | edge(b, t)
                if s != at[t]:
                    at[t] = s
                    if t not in todo:
                        todo.append(t)
        for k in order:
            b = blocks[k]
            for t in b.next():
                x = blocks[t]
                if x.term[0] != 'if' or x.ops or x is b:
                    continue
                s = edge(b, t)
                yes = HOLDS[x.term[1]]
                go = x.term[2] if s and not s & ~yes else x.term[3] if s and not s & yes else None
                if go and go != t:
                    b.retarget(t, go)
                    changed = True
            if b.term[0] == 'if' and b.term[2] == b.term[3]:
                b.term = ('go', b.term[2])
                changed = True
        for k in order:                                                     # what only hands on
            b = blocks[k]
            if not b.ops and b.term[0] == 'go' and b.term[1] != k and k != order[0]:
                for p in blocks.values():
                    if k in p.next():
                        p.retarget(k, b.term[1])
                        changed = True
        if not changed:
            break
    return reach(blocks)


def join(blocks):
    """Blocks that always follow each other become one."""
    order = reach(blocks)
    for k in order:
        b = blocks.get(k)
        while b and b.term[0] == 'go' and b.term[1] != k and len(blocks[b.term[1]].preds) == 1 and b.term[1] != order[0]:
            x = blocks.pop(b.term[1])
            b.ops += x.ops
            b.term = x.term
            for t in x.next():
                blocks[t].preds = [b if p is x else p for p in blocks[t].preds]
    return reach(blocks)


def kinds(blocks, order):
    """What the last comparison was at the start of each block. A block that can't tell is made once for each way to it."""
    most = max(400, len(blocks) + 300)
    for _ in range(200):
        at, todo = {order[0]: frozenset()}, [order[0]]
        while todo:
            b = blocks[todo.pop(0)]
            s = at[b.key]
            for o in b.ops:
                s = frozenset([o[1]]) if o[0] == 'fl' else frozenset() if o[0] == 'call' else s
            for t in b.next():
                if t not in at or not s <= at[t]:
                    at[t] = at.get(t, frozenset()) | s
                    if t not in todo:
                        todo.append(t)
        for k in order:
            blocks[k].flags = at.get(k, frozenset())
        mixed = next((b for b in (blocks[k] for k in order) if len(b.flags) > 1 and len(b.preds) > 1 and reads_flags(blocks, b)), None)
        if not mixed:
            return order
        if len(mixed.ops) > 40 or len(blocks) > most:
            raise Hard('a condition of several comparisons')
        for i, p in enumerate(list(dict.fromkeys(mixed.preds))[1:]):
            x = Block((*mixed.key, p.key, i))
            x.ops, x.term = list(mixed.ops), mixed.term
            blocks[x.key] = x
            p.retarget(mixed.key, x.key)
        order = reach(blocks)
    raise Hard('a condition of several comparisons')


def reads_flags(blocks, b, seen=()):
    for o in b.ops:
        if o[0] in ('fl', 'call'):
            return False
        if any(e == ('cy',) for x in exprs(o) for e in leaves(x, ('cy',))):
            return True
    return b.term[0] == 'if' or b.key not in seen and any(reads_flags(blocks, blocks[t], (*seen, b.key)) for t in b.next() if len(seen) < 6)


def exprs(o):
    k = o[0]
    return [e for _, e in o[1]] if k == 'set' else [o[2], o[3]] if k == 'st' else [o[1], *(o[2] if len(o) > 2 and isinstance(o[2], list) else [])] if k == 'call' else o[2] if k == 'raw' else []


HANDED_ON = set()                                                           # (function, register): what a function only hands on to one of any number of arguments
KEEPS = {}                                                                  # function: which of ALL it never touches, as bits


def clobbered(t):
    m = KEEPS.get(t[1] & ~1, 0) if t[0] == 'c' else 0
    return [r for r in CLOBBER if not (m >> BIT[r].bit_length() - 1 & 1 if r in BIT else r[0] == 'D' and m >> 4 + 2 * r[1] & 3 == 3)] if m else CLOBBER


def defs_of(o):
    return [r for r, _ in o[1]] if o[0] == 'set' else clobbered(o[1]) if o[0] == 'call' else o[3] if o[0] == 'raw' else []


def aliases(o):
    """What an operation makes useless by changing something that shares its bits."""
    if o[0] not in ('set', 'raw'):
        return []
    ds = defs_of(o)
    return [q for r in ds for q in alias(r) if q not in ds]


def alias(r):
    """The other registers that a register shares its bits with."""
    if r[0] == 'D':
        return [('s', r[1] * 2), ('s', r[1] * 2 + 1)]
    return [('D', r[1] // 2)] if r[0] == 's' and r[1] < 32 else []


# ---------------------------------------------------------------- arguments and results, over the whole program

def mask_of(es):
    m = 0
    for e in es:
        for r in leaves(e):
            m |= BIT.get(r, 0) or (BIT.get(('s', r[1] * 2), 0) | BIT.get(('s', r[1] * 2 + 1), 0) if r[0] == 'D' else 0)
    return m


ALLBITS = (1 << len(ALL)) - 1
RESULT = BIT[('r', 0)] | BIT[('r', 1)] | sum(BIT[('s', i)] for i in range(4))


def summary(f, game):
    """What the program-wide analysis needs of a function: (blocks: [(events, next)], stack words read, registers left set on purpose)."""
    blocks = blocks_of(f, game)
    order = thread(blocks)
    at = {k: i for i, k in enumerate(order)}
    sp, stack, depth = {order[0]: 0}, 0, 0
    for k in order:
        d = sp.get(k, 0)
        for o in blocks[k].ops:
            for e in exprs(o):
                for a in (x for x in walk(e) if x[0] == 'ld'):
                    p = a[2]
                    off = d + (p[2][1] ^ 1 << 31) - (1 << 31) if p[0] == '+' and p[1] == SP and p[2][0] == 'c' else d if p == SP else -1
                    if off >= 0:
                        stack = max(stack, off // 4 + 1)
                for a in (x for x in walk(e) if x[0] == '+' and x[1] == SP and x[2][0] == 'c'):
                    off = d + (a[2][1] ^ 1 << 31) - (1 << 31)
                    if 0 <= off < 0x100:
                        stack = max(stack, off // 4 + 1)
            if o[0] == 'sp':
                d += o[1]
        for t in blocks[k].next():
            sp.setdefault(t, d)
    # Arguments that are put on the stack first count if something reads them from there (or gets their address).
    home, stored, seen, taken, asis, changed = {}, collections.Counter(), set(), set(), set(), set()
    for k in order:
        d = sp.get(k, 0)
        for i, o in enumerate(blocks[k].ops):
            def spot(a):
                off = 0 if a == SP else a[2][1] if a[0] == '+' and a[1] == SP and a[2][0] == 'c' else None
                return None if off is None else d + (off ^ 1 << 31) - (1 << 31)
            if o[0] == 'st' and (s := spot(o[2])) is not None:
                stored[s] += 1
                if k == order[0] and o[3][0] == 'r' and o[3][1] < 4 and i < 16:
                    home[s] = o[3][1]
                    asis |= {o[3][1]} - changed
                if o[3] != SP and o[3][0] != 'r':
                    seen |= {s for x in walk(o[3]) if (s := spot(x)) is not None}
            else:
                for e in exprs(o):
                    inner = {x[2] for x in walk(e) if x[0] == 'ld'}
                    for x in walk(e):
                        if (s := spot(x[2] if x[0] == 'ld' else x)) is not None:
                            seen.add(s)
                            if x[0] != 'ld' and x not in inner:
                                taken.add(s)
            if k == order[0]:
                changed |= {15} if o[0] == 'call' else {r[1] for r in defs_of(o) if r[0] == 'r'}
            if o[0] == 'sp':
                d += (o[1] ^ 1 << 31) - (1 << 31) if o[1] > M32 >> 1 else o[1]
    pushed = set(home.values())
    home = {s: r for s, r in home.items() if stored[s] == 1 and s in seen}
    maybe = sum({BIT['r', r] for s, r in home.items() if s in taken and r in asis and all(q in asis for q in range(r, 4))})      # its address is used: an argument, or room for something of its own
    home = {s: r for s, r in home.items() if not maybe & BIT['r', r]}
    fresh, used = set(), 0                                                  # what is set before anything reads it was no argument
    for o in blocks[order[0]].ops:
        if o[0] == 'call':
            break
        if not (o[0] == 'st' and o[3][0] == 'r' and SP in leaves(o[2])):
            used |= mask_of(exprs(o))
        fresh |= {r[1] for r in defs_of(o) if r[0] == 'r' and r[1] < 4 and not used & BIT[r]}
    for s, r in sorted(home.items(), key=lambda x: x[1]):
        if any(q in fresh and q not in pushed for q in range(r)):    # then this one only makes room on the stack
            del home[s]
    if any(q in fresh and q not in pushed for q in range(4) if maybe >> q):
        maybe = 0
    word = game.word(f.addr) if hasattr(game, 'word') else int.from_bytes(game.bytes(f.addr, 4), 'little')
    several = None
    if word == 0xE92D000F and (first := [s for s in taken if -16 < s <= 0]):  # push {r0, r1, r2, r3} on its own: any number of arguments
        several = min(first) // 4 + 4
    out = []
    for k in order:
        b, ev = blocks[k], []
        for o in b.ops:
            if o[0] == 'call':
                t = o[1]
                m = mask_of([t])
                if t[0] != 'c':
                    m |= 1
                if m:
                    ev.append(('u', m))
                ev.append(('c', t[1] if t[0] == 'c' else 0))
                continue
            m = mask_of(exprs(o))
            if m and not (o[0] == 'st' and o[2][0] in ('r', '+') and SP in leaves(o[2]) and o[3][0] == 'r' and k == order[0] and o[3][1] < 4 and o[3][1] not in home.values() and all(x[0] == 'u' for x in ev)):
                ev.append(('u', m))
            d = mask_of([r for r in defs_of(o)])
            if d:
                ev.append(('d', d))
                if o[0] == 'set' and (d := mask_of([r for r, e in o[1] if e == SP or e[0] == '+' and e[1] == SP])):
                    ev.append(('u', d))                                     # an address on the stack is never a result
        if b.term[0] == 'switch':
            ev.append(('u', mask_of([b.term[1]])))
        squeezed = []
        for x in ev:
            if squeezed and squeezed[-1][0] == x[0] == 'u':
                squeezed[-1] = ('u', squeezed[-1][1] | x[1])
            else:
                squeezed.append(x)
        out.append((squeezed, [at[t] for t in b.next()], b.term[0] == 'ret'))
    return out, stack, left_on_purpose(out), evidence(out), several, maybe


SAME = set()                                                                # functions that return their first argument


def returns_first(f, game, same):
    """Whether every way out of a function returns its first argument, given others that do."""
    blocks = blocks_of(f, game)
    order = thread(blocks)
    ins, todo, end = {order[0]: {('r', 0): 0}}, [order[0]], False
    while todo:
        k = todo.pop()
        b, s = blocks[k], dict(ins[k])
        for o in b.ops:
            if o[0] == 'set':
                new = {}
                for r, e in o[1]:
                    p, off = (e[1], e[2][1] if e[0] == '+' else -e[2][1]) if e[0] in ('+', '-') and e[2][0] == 'c' else (e, 0)
                    new[r] = s[p] + off & M32 if p in s else None
                for r, v in new.items():
                    if v is None:
                        s.pop(r, None)
                    else:
                        s[r] = v
            elif o[0] == 'raw':
                for r in o[3]:
                    s.pop(r, None)
            elif o[0] == 'call':
                kept = s.get(('r', 0)) if o[1][0] == 'c' and o[1][1] & ~1 in same else None
                for r in clobbered(o[1]):
                    s.pop(r, None)
                if kept is not None:
                    s[('r', 0)] = kept
        if b.term[0] == 'ret':
            if s.get(('r', 0)) != 0:
                return False
            end = True
        for t in b.next():
            old = ins.get(t)
            new = s if old is None else {r: v for r, v in old.items() if s.get(r) == v}
            if new != old:
                ins[t] = dict(new)
                todo.append(t)
    return end


def evidence(blocks):
    """(call sites: [(target, registers set for it, registers handed on from the caller)], registers that hold something of
    the function's own at its end, ones that hold what a call left there, and which calls those are)."""
    ins, todo = [None] * len(blocks), [0]
    ins[0] = 0, ALLBITS, 0, frozenset()                                     # set here, given, left by a call, by which calls
    sites, own, left, last, bare = [], 0, 0, set(), 0
    while todo:
        i = todo.pop()
        s, g, k, z = ins[i]
        ev, nxt, ret = blocks[i]
        for what, m in ev:
            if what == 'd':
                s, g, k = s | m, g & ~m, k & ~m
            elif what == 'c':
                q = KEEPS.get(m & ~1, 0)
                s, g, k, z = s & q, g & q, k & q | ALLBITS & ~q, frozenset([m & ~1])
        for t in nxt:
            old = ins[t]
            new = (s, g, k, z) if old is None else (s | old[0], g | old[1], k | old[2], z | old[3])
            if new != old:
                ins[t] = new
                todo.append(t)
    for i, (ev, nxt, ret) in enumerate(blocks):
        if ins[i] is None:
            continue
        s, g, k, z = ins[i]
        for what, m in ev:
            if what == 'd':
                s, g, k = s | m, g & ~m, k & ~m
            elif what == 'c':
                if m:
                    sites.append((m & ~1, s, g, k, sorted(z)))
                q = KEEPS.get(m & ~1, 0)
                s, g, k, z = s & q, g & q, k & q | ALLBITS & ~q, frozenset([m & ~1])
        if ret:
            own, left, last, bare = own | s | g & 1, left | k, last | z, bare | g
    purposeful = left_on_purpose(blocks, 2)                                 # r1 is usually only a scratch register
    floats = ALLBITS & ~15 & bare & ~live_in(blocks)                        # nor is a float register that isn't set on every way
    return sites, own & ~2 & ~floats | purposeful, left & ~floats, sorted(last)


def left_on_purpose(blocks, only=0):
    """The result registers that every way out leaves set, at least one of them with a value that nothing has read."""
    GIVEN, NEW, READ, CALL = 1, 2, 4, 8
    out = 0
    for bit, no in ((2, GIVEN | READ | CALL),) if only else ((1, GIVEN), (BIT[('s', 0)], GIVEN | READ | CALL)):
        ins, end, todo = [0] * len(blocks), 0, [0]
        ins[0] = GIVEN
        while todo:
            i = todo.pop()
            s = ins[i]
            ev, nxt, ret = blocks[i]
            for k, m in ev:
                if k == 'c':
                    s = s if KEEPS.get(m & ~1, 0) & bit else CALL
                elif m & bit:
                    s = NEW if k == 'd' else s & ~NEW | READ if s & NEW else s
            if ret:
                end |= s
            for t in nxt:
                if s & ~ins[t]:
                    ins[t] |= s
                    todo.append(t)
        if end & NEW and not end & no:
            out |= bit
    return out & 1 or out


def walk(e):
    yield e
    for x in e[1:]:
        if isinstance(x, tuple):
            yield from walk(x)


def solve_program(summaries, given):
    """{address: [argument registers as bits, stack words, result registers as bits]}, from every function's summary.

    given holds what is known already and doesn't change."""
    sig = {a: list(given[a]) if a in given else [0, s[1], 0] for a, s in summaries.items()}
    # What callers don't set isn't an argument, whatever the function reads.
    count, votes = collections.Counter(), collections.defaultdict(lambda: [0] * len(ALL))
    mine_, handed = collections.defaultdict(lambda: [0] * len(ALL)), collections.defaultdict(list)
    for a, s in summaries.items():
        for t, mine, given_, left, last in s[3][0]:
            count[t] += 1
            handed[t].append((a, given_ & ~mine))
            for i in range(4, len(ALL)):
                mine_[t][i] += mine >> i & 1 or i == 4 and any(z in summaries and summaries[z][2] >> 4 & 1 for z in last)
            for i in range(4):
                if (mine | given_) >> i & 1 or i == 0 and left & 1:
                    votes[t][i] += 1
    allowed = {a: ALLBITS if not count[a] else sum(1 << i for i in range(len(ALL)) if votes[a][i] * 2 >= count[a]) for a in summaries}
    # A float is handed on from the function's own arguments only if that has it itself.
    direct = {a: live_in(s[0]) for a, s in summaries.items()}
    for i in range(4, len(ALL)):
        has = {a for a in summaries if direct[a] >> i & 1 or count[a] and mine_[a][i] * 2 >= count[a]}
        while True:
            now = set()
            for a in has:
                if not count[a]:
                    now.add(a)
                elif (mine_[a][i] + sum(1 for b, g in handed[a] if g >> i & 1 and b in has)) * 2 >= count[a]:
                    now.add(a)
            for a in summaries:                                             # what only hands it on to one that has it
                if a not in now and not count[a] and any(g >> i & 1 and t in now and mine_[t][i] for t, _, g, _, _ in summaries[a][3][0]):
                    now.add(a)
            if now == has:
                break
            if len(now) >= len(has) and now >= has and getattr(solve_program, 'turns', 0) > 20:
                break
            solve_program.turns = getattr(solve_program, 'turns', 0) + 1
            has = now
        solve_program.turns = 0
        for a in summaries:
            allowed[a] = allowed[a] & ~(1 << i) | (a in has) << i
    callers = collections.defaultdict(set)
    for a, (bs, *_) in summaries.items():
        for ev, _, _ in bs:
            for k, t in ev:
                if k == 'c' and t:
                    callers[t & ~1].add(a)
    for turn in range(2):
        if turn:                                                            # nobody uses it, but it was set on purpose
            for a, s in summaries.items():
                if a not in given and not sig[a][2]:
                    sig[a][2] = s[2] & 1 or s[2]
        uses = settle_program(summaries, given, sig, callers, allowed)
    # What is only pushed is an argument if all before it are, and if most callers set it themselves.
    sets = collections.defaultdict(lambda: [0] * 4)
    for a, s in summaries.items():
        for t, mine, *_ in s[3][0]:
            for i in range(4):
                sets[t][i] += mine >> i & 1
    more = {}
    for a, s in summaries.items():
        if s[5] and a not in given and not s[4]:
            low = (s[5] & -s[5]).bit_length() - 1
            if sig[a][0] & (1 << low) - 1 == (1 << low) - 1 and all(sets[a][i] * 2 >= count[a] for i in range(low, 4) if s[5] >> i & 1):
                more[a] = s[5]
    if more:
        for a, m in more.items():
            sig[a][0] |= m
        uses = settle_program(summaries, given, sig, callers, allowed)
    print(len(more), 'functions keep an argument on the stack,', sum(1 for s in summaries.values() if s[5]) - len(more), 'only make room there')
    for a, s in sig.items():
        if a in given:
            continue
        words = (s[0] & 15).bit_length()
        floats = s[0] >> 4
        s[0] = (1 << (4 if s[1] else words)) - 1 | ((1 << floats.bit_length()) - 1) << 4
        fs = next((i for i in range(4) if not s[2] >> 4 + i & 1), 4)
        votes_ = uses[a]
        s[2] = s[2] & 3 if s[2] & 1 and not (fs and votes_[4] > votes_[0]) else ((1 << fs) - 1) << 4
        if summaries[a][4]:                                                 # the first of any number of arguments
            s[0] = (1 << summaries[a][4]) - 1
            s[1] = 0
            s.append(summaries[a][4])
    return sig


def solve_keeps(summaries):
    """KEEPS, from the same summaries: what neither a function nor anything it calls ever changes."""
    own, calls = {}, {}
    for a, s in summaries.items():
        m, to = 0, set()
        for ev, _, _ in s[0]:
            for k, x in ev:
                if k == 'd':
                    m |= x
                elif k == 'c':
                    if x:
                        to.add(x & ~1)
                    else:
                        m = ALLBITS
        own[a], calls[a] = m, to
    todo, by = collections.deque(own), collections.defaultdict(set)
    for a, to in calls.items():
        for t in to:
            by[t].add(a)
        if any(t not in own for t in to):
            own[a] = ALLBITS
    while todo:
        t = todo.popleft()
        for a in by[t]:
            if own[t] & ~own[a]:
                own[a] |= own[t]
                todo.append(a)
    return {a: ALLBITS & ~m for a, m in own.items() if m != ALLBITS}


def live_in(blocks):
    """The registers that a function reads itself before it sets them or calls anything."""
    ins, changed = [0] * len(blocks), True
    while changed:
        changed = False
        for i in range(len(blocks) - 1, -1, -1):
            ev, nxt, _ = blocks[i]
            live = 0
            for t in nxt:
                live |= ins[t]
            for kind, m in reversed(ev):
                live = live | m if kind == 'u' else live & ~m if kind == 'd' else live & KEEPS.get(m & ~1, 0)
            if live != ins[i]:
                ins[i], changed = live, True
    return ins[0]


def settle_program(summaries, given, sig, callers, allowed):
    def produces(t, seen=()):
        _, own, left, last = summaries[t][3]
        for z in last if len(seen) < 6 else ():
            if z in summaries and z not in seen and left & ~own:
                own |= left & produces(z, (*seen, t))
        if 0 in last:                                                       # a call through a pointer
            own |= left & (1 | BIT[('s', 0)])
        return own
    todo, queued = collections.deque(sorted(summaries)), set(summaries)
    count, uses = collections.Counter(), {}
    while todo:
        a = todo.popleft()
        queued.discard(a)
        count[a] += 1
        if count[a] > 60:
            continue
        bs = summaries[a][0]
        ins, result = [0] * len(bs), sig[a][2]
        changed, used = True, {}
        while changed:
            changed = False
            for i in range(len(bs) - 1, -1, -1):
                ev, nxt, ret = bs[i]
                live = result if ret else 0
                for t in nxt:
                    live |= ins[t]
                for kind, m in reversed(ev):
                    if kind == 'u':
                        live |= m
                    elif kind == 'd':
                        live &= ~m
                    else:
                        q = KEEPS.get(m & ~1, 0)
                        if m and live & RESULT & ~q:
                            used[m & ~1] = used.get(m & ~1, 0) | live & RESULT & ~q
                        live = live & q | (sig[m & ~1][0] if m and m & ~1 in sig else 0)
                if live != ins[i]:
                    ins[i], changed = live, True
        uses[a] = used
        for t, m in used.items():
            if t in sig and t not in given and m & ~sig[t][2] and (m := m & produces(t)) & ~sig[t][2]:
                sig[t][2] |= m
                if t not in queued:
                    queued.add(t)
                    todo.append(t)
        if a not in given and ins[0] & allowed[a] & ~sig[a][0]:
            sig[a][0] |= ins[0] & allowed[a]
            for t in callers[a]:
                if t in summaries and t not in queued:
                    queued.add(t)
                    todo.append(t)
    votes = collections.defaultdict(collections.Counter)
    for used in uses.values():
        for t, m in used.items():
            for i in range(len(ALL)):
                votes[t][i] += m >> i & 1
    return votes


# ---------------------------------------------------------------- one function

class Flow:
    """A function as blocks whose operations work on named values ('w', n)."""

    apart = False                       # whether saved arguments are no part of what lies below them
    ends = {}                           # how big some objects on the stack are, if somebody knows: {where they begin: where they end}

    def __init__(self, f, game, sigs, whole=False):
        self.f, self.game, self.sigs, self.whole = f, game, sigs, whole
        self.sig = sigs.get(f.addr, [1, 0, 0])
        self.blocks = blocks_of(f, game)
        thread(self.blocks)
        self.order = kinds(self.blocks, join(self.blocks))
        self.unneeded()
        self.stack()
        self.carries()
        self.calls()
        self.clean()
        self.name()

    def each(self):
        for k in self.order:
            yield self.blocks[k]

    def map(self, sub):
        """Replaces leaves everywhere."""
        for b in self.each():
            b.ops = [mapped(o, lambda e: rebuild(e, sub)) for o in b.ops]
            if b.term[0] == 'switch':
                b.term = ('switch', rebuild(b.term[1], sub), *b.term[2:])

    # ---- the stack

    def unneeded(self):
        """Leaves out the addresses on the stack that nothing needs any more, now that what they lead to is read directly."""
        def is_spot(e):
            return e == SP or e[0] == '+' and e[1] == SP and e[2][0] == 'c'
        regs = {o[1][0][0] for b in self.each() for o in b.ops if o[0] == 'set' and len(o[1]) == 1 and o[1][0][0][0] == 'r' and is_spot(o[1][0][1])}
        if not regs:
            return

        def back(b, live, drop=False):
            out = []
            if b.term[0] == 'switch':
                live = live | {r for r in leaves(b.term[1]) if r in regs}
            elif b.term[0] == 'ret':
                live = live | {r for r in regs if self.sig[2] & BIT.get(r, 0)}
            for o in reversed(b.ops):
                if drop and o[0] == 'set' and len(o[1]) == 1 and o[1][0][0] in regs and o[1][0][0] not in live and is_spot(o[1][0][1]):
                    continue
                out.append(o)
                live = live - {r for r in defs_of(o)}
                live |= {r for e in exprs(o) for r in leaves(e) if r in regs}
                if o[0] == 'call':
                    s = self.sigs.get(o[1][1] & ~1) if o[1][0] == 'c' else None
                    helper = o[1][0] == 'c' and self.game.helpers.get(o[1][1] & ~1)
                    live |= {r for r in regs if r[1] < 4 and (s is None or helper or s[0] & BIT[r])}
            if drop:
                b.ops = out[::-1]
            return live
        into = {b.key: set() for b in self.each()}
        while True:
            n = sum(map(len, into.values()))
            for k in reversed(self.order):
                into[k] |= back(self.blocks[k], {r for t in self.blocks[k].next() for r in into[t]})
            if n == sum(map(len, into.values())):
                break
        for b in self.each():
            back(b, {r for t in b.next() for r in into[t]}, True)

    def stack(self):
        self.blocks[self.order[0]].sp = 0
        for k in self.order:
            b = self.blocks[k]
            d = b.sp or 0
            new = []
            for o in b.ops:
                if o[0] == 'sp':
                    d += (o[1] ^ 1 << 31) - (1 << 31) if o[1] > M32 >> 1 else o[1]
                    continue
                here = d
                if o[0] == 'call':
                    new.append(('call', o[1] if o[1][0] == 'c' else rebuild(o[1], lambda e: ('sp', here) if e == SP else e), here))
                else:
                    new.append(mapped(o, lambda e: rebuild(e, lambda x: ('sp', here) if x == SP else x)))
            b.ops = new
            for t in b.next():
                if self.blocks[t].sp is None:
                    self.blocks[t].sp = d
                elif self.blocks[t].sp != d:
                    raise Hard('the stack pointer differs')
        direct, taken, narrow = {}, set(), set()

        def look(e, inside=False):
            if e[0] == 'ld' and e[2][0] == 'sp':
                use(e[2][1], e[1])
                return
            if e[0] == 'sp':
                taken.add(e[1])
            for x in e[1:]:
                if isinstance(x, tuple):
                    look(x)

        def use(off, size):
            direct.setdefault(off, set()).add(size)
            if size not in ('w', 'f') or off & 3:
                narrow.add(off & ~3)
                if size == 'd':
                    narrow.add((off & ~3) + 4)
        pushed, kept = set(), set()
        for b in self.each():
            for i, o in enumerate(b.ops):
                if o[0] == 'st' and o[2][0] == 'sp':
                    use(o[2][1], o[1])
                    look(o[3])
                    if o[2][1] < 0 and (o[3][0] == 'r' and o[3][1] >= 4 or o[3][0] == 's' and o[3][1] >= 16) and self.untouched(b, i, o[3]):
                        pushed.add(o[2][1])
                    elif b.key == self.order[0] and o[2][1] < 0 and o[3] in (('r', 0), ('r', 1), ('r', 2), ('r', 3)) and self.untouched(b, i, o[3]):
                        kept.add(o[2][1])                                       # an argument, for later
                else:
                    for e in exprs(o) if o[0] != 'call' else [o[1]]:
                        look(e)
        saved = 0
        while saved - 4 in pushed or saved == 0 and -4 not in pushed and -8 in pushed:
            saved -= 4
        kept -= taken | narrow
        while self.apart and saved < 0 and saved - 4 in pushed | kept:
            saved -= 4
        inside = sorted(t for t in taken if t < 0)
        above = [t for t in taken if t >= 0]
        self.regions = []                                                   # (from, to): what is memory, because its address goes somewhere
        if inside:
            top = max(saved, max(inside) + 4) if saved > max(inside) else 0
            if saved > max(inside):                                         # where registers are kept is nobody's memory
                narrow = {n for n in narrow if n < saved or n >= 0}
            inside = [t for t in inside if not any(a < t < e for a, e in self.ends.items())]
            marks = [inside[0]] if self.whole else inside
            self.regions = [(a, b) for a, b in zip(marks, marks[1:] + [top])]
        for off in sorted(narrow):
            if off < 0 and not any(a <= off < b for a, b in self.regions):
                self.regions.append((off, off + 4))
        self.regions.sort()
        merged = []
        for a, b in self.regions:                                           # doubles and what lies side by side
            if merged and (a < merged[-1][1] or a - 4 in narrow and a in narrow):
                merged[-1] = merged[-1][0], max(b, merged[-1][1])
            else:
                merged.append((a, b))
        self.regions, merged = [], merged
        for a, b in merged:                                                 # what comes after an object are values that found no register
            e = self.ends.get(a, b)
            if e < b and not any(e <= t < b for t in taken):
                self.regions.append((a, e))
                for off in sorted(narrow):
                    if e <= off < b:
                        if self.regions[-1][1] == off and off - 4 in narrow:
                            self.regions[-1] = self.regions[-1][0], off + 4
                        else:
                            self.regions.append((off, off + 4))
            else:
                self.regions.append((a, b))
        self.given = max(self.sig[1], *(t // 4 + 1 for t in above), *(o // 4 + 1 for o in direct if o >= 0), 0)
        if above or any(o >= 0 for o in narrow):
            self.regions.append((0, self.given * 4))

        def place(off):
            for a, b in self.regions:
                if a <= off < b:
                    return plus(('buf', a), off - a)
            return None
        self.place = place

        def value(e):
            if e[0] == 'ld' and e[2][0] == 'sp':
                p = place(e[2][1])
                return ('ld', e[1], p) if p else ('k', e[2][1]) if e[1] == 'w' else ('flt', ('k', e[2][1]))
            if e[0] == 'sp':
                p = place(e[1])
                if not p:
                    raise Hard('an address on the stack')
                return p
            if e[0] in ('c', 'dc', 'k', 'buf'):
                return e
            return fold((e[0], *(value(x) if isinstance(x, tuple) else x for x in e[1:])))
        for b in self.each():
            new = []
            for o in b.ops:
                if o[0] == 'st' and o[2][0] == 'sp' and not place(o[2][1]):
                    new.append(('set', [(('k', o[2][1]), value(o[3]) if o[1] == 'w' else fold(('bits', value(o[3]))))]))
                elif o[0] == 'call':
                    new.append(('call', value(o[1]), o[2]))
                else:
                    new.append(mapped(o, value))
            b.ops = new

    def untouched(self, b, i, r):
        """Whether a register still holds what the caller had in it: nothing on the way here sets it."""
        def sets(o):
            return o[0] == 'set' and any(x == r for x, _ in o[1])
        if any(sets(o) for o in b.ops[:i]):
            return False
        seen, todo = {b.key}, [k for k in self.order if b.key in self.blocks[k].next()]
        while todo:
            k = todo.pop()
            if k in seen:
                if k == b.key:
                    return False
                continue
            seen.add(k)
            if any(sets(o) for o in self.blocks[k].ops):
                return False
            todo += [x for x in self.order if k in self.blocks[x].next()]
        return True

    def carries(self):
        """The carry flag as a value: the last comparison's."""
        # Most of the time nothing reads it.
        need, changed = {k: False for k in self.order}, True
        while changed:
            changed = False
            for b in reversed(list(self.each())):
                live = b.term[0] == 'if' and b.term[1] in ('cs', 'cc', 'hi', 'ls') or any(need[t] for t in b.next())
                for i in range(len(b.ops) - 1, -1, -1):
                    o = b.ops[i]
                    if o[0] == 'fl':
                        before, live = live, False
                        p = b.ops[i - 1] if i else None
                        if not before and p and p[0] == 'set' and any(r == FB and e == ('cy',) for r, e in p[1]):
                            b.ops[i - 1] = ('set', [(r, c(0) if e == ('cy',) else e) for r, e in p[1]])
                    elif o[0] == 'call':
                        live = False
                    elif any(x == ('cy',) for e in exprs(o) for x in walk(e)):
                        live = True
                if live != need[b.key]:
                    need[b.key] = changed = True
        for b in self.each():
            kind, new = next(iter(b.flags), None), []
            for o in b.ops:
                if o[0] == 'fl':
                    kind = o[1]
                    continue
                now = kind
                new.append(mapped(o, lambda e: rebuild(e, lambda x: (('cond', 'cs', now, FA, FB) if now and now != 'f' else c(0)) if x == ('cy',) else x)) if o[0] != 'call' else o)
                if o[0] == 'call':
                    kind = None
            b.ops = new
            if b.term[0] == 'if':
                if kind is None:
                    raise Hard('a condition without a comparison')
                a, z = (HA, HB) if kind == 'f' else (FA, FB)
                b.cond = ('cond', b.term[1], kind, a, z)

    # ---- calls

    def calls(self):
        """Gives every call its arguments and results."""
        have = self.reaching()
        used = collections.Counter()                                        # how often a definition is read by anything but calls
        for b in self.each():
            cur = dict(have[b.key])
            for i, o in enumerate(b.ops):
                for e in exprs(o) if o[0] != 'call' else [o[1]]:
                    for r in leaves(e, ('r', 's', 'D', 'F', 'G', 'k')):
                        for d in cur.get(r, ()):
                            used[d] += 1
                for r in defs_of(o):
                    cur[r] = {(b.key, i, r)}
                for q in aliases(o):
                    cur[q] = {(b.key, i, 'gone')}
        ops = {(b.key, i): o for b in self.each() for i, o in enumerate(b.ops)}
        for b in self.each():
            cur, new = dict(have[b.key]), []
            for i, o in enumerate(b.ops):
                if o[0] == 'call':
                    new += self.call(o, cur, used, ops)
                else:
                    new.append(o)
                for r in defs_of(o):
                    cur[r] = {(b.key, i, r)}
                for q in aliases(o):
                    cur[q] = {(b.key, i, 'gone')}
            b.ops = new

    def call(self, o, cur, used, ops):
        t, sp, slots = o[1], o[2], None
        if t[0] != 'c':
            known = {next((e for r, e in ops[d[:2]][1] if r == d[2]), None) if d[0] != 'in' and ops[d[:2]][0] == 'set' else None for d in cur.get(t, ())}
            if len(known) == 1 and (known or [None]) and (v := known.pop()) and v[0] == 'c':
                t = v
        r = [('r', i) for i in range(4)]
        what = self.game.helpers.get(t[1] & ~1) if t[0] == 'c' else None
        rest = clobbered(t)
        kept = KEEPS.get(t[1] & ~1, 0) if t[0] == 'c' else 0

        def result(pairs):
            return [('set', pairs), ('junk', [x for x in rest if x not in dict(pairs)])]
        if what in ('idiv', 'idivmod'):
            return result([(r[0], ('/', r[0], r[1])), (r[1], ('%', r[0], r[1]))])
        if what in ('udiv', 'udivmod'):
            return result([(r[0], ('/u', r[0], r[1])), (r[1], ('%u', r[0], r[1]))])
        if what in ('ldivmod', 'uldivmod'):
            a, b, u = ('join', r[0], r[1]), ('join', r[2], r[3]), 'u' * (what[0] == 'u')
            q, m = ('div64' + u, a, b), ('mod64' + u, a, b)
            return result([(r[0], ('lo', q)), (r[1], ('hi', q)), (r[2], ('lo', m)), (r[3], ('hi', m))])
        if what in ('f2lz', 'f2ulz'):
            e = (what[:-1], ('flt', r[0]))
            return result([(r[0], ('lo', e)), (r[1], ('hi', e))])
        if what in ('l2f', 'ul2f'):
            return result([(r[0], ('bits', (what, ('join', r[0], r[1]))))])
        def real(q):
            for d in cur.get(q, ()):
                if d[0] != 'in':
                    x = ops[d[:2]]
                    if d[2] == 'gone' or x[0] == 'junk' or x[0] == 'call' and not (q in (r[0], ('s', 0)) and self.returns(x[1]) & BIT[q]):
                        return False
            return q in cur
        ours = lambda q: any(d[0] != 'in' for d in cur.get(q, ()))
        s = self.sigs.get(t[1] & ~1) if t[0] == 'c' else None
        if what in ('copy', 'set_eabi', 'set'):
            s = [7, 0, 0]
        elif what == 'clear':
            s = [3, 0, 0]
        if s:
            args = [x for x in ALL if s[0] & BIT[x]]
            stack, res = s[1], s[2]
            exact = self.asked_for(cur, ops, r[s[3] - 1], s[3]) if len(s) > 3 and s[3] <= 4 else None
            if exact is not None and all(q >= 4 or self.set_here(cur, ops, r[q]) for q in exact):
                args += [r[q] for q in exact if q < 4]
                slots = [q - 4 for q in exact if q >= 4]
            elif len(s) > 3:                                                # and any number of others
                n = s[3]
                while n < 4 and real(r[n]) and ours(r[n]) and not any(used[d] for d in cur[r[n]]):
                    args.append(r[n])
                    n += 1
                while n == 4 and stack < 12 and self.slot_set(cur, ops, used, sp + 4 * stack):
                    stack += 1
        else:                                                               # through a pointer: what was set for it
            n, far = 0, {d for x in leaves(t) for d in cur.get(x, ())}
            own = self.sig[0]
            while n < 4 and real(r[n]) and not cur[r[n]] & far and (n == 0 or ours(r[n]) or own & BIT[r[n]]):
                n += 1
            args, m = r[:n], 0
            while m < 16 and real(('s', m)) and ours(('s', m)) and not any(used[d] for d in cur[('s', m)]):
                m += 1
            args += [('s', i) for i in range(m)]
            stack, res = 0, RESULT
            while n == 4 and stack < 8 and self.slot_set(cur, ops, used, sp + 4 * stack):
                stack += 1
        res &= ~kept
        if not kept & 1 and t[0] == 'c' and t[1] & ~1 in SAME and args and args[0] == r[0]:  # what it returns is known without looking at it
            keep = ('F', 7)
            before, after, res = [('set', [(keep, r[0])])], [('set', [(r[0], keep)])], res & ~3
        else:
            before = after = []
        given = [x if x[0] == 'r' else x for x in args] + [('ld', 'w', p) if (p := self.place(sp + 4 * j)) else ('k', sp + 4 * j) for j in (range(stack) if slots is None else slots)]
        return before + [('call', t, given, res)] + after

    def asked_for(self, cur, ops, r, n):
        """The registers and places on the stack (from 4) that a format text in a register asks for, after n words; None: it isn't known."""
        most = None
        for d in cur.get(r, ()):
            x = ops[d[:2]] if d[0] != 'in' else None
            v = next((e for q, e in x[1] if q == d[2]), None) if x and x[0] == 'set' else None
            what = self.game.placeholders(v[1]) if v and v[0] == 'c' else None
            if what is None:
                return None
            at, out = n, []
            for k in what:
                if k != 'w':
                    at += at & 1
                    out += [at, at + 1]
                    at += 2
                else:
                    out.append(at)
                    at += 1
            if most is None or len(out) > len(most):
                most = out
        return most

    def set_here(self, cur, ops, q):
        """Whether a register holds a value of this function, or one that it was given."""
        for d in cur.get(q, ()):
            if d[0] == 'in':
                if not self.sig[0] & BIT.get(q, 0):
                    HANDED_ON.add((self.f.addr, q[1]))
            elif d[2] == 'gone' or ops[d[:2]][0] == 'junk' or ops[d[:2]][0] == 'call' and not (q == ('r', 0) and self.returns(ops[d[:2]][1]) & 1):
                return False
        return bool(cur.get(q))

    def returns(self, t):
        s = self.sigs.get(t[1] & ~1) if t[0] == 'c' else None
        return s[2] if s else 1

    def slot_set(self, cur, ops, used, off):
        if self.place(off):
            return False
        ds = cur.get(('k', off), ())
        return bool(ds) and all(d[0] != 'in' and not used[d] for d in ds)

    # ---- data flow

    def reaching(self):
        """{block: {register: definitions that reach its start}}; a definition is (block, operation, register)."""
        gen = {}
        for b in self.each():
            g = {}
            for i, o in enumerate(b.ops):
                for r in defs_of(o) if o[0] != 'junk' else o[1]:
                    g[r] = {(b.key, i, r)}
                for q in aliases(o):
                    g[q] = {(b.key, i, 'gone')}
            gen[b.key] = g
        regs = {x for g in gen.values() for x in g} | {('r', i) for i in range(15)} | {('s', i) for i in range(32)}
        regs |= {r for b in self.each() for o in b.ops for e in exprs(o) for r in leaves(e, ('k',))}
        have = {k: {} for k in self.order}
        have[self.order[0]] = {r: {('in', 0, r)} for r in regs}
        todo, waiting = collections.deque(self.order), set(self.order)
        while todo:
            k = todo.popleft()
            waiting.discard(k)
            out = {**have[k], **gen[k]}
            for t in self.blocks[k].next():
                x, grew = have[t], False
                for r, s in out.items():
                    old = x.get(r)
                    if old is None:
                        x[r], grew = set(s), True
                    elif not s <= old:
                        old |= s
                        grew = True
                if grew and t not in waiting:
                    waiting.add(t)
                    todo.append(t)
        return have

    def results(self):
        """The registers with this function's result."""
        m = self.sig[2]
        floats = [('s', i) for i in range(4) if m & BIT[('s', i)]]
        if floats and not m & 1:
            return [('s', i) for i in range(floats[-1][1] + 1)]
        return [('r', 0), ('r', 1)][:2 if m & 2 else 1] if m & 3 else []

    def term_uses(self, b):
        return list(leaves(b.cond)) if b.term[0] == 'if' else list(leaves(b.term[1], ('r', 's', 'k'))) if b.term[0] == 'switch' else self.results() if b.term[0] == 'ret' else []

    def clean(self):
        """Leaves out what nobody reads."""
        KINDS = ('r', 's', 'D', 'F', 'G', 'k')
        ins = {k: set() for k in self.order}
        for final in (False, True):
            changed = True
            while changed:
                changed = False
                for k in reversed(self.order):
                    b = self.blocks[k]
                    live = set().union(*(ins[t] for t in b.next())) | set(self.term_uses(b))
                    new = []
                    for o in reversed(b.ops):
                        if o[0] == 'junk':
                            live -= set(o[1])
                            if final:
                                new.append(o)
                            continue
                        if o[0] == 'set':
                            keep = [(r, e) for r, e in o[1] if r in live and r != e]
                            gone = {r for r, e in o[1] if r in live and r == e}
                            if final and not keep:
                                continue
                            live -= {r for r, _ in keep}
                            live |= gone
                            for _, e in keep:
                                live |= set(leaves(e, KINDS))
                            if final:
                                new.append(('set', keep))
                            continue
                        live -= set(defs_of(o))
                        for e in exprs(o):
                            live |= set(leaves(e, KINDS))
                        if final:
                            new.append(o)
                    if final:
                        b.ops = new[::-1]
                    elif live != ins[k]:
                        ins[k], changed = live, True

    def name(self):
        """Registers become values: one for all definitions that reach the same use."""
        KINDS = ('r', 's', 'D', 'F', 'G', 'k')
        have, parent = self.reaching(), {}

        def find(d):
            while parent.get(d, d) != d:
                parent[d] = parent.get(parent[d], parent[d])
                d = parent[d]
            return d
        for go in (0, 1):
            for b in self.each():
                cur, new = dict(have[b.key]), []

                def use(r):
                    if r[0] not in KINDS:
                        return r
                    ds = sorted(cur.get(r) or {('in', 0, r)}, key=str)
                    if not go:
                        for d in ds[1:]:
                            x, y = find(ds[0]), find(d)
                            if x != y:
                                parent[max(x, y, key=str)] = min(x, y, key=str)
                    return 'w', find(ds[0])
                for i, o in enumerate(b.ops):
                    if o[0] == 'junk':
                        for r in o[1]:
                            cur[r] = {(b.key, i, r)}
                        continue
                    x = mapped(o, lambda e: rebuild(e, use))
                    if o[0] == 'set':
                        x = ('set', [(('w', find((b.key, i, r))), e) for (r, _), (_, e) in zip(o[1], x[1])])
                    elif o[0] == 'raw':
                        x = ('raw', x[1], x[2], [('w', find((b.key, i, r))) for r in o[3]])
                    elif o[0] == 'call':
                        x = (*x, {r: ('w', find((b.key, i, r))) for r in clobbered(o[1]) if r in BIT and BIT[r] & RESULT})
                    new.append(x)
                    for r in defs_of(o):
                        cur[r] = {(b.key, i, r)}
                    for q in aliases(o):
                        cur[q] = {(b.key, i, 'gone')}
                if b.term[0] == 'if':
                    cond = rebuild(b.cond, use)
                elif b.term[0] == 'switch':
                    cond = rebuild(b.term[1], use)
                elif b.term[0] == 'ret':
                    cond = [use(r) for r in self.results()]
                if go:
                    b.ops = new
                    if b.term[0] != 'go':
                        b.cond = cond


def mapped(o, f):
    """An operation with a function applied to its expressions."""
    k = o[0]
    if k == 'set':
        return 'set', [(r, f(e)) for r, e in o[1]]
    if k == 'st':
        return 'st', o[1], f(o[2]), f(o[3])
    if k == 'call':
        return ('call', f(o[1]), [f(e) for e in o[2]], *o[3:]) if isinstance(o[2], list) else ('call', f(o[1]), *o[2:])
    if k == 'raw':
        return 'raw', o[1], [f(e) for e in o[2]], o[3]
    if k == 'copy':
        return 'copy', o[1], f(o[2]), f(o[3])
    return o
