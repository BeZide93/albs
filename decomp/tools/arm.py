"""ARM11 instructions as small operations on expressions, for translate.py.

Registers: ('r', n), ('s', n) a float, ('D', n) a double, ('F', 0/1) what was compared last, ('G', 0/1) the same for floats.
Expressions: a register, ('c', v) a constant, ('ld', size, address) with sizes w u8 s8 u16 s16 f d, (op, a, b), (op, a), and
  bits/flt   the same 32 bits seen as an int / a float
  lo/hi      half of a 64-bit value: smul umul smlal umlal (4 words), join (lo, hi), f2l f2ul (float), d2l d2ul ...
  cond       (condition, kind, a, b): 1 when a comparison has a result
Operations: ('set', [(register, expression)]), ('st', size, address, value), ('fl', kind, a, b), ('call', target),
('jump', target), ('ret',), ('sp', delta), ('raw', text, uses, defs).
"""
import struct

CONDS = ['eq', 'ne', 'cs', 'cc', 'mi', 'pl', 'vs', 'vc', 'hi', 'ls', 'ge', 'lt', 'gt', 'le', 'al', 'nv']
SHIFT = ['<<', '>>u', '>>', 'ror']
M32 = 0xFFFFFFFF
SP = ('r', 13)
FA, FB, GA, GB = ('F', 0), ('F', 1), ('G', 0), ('G', 1)
HA, HB = ('G', 2), ('G', 3)              # what the last comparison of floats had whose result went to the flags


class Hard(Exception):
    """Something the translation doesn't know how to write."""


def c(v):
    return 'c', v & M32


def R(n, pc):
    return c(pc + 8) if n == 15 else ('r', n)


def plus(a, n):
    if a[0] == 'c':
        return c(a[1] + n)
    if a[0] == '+' and a[2][0] == 'c':
        a, n = a[1], n + a[2][1]
    return ('+', a, c(n)) if n & M32 else a


def ror(v, n):
    n &= 31
    return (v >> n | v << (32 - n)) & M32 if n else v


def shifted(w, pc):
    """(value, what the shift leaves in the carry flag or None) of the second operand."""
    rm, kind = R(w & 15, pc), w >> 5 & 3
    if w & 0x10:
        return (SHIFT[kind] + 'r', rm, ('r', w >> 8 & 15)), None
    n = w >> 7 & 31
    if not n:
        if kind == 0:
            return rm, None
        if kind == 3:
            return ('|', ('>>u', rm, c(1)), ('<<', ('cy',), c(31))), ('&', rm, c(1))
        n = 32
    if n == 32:
        return (c(0) if kind == 1 else ('>>', rm, c(31))), ('>>u', rm, c(31))
    out = ('&', ('>>u', rm, c(32 - n if kind == 0 else n - 1)), c(1)) if (32 - n if kind == 0 else n - 1) else ('&', rm, c(1))
    return (SHIFT[kind], rm, c(n)), out


def imm_float(v):
    e = v >> 4 & 7
    return (v >> 7 & 1) << 31 | ((0x7C if e & 4 else 0x80) + (e & 3)) << 23 | (v & 15) << 19


def holds(e, r):
    return e == r or isinstance(e, tuple) and any(holds(x, r) for x in e)


def vfp(w, pc, word):
    k, rn, rd, rm = w >> 25 & 7, w >> 16 & 15, w >> 12 & 15, w & 15
    two = w >> 8 & 1
    d, n, m = (rd * 2, rn * 2, rm * 2) if two else (rd * 2 | w >> 22 & 1, rn * 2 | w >> 7 & 1, rm * 2 | w >> 5 & 1)
    V = (lambda i: ('D', i // 2)) if two else (lambda i: ('s', i))
    if k == 6:
        up, pre, wb, load = w >> 23 & 1, w >> 24 & 1, w >> 21 & 1, w >> 20 & 1
        imm = (w & 0xFF) * 4
        if not pre and not up:
            if load:
                return [('set', [(('r', rd), ('dlo', V(m))), (('r', rn), ('dhi', V(m)))])] if two else [('set', [(('r', rd), ('bits', V(m))), (('r', rn), ('bits', V(m + 1)))])]
            return [('set', [(V(m), ('mkd', R(rd, pc), R(rn, pc)))])] if two else [('set', [(V(m), ('flt', R(rd, pc))), (V(m + 1), ('flt', R(rn, pc)))])]
        base = R(rn, pc)
        if pre and not wb:
            a = plus(base, imm if up else -imm)
            if load and a[0] == 'c' and rn == 15:
                v = word(a[1])
                if v is not None:
                    if two:                                                 # one double or two floats
                        return [('set', [(V(d), ('dc', word(a[1] + 4) << 32 | v)), (('s', d), ('flt', c(v))), (('s', d + 1), ('flt', c(word(a[1] + 4))))])]
                    return [('set', [(V(d), ('flt', c(v)))])]
            return [('set', [(V(d), ('ld', 'd' if two else 'f', a))])] if load else [('st', 'd' if two else 'f', a, V(d))]
        count = (w & 0xFF) & ~two                                       # several, as single words: saved ones and copies
        at = [(('s', d + i), plus(base, (0 if up else -imm) + 4 * i)) for i in range(count)]
        move = [('sp', imm if up else -imm)] if rn == 13 else [('set', [(base, plus(base, imm if up else -imm))])]
        move = move if wb else []
        if load:
            return [('set', [(r, ('ld', 'f', a)) for r, a in at])] + move
        if rn == 13 and wb:
            return move + [('st', 'f', plus(base, 4 * i), r) for i, (r, _) in enumerate(at)]
        return [('st', 'f', a, r) for r, a in at] + move
    if w & 0x10:
        what, load = w >> 21 & 7, w >> 20 & 1
        if what == 7:
            if load and rn == 1 and rd == 15:
                return [('set', [(HA, GA), (HB, GB)]), ('fl', 'f', HA, HB)]
            if load:
                return [('set', [(('r', rd), ('fpscr',) if rn == 1 else c(0))])]
            return [('raw', 'set_fpscr({0})', [R(rd, pc)], [])]
        if two or what:
            raise Hard('half of a double')
        return [('set', [(('r', rd), ('bits', V(n)))])] if load else [('set', [(V(n), ('flt', R(rd, pc)))])]
    what = (w >> 20 & 8) | (w >> 19 & 6) | (w >> 6 & 1)
    p = 'd' if two else 'f'
    if what != 15:
        a, b, z = V(n), V(m), V(d)
        t = (p + '*', a, b)
        if what > 8:
            raise Hard(f'{w:08x}')
        return [('set', [(z, [(p + '+', z, t), (p + '-', z, t), (p + '-', t, z), (p + 'neg', (p + '+', t, z)), t, (p + 'neg', t), (p + '+', a, b), (p + '-', a, b), (p + '/', a, b)][what])])]
    top = w >> 7 & 1
    sm, sd = ('s', rm * 2 | w >> 5 & 1), ('s', rd * 2 | w >> 22 & 1)
    if rn < 2:
        if two and not (rn or top):                                     # one double or two floats
            return [('set', [(V(d), V(m)), (('s', d), ('s', m)), (('s', d + 1), ('s', m + 1))])]
        return [('set', [(V(d), V(m) if not (rn or top) else (p + ('abs' if not rn else 'sqrt' if top else 'neg'), V(m)))])]
    if rn in (4, 5):
        if two:
            return [('set', [(GA, V(d)), (GB, ('dc', 0) if rn == 5 else V(m))])]
        return [('set', [(GA, V(d)), (GB, ('flt', c(0)) if rn == 5 else V(m))])]
    if rn == 7 and top:
        return [('set', [(sd, ('d2f', V(m)))])] if two else [('set', [(('D', d // 2 if not d & 1 else 16), ('f2d', V(m)))])] if False else [('set', [(('D', rd), ('f2d', V(m)))])]
    if rn == 8:
        return [('set', [(V(d), (('i2' if top else 'u2') + p, ('bits', sm)))])]
    if rn in (12, 13):
        if not top:
            raise Hard('vcvtr')
        return [('set', [(sd, ('flt', (p + ('2i' if rn == 13 else '2u'), V(m))))])]
    raise Hard(f'{w:08x}')


def media(w, pc):
    one, two = w >> 20 & 31, w >> 5 & 7
    rn, rd, rs, rm = w >> 16 & 15, w >> 12 & 15, w >> 8 & 15, w & 15
    a, b, z = R(rn, pc), R(rm, pc), ('r', rd)
    half = lambda x, top: ('>>', x, c(16)) if top else ('s16', x)
    if one < 8 or one == 8 and two == 5:
        name = {0: '', 1: 's', 2: 'q', 3: 'sh', 5: 'u', 6: 'uq', 7: 'uh'}.get(one, 'sel') + ({0: 'add16', 1: 'asx', 2: 'sax', 3: 'sub16', 4: 'add8', 7: 'sub8'}.get(two, '') if one < 8 else '')
        return [('raw', f'{{>0}} = {name}({{0}}, {{1}})', [a, b], [z])]
    if one < 16:
        n = w >> 7 & 31
        if two == 3:
            r = (w >> 10 & 3) * 8
            t = {10: 's8', 11: 's16', 14: 'u8', 15: 'u16'}.get(one)
            x = b if not r else ('ror', b, c(r)) if r > 8 and not t or r == 24 and t[-1] == '6' else ('>>u', b, c(r))      # what comes around counts, too
            if not t:
                return [('raw', f'{{>0}} = {"s" if one == 8 else "u"}xtb16({{0}})', [x], [z])] if rn == 15 else [('raw', f'{{>0}} = add16({{1}}, {"s" if one == 8 else "u"}xtb16({{0}}))', [x, a], [z])]
            return [('set', [(z, (t, x) if rn == 15 else ('+', a, (t, x)))])]
        if one == 8 and not two & 1:
            return [('set', [(z, ('|', ('&', a, c(0xFFFF0000)), ('u16', ('>>', b, c(n or 31)))) if two & 2 else ('|', ('u16', a), ('&', ('<<', b, c(n)) if n else b, c(0xFFFF0000))))])]
        if one == 11 and two == 1:
            return [('set', [(z, ('rev', b))])]
        if one == 11 and two == 5:
            return [('set', [(z, ('rev16', b))])]
        if one == 15 and two == 5:
            return [('set', [(z, ('revsh', b))])]
        if one in (10, 14) and two == 1:
            return [('raw', f'{{>0}} = {"s" if one == 10 else "u"}sat16<{(w >> 16 & 15) + (one == 10)}>({{0}})', [b], [z])]
        if one >= 10 and not two & 1:
            x = (('>>', b, c(n or 31)) if two & 2 else ('<<', b, c(n))) if n or two & 2 else b
            return [('set', [(z, ('usat' if one >= 14 else 'ssat', c((w >> 16 & 31) + (one < 14)), x))])]
        raise Hard(f'{w:08x}')
    y, z = R(rs, pc), ('r', rn)
    if one == 16:
        e = ('+' if not two & 2 else '-', ('*', half(b, 0), half(y, two & 1)), ('*', half(b, 1), half(y, not two & 1)))
        return [('set', [(z, e if rd == 15 else ('+', e, R(rd, pc)))])]
    if one == 21:
        e = ('smul', b, y)
        if two & 1:
            e = ('add64', e, c(0x80000000))
        if rd != 15:
            e = ('sub64' if two & 4 else 'add64', ('join', c(0), R(rd, pc)), e)
        return [('set', [(z, ('hi', e))])]
    if one == 24:
        return [('raw', f'{{>0}} = usad8({{0}}, {{1}}){" + {2}" if rd != 15 else ""}', [b, y] + ([R(rd, pc)] if rd != 15 else []), [z])]
    raise Hard(f'{w:08x}')


# The registers that hold what each of the system's calls takes (r0 to r5 as bits). The results are r0 and r1.
SVC = {0x01: 31, 0x02: 4, 0x03: 0, 0x08: 31, 0x09: 0, 0x0A: 3, 0x0B: 2, 0x0C: 3, 0x13: 2, 0x14: 1, 0x15: 6, 0x16: 6, 0x17: 2, 0x18: 1, 0x19: 1,
       0x1A: 2, 0x1B: 31, 0x1C: 1, 0x1D: 1, 0x1E: 15, 0x1F: 15, 0x20: 3, 0x21: 0, 0x22: 63, 0x23: 1, 0x24: 13, 0x25: 31, 0x27: 2, 0x28: 0,
       0x2A: 6, 0x2B: 6, 0x2D: 2, 0x32: 1, 0x33: 2, 0x34: 2, 0x35: 2, 0x36: 2, 0x37: 2, 0x38: 2, 0x39: 15, 0x3A: 15, 0x3C: 1, 0x3D: 3}


def decode(w, pc, word):
    """(condition, [operations]) of one instruction; word(address) reads a constant of the game's."""
    cond, op = CONDS[w >> 28], w >> 25 & 7
    rn, rd, rs, rm = w >> 16 & 15, w >> 12 & 15, w >> 8 & 15, w & 15
    if w >> 28 == 15:
        if op == 5:
            return 'al', [('call', c(pc + 8 + (((w & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4 + (w >> 23 & 2) | 1))]
        return 'al', [('raw', 'clrex()', [], [])] if w == 0xF57FF01F else []
    if op == 5:
        t = c(pc + 8 + (((w & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4)
        return cond, [('call' if w >> 24 & 1 else 'jump', t)]
    if (op == 6 or op == 7 and not w >> 24 & 1) and w & 0xE00 == 0xA00:
        return cond, vfp(w, pc, word)
    if op == 3 and w & 0x10:
        return cond, media(w, pc)
    if op == 4:
        regs = [i for i in range(16) if w >> i & 1]
        load, wb, up, pre = w >> 20 & 1, w >> 21 & 1, w >> 23 & 1, w >> 24 & 1
        n, base = 4 * len(regs), R(rn, pc)
        start = (0 if up else -n) + (4 if pre == up else 0)
        move = [('sp', n if up else -n)] if rn == 13 else [('set', [(base, plus(base, n if up else -n))])]
        move = move if wb and not (load and rn in regs) else []
        at = [(r, plus(base, start + 4 * i)) for i, r in enumerate(regs)]
        if load:
            out = [('set', [(('r', r), ('ld', 'w', a)) for r, a in at if r != 15])] if regs != [15] else []
            return cond, out + move + ([('ret',)] if 15 in regs else [])
        if rn == 13 and wb:
            return cond, move + [('st', 'w', plus(SP, 4 * i), R(r, pc)) for i, r in enumerate(regs)]
        return cond, [('st', 'w', a, R(r, pc)) for r, a in at] + move
    if op in (2, 3) or op == 0 and w & 0x90 == 0x90 and w & 0x60:
        up, pre, wb, load = w >> 23 & 1, w >> 24 & 1, w >> 21 & 1, w >> 20 & 1
        if op in (2, 3):
            size = 'u8' if w >> 22 & 1 else 'w'
            off = shifted(w, pc)[0] if op == 3 else c(w & 0xFFF)
        else:
            sh = w >> 5 & 3
            off = c((w >> 4 & 0xF0) | w & 15) if w >> 22 & 1 else R(rm, pc)
            size, load = ('dd', sh == 2) if not load and sh > 1 else (['', 'u16', 's8', 's16'][sh] if load else 'u16', load)
        base = R(rn, pc)
        n = (off[1] if up else -off[1]) if off[0] == 'c' else None
        moved = plus(base, n) if n is not None else ('+' if up else '-', base, off)
        a, out = moved if pre else base, []
        if (not pre or wb) and rn == 13 and n is None:
            raise Hard('the stack pointer moves by a register')
        move = ([('sp', n)] if rn == 13 else [('set', [(base, moved)])]) if not pre or wb else []
        if load:
            if a[0] == 'c' and rn == 15 and size == 'w' and word(a[1]) is not None:
                v = c(word(a[1]))
                return cond, [('set', [(('r', rd), v)])] if rd != 15 else [('jump', v)]
            if size == 'dd':
                return cond, [('set', [(('r', rd), ('ld', 'w', a)), (('r', rd + 1), ('ld', 'w', plus(a, 4)))])] + move
            if rd == 15:
                return cond, move + [('ret',)] if rn == 13 and move else [('jump', ('ld', 'w', a))]
            if move and rn != 13 and holds(off, ('r', rd)):                        # both at once: the register that is loaded moves the other
                return cond, [('set', [(('r', rd), ('ld', size, a)), (base, moved)])]
            return cond, [('set', [(('r', rd), ('ld', size, a))])] + (move if rn != rd else [])
        if rn == 13 and move and pre:
            out, a, move = move, SP, []
        if size == 'dd':
            return cond, out + [('st', 'w', a, R(rd, pc)), ('st', 'w', plus(a, 4), R(rd + 1, pc))] + move
        return cond, out + [('st', size, a, R(rd, pc))] + move
    if op == 0 and w & 0xF0 == 0x90:
        s = w >> 20 & 1
        fl = [('fl', 's', ('r', rn), c(0))] if s else []
        if w >> 24 & 1:
            which = w >> 20 & 15
            if which < 8:
                return cond, [('raw', '{>0} = swp({0}, {1})', [R(rn, pc), R(rm, pc)], [('r', rd)])]
            size = {4: '', 5: 'd', 6: 'b', 7: 'h'}[which >> 1]
            if which == 11:
                raise Hard('ldrexd')
            if which & 1:
                return cond, [('raw', f'{{>0}} = ldrex{size}({{0}})', [R(rn, pc)], [('r', rd)])]
            if size == 'd':
                raise Hard('strexd')
            return cond, [('raw', f'{{>0}} = strex{size}({{0}}, {{1}})', [R(rm, pc), R(rn, pc)], [('r', rd)])]
        x, y = R(rm, pc), R(rs, pc)
        if w >> 21 & 7 == 2:
            e = ('add64', ('add64', ('umul', x, y), ('join', ('r', rd), c(0))), ('join', ('r', rn), c(0)))
            return cond, [('set', [(('r', rd), ('lo', e)), (('r', rn), ('hi', e))])]
        if w >> 23 & 1:
            e = ('smul' if w >> 22 & 1 else 'umul', x, y)
            if w >> 21 & 1:
                e = ('add64', ('join', ('r', rd), ('r', rn)), e)
            return cond, [('set', [(('r', rd), ('lo', e)), (('r', rn), ('hi', e))])] + fl
        e = ('*', x, y)
        return cond, [('set', [(('r', rn), ('+', e, R(rd, pc)) if w >> 21 & 1 else e)])] + fl
    if op == 0 and w >> 23 & 3 == 2 and not w >> 20 & 1:
        k, low = w >> 21 & 3, w >> 4 & 15
        x = R(rm, pc)
        if low == 1 and k == 1:
            return cond, [('jump', x)] if rm != 14 else [('ret',)]
        if low == 3 and k == 1:
            return cond, [('call', x)]
        if low == 1 and k == 3:
            return cond, [('set', [(('r', rd), ('clz', x))])]
        if low == 0 and k == 0:
            return cond, [('raw', '{>0} = cpsr()', [], [('r', rd)])]
        if low == 0 and k == 1:
            return cond, [('raw', 'set_cpsr({0})', [x], [])]
        if low == 5:
            return cond, [('set', [(('r', rd), ('q' + ['add', 'sub', 'dadd', 'dsub'][k], x, R(rn, pc)))])]
        if low & 9 == 8:
            half = lambda r, top: ('>>', R(r, pc), c(16)) if top else ('s16', R(r, pc))
            y = half(rs, low & 4)
            if k == 1:
                e = ('mulw', x, y)
                return cond, [('set', [(('r', rn), e if low & 2 else ('+', e, R(rd, pc)))])]
            if k == 2:
                e = ('add64', ('join', ('r', rd), ('r', rn)), ('smul', half(rm, low & 2), y))
                return cond, [('set', [(('r', rd), ('lo', e)), (('r', rn), ('hi', e))])]
            e = ('*', half(rm, low & 2), y)
            return cond, [('set', [(('r', rn), ('+', e, R(rd, pc)) if k == 0 else e)])]
        if low == 7:
            return cond, [('raw', '__builtin_trap()', [], [])]
        raise Hard(f'{w:08x}')
    if op in (0, 1):
        code, s = w >> 21 & 15, w >> 20 & 1
        if op == 1:
            r = w >> 7 & 30
            v = ror(w & 0xFF, r)
            b, out_c = c(v), c(v >> 31) if r else None
            if w >> 23 & 3 == 2 and not s:
                return cond, [('raw', 'set_cpsr({0})', [b], [])] if w >> 16 & 15 else []        # nop
        else:
            b, out_c = shifted(w, pc)
        a = R(rn, pc)
        if code in (10, 11):
            return cond, [('fl', 'cmp' if code == 10 else 'cmn', a, b)]
        if code in (8, 9):
            return cond, [('fl', 's', ('&' if code == 8 else '^', a, b), out_c or ('cy',))]
        if code == 13 and rd == 15 and b == ('r', 14):
            return cond, [('ret',)]
        cy = ('cy',)
        e = [('&', a, b), ('^', a, b), ('-', a, b), ('-', b, a), ('+', a, b), ('+', ('+', a, b), cy), ('-', ('-', a, b), ('^', cy, c(1))), ('-', ('-', b, a), ('^', cy, c(1))),
             0, 0, 0, 0, ('|', a, b), b, ('&', a, ('not', b)), ('not', b)][code]
        if rd == 15:
            return cond, [('jump', e)]
        if rd == 13:
            if rn == 13 and b[0] == 'c' and code in (2, 4):
                return cond, [('sp', b[1] if code == 4 else -b[1])]
            raise Hard('the stack pointer is set')
        fl = []
        if s:
            if code in (2, 3):
                fl = [('fl', 'cmp', *((a, b) if code == 2 else (b, a)))]
            elif code == 4:
                fl = [('fl', 'adds', a, b)]
            elif code in (5, 6, 7):
                fl = [('fl', 's', e, ('hi', ('add64', ('add64', ('join', a if code != 7 else b, c(0)), ('join', b if code == 5 else ('not', b if code == 6 else a), c(0))), ('join', cy, c(0)))))]
            else:
                fl = [('fl', 's', e, out_c or ('cy',))]
        return cond, [('set', [(('r', rd), e)] + ([(FA, fl[0][2]), (FB, fl[0][3])] if fl else [])), *([('fl', fl[0][1])] if fl else [])]
    if op == 7 and w >> 24 & 1:
        n = w & 0xFF
        if n not in SVC:
            raise Hard(f'system call {n:#x}')
        used = [('r', i) for i in range(6) if SVC[n] >> i & 1]
        return cond, [('raw', f'{{>0}} = svc<{n:#x}, {SVC[n]:#x}>({{>1}}{"".join(f", {{{i}}}" for i in range(len(used)))})', used, [('r', 0), ('r', 1)])]
    if op == 7 and w & 0x10:
        crn, crm, o1, o2 = rn, rm, w >> 21 & 7, w >> 5 & 7
        if w >> 20 & 1:
            return cond, [('set', [(('r', rd), ('tls',))])] if (crn, crm, o1, o2) == (13, 0, 0, 3) else [('raw', f'{{>0}} = cp15<{crn}, {crm}, {o1}, {o2}>()', [], [('r', rd)])]
        return cond, [('raw', f'set_cp15<{crn}, {crm}, {o1}, {o2}>({{0}})', [R(rd, pc)], [])]
    raise Hard(f'{w:08x}')


def floated(v):
    """A float constant as C++ writes it, or None for what isn't a number."""
    f = struct.unpack('<f', struct.pack('<I', v))[0]
    if f != f or f in (float('inf'), float('-inf')):
        return None
    for n in range(1, 10):
        s = f'{f:.{n}g}'
        if abs(float(s)) < 3.4028235e38 and struct.pack('<f', float(s)) == struct.pack('<f', f):
            break
    if 'e' in s:
        m, x = s.split('e')
        t = f'{f:.12f}'.rstrip('0') if -5 <= int(x) < 0 else str(int(f)) if 0 < int(x) < 12 and f == int(f) else ''
        s = t if t and struct.pack('<f', float(t)) == struct.pack('<f', f) else f'{m}e{int(x)}'
    return s + ('f' if '.' in s or 'e' in s else '.0f')
