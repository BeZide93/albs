"""The game's functions as C++ that compiles, each one checked: a tested first version to write units from.

  translate.py analyze              what every function takes and returns, over the whole program (build/auto/program.json)
  translate.py all [--jobs N]       translates and checks everything that isn't written yet
  translate.py ADDRESS [LAST]       the same for a stretch, printed
  translate.py failed [--keep]      the ones that weren't right at the last run (what still isn't: build/auto/failed.txt)
  translate.py --summary

The output is made from the game's code by a program: it stays in build/. A unit in src/ is written by someone who has read
and understood it. tools/read.py prints the same in short, to read.
"""
import collections
import concurrent.futures as cf
import ctypes
import functools
import json
import os
import re
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import arm  # noqa: E402
import flow  # noqa: E402
from arm import FA, FB, GA, GB, M32, Hard, c, floated, plus  # noqa: E402
from flow import ALL, BIT, Flow, fold, inverse, leaves, rebuild, walk  # noqa: E402
from game import BASE, BSS_END, CONFIG, ROOT, RODATA, TEXT_END, the_game  # noqa: E402

AUTO = os.environ.get('AUTO') or ROOT + '/build/auto'
RUNS = 48
PRELUDE = '''#pragma once
// What the translated functions need.
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
struct F2 { f32 v[2]; }; struct F3 { f32 v[3]; }; struct F4 { f32 v[4]; };
template <class T> inline T& field(const void* p, s32 offset) { return *(T*)((u8*)p + offset); }
template <class T> inline T& field(s32 p, s32 offset) { return *(T*)(p + offset); }
template <class T> inline T& at(s32 address) { return *(T*)address; }
template <int N> inline void copy(s32 to, s32 from) { struct Words { u32 w[N]; }; Words t = *(const Words*)from; *(Words*)to = t; }
inline s32 bits(f32 f) { s32 v; asm("vmov %0, %1" : "=r"(v) : "t"(f)); return v; }
inline f32 flt(s32 v) { f32 f; asm("vmov %0, %1" : "=t"(f) : "r"(v)); return f; }
inline s64 join(s32 lo, s32 hi) { return (s64)((u64)(u32)hi << 32 | (u32)lo); }
inline s32 dlo(f64 d) { return (s32)__builtin_bit_cast(s64, d); }
inline s32 dhi(f64 d) { return (s32)(__builtin_bit_cast(s64, d) >> 32); }
inline f64 mkd(s32 lo, s32 hi) { return __builtin_bit_cast(f64, join(lo, hi)); }
inline s32 lsl(s32 a, s32 n) { n &= 255; return n > 31 ? 0 : a << n; }
inline s32 safeIndex(s32 i, s32 n) { return (u32)i < (u32)n ? i : 0; }
inline s32 lsr(s32 a, s32 n) { n &= 255; return n > 31 ? 0 : (s32)((u32)a >> n); }
inline s32 asr(s32 a, s32 n) { n &= 255; return a >> (n > 31 ? 31 : n); }
inline s32 ror(s32 a, s32 n) { n &= 31; return n ? (s32)((u32)a >> n | (u32)a << (32 - n)) : a; }
inline s32 clz(s32 v) { return v ? __builtin_clz(v) : 32; }
inline s32 rev(s32 v) { return (s32)__builtin_bswap32(v); }
inline s32 rev16(s32 v) { return (s32)(((u32)v & 0xFF00FF) << 8 | ((u32)v >> 8 & 0xFF00FF)); }
inline s32 revsh(s32 v) { return (s16)__builtin_bswap16((u16)v); }
inline s32 toInt(f32 f) { s32 v; asm("vcvt.s32.f32 %1, %1\\n\\tvmov %0, %1" : "=r"(v), "+t"(f)); return v; }
inline s32 toUInt(f32 f) { s32 v; asm("vcvt.u32.f32 %1, %1\\n\\tvmov %0, %1" : "=r"(v), "+t"(f)); return v; }
extern "C" s64 __aeabi_f2lz(s32), __aeabi_f2ulz(s32); extern "C" s32 __aeabi_l2f(s64), __aeabi_ul2f(s64);
template <int N> inline s32 ssat(s32 v) { s32 r; asm("ssat %0, %2, %1" : "=r"(r) : "r"(v), "I"(N)); return r; }
template <int N> inline s32 usat(s32 v) { s32 r; asm("usat %0, %2, %1" : "=r"(r) : "r"(v), "I"(N)); return r; }
template <int N> inline s32 ssat16(s32 v) { s32 r; asm("ssat16 %0, %2, %1" : "=r"(r) : "r"(v), "I"(N)); return r; }
template <int N> inline s32 usat16(s32 v) { s32 r; asm("usat16 %0, %2, %1" : "=r"(r) : "r"(v), "I"(N)); return r; }
#define TWO(name) inline s32 name(s32 a, s32 b) { s32 r; asm volatile(#name " %0, %1, %2" : "=r"(r) : "r"(a), "r"(b) : "cc"); return r; }
TWO(sadd16) TWO(ssub16) TWO(sasx) TWO(ssax) TWO(sadd8) TWO(ssub8) TWO(qadd16) TWO(qsub16) TWO(qadd8) TWO(qsub8) TWO(shadd16) TWO(shsub16) TWO(shadd8) TWO(shsub8)
TWO(uadd16) TWO(usub16) TWO(uasx) TWO(usax) TWO(uadd8) TWO(usub8) TWO(uqadd16) TWO(uqsub16) TWO(uqadd8) TWO(uqsub8) TWO(uhadd16) TWO(uhsub16) TWO(uhadd8) TWO(uhsub8)
TWO(sel) TWO(usad8) TWO(qadd) TWO(qsub) TWO(qdadd) TWO(qdsub)
inline s32 add16(s32 a, s32 b) { return (a + b & 0xFFFF) | (s32)((((u32)a >> 16) + ((u32)b >> 16)) << 16); }
inline s32 uxtb16(s32 a) { return a & 0xFF00FF; }
inline s32 sxtb16(s32 a) { return ((s8)a & 0xFFFF) | (s32)((u32)(s32)(s8)(a >> 16) << 16); }
inline s32 ldrex(s32 p) { s32 r; asm volatile("ldrex %0, [%1]" : "=r"(r) : "r"(p) : "memory"); return r; }
inline s32 ldrexb(s32 p) { s32 r; asm volatile("ldrexb %0, [%1]" : "=r"(r) : "r"(p) : "memory"); return r; }
inline s32 ldrexh(s32 p) { s32 r; asm volatile("ldrexh %0, [%1]" : "=r"(r) : "r"(p) : "memory"); return r; }
inline s32 strex(s32 v, s32 p) { s32 r; asm volatile("strex %0, %1, [%2]" : "=&r"(r) : "r"(v), "r"(p) : "memory"); return r; }
inline s32 strexb(s32 v, s32 p) { s32 r; asm volatile("strexb %0, %1, [%2]" : "=&r"(r) : "r"(v), "r"(p) : "memory"); return r; }
inline s32 strexh(s32 v, s32 p) { s32 r; asm volatile("strexh %0, %1, [%2]" : "=&r"(r) : "r"(v), "r"(p) : "memory"); return r; }
inline void clrex() { asm volatile("clrex" : : : "memory"); }
template <int N, int Used> inline s32 svc(s32& second, s32 a = 0, s32 b = 0, s32 c = 0, s32 d = 0, s32 e = 0, s32 f = 0)
{
    s32 given[] = { a, b, c, d, e, f }; int n = 0;
    register s32 r0 asm("r0"); register s32 r1 asm("r1"); register s32 r2 asm("r2"); register s32 r3 asm("r3"); register s32 r4 asm("r4"); register s32 r5 asm("r5");
    if constexpr (Used & 1) r0 = given[n++]; if constexpr (Used & 2) r1 = given[n++]; if constexpr (Used & 4) r2 = given[n++];
    if constexpr (Used & 8) r3 = given[n++]; if constexpr (Used & 16) r4 = given[n++]; if constexpr (Used & 32) r5 = given[n++];
    if constexpr (Used & 16) asm volatile("svc %c6" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5) : "i"(N) : "memory", "cc", "r12", "lr");
    else asm volatile("svc %c4" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3) : "i"(N) : "memory", "cc", "r12", "lr");
    second = r1; return r0;
}
inline s32 tls() { s32 r; asm("mrc p15, 0, %0, c13, c0, 3" : "=r"(r)); return r; }
template <int N, int M, int O, int P> inline s32 cp15() { s32 v; asm volatile("mrc p15, %c2, %0, c%c1, c%c3, %c4" : "=r"(v) : "i"(N), "i"(O), "i"(M), "i"(P)); return v; }
template <int N, int M, int O, int P> inline void set_cp15(s32 v) { asm volatile("mcr p15, %c2, %0, c%c1, c%c3, %c4" : : "r"(v), "i"(N), "i"(O), "i"(M), "i"(P) : "memory"); }
inline s32 fpscr() { s32 v; asm volatile("vmrs %0, fpscr" : "=r"(v)); return v; }
inline void set_fpscr(s32 v) { asm volatile("vmsr fpscr, %0" : : "r"(v)); }
inline s32 cpsr() { s32 v; asm volatile("mrs %0, cpsr" : "=r"(v)); return v; }
'''
CTYPE = {'w': 's32', 'u8': 'u8', 's8': 's8', 'u16': 'u16', 's16': 's16', 'f': 'f32', 'd': 'f64'}
SHORT = {'w': '', 'u8': 'b', 's8': 'sb', 'u16': 'h', 's16': 'sh', 'f': 'f', 'd': 'd'}
FLOATS = {'f+', 'f-', 'f*', 'f/', 'fneg', 'fabs', 'fsqrt', 'i2f', 'u2f', 'd2f', 'flt', 'l2f', 'ul2f'}
DOUBLES = {'d+', 'd-', 'd*', 'd/', 'dneg', 'dabs', 'dsqrt', 'i2d', 'u2d', 'f2d', 'mkd', 'dc'}
LONGS = {'smul', 'umul', 'add64', 'sub64', 'join', 'f2l', 'f2ul', 'div64', 'mod64', 'div64u', 'mod64u'}
BINARY = {'*': 13, '/': 13, '%': 13, '+': 12, '-': 12, '<<': 11, '>>': 11, '&': 8, '^': 7, '|': 6}
CMP = {'eq': '==', 'ne': '!=', 'ge': '>=', 'lt': '<', 'gt': '>', 'le': '<=', 'cs': '>=', 'cc': '<', 'hi': '>', 'ls': '<='}
CALLED = {'copy': 'memcpy', 'set': 'memset', 'clear': 'memclr', 'set_eabi': '__aeabi_memset'}


def dirty(e):
    return any(x[0] in ('ld', 'cast') for x in walk(e))


def weight(e):
    return 1 if e[0] in ('w', 'c', 'dc', 'buf', 'k') else 1 + sum(weight(x) for x in e[1:] if isinstance(x, tuple))


def negate(k):
    if k[0] == 'cond':
        return ('cond', inverse(k[1]), *k[2:])
    return '||' if k[0] == '&&' else '&&', negate(k[1]), negate(k[2])


def canon(k):
    """A comparison in one form, whichever way round it was written; True if it always holds."""
    if k[0] != 'cond':
        return k[0], canon(k[1]), canon(k[2])
    _, cc, kind, a, b = k
    if kind == 's':
        kind, cc = 'cmp', {'mi': 'lt', 'pl': 'ge'}.get(cc, cc)
    if kind == 'cmp' and a[0] == b[0] == 'c':
        s = lambda v: (v ^ 1 << 31) - (1 << 31)
        x, y = (a[1], b[1]) if cc in ('cs', 'cc', 'hi', 'ls') else (s(a[1]), s(b[1]))
        return {'eq': x == y, 'ne': x != y, 'ge': x >= y, 'cs': x >= y, 'lt': x < y, 'cc': x < y, 'gt': x > y, 'hi': x > y, 'le': x <= y, 'ls': x <= y}.get(cc)
    turn = {'gt': 'lt', 'le': 'ge', 'hi': 'cc', 'ls': 'cs'}
    return (kind, turn[cc], b, a) if cc in turn else (kind, cc, *sorted((a, b), key=str)) if cc in ('eq', 'ne') else (kind, cc, a, b)


def tidied(e):
    """c ? a : b with the plain test first."""
    k, cond, a, b = e
    if cond[0] == 'cond' and cond[1] in ('ne', 'ls', 'cc') and cond[2] != 'f' and a[0] == 'c' and b[0] != 'c':
        return k, negate(cond), b, a
    return e


def times(e):
    """(x, n): an expression as x * n."""
    k = e[0]
    if k == '<<' and e[2][0] == 'c' and e[2][1] < 32:
        x, n = times(e[1])
        return x, n << e[2][1]
    if k == '*' and e[2][0] == 'c':
        x, n = times(e[1])
        return x, n * e[2][1]
    if k in '+-' and len(e) == 3 and e[2][0] != 'c':
        x, n = times(e[1])
        y, m = times(e[2])
        if x == y:
            return x, n + m if k == '+' else n - m
    return e, 1


def indexed(cond, a, b):
    """c ? base + i * n : base, where c is that i lies below a number: base + (c ? i : 0) * n. An array that looks at its index does that."""
    if cond[0] == 'cond' and cond[1] == 'cs':
        cond, a, b = negate(cond), b, a
    if not (cond[0] == 'cond' and cond[1] == 'cc' and cond[2] == 'cmp' and cond[4][0] == 'c' and 1 < cond[4][1] < 0x10000) or a == b:
        return None

    def terms(e, sign=1):
        if e[0] in '+-' and len(e) == 3:
            return terms(e[1], sign) + terms(e[2], sign if e[0] == '+' else -sign)
        return [(e, sign)]
    more = terms(a)
    for t in terms(b) if b != c(0) else []:
        if t not in more:
            return None
        more.remove(t)
    if not more or len(more) > 3 or any(e[0] == 'c' for e, _ in more):
        return None
    x, n = None, 0
    for e, sign in more:
        y, m = times(e)
        if x is not None and y != x:
            return None
        x, n = y, n + sign * m
    if n < 1 or b == c(0) and n == 1:
        return None
    i = 'sel', cond, x, c(0)
    if b == c(0):
        return ('<<', i, c(n.bit_length() - 1)) if n & n - 1 == 0 else ('*', i, c(n))
    return ('+', b, i if n == 1 else ('<<', i, c(n.bit_length() - 1)) if n & n - 1 == 0 else ('*', i, c(n)))


def product(e):
    """(x, n) if an expression is x * n, written with shifts and additions."""
    def times(e):
        k = e[0]
        if k == '<<' and e[2][0] == 'c' and e[2][1] < 32:
            x, n = times(e[1])
            return x, n << e[2][1]
        if k in '+-' and len(e) == 3 and e[2][0] != 'c':
            x, n = times(e[1])
            y, m = times(e[2])
            if x == y:
                return x, n + m if k == '+' else n - m
        return e, 1
    if e[0] == '<<' and e[1][0] not in ('+', '-', '<<'):
        return None
    x, n = times(e)
    return (x, n) if 1 < n < 1 << 31 and x != e and not dirty(x) else None


class Writer(Flow):
    def __init__(self, f, game, sigs, policy=''):
        self.policy, self.fixed = policy, {}
        super().__init__(f, game, sigs, 'whole' in policy)
        first = self.blocks[self.order[0]]                                  # a register that nobody set, stored to make room on the stack
        first.ops = [o for o in first.ops if not (o[0] == 'st' and o[3][0] == 'w' and o[3][1][0] == 'in' and o[3][1][2][0] == 'r' and not self.sig[0] & BIT.get(o[3][1][2], 0)
                                                  and (o[2][0] == 'buf' or o[2][0] == '+' and o[2][1][0] == 'buf' and o[2][2][0] == 'c'))]
        self.ints()
        self.copies()
        self.prepare()
        self.inline()
        self.merge()
        for _ in range(4):
            if 'flat' in policy or not self.select():
                break
            self.inline()
            self.merge()
        self.types()

    def prepare(self):
        pass

    # ---- which values are written where they are used

    def scan(self):
        """Where every value is defined and used: positions count operations over the whole function."""
        self.defs, self.uses, self.at, self.effects, pos = collections.defaultdict(list), collections.defaultdict(list), {}, {}, 0
        for b in self.each():
            self.effects[b.key] = []
            for i, o in enumerate(b.ops):
                pos += 1
                self.at[pos] = b, i
                for w in [w for w, _ in o[1]] if o[0] == 'set' else list(o[4].values()) if o[0] == 'call' else o[3] if o[0] == 'raw' else []:
                    self.defs[w].append(pos)
                for e in flow.exprs(o):
                    for w in leaves(e, ('w',)):
                        self.uses[w].append((pos, b.key))
                if o[0] in ('st', 'call', 'raw', 'copy') or o[0] == 'set' and any(e[0] == 'cast' for _, e in o[1]):
                    self.effects[b.key].append(pos)
                    if o[0] == 'copy':
                        for e in o[2:]:
                            for w in leaves(e, ('w',)):
                                self.uses[w].append((pos, b.key))
            pos += 1
            todo = list(b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else [])
            while todo:
                for w in leaves(todo.pop(), ('w',)):
                    self.uses[w].append((pos, b.key))
                    if (v := self.fixed.get(w)) is not None:
                        todo += [v[1][1], *v[1][2]] if v[0] == 'call' else [v]

    def ints(self):
        """A float register that only carries a whole number is a whole number."""
        defs, plain = collections.defaultdict(list), set()

        def look(e, inside=False):
            if e[0] == 'w':
                if not inside:
                    plain.add(e)
                return
            for x in e[1:]:
                if isinstance(x, tuple):
                    look(x, e[0] == 'bits')
        for b in self.each():
            for o in b.ops:
                for w, e in o[1] if o[0] == 'set' else [(w, None) for w in (o[4].values() if o[0] == 'call' else o[3] if o[0] == 'raw' else [])]:
                    defs[w].append(e)
                for e in flow.exprs(o) + (o[2:] if o[0] == 'copy' else []):
                    look(e)
            for e in b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []:
                look(e)
        self.whole_ones = {w for w, es in defs.items() if w not in plain and w[1][0] != 'in' and w[1][2][0] in 'sG' and all(e and (e[0] == 'flt' or e[0] == 'ld' and e[1] == 'f') for e in es)}
        if not self.whole_ones:
            return

        def sub(e):
            if e[0] == 'bits' and e[1] in self.whole_ones:
                return e[1]
            return e if e[0] in ('w', 'c', 'dc', 'buf', 'k') else (e[0], *(sub(x) if isinstance(x, tuple) else x for x in e[1:]))
        for b in self.each():
            b.ops = [flow.mapped(o, sub) if o[0] != 'set' else ('set', [(w, (sub(e[1]) if e[0] == 'flt' else ('ld', 'w', sub(e[2]))) if w in self.whole_ones else sub(e)) for w, e in o[1]]) for o in b.ops]
            if b.cond:
                b.cond = [sub(e) for e in b.cond] if isinstance(b.cond, list) else sub(b.cond)

    def copies(self):
        """Several words loaded together and stored together: a struct is copied."""
        self.scan()
        for b in self.each():
            for i, o in enumerate(b.ops):
                if o[0] != 'set' or len(o[1]) < 2 or not all(e[0] == 'ld' and e[1] == 'w' and len(self.defs[w]) == 1 and len(self.uses[w]) == 1 for w, e in o[1]):
                    continue
                n, src = len(o[1]), o[1][0][1][2]
                if [e[2] for _, e in o[1]] != [plus(src, 4 * k) for k in range(n)]:
                    continue
                j = next((j for j in range(i + 1, min(i + 8, len(b.ops))) if b.ops[j][0] != 'set'), None)
                if j is None or [(x[0], x[1], x[-1]) for x in b.ops[j:j + n]] != [('st', 'w', w) for w, _ in o[1]]:
                    continue
                dst, roots = b.ops[j][2], set(leaves(src, ('w',)))
                if [x[2] for x in b.ops[j:j + n]] != [plus(dst, 4 * k) for k in range(n)] or any(w in roots for x in b.ops[i:j] if x[0] == 'set' for w, _ in x[1]):
                    continue
                b.ops[i] = ('set', [])
                b.ops[j:j + n] = [('copy', n, dst, src)] + [('set', [])] * (n - 1)
            b.ops = [o for o in b.ops if o != ('set', [])]

    def inline(self):
        self.scan()
        self.value = dict(self.fixed)                                       # value -> its expression, or ('call', operation)

        def roots(es):
            out, todo = set(), list(es)
            while todo:
                for w in leaves(todo.pop(), ('w',)):
                    if w not in out:
                        out.add(w)
                        v = self.value.get(w)
                        if v is not None:
                            todo += [v[1][1], *v[1][2]] if v[0] == 'call' else [v]
            return out

        def unclean(e):
            return dirty(e) or any(v[0] == 'call' or dirty(v) for v in (self.value.get(w) for w in roots([e])) if v is not None)
        single = lambda w: len(self.defs.get(w, ())) + (w[1][0] == 'in') <= 1
        for pos in sorted(self.at):
            b, i = self.at[pos]
            o = b.ops[i]
            effects = self.effects[b.key]
            if o[0] == 'set':
                for w, e in o[1]:
                    us = self.uses.get(w, [])
                    if not us:
                        self.value[w] = e
                        continue
                    if len(self.defs[w]) != 1 or w[1][0] == 'in' or 'plain' in self.policy and dirty(e):
                        continue
                    rs = roots([e])
                    if w in rs:
                        continue
                    near, last = all(k == b.key for _, k in us), max(q for q, _ in us)
                    kept = near and last > pos and min(q for q, _ in us) > pos and not any(pos <= q <= last and not (q == last and self.at.get(q, (0, 0))[0] and True) for x in rs for q in self.defs.get(x, ()))
                    if unclean(e):
                        ok = len(us) == 1 and near and kept and not any(pos < q < last for q in effects)
                    else:
                        ok = (kept or all(single(x) for x in rs)) and (len(us) == 1 or weight(self.open(e)) <= 3 and e[0] not in ('/', '%', 'f/', 'd/', 'sel'))
                    if ok:
                        self.value[w] = e
            elif o[0] == 'call':
                got = list(self.got(o).values())
                if len(got) == 1 and list(self.got(o))[0] in (('r', 0), ('s', 0)) and len(self.defs[got[0]]) == 1 and len(us := self.uses[got[0]]) == 1 and us[0][1] == b.key:
                    last = us[0][0]
                    if last > pos and not any(pos < q < last for q in effects) and not any(pos < q <= last for x in roots([o[1], *o[2]]) for q in self.defs.get(x, ()) if q < last):
                        self.value[got[0]] = ('call', o, pos)
        # A call that moved mustn't pass anything that reads memory, nor share an expression with it.
        while True:
            wrong = None
            for w, v in self.value.items():
                if v[0] != 'call' or not self.uses.get(w) or w in self.fixed:
                    continue
                last = self.final(w)
                b, _ = self.at[v[2]]
                for q in range(v[2] + 1, last):
                    x = self.at.get(q)
                    if x and x[0] is b and self.shown(x[0].ops[x[1]]) and any(self.touches(e) for e in flow.exprs(x[0].ops[x[1]])):
                        wrong = w
                x = self.at.get(last)
                es = (flow.exprs(x[0].ops[x[1]]) if x[0].ops[x[1]][0] != 'st' else [x[0].ops[x[1]][3]]) if x else b.cond if isinstance(b.cond, list) else [b.cond]
                if sum(self.touches(e, True) for e in es) > 1:
                    wrong = w
            if wrong is None:
                break
            del self.value[wrong]

    def got(self, o):
        """The results of a call that something uses: {register: value}. The rest is what the call happened to leave."""
        sig = self.target(o[1])[1]
        return {r: w for r, w in o[4].items() if self.uses.get(w) and (not sig or sig[2] & BIT[r])}

    def final(self, w):
        """The position where a value that is written in place ends up."""
        for _ in range(200):
            q = self.uses[w][0][0]
            x = self.at.get(q)
            if not x:
                return q
            o = x[0].ops[x[1]]
            up = next((v for v, e in o[1] if w in leaves(e, ('w',)) and v in self.value and self.uses.get(v)), None) if o[0] == 'set' else \
                next((v for v in o[4].values() if v in self.value and self.uses.get(v)), None) if o[0] == 'call' else None
            if up is None:
                return q
            w = up
        return q

    def shown(self, o):
        """Whether an operation becomes a statement."""
        if o[0] == 'set':
            return any(w not in self.value for w, _ in o[1])
        return not (o[0] == 'call' and any(w in self.value and self.uses.get(w) for w in o[4].values()))

    def touches(self, e, count=False):
        """How often an expression reads memory or calls (what is in a call's arguments comes before it anyway)."""
        n = 0
        for x in walk(e):
            if x[0] in ('ld', 'cast'):
                n += 1
            elif x[0] == 'w' and (v := self.value.get(x)) is not None:
                n += 1 if v[0] == 'call' else self.touches(v, count)
        return n

    def open(self, e):
        def sub(x):
            v = self.value.get(x) if x[0] == 'w' else None
            return x if v is None else ('w', x[1]) if v[0] == 'call' else rebuild(v, sub)
        return rebuild(e, sub)

    # ---- conditions

    def quiet(self, b):
        return not any(self.shown(o) for o in b.ops)

    def merge(self):
        """Two tests that lead to the same place are one with && or ||."""
        for b in self.each():
            if b.term[0] == 'if':
                b.cond = self.open(b.cond)
        changed = True
        while changed:
            changed = False
            for k in list(self.order):
                a = self.blocks.get(k)
                while a and a.term[0] == 'if':
                    _, _, t, f = a.term
                    done = True
                    for x, other, yes in ((t, f, True), (f, t, False)):
                        b = self.blocks[x]
                        if b is a or b.term[0] != 'if' or len(b.preds) != 1 or not self.quiet(b) or t == f or x == self.order[0]:
                            continue
                        _, _, t2, f2 = b.term
                        ca = a.cond if yes else negate(a.cond)
                        if other == f2 and t2 != f2:
                            a.cond, a.term = ('&&', ca, b.cond), ('if', '', t2, f2)
                        elif other == t2 and t2 != f2:
                            a.cond, a.term = ('||', negate(ca), b.cond), ('if', '', t2, f2)
                        else:
                            continue
                        for o in b.ops:                                     # what the second test calls stays a part of it
                            for w in [w for w, _ in o[1]] if o[0] == 'set' else o[4].values():
                                if w in self.value:
                                    self.fixed[w] = self.value[w]
                        del self.blocks[x]
                        flow.preds(self.blocks)
                        done, changed = False, True
                        break
                    if done:
                        break
            self.order = [k for k in self.order if k in self.blocks]
        self.order = flow.reach(self.blocks)

    def select(self):
        """Two ways to set the same value are one expression with ?: ."""
        found = False

        def only(k, b):
            """(value, expression) if that is all that a block does before it goes on."""
            x = self.blocks[k]
            if len(x.preds) != 1 or x.term[0] != 'go' or x is b or x.term[1] == k:
                return None
            sets = [(w, e) for o in x.ops if self.shown(o) for w, e in (o[1] if o[0] == 'set' else [(None, None), (None, None)]) if w not in self.value]
            if len(sets) != 1 or sets[0][0] is None:
                return None
            e = self.open(sets[0][1])
            return None if any(y[0] == 'w' and self.value.get(y) for y in walk(e)) or weight(e) > 24 else (sets[0][0], e, x.term[1])
        for k in list(self.order):
            b = self.blocks.get(k)
            if not b or b.term[0] != 'if' or any(y[0] == 'w' and self.value.get(y) for y in walk(b.cond)):
                continue
            _, _, t, f = b.term
            p, q = only(t, b), only(f, b)
            if (p and p[2] == f or q and q[2] == t) and self.checked(b, p if p and p[2] == f else q, p and p[2] == f):
                found = True
                continue
            if p and q and p[0] == q[0] and p[2] == q[2] and p[2] not in (t, f):
                w, to, gone = p[0], p[2], (t, f)
                e = indexed(b.cond, p[1], q[1]) or ('sel', b.cond, p[1], q[1])
            elif p and p[2] == f or q and q[2] == t:                         # x = a; if (c) x = b;
                one = p if p and p[2] == f else q
                w, to, gone = one[0], one[2], (t if one is p else f,)
                i = next((i for i in range(len(b.ops) - 1, -1, -1) if self.shown(b.ops[i])), None)
                if i is None or b.ops[i][0] != 'set' or [v for v, _ in b.ops[i][1] if v not in self.value] != [w]:
                    continue
                first = self.open(dict(b.ops[i][1])[w])
                if w in leaves(b.cond, ('w',)) or w in leaves(one[1], ('w',)) or w in leaves(first, ('w',)) or any(y[0] == 'w' and self.value.get(y) for y in walk(first)):
                    continue
                b.ops[i] = ('set', [(v, x) for v, x in b.ops[i][1] if v != w])
                e = ('sel', b.cond, one[1], first) if one is p else ('sel', b.cond, first, one[1])
                e = indexed(*e[1:]) or e
            else:
                continue
            for x in gone:
                b.ops += [o for o in self.blocks[x].ops if o[0] == 'set' and not self.shown(o)]
                del self.blocks[x]
            b.ops.append(('set', [(w, tidied(e) if e[0] == 'sel' else e)]))
            b.term, b.cond, found = ('go', to), None, True
            flow.preds(self.blocks)
            self.order = [x for x in self.order if x in self.blocks]
        for k in list(self.order):                                          # if (c) w = a;  v = c ? f(w) : b;
            b = self.blocks.get(k)
            p = only(b.term[2], b) if b and b.term[0] == 'if' and not any(y[0] == 'w' and self.value.get(y) for y in walk(b.cond)) else None
            if not p or p[2] != b.term[3]:
                continue
            us = [u for u in self.uses[p[0]] if u[1] != k]
            before, set_ = [u[0] for u in self.uses[p[0]] if u[1] == k], [q for q in self.defs[p[0]] if q in self.at and self.at[q][0] is b]
            if len(us) != 1 or us[0][1] != p[2] or us[0][0] not in self.at or before and (not set_ or min(before) <= min(set_)):
                continue
            j, i = self.at[us[0][0]]
            o, w = j.ops[i], p[0]
            hit = [n for n, (_, e) in enumerate(o[1]) if w in leaves(e, ('w',))] if o[0] == 'set' else []
            if len(hit) != 1 or any(self.shown(x) for x in j.ops[:i]):
                continue
            v, e = o[1][hit[0]]
            if e[0] != 'sel' or self.open(e[1]) != b.cond or w in leaves(e[1], ('w',)) or w in leaves(e[3], ('w',)):
                continue
            j.ops[i] = ('set', [(x, y) if n != hit[0] else (v, ('sel', e[1], rebuild(e[2], lambda y: p[1] if y == w else y), e[3])) for n, (x, y) in enumerate(o[1])])
            gone = b.term[2]
            b.ops += [x for x in self.blocks[gone].ops if x[0] == 'set' and not self.shown(x)]
            b.term, b.cond, found = ('go', p[2]), None, True
            del self.blocks[gone]
            flow.preds(self.blocks)
            self.order = [x for x in self.order if x in self.blocks]
        if found:
            self.joined()
        return found

    def checked(self, b, one, then):
        """p = array; if (i < n) p += i; is p = array + (i < n ? i : 0)."""
        w, e, to = one
        i = next((i for i in range(len(b.ops) - 1, -1, -1) if b.ops[i][0] == 'set' and any(v == w for v, _ in b.ops[i][1])), None)
        if i is None or w in leaves(b.cond, ('w',)):
            return False
        first = self.open(dict(b.ops[i][1])[w])
        if w in leaves(first, ('w',)) or any(x[0] == 'ld' for x in walk(first)) or any(len(self.defs.get(v, ())) > 1 for v in leaves(first, ('w',))):
            return False
        if any(w in leaves(self.open(x), ('w',)) for o in b.ops[i + 1:] for x in flow.exprs(o)):
            return False
        e = self.open(rebuild(e, lambda y: first if y == w else y))
        new = indexed(b.cond, e, first) if then else indexed(b.cond, first, e)
        if not new or any(y[0] == 'w' and self.value.get(y) for y in walk(new)):
            return False
        b.ops[i] = ('set', [(v, x) for v, x in b.ops[i][1] if v != w])
        gone = b.term[2] if then else b.term[3]
        b.ops += [o for o in self.blocks[gone].ops if o[0] == 'set' and not self.shown(o)]
        del self.blocks[gone]
        b.ops.append(('set', [(w, new)]))
        b.term, b.cond = ('go', to), None
        flow.preds(self.blocks)
        self.order = [x for x in self.order if x in self.blocks]
        return True

    def joined(self):
        """What follows a block and nothing else is part of it."""
        for k in list(self.order):
            b = self.blocks.get(k)
            while b and b.term[0] == 'go' and (n := self.blocks[b.term[1]]) is not b and len(n.preds) == 1 and n.key != self.order[0]:
                b.ops, b.term, b.cond = b.ops + n.ops, n.term, n.cond
                del self.blocks[n.key]
                flow.preds(self.blocks)
                self.order = [x for x in self.order if x in self.blocks]

    # ---- types and names

    def etype(self, e):
        k = e[0]
        if k == 'w':
            return self.kind(e)
        if k == 'ld':
            return e[1] if e[1] in 'fd' else 'i'
        if k == 'sel':
            return self.etype(e[2])
        return 'f' if k in FLOATS else 'd' if k in DOUBLES else 'l' if k in LONGS else 'i'

    def kind(self, w):
        if w not in self.kinds:
            r = w[1][2]
            self.kinds[w] = 'i' if w in self.whole_ones else {'s': 'f', 'D': 'd'}.get(r[0], 'i')
            if w in self.whole_ones:
                return 'i'
            if r[0] == 'G':
                es = [e for p in self.defs.get(w, ()) for v, e in self.at[p][0].ops[self.at[p][1]][1] if v == w]
                self.kinds[w] = 'd' if any(self.etype(e) == 'd' for e in es) else 'f'
        return self.kinds[w]

    def types(self):
        self.kinds, self.names, taken = {}, {}, collections.Counter()
        params, floats, stack = self.sig[0] & 15, self.sig[0] >> 4, self.sig[1]
        self.params = [('r', i) for i in range(params.bit_length())] + [('s', i) for i in range(floats.bit_length())] + [('k', 4 * i) for i in range(stack)]
        for w in sorted(set(self.uses) | set(self.defs), key=lambda w: (w[1][0] != 'in', str(w[1]))):
            r = w[1][2]
            if r == 'gone':
                raise Hard('half of a double')
            if w[1][0] == 'in' and r in self.params:
                self.names[w] = self.param(r)
                continue
            base = {'r': f'r{r[1]}', 's': f'x{r[1]}', 'D': f'd{r[1]}', 'F': 't', 'G': 'y'}.get(r[0]) or f'v{abs(r[1]):x}'
            taken[base] += 1
            self.names[w] = base + ('' if taken[base] == 1 else f'_{taken[base]}')
        self.asfloat = set()
        self.floats()

    def floats(self):
        """A stack slot or register that only ever holds floats is one."""
        seen, asked = collections.defaultdict(lambda: [0, 0]), collections.Counter()

        def look(e, inside=False):
            if e[0] == 'w':
                seen[e][inside] += 1
            elif e[0] == 'cond' and e[2] == 'cmp' and e[3][0] == 'w' and e[4][0] == 'c' and self.float_limit(e[1], e[4][1]):
                asked[e[3]] += 1                                            # compared with a number as if both were whole
                return
            for x in e[1:]:
                if isinstance(x, tuple) and e[0] != 'w':
                    look(x, e[0] == 'flt')
        goes = collections.defaultdict(set)
        for b in self.each():
            for o in b.ops:
                if o[0] == 'st' and o[1] == 'w' and self.float_place(o[2]):  # its new place says what it is
                    look(self.open(o[2]))
                    look(self.open(o[3]), True)
                    continue
                if o[0] == 'set':
                    for v, e in o[1]:
                        if v in self.value:                                 # seen where it is used
                            continue
                        e = self.open(e)
                        if e[0] == 'w' and self.kind(v) == 'i':             # goes on under another name
                            goes[e].add(v)
                        else:
                            look(e)
                    continue
                for e in flow.exprs(o):
                    look(self.open(e))
            for e in b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []:
                look(self.open(e))
        some, froms = set(), {}
        for w in {**seen, **asked, **goes, **{v: 0 for vs in goes.values() for v in vs}}:
            if not seen.get(w, (0, 0))[0] and w not in self.value and w[1][0] != 'in' and self.kind(w) == 'i':
                es = [e if e[0] in ('bits', 'c') else self.open(e) for p in self.defs.get(w, ()) for v, e in (self.at[p][0].ops[self.at[p][1]][1] if self.at[p][0].ops[self.at[p][1]][0] == 'set' else [(w, ('x',))]) if v == w]
                if es and all(e[0] in ('bits', 'c', 'w') or e[0] == 'ld' and e[1] == 'w' for e in es):
                    some.add(w)
                    froms[w] = es
        while bad := {w for w in some if goes.get(w, set()) - some or any(e[0] == 'w' and e not in some and e not in self.asfloat for e in froms[w])}:
            some -= bad
        while some:                                                         # those that pass on to each other are one: something has to say that it is a float
            one, todo = set(), [some.pop()]
            while todo:
                w = todo.pop()
                one.add(w)
                near = (goes.get(w, set()) | {e for e in froms[w] if e[0] == 'w'}) & some
                some -= near
                todo += near
            used = any(seen.get(w, (0, 0))[1] for w in one)
            if (used or any(asked[w] for w in one)) and (used or any(e[0] == 'bits' or e[0] == 'ld' and self.float_place(e[2]) for w in one for e in froms[w])):
                self.asfloat |= one

    @staticmethod
    def float_limit(cc, v):
        """How a float is compared with a number when the compiler compares their words: signed above zero, unsigned below."""
        if 0x00800000 <= v < 0x7F800000:
            return {'gt': '>', 'ge': '>=', 'lt': '<', 'le': '<='}.get(cc)
        if 0x80800000 <= v < 0xFF800000:
            return {'hi': '<', 'cs': '<=', 'cc': '>', 'ls': '>='}.get(cc)

    def float_place(self, a):
        return False

    @staticmethod
    def param(r):
        return f'a{r[1]}' if r[0] == 'r' else f'f{r[1]}' if r[0] == 's' else f'a{4 + r[1] // 4}'

    # ---- text

    read = False                                                            # short, for reading, instead of C++ for the compiler

    def num(self, v, wide=False):
        if self.read:
            g = self.game
            if BSS_END > v >= RODATA or v in g.at or v & 1 and v & ~1 in g.at:
                t = g.text(v) if v < g_data() else None
                return f'"{t}"'.replace('\n', '\\n') if t and len(t) > 2 else '&' + g.name_of(v)
            if BASE < v < TEXT_END and (t := g.text(v)) and len(t) > 2:
                return f'"{t}"'.replace('\n', '\\n')
            if 0x3A000000 < v & 0x7FFFFFFF < 0x4C000000 and v & 0xFFF == 0 or v in FLOATY:
                return floated(v) or hex(v)
        return self.digits(v, wide)

    @staticmethod
    def digits(v, wide=False):
        s = (v ^ 1 << 31) - (1 << 31)
        return str(s) if -10 < s < 10 else hex(s) if -0x10000 < s < 0 else f'0x{v:X}' if v < 1 << 31 or not wide else f'(s32)0x{v:X}'

    def x(self, e, need=0):
        s, p = self.text(e)
        return f'({s})' if p < need else s

    def unsigned(self, e):
        return e[0] in ('>>u', '/u', '%u') or e[0] in ('+', '-', '*', '/', '%', '&', '|', '^', 'neg', 'not') and any(self.unsigned(x) for x in e[1:]) or e[0] in ('<<', '>>') and self.unsigned(e[1]) \
            or e[0] == 'sel' and any(self.unsigned(x) for x in e[2:]) or e[0] == 'w' and (v := self.value.get(e)) is not None and v[0] != 'call' and self.unsigned(v)

    def signed(self, e, need=0):
        return f'(s32){self.x(e, 14)}' if self.unsigned(e) and not self.read else self.x(e, need)

    def u(self, e, need=11):
        return self.x(e, 14) if e[0] == 'c' and e[1] < 1 << 31 and not self.read else self.x(e, need) if self.read else f'(u32){self.x(e, 14)}'

    def mem(self, size, a):
        a = fold(a)
        base, off = (a[1], a[2][1]) if a[0] == '+' and a[2][0] == 'c' else (a, 0)
        t = CTYPE[size]
        if base[0] == 'c':
            v = base[1] + off & M32
            return (f'{t if size != "w" else ""}[{self.game.name_of(v) or hex(v)}]' if self.read else f'at<{t}>(0x{v:X})'), 15
        so = (off ^ 1 << 31) - (1 << 31)
        if self.read:
            if off > 0x100000 and so > 0:
                return f'{t if size != "w" else ""}[{self.game.name_of(off) or hex(off)} + {self.x(base, 12)}]', 15
            if base[0] in ('w', 'ld', 'buf'):
                b = self.x(base, 15) if base[0] != 'buf' else self.buffer(base[1])
                return f'{b}->{SHORT[size]}{so:X}' if so >= 0 else f'{b}->{SHORT[size]}m{-so:X}', 15
            return f'{t if size != "w" else ""}[{self.x(a)}]', 15
        if base[0] == 'buf':
            return f'field<{t}>({self.buffer(base[1])}, {so})', 15
        return f'field<{t}>({self.signed(base)}, {self.num(off, True)})', 15

    @staticmethod
    def buffer(off):
        return f'b{-off:x}' if off < 0 else 'args'

    def mask(self, e):
        """A constant that bits are taken or counted with: a number, even if something lies at the address with its value."""
        s = self.digits(e[1])
        return f'({s})' if s[0] == '-' else s

    def text(self, e):
        k, read = e[0], self.read
        if k == 'w':
            v = self.value.get(e)
            if v is None:
                return self.names[e], 15
            if v[0] != 'call':
                return self.text(self.open(v))
            s, ty = self.calltext(v[1])[0], self.rtype(self.declares(v[1], self.got(v[1])))
            return (s, 15) if ty in ('s32', 'f32') or self.read else (f'(s32){s}', 14) if ty == 's64' else (f'{s}.v[0]', 15)
        if k == 'c':
            s = self.num(e[1], True)
            return s, 15 if s[0] != '-' and s[0] != '(' else 14
        if k == 'dc':
            import struct
            return repr(struct.unpack('<d', struct.pack('<Q', e[1]))[0]), 14
        if k == 'ld':
            return self.mem(e[1], e[2])
        if k == 'buf':
            return (self.buffer(e[1]), 15) if read else (f'(s32){self.buffer(e[1])}', 14)
        if k == 'sel' and e[1][0] == 'cond' and e[1][1:3] == ('cc', 'cmp') and e[3] == c(0) and self.open(e[1][3]) == self.open(e[2]):
            return f'safeIndex({self.signed(e[2])}, {self.num(e[1][4][1])})', 15
        if k == 'sel':
            s = [self.fl(x, 4) if self.etype(e) in 'fd' else self.signed(x, 4) for x in e[2:]]
            return f'{(lambda t: t[0] if t[1] > 3 else "(" + t[0] + ")")(self.condition(e[1]))} ? {s[0]} : {s[1]}', 3
        if k in ('+', '-', '<<') and (m := product(e)):
            return f'{self.x(m[0], 13)} * {self.num(m[1])}', 13
        if k == '+' and e[2][0] == 'c':
            v = (e[2][1] ^ 1 << 31) - (1 << 31)
            if read and 0x100000 <= e[2][1] < BSS_END:
                return f'{self.x(e[2], 12)} + {self.x(e[1], 12)}', 12
            return f'{self.signed(e[1], 12)} {"-" if v < 0 else "+"} {self.num(abs(v))}', 12
        if k in BINARY:
            p = BINARY[k]
            wide = k in ('/', '%', '>>')
            a, b = (self.mask(q) if q[0] == 'c' and k not in ('+', '-') else self.signed(q, r) if wide else self.x(q, r) for q, r in ((e[1], p), (e[2], p + 1)))
            return f'{a} {k} {b}', p
        if k in ('/u', '%u', '>>u'):
            return f'{self.u(e[1], 13 if k != ">>u" else 11)} {k if read else k[:-1]} {self.u(e[2], 14) if k != ">>u" else self.x(e[2], 12)}', 13 if k != '>>u' else 11
        if k in ('<<r', '>>r', '>>ur', 'rorr', 'ror'):
            if read and k != 'rorr' and k != 'ror':
                return f'{self.x(e[1], 11)} {k[:-1]} {self.x(e[2], 12)}', 11
            return f'{dict(zip(("<<r", ">>r", ">>ur", "rorr", "ror"), ("lsl", "asr", "lsr", "ror", "ror")))[k]}({self.x(e[1])}, {self.x(e[2])})', 15
        if k in ('neg', 'not'):
            return ('-' if k == 'neg' else '~') + (self.mask(e[1]) if e[1][0] == 'c' else self.x(e[1], 15)), 14
        if k in ('u8', 's8', 'u16', 's16'):
            return f'({k}){self.x(e[1], 14)}', 14
        if k == 'mulw':
            return f'(s32)((s64){self.signed(e[1], 14)} * {self.signed(e[2], 14)} >> 16)', 14
        if k == 'cond':
            s, p = self.condition(e)
            return f'({s})', 15
        if k in ('f+', 'f-', 'f*', 'f/', 'd+', 'd-', 'd*', 'd/'):
            p = BINARY[k[1]]
            return f'{self.fl(e[1], p)} {k[1]} {self.fl(e[2], p + 1)}', p
        if k in ('fneg', 'dneg'):
            return '-' + self.fl(e[1], 15), 14
        if k in ('fabs', 'dabs', 'fsqrt', 'dsqrt'):
            return f'{k[1:] if read else "__builtin_" + ("f" if k[1] == "a" else "") + k[1:] + ("f" if k[0] == "f" else "")}({self.fl(e[1])})', 15
        if k in ('i2f', 'u2f', 'i2d', 'u2d'):
            return f'({"f32" if k[2] == "f" else "f64"}){self.signed(e[1], 14) if k[0] == "i" else "(u32)" + self.x(e[1], 14)}', 14
        if k in ('f2i', 'f2u'):
            return (f'({"s32" if k[2] == "i" else "u32"}){self.fl(e[1], 14)}', 14) if read else (f'{"toInt" if k[2] == "i" else "toUInt"}({self.fl(e[1])})', 15)
        if k in ('d2i', 'd2u'):
            return f'({"s32" if k[2] == "i" else "s32)(u32"}){self.fl(e[1], 14)}', 14
        if k in ('f2d', 'd2f'):
            return f'({"f64" if k[2] == "d" else "f32"}){self.fl(e[1], 14)}', 14
        if k == 'flt':
            if e[1][0] == 'c' and floated(e[1][1]):
                s = floated(e[1][1])
                return s, 14 if s[0] == '-' else 15
            if e[1] in self.asfloat:
                return self.names[e[1]], 15
            if e[1][0] == 'ld' and e[1][1] == 'w':
                return self.mem('f', e[1][2])
            return f'flt({self.x(e[1])})', 15
        if k == 'bits' and e[1][0] == 'flt':
            return self.text(e[1][1])
        if k == 'bits':
            return f'bits({self.fl(e[1])})', 15
        if k in ('lo', 'hi'):
            return (f'(s32)({self.x(e[1])})' if k == 'lo' else f'(s32)(({self.x(e[1])}) >> 32)'), 14
        if k in ('smul', 'umul'):
            return f'(s64){self.signed(e[1], 14)} * {self.signed(e[2], 14)}' if k == 'smul' else f'(s64)((u64)(u32){self.x(e[1], 14)} * (u32){self.x(e[2], 14)})', 13 if k == 'smul' else 14
        if k in ('add64', 'sub64'):
            return f'{self.x(e[1], 12)} {"+" if k[0] == "a" else "-"} {self.x64(e[2])}', 12
        if k == 'join':
            return (f'(u32){self.x(e[1], 14)}', 14) if e[2] == c(0) and read else (f'join({self.x(e[1])}, {self.x(e[2])})', 15)
        if k in ('div64', 'mod64'):
            return f'{self.x(e[1], 13)} {"/" if k[0] == "d" else "%"} {self.x(e[2], 14)}', 13
        if k in ('div64u', 'mod64u'):
            return f'(s64)((u64){self.x(e[1], 14)} {"/" if k[0] == "d" else "%"} (u64){self.x(e[2], 14)})', 14
        if k in ('f2l', 'f2ul'):
            return f'({"s64" if k == "f2l" else "u64"}){self.fl(e[1], 14)}' if read else f'__aeabi_{k}z({self.x(fold(("bits", e[1])))})', 14 if read else 15
        if k in ('l2f', 'ul2f'):
            return f'(f32){self.x(e[1], 14)}' if read else f'flt(__aeabi_{k}({self.x(e[1])}))', 14 if read else 15
        if k in ('ssat', 'usat'):
            return f'{k}<{e[1][1]}>({self.x(e[2])})', 15
        if k == 'tls' or k == 'fpscr':
            return k + '()', 15
        if k in ('clz', 'rev', 'rev16', 'revsh', 'qadd', 'qsub', 'qdadd', 'qdsub', 'mkd', 'dlo', 'dhi'):
            return f'{k}({", ".join(self.x(y) for y in e[1:])})', 15
        raise Hard(f'no text for {k}')

    def x64(self, e):
        return str(e[1]) if e[0] == 'c' else self.x(e, 13)

    def fl(self, e, need=0):
        """Text of a float or double."""
        if e in self.asfloat:
            return self.names[e]
        if self.etype(e) == 'i':
            return self.x(('flt', e), need)
        return self.x(e, need)

    def target(self, t):
        """(text of what is called, its signature or None)."""
        if t[0] == 'c':
            a = t[1] & ~1
            what = self.game.helpers.get(a)
            sig = {'copy': [7, 0, 0], 'set': [7, 0, 0], 'set_eabi': [7, 0, 0], 'clear': [3, 0, 0]}.get(what) or self.sigs.get(a)
            return (CALLED.get(what) if self.read and what in CALLED else self.game.name_of(a) or f'func_{a:08X}') if self.read else f'func_{a:08X}', sig
        return None, None

    def rtype(self, m):
        fs = max([i + 1 for i in range(4) if m & BIT[('s', i)]], default=0)
        return ['', 'f32', 'F2', 'F3', 'F4'][fs] if fs and not m & 1 else 's64' if m & 2 else 's32' if m & 1 else 'void'

    def calltext(self, o):
        _, t, args, res, regs = o
        t = self.open(t)
        args = [self.open(a) for a in args]
        name, sig = self.target(t)
        kinds = [self.etype(a) for a in args]
        ts = [self.fl(a) if k in 'fd' else self.signed(a) for a, k in zip(args, kinds)]
        got = sum(BIT[r] for r in self.got(o))
        if name:
            r = self.rtype(sig[2] if sig else got)
            proto = r, [('f32' if k == 'f' else 's32') for k in kinds]
            if self.called.setdefault(name, proto) != proto and not self.read:
                return f'(({r} (*)({", ".join(proto[1])})){name})({", ".join(ts)})', 15
            return f'{name}({", ".join(ts)})', 15
        r = self.rtype(got)
        if self.read:
            if t[0] == 'ld':
                a, off = (t[2][1], t[2][2][1]) if t[2][0] == '+' and t[2][2][0] == 'c' else (t[2], 0)
                if a[0] == 'ld' and args and a[2] == args[0]:
                    return f'{ts[0] if args[0][0] in ("w", "ld") else "(" + ts[0] + ")"}->v{off:02X}({", ".join(ts[1:])})', 15
            return f'(*{self.x(t, 14)})({", ".join(ts)})', 15
        return f'(({r} (*)({", ".join("f32" if k == "f" else "s32" for k in kinds)}))({self.x(t)}))({", ".join(ts)})', 15

    def condition(self, k):
        """(text, precedence)."""
        if k[0] in ('&&', '||'):
            p = 5 if k[0] == '&&' else 4
            s = [self.condition(y) for y in k[1:]]
            return f' {k[0]} '.join(f'({t})' if q < p or q != p and q < 6 else t for t, q in s), p
        _, cc, kind, a, b = k
        a, b = self.open(a), self.open(b)
        if kind == 'f':
            op = {'eq': '==', 'ne': '!=', 'gt': '>', 'ge': '>=', 'mi': '<', 'cc': '<', 'ls': '<='}.get(cc)
            if op:
                return f'{self.fl(a, 11)} {op} {self.fl(b, 11)}', 10
            op = {'lt': '>=', 'le': '>', 'hi': '<=', 'cs': '<', 'pl': '<'}.get(cc)
            if op and self.read:
                op = {'>=': '<', '>': '<=', '<=': '>', '<': '>='}[op]
                return f'{self.fl(a, 11)} {op} {self.fl(b, 11)}', 10
            if op:
                return f'!({self.fl(a, 11)} {op} {self.fl(b, 11)})', 14
            if cc in ('vs', 'vc'):
                x, y = self.fl(a, 11), self.fl(b, 11)
                return (f'{x} != {x} || {y} != {y}', 4) if cc == 'vs' else (f'{x} == {x} && {y} == {y}', 5)
            raise Hard('a float comparison for ' + cc)
        if kind == 's':
            if cc in ('cs', 'cc'):
                return f'{self.x(b, 10)} {"!=" if cc == "cs" else "=="} 0', 9
            if cc in ('hi', 'ls'):
                raise Hard('hi after a test')
            return f'{self.signed(a, 11 if cc not in ("eq", "ne") else 10)} {CMP.get({"mi": "lt", "pl": "ge"}.get(cc, cc)) or bad(cc)} 0', 9 if cc in ('eq', 'ne') else 10
        if kind == 'cmn' and b[0] == 'c' and b[1] not in (0, 1 << 31):
            kind, b = 'cmp', c(-b[1])
        if kind in ('adds', 'cmn'):
            t = fold(('+', a, b))
            if cc in ('eq', 'ne', 'mi', 'pl'):
                return self.condition(('cond', cc, 's', t, c(0)))
            if cc in ('cs', 'cc'):
                return f'(u32)({self.x(t)}) {"<" if cc == "cs" else ">="} (u32){self.x(b, 14)}', 10
            if cc in ('lt', 'ge', 'gt', 'le'):
                return f'(s64){self.signed(a, 14)} + {self.signed(b, 13)} {CMP[cc]} 0', 10
            raise Hard(cc + ' after an addition')
        if cc in ('eq', 'ne') and a[0] == '+' and a[2] == b:                 # x + n == n
            a, b = a[1], c(0)
        if cc in ('mi', 'pl'):
            return self.condition(('cond', cc, 's', fold(('-', a, b)), c(0)))
        if cc in ('eq', 'ne'):
            return f'{self.signed(a, 10)} {CMP[cc]} {self.signed(b, 10)}', 9
        if cc in ('cs', 'cc', 'hi', 'ls'):
            return f'{self.u(a)} {CMP[cc]}{"u" if self.read else ""} {self.u(b)}', 10
        if cc in CMP:
            if self.read and a[0] == 'bits' and b[0] == 'c' and 0 < b[1] < 0x7F800000:       # floats compared as whole numbers
                return f'{self.fl(a[1], 11)} {CMP[cc]} {self.fl(("flt", b), 11)}', 10
            if self.read and a[0] == '+' and a[2] == b:
                a, b = a[1], c(0)
            return f'{self.signed(a, 11)} {CMP[cc]} {self.signed(b, 11)}', 10
        raise Hard('the overflow flag')

    def assign(self, w, s):
        self.assigned.add(w)
        n = self.names[w]
        m = re.match(re.escape(n) + r' ([+\-*&|^]|<<|>>) (.*)$', s)
        if m and not re.search(r' [+\-*&|^?<>=]', m[2]):
            return f'{n} {m[1]}= {m[2]};'
        return f'{n} = {s};'

    def value_text(self, w, e):
        if w in self.asfloat:
            return self.fl(e[1] if e[0] == 'bits' else e)
        return self.fl(e) if self.kind(w) in 'fd' else self.x(e)

    def statements(self, b):
        out = []
        for o in b.ops:
            if o[0] == 'set':
                todo = [(w, self.open(e)) for w, e in o[1] if w not in self.value]
                todo = [(w, e) for w, e in todo if e != w]
                order = []
                while todo:                                                 # all at once: what is still read comes first
                    k = next((k for k, (w, _) in enumerate(todo) if not any(w in leaves(e, ('w',)) for v, e in todo if v != w)), None)
                    if k is None:
                        w, e = todo[0]
                        self.temps += 1
                        t = f'q{self.temps}'
                        self.declared.append(({'f': 'f32', 'd': 'f64'}.get(self.kind(w), 's32') if w not in self.asfloat else 'f32', t))
                        out.append(f'{t} = {self.names[w]};')
                        fake = ('w', ('temp', 0, w[1][2], self.temps))
                        self.names[fake], self.kinds[fake] = t, self.kind(w)
                        if w in self.asfloat:
                            self.asfloat.add(fake)
                        todo = [(v, rebuild(x, lambda y: fake if y == w and v != w else y)) for v, x in todo]
                        continue
                    order.append(todo.pop(k))
                out += [self.assign(w, self.value_text(w, e)) for w, e in order]
            elif o[0] == 'st':
                a, v = self.open(o[2]), self.open(o[3])
                if v[0] in ('u8', 's8') and o[1] == 'u8' or v[0] in ('u16', 's16', 'u8') and o[1] == 'u16' and v[0] != 'u8':
                    v = v[1]
                p, size = None, o[1]
                if size == 'f' and v[0] == 'flt' and not (v[1][0] == 'c' and floated(v[1][1])) and v[1] not in self.asfloat:
                    size, v = 'w', v[1]
                if size == 'w' and v[0] == 'bits':
                    size, v = 'f', v[1]
                p = self.mem(size, a)[0]
                s = self.fl(v) if size in 'fd' else self.x(v)
                m = re.match(re.escape(p) + r' ([+\-*&|^]|<<) (.*)$', s)
                out.append(f'{p} {m[1]}= {m[2]};' if m and not re.search(r' [+\-*&|^?<>=]', m[2]) else f'{p} = {s};')
            elif o[0] == 'copy':
                out.append(f'copy<{o[1]}>({self.x(self.open(o[2]))}, {self.x(self.open(o[3]))});')
            elif o[0] == 'raw':
                s = re.sub(r'\{>(\d)\}', lambda m: self.names[o[3][int(m[1])]], o[1])
                self.assigned |= set(o[3])
                out.append(re.sub(r'\{(\d)\}', lambda m: self.x(self.open(o[2][int(m[1])])), s) + ';')
            elif o[0] == 'call':
                got = self.got(o)
                if any(w in self.value for w in got.values()):
                    continue
                s = self.calltext(o)[0]
                if not got:
                    out.append(s + ';')
                elif len(got) == 1 and (list(got)[0] in (('r', 0), ('s', 0))) and self.rtype(self.declares(o, got)) in ('s32', 'f32'):
                    out.append(self.assign(list(got.values())[0], self.returned(o, s, list(got.values())[0])))
                else:
                    self.temps += 1
                    t, ty = f'q{self.temps}', self.rtype(self.declares(o, got))
                    if ty in ('s32', 'f32', 'void'):
                        raise Hard('results of two kinds')
                    self.declared.append((ty, t))
                    out.append(f'{t} = {s};')
                    for r, w in got.items():
                        out.append(self.assign(w, self.cast(w, f'(s32){t}' if r == ('r', 0) else f'(s32)({t} >> 32)' if r == ('r', 1) else f'{t}.v[{r[1]}]')))
        return out

    def returned(self, o, s, w):
        return s

    def cast(self, w, s):
        return s

    def declares(self, o, got):
        t = self.open(o[1])
        s = self.sigs.get(t[1] & ~1) if t[0] == 'c' else None
        return s[2] if s else sum(BIT[r] for r in got)

    def result(self, b):
        rs = b.cond or []
        if not rs:
            return 'return;'
        ty = self.rtype(self.sig[2])
        es = [self.open(e) for e in rs]
        if ty == 's64' and len(es) > 1:
            return f'return join({self.x(es[0])}, {self.x(es[1])});'
        if ty in ('F2', 'F3', 'F4'):
            return f'return {ty}{{{", ".join(self.fl(e) for e in es)}}};'
        return f'return {self.fl(es[0]) if ty == "f32" else self.signed(es[0])};'

    def case(self, v, e):
        return v

    # ---- structure

    def structure(self):
        """The blocks as nested statements: dominators say what goes inside what."""
        order = self.order = flow.reach(self.blocks)
        num = {k: i for i, k in enumerate(order)}
        idom = {order[0]: order[0]}
        changed = True
        while changed:
            changed = False
            for k in order[1:]:
                new = None
                for p in self.blocks[k].preds:
                    if p.key in idom:
                        new = p.key if new is None else meet(idom, num, new, p.key)
                if idom.get(k) != new:
                    idom[k], changed = new, True

        def dominates(a, b):
            while num[b] > num[a]:
                b = idom[b]
            return a == b
        self.loops, self.rpo = {}, num
        for k in order:
            for t in self.blocks[k].next():
                if num[t] <= num[k]:
                    if not dominates(t, k):
                        return None                                         # two ways into a loop
                    body = self.loops.setdefault(t, {t})
                    stack = [k]
                    while stack:
                        x = stack.pop()
                        if x not in body:
                            body.add(x)
                            stack += [p.key for p in self.blocks[x].preds]
        self.kids, self.merges = collections.defaultdict(list), set()
        for k in order[1:]:
            self.kids[idom[k]].append(k)
            if sum(1 for p in set(p.key for p in self.blocks[k].preds) if num[p] < num[k]) > 1:
                self.merges.add(k)
        self.exits = {}
        for h, body in self.loops.items():                                  # what comes after a loop
            outs = [t for k in body for t in self.blocks[k].next() if t not in body and dominates(h, t)]
            good = [t for t in dict.fromkeys(outs) if not any(p.key not in body and num[p.key] < num[h] for p in self.blocks[t].preds)]
            if good:
                size = lambda t: (outs.count(t), sum(dominates(t, x) for x in order))
                best = max(good, key=lambda t: (size(t)[1] > 1 or size(t)[0] > 1, size(t)[1], size(t)[0]))
                self.exits[h] = best
                for v in self.kids.values():
                    if best in v:
                        v.remove(best)
        self.labels = set()
        out = self.tree(order[0], Ctx(None, None, None))
        return out

    def tree(self, k, ctx):
        if k in self.loops:
            after = self.exits.get(k)
            body = self.inner(k, Ctx(k, k, after or ctx.follow))                # a way out may also lead to what follows anyway
            out = [('label', k), ('loop', body)]
            if after:
                out += self.put(after, ctx)
            return out
        return [('label', k)] + self.inner(k, ctx)

    def put(self, k, ctx):
        self.placed.add(k)
        return self.tree(k, ctx)

    def inner(self, k, ctx):
        """A block and what it dominates."""
        kids = sorted((x for x in self.kids[k] if x in self.merges), key=self.rpo.get)
        out = []
        follows = kids[1:] + [ctx.follow]
        self.waiting |= set(kids)
        out += self.block(k, Ctx(kids[0] if kids else ctx.follow, ctx.cont, ctx.brk))
        for x, f in zip(kids, follows):
            out += self.put(x, Ctx(f, ctx.cont, ctx.brk))
        return out

    def block(self, k, ctx):
        b = self.blocks[k]
        out = [s for s in self.body[k]]
        t = b.term
        if t[0] == 'ret':
            return out + [self.result(b)]
        if t[0] == 'go':
            return out + self.goto(t[1], ctx)
        if t[0] == 'if':
            yes, no = self.goto(t[2], ctx), self.goto(t[3], ctx)
            cond = b.cond
            if yes and no and leaves_(no) and (not leaves_(yes) or size(no) < size(yes)):
                yes, no, cond = no, yes, negate(cond)
            if not yes:
                yes, no, cond = no, yes, negate(cond)
            if not yes:
                return out
            if leaves_(yes):
                return out + [('if', cond, yes, [])] + no
            return out + [('if', cond, yes, no)]
        groups = {}
        for v, x in enumerate(t[2]):
            groups.setdefault(x, []).append(v)
        cases = []
        inside = Ctx(ctx.follow, ctx.cont, ctx.follow)
        groups.setdefault(t[3], []).append(None)
        for x, vs in sorted(groups.items(), key=lambda g: (None in g[1], [v for v in g[1] if v is not None])):
            ls = self.goto(x, inside)
            if not leaves_(ls):
                ls = ls + ['break;']
            cases.append((vs, ls))
        return out + [('switch', b.cond, cases)]

    def goto(self, t, ctx):
        if t == ctx.follow:
            return []
        if t == ctx.cont:
            return ['continue;']
        if t == ctx.brk:
            return ['break;']
        if t in self.waiting or t in self.placed or t in self.exits.values() or t in self.active:
            b = self.blocks[t]
            if b.term[0] == 'ret' and not self.body[t] and t not in self.loops:
                return [self.result(b)]
            self.labels.add(t)
            return [('goto', t)]
        self.active.add(t)
        self.placed.add(t)
        return self.tree(t, ctx)

    def flat(self):
        """Every block with a label: for loops with two ways in."""
        out = []
        self.labels = set(self.order)
        for i, k in enumerate(self.order):
            b, nxt = self.blocks[k], self.order[i + 1] if i + 1 < len(self.order) else None
            out += [('label', k)] + self.body[k]
            t = b.term
            go = lambda x: [] if x == nxt else [('goto', x)]
            if t[0] == 'ret':
                out.append(self.result(b))
            elif t[0] == 'go':
                out += go(t[1])
            elif t[0] == 'if':
                out += [('if', b.cond, [('goto', t[2])], [])] + go(t[3])
            else:
                out.append(('switch', b.cond, [([v], [('goto', x)]) for v, x in enumerate(t[2])] + [([None], [('goto', t[3])])]))
        return out

    def write(self):
        """The function as lines of text."""
        self.called, self.declared, self.temps, self.assigned = {}, [], 0, set()
        self.waiting, self.placed, self.active, self.now = set(), set(), set(), 0
        self.body = {b.key: self.statements(b) for b in self.each()}
        self.active.add(self.order[0])
        tree = None if 'flat' in self.policy else self.structure()
        if tree is None:
            tree = self.flat()
        tree = self.counted(tidy(tree, self.labels))
        if self.rtype(self.sig[2]) == 'void':
            tree = self.counted(tidy(drop_return(tree), self.labels))
        lines = self.lines(tree, 1)
        a = self.f.addr
        ps, first = [], []
        based = {('r', i) for i in range(4) if pointers().get(a, 0) >> i & 1} | self.based()
        for r in self.params:
            n = self.param(r)
            if r[0] == 's':
                ps.append(f'f32 {n}')
            elif r in based and not self.read:
                ps.append(f'void* p{n[1:]}')
                first.append(f'    s32 {n} = (s32)p{n[1:]};')
            else:
                ps.append(f's32 {n}')
        ret = self.rtype(self.sig[2])
        if self.read:
            ps = [p.split()[1] if p[0] == 's' else p for p in ps]
            return [f'{ret} {self.f.name}({", ".join(ps)})'] + lines
        for a_, b_ in self.regions:
            if a_ < 0:
                first.append(f'    s32 b{-a_:x}[{(b_ - a_ + 3) // 4}];')
            else:
                first.append(f'    s32 args[] = {{ {", ".join(self.param(("k", 4 * i)) if ("k", 4 * i) in self.params else "0" for i in range(b_ // 4))} }};')
        kinds = collections.defaultdict(list)
        text = '\n'.join(lines)
        for w, n in self.names.items():
            if n not in {self.param(r) for r in self.params} and w[1][0] != 'temp' and re.search(rf'\b{n}\b', text):
                kinds['f32' if w in self.asfloat else {'f': 'f32', 'd': 'f64'}.get(self.kind(w), 's32')].append(n + ('' if w in self.assigned else ' = 0'))
        for t, n in self.declared:
            kinds[t].append(n)
        first += [f'    {t} {", ".join(ns)};' for t, ns in kinds.items()]
        return [f'extern "C" {ret} auto_{a:08X}({", ".join(ps)})', '{'] + first + lines + ['}']

    def based(self):
        """The arguments that are used as addresses."""
        out = set()

        def look(e):
            for x in walk(e):
                if x[0] == 'ld':
                    mark(x[2])

        def mark(a):
            a = a[1] if a[0] == '+' else a
            if a[0] == 'w' and a[1][0] == 'in':
                out.add(a[1][2])
        for b in self.each():
            for o in b.ops:
                for e in flow.exprs(o):
                    look(self.open(e))
                if o[0] in ('st', 'copy'):
                    mark(self.open(o[2]))
        return out

    def counted(self, ls):
        """i = 0; if (0 < n) do { ...; i += 1; } while (i < n); is a for loop."""
        ls = [s if isinstance(s, str) or s[0] in ('label', 'goto') else ('if', s[1], self.counted(s[2]), self.counted(s[3])) if s[0] == 'if' else
              ('switch', s[1], [(v, self.counted(x)) for v, x in s[2]]) if s[0] == 'switch' else (*s[:-1], self.counted(s[-1])) for s in ls]
        out, by = [], {n: w for w, n in self.names.items()}
        for s in ls:
            if not isinstance(s, str) and out and s[0] in ('if', 'do', 'while') and (hit := self.start(out, s, by)) is not None:
                i, m = hit
                w, start = by[m[1]], self.number(m[2])
                loop = s[2][0] if s[0] == 'if' and len(s[2]) == 1 and not s[3] and not isinstance(s[2][0], str) and s[2][0][0] == 'do' else s if s[0] != 'if' else None
                body = loop[2] if loop else []
                step = re.fullmatch(re.escape(m[1]) + r'(?: [+-]= \w+|\+\+|--);', body[-1]) if body and isinstance(body[-1], str) else None
                if step and start is not None and w in leaves(loop[1], ('w',)) and not has(body, 'continue;'):
                    first = canon(rebuild(loop[1], lambda y: c(start) if y == w else y))
                    if s[0] == 'while' or first is True or s[0] == 'if' and first == canon(s[1]):
                        first = out.pop(i)
                        out.append(('for', first[:-1], loop[1], step[0][:-1], body[:-1]))
                        continue
            out.append(s)
        return out

    @staticmethod
    def start(out, s, by):
        """Where the counter of a loop gets its first value, if nothing between there and the loop has to do with it."""
        loop = s[2][0] if s[0] == 'if' and len(s[2]) == 1 and not isinstance(s[2][0], str) and s[2][0][0] == 'do' else s if s[0] != 'if' else None
        last = loop[2][-1] if loop and loop[2] else None
        step = re.fullmatch(r'(\w+)(?: [+-]= \w+|\+\+|--);', last) if isinstance(last, str) else None
        for i in range(len(out) - 1, max(-1, len(out) - 6), -1) if step and step[1] in by else ():
            if not isinstance(out[i], str):
                return None
            m = re.fullmatch(r'(\w+) = (-?\w+);', out[i])
            if m and m[1] == step[1]:
                return i, m
            if re.search(rf'\b{step[1]}\b', out[i]):
                return None
        return None

    @staticmethod
    def number(s):
        try:
            return int(s, 0) & M32
        except ValueError:
            return None

    def label(self, k):
        return 'L' + '_'.join(f'{x:X}' if isinstance(x, int) else x if isinstance(x, str) else ''.join(f'{y:X}' if isinstance(y, int) else 'x' for y in x) for x in k if x != 0 or k == (0, 0))

    def lines(self, tree, depth):
        pad, out = ('  ' if self.read else '    ') * depth, []
        for s in tree:
            if isinstance(s, str):
                out.append(pad + s)
            elif s[0] == 'label':
                if s[1] in self.labels:
                    out.append(pad[:-2 if self.read else -4] + self.label(s[1]) + ':;')
            elif s[0] == 'goto':
                out.append(f'{pad}goto {self.label(s[1])};')
            elif s[0] == 'if':
                cond, a, b = s[1:]
                head = f'if ({self.condition(cond)[0]})'
                x = self.lines(a, depth + 1)
                if len(x) == 1 and not b and len(a) == 1 and (isinstance(a[0], str) or a[0][0] == 'goto'):
                    out.append(f'{pad}{head} {x[0].strip()}')
                    continue
                out += [f'{pad}{head} {{'] + x
                while len(b) == 1 and not isinstance(b[0], str) and b[0][0] == 'if':
                    _, cond, a, b = b[0]
                    out += [f'{pad}}} else if ({self.condition(cond)[0]}) {{'] + self.lines(a, depth + 1)
                if b:
                    out += [f'{pad}}} else {{'] + self.lines(b, depth + 1)
                out.append(pad + '}')
            elif s[0] == 'loop':
                out += [f'{pad}for (;;) {{'] + self.lines(s[1], depth + 1) + [pad + '}']
            elif s[0] == 'while':
                out += [f'{pad}while ({self.condition(s[1])[0]}) {{'] + self.lines(s[2], depth + 1) + [pad + '}']
            elif s[0] == 'for':
                out += [f'{pad}for ({s[1]}; {self.condition(s[2])[0]}; {s[3]}) {{'] + self.lines(s[4], depth + 1) + [pad + '}']
            elif s[0] == 'do':
                out += [f'{pad}do {{'] + self.lines(s[2], depth + 1) + [f'{pad}}} while ({self.condition(s[1])[0]});']
            elif s[0] == 'switch':
                out.append(f'{pad}switch ({self.x(self.open(s[1]))}) {{')
                for vs, ls in s[2]:
                    out.append(pad + ' '.join('default:' if v is None else f'case {self.case(v, s[1])}:' for v in vs))
                    out += self.lines(ls, depth + 1)
                out.append(pad + '}')
        return out


class Ctx:
    __slots__ = ('follow', 'cont', 'brk')

    def __init__(self, follow, cont, brk):
        self.follow, self.cont, self.brk = follow, cont, brk


def bad(cc):
    raise Hard(cc + ' after a test')


def meet(idom, num, a, b):
    while a != b:
        while num[a] > num[b]:
            a = idom[a]
        while num[b] > num[a]:
            b = idom[b]
    return a


def leaves_(ls):
    """Whether nothing comes after some statements."""
    while ls and not isinstance(ls[-1], str) and ls[-1][0] == 'label':
        ls = ls[:-1]
    if not ls:
        return False
    x = ls[-1]
    if isinstance(x, str):
        return x.startswith(('return;', 'return ', 'break;', 'continue;'))
    return x[0] == 'goto' or x[0] == 'if' and bool(x[3]) and leaves_(x[2]) and leaves_(x[3]) or x[0] == 'loop' and not breaks(x[1])


def breaks(ls):
    return any(s == 'break;' or not isinstance(s, str) and s[0] == 'if' and (breaks(s[2]) or breaks(s[3])) for s in ls)


def size(ls):
    return sum(1 if isinstance(s, str) or s[0] in ('goto', 'label') else 1 + size(s[2]) + size(s[3]) if s[0] == 'if' else 3 + size(s[1]) if s[0] == 'loop' else 9 for s in ls)


def has(ls, what):
    return any(s == what or not isinstance(s, str) and (s[0] == 'if' and (has(s[2], what) or has(s[3], what)) or s[0] == 'switch' and any(has(x, what) for _, x in s[2])) for s in ls)


def drop_return(ls):
    """Without the return at the end of a function that returns nothing: leaving the last loop is the same."""
    if ls and ls[-1] == 'return;':
        ls = ls[:-1]
    if not ls or isinstance(ls[-1], str):
        return ls
    s = ls[-1]
    if s[0] == 'if':
        return ls[:-1] + [('if', s[1], drop_return(s[2]) or s[2], drop_return(s[3]))]
    if s[0] in ('loop', 'while', 'do'):
        return ls[:-1] + [(*s[:-1], leave(s[-1]))]
    return ls


def leave(ls):
    return ['break;' if s == 'return;' else ('if', s[1], leave(s[2]), leave(s[3])) if not isinstance(s, str) and s[0] == 'if' else s for s in ls]


def tidy(ls, labels):
    """Loops with their test where a person puts it."""
    out = []
    ls = [s for s in ls if isinstance(s, str) or s[0] != 'label' or s[1] in labels]
    for s in ls:
        if isinstance(s, str) or s[0] in ('label', 'goto'):
            out.append(s)
        elif s[0] == 'if':
            a, b = tidy(s[2], labels), tidy(s[3], labels)
            if not b and len(a) == 1 and not isinstance(a[0], str) and a[0][0] == 'do' and a[0][1] == s[1]:
                out.append(('while', s[1], a[0][2]))
                continue
            out.append(('if', s[1], a, b))
        elif s[0] == 'switch':
            out.append(('switch', s[1], [(v, tidy(x, labels)) for v, x in s[2]]))
        elif s[0] in ('while', 'do', 'for'):
            out.append((*s[:-1], tidy(s[-1], labels)))
        else:
            b = tidy(s[1], labels)
            if b and b[-1] == 'continue;':
                b = b[:-1]
            if b and not isinstance(b[0], str) and b[0][0] == 'if' and b[0][2] == ['break;'] and not b[0][3]:
                out.append(('while', negate(b[0][1]), b[1:]))
            elif b and not isinstance(b[-1], str) and b[-1][0] == 'if' and b[-1][2] == ['break;'] and not b[-1][3] and not has(b[:-1], 'continue;'):
                out.append(('do', negate(b[-1][1]), b[:-1]))
            elif len(b) > 1 and b[-1] == 'break;' and not isinstance(b[-2], str) and b[-2][0] == 'if' and b[-2][2] == ['continue;'] and not b[-2][3] and not has(b[:-2], 'continue;'):
                out.append(('do', b[-2][1], b[:-2]))
            else:
                out.append(('loop', b))
    return out


FLOATY = {0x3F000000, 0x3DCCCCCD, 0x3E4CCCCD, 0x3F333333, 0x3F666666, 0x3F4CCCCD, 0x3ECCCCCD, 0x3F19999A, 0x3E99999A, 0x3C23D70A, 0x3D4CCCCD}


@functools.lru_cache(None)
def g_data():
    from game import RODATA_END
    return RODATA_END


# ---------------------------------------------------------------- the whole program

def known():
    """What is known of functions from sources that are checked already: {address: [arguments, stack words, results]}."""
    p = ROOT + '/build/sigs.json'
    out = {int(a, 16): v for a, v in json.load(open(p)).items()} if os.path.exists(p) else {}
    return {**out, **{int(CONFIG[k], 16): v for k, v in (('vec_ctor', [15, 0, 1]), ('vec_ctor_stub', [15, 0, 1]), ('vec_dtor', [15, 0, 0]), ('guard_acquire', [1, 0, 1])) if CONFIG.get(k)}}


def summarize(addrs):
    game, out = the_game(), {}
    for a in addrs:
        try:
            out[a] = flow.summary(game.at[a], game)
        except Hard:
            pass
    return out


def analyze(jobs=16):
    game = the_game()
    fs = [f.addr for f in game.functions if not f.thumb]
    parts = [fs[i::jobs * 4] for i in range(jobs * 4)]
    all_ = {}
    with cf.ProcessPoolExecutor(jobs) as ex:
        for r in ex.map(summarize, parts):
            all_.update(r)
    flow.KEEPS.clear()
    flow.KEEPS.update(flow.solve_keeps(all_))
    os.makedirs(AUTO, exist_ok=True)
    with open(AUTO + '/keeps.json', 'w') as f:
        json.dump({f'{a:08X}': m for a, m in sorted(flow.KEEPS.items())}, f)
    print(sum(1 for m in flow.KEEPS.values() if m >> 2 & 1), 'functions leave r2 alone')
    # Once more, now that this is known.
    all_ = {a: (s[0], s[1], flow.left_on_purpose(s[0]), flow.evidence(s[0]), *s[4:]) for a, s in all_.items()}
    sigs = flow.solve_program(all_, known())
    sigs.update((a, s) for a, s in known().items() if a not in sigs)
    os.makedirs(AUTO, exist_ok=True)
    with open(AUTO + '/program.json', 'w') as f:
        json.dump({f'{a:08X}': s for a, s in sorted(sigs.items())}, f)
    same = {int(CONFIG[k], 16) for k in ('vec_ctor', 'vec_ctor_stub') if CONFIG.get(k)}
    with cf.ProcessPoolExecutor(jobs) as ex:
        while True:
            now = set()
            for r in ex.map(firsts, [(p, same) for p in parts]):
                now |= r
            now = {a for a in now if sigs.get(a, (0, 0, 0))[2] & 1}
            if now <= same:
                break
            same |= now
    with open(AUTO + '/same.json', 'w') as f:
        json.dump([f'{a:08X}' for a in sorted(same)], f)
    print(len(same), 'functions return their first argument')
    program.cache_clear()
    # A second register that comes back counts only if a caller makes something of it.
    real, passed, gives = set(), collections.defaultdict(set), {}
    with cf.ProcessPoolExecutor(jobs) as ex:
        for used, on, given in ex.map(second_results, parts):
            real |= used
            gives.update(given)
            for k, v in on.items():
                passed[k] |= v
    is_one = {k for k, v in gives.items() if 'x' in v}                       # and only if there is something in it: not an address of the function's own stack
    while more := {k for k, v in gives.items() if k not in is_one and v & is_one}:
        is_one |= more
    real = {k for k in real if k in is_one or k not in gives}
    todo = list(real)
    while todo:
        for k in passed.get(todo.pop(), ()):
            if k not in real:
                real.add(k)
                todo.append(k)
    n = 0
    for a, s in sigs.items():
        less = s[2] & ~sum(BIT[r] for r in SECOND if s[2] & BIT[r] and (a, r) not in real)
        n += less != s[2]
        sigs[a] = [s[0], s[1], less]
    with open(AUTO + '/program.json', 'w') as f:
        json.dump({f'{a:08X}': s for a, s in sorted(sigs.items())}, f)
    program.cache_clear()
    print(n, 'functions leave something in a second register that nobody looks at')
    facts, ptr = {}, collections.defaultdict(int)
    with cf.ProcessPoolExecutor(jobs) as ex:
        for r in ex.map(pointer_facts, parts):
            facts.update(r)
    todo = [a for a, (m, _) in facts.items() if m]
    for a, (m, _) in facts.items():
        ptr[a] = m
    into = collections.defaultdict(list)
    for a, (_, passed) in facts.items():
        for i, t, j in passed:
            into[t].append((a, i, j))
    while todo:                                                             # what is passed on as an address is one
        t = todo.pop()
        for a, i, j in into[t]:
            if ptr[t] >> j & 1 and not ptr[a] >> i & 1:
                ptr[a] |= 1 << i
                todo.append(a)
    with open(AUTO + '/pointers.json', 'w') as f:
        json.dump({f'{a:08X}': m for a, m in sorted(ptr.items()) if m}, f)
    print(len(all_), 'functions analyzed of', len(fs), '-', sum(1 for m in ptr.values() if m), 'with addresses as arguments')
    return sigs


SECOND = [('r', 1), ('s', 1), ('s', 2), ('s', 3)]


def second_results(addrs):
    """Which functions' second results are used, and by whom they are only passed on: ({(function, register)}, {(caller, register): {(function, register)}})."""
    game, sigs, used, on, gives = the_game(), program(), set(), collections.defaultdict(set), {}
    for a in addrs:
        try:
            w = Flow(game.at[a], game, sigs)
        except (Hard, RecursionError):
            continue
        mine = [r for r in ALL if sigs.get(a, (0, 0, 0))[2] & BIT[r]]
        from_, uses, value = collections.defaultdict(set), collections.defaultdict(set), {}
        for b in w.each():
            for o in b.ops:
                if o[0] == 'set':
                    for v, e in o[1]:
                        value.setdefault(v, []).append(e)
                if o[0] == 'call' and o[1][0] == 'c':
                    for r, v in o[4].items():
                        if r in SECOND:
                            from_[v].add((o[1][1] & ~1, r))
                for e in flow.exprs(o) + (list(o[2:]) if o[0] == 'copy' else []):
                    for v in leaves(e, ('w',)):
                        uses[v].add('x')
            if isinstance(b.cond, list):
                for r, e in zip(mine, b.cond):
                    for v in leaves(e, ('w',)):
                        uses[v].add(r if e == v else 'x')
            elif b.cond:
                for v in leaves(b.cond, ('w',)):
                    uses[v].add('x')
        for r in mine:
            if r in SECOND:
                out, seen, todo = set(), set(), [b.cond[mine.index(r)] for b in w.each() if isinstance(b.cond, list) and len(b.cond) > mine.index(r)]
                while todo:
                    e = todo.pop()
                    if e in seen:
                        continue
                    seen.add(e)
                    if e[0] == 'w' and e in from_:
                        out |= from_[e]
                    elif e[0] == 'w' and e in value:
                        todo += value[e]
                    elif e[0] == 'w' and e[1][0] == 'in':                   # as the caller left it
                        pass
                    elif not (e[0] == 'buf' or e[0] == '+' and e[1][0] == 'buf'):
                        out.add('x')
                gives[a, r] = out
        for v, fs in from_.items():
            for u in uses.get(v, ()):
                if u == 'x':
                    used |= fs
                else:
                    on[a, u] |= fs
    return used, dict(on), gives


def firsts(job):
    addrs, same = job
    game, out = the_game(), set()
    program()
    for a in addrs:
        if a not in same:
            try:
                if flow.returns_first(game.at[a], game, same):
                    out.add(a)
            except Hard:
                pass
    return out


def pointer_facts(addrs):
    """{address: (the arguments used as addresses as bits, [(argument, function it is passed to, as which)])}."""
    game, sigs, out = the_game(), program(), {}
    for a in addrs:
        try:
            w = Writer(game.at[a], game, sigs)
        except (Hard, RecursionError):
            continue
        passed = set()
        for b in w.each():
            for o in b.ops:
                if o[0] == 'call' and o[1][0] == 'c':
                    for j, e in enumerate(o[2][:4]):
                        e = w.open(e)
                        e = e[1] if e[0] == '+' and e[2][0] == 'c' and e[2][1] < 0x10000 else e
                        if e[0] == 'w' and e[1][0] == 'in' and e[1][2][0] == 'r' and e[1][2][1] < 4:
                            passed.add((e[1][2][1], o[1][1] & ~1, j))
        out[a] = sum(1 << r[1] for r in w.based() if r[0] == 'r' and r[1] < 4), sorted(passed)
    return out


@functools.lru_cache(None)
def pointers():
    p = AUTO + '/pointers.json'
    return {int(a, 16): m for a, m in json.load(open(p)).items()} if os.path.exists(p) else {}


@functools.lru_cache(None)
def thumb():
    """{address: signature} of the Thumb functions that the game calls: config/thumb.txt."""
    p = ROOT + '/config/thumb.txt'
    rows = [x.split() for x in open(p, encoding='utf-8') if x.strip() and x[0] != '#'] if os.path.exists(p) else []
    return {int(a, 16): [(1 << int(n)) - 1, int(more), int(back)] for a, n, more, back in rows}


@functools.lru_cache(None)
def program():
    if os.path.exists(AUTO + '/keeps.json'):
        flow.KEEPS.clear()
        flow.KEEPS.update((int(a, 16), m) for a, m in json.load(open(AUTO + '/keeps.json')).items())
    if os.path.exists(AUTO + '/same.json'):
        flow.SAME.clear()
        flow.SAME.update(int(a, 16) for a in json.load(open(AUTO + '/same.json')))
    game = the_game()
    out = {int(a, 16): s for a, s in json.load(open(AUTO + '/program.json')).items()}
    for p in (AUTO + '/fewer.json', ROOT + '/config/fewer.json'):                 # arguments that aren't any: see tools/fewer.py; the second: found by hand
        for a, n in json.load(open(p)) if os.path.exists(p) else ():
            if (s := out.get(int(a, 16))) and not s[1]:
                s[0] = s[0] & ~15 | s[0] & (1 << n) - 1
    p = ROOT + '/config/floats.json'                                        # how many floats some really take, found by hand
    for a, n in json.load(open(p)) if os.path.exists(p) else ():
        if s := out.get(int(a, 16)):
            s[0] &= 15 | (1 << n) - 1 << 4
    if os.path.exists(AUTO + '/given.json'):                                # and those it only hands on: see tools/given.py
        for a, m in json.load(open(AUTO + '/given.json')):
            if s := out.get(int(a, 16)):
                s[0] |= m
    for a, s in thumb().items():
        out.setdefault(a, s)
    for a, n in json.load(open(ROOT + '/config/game.json')).get('variadic', {}).items():      # {function of any number of arguments: how many words come first}
        s = out.setdefault(int(a, 16), [0, 0, 1])
        s[:] = [(1 << min(n, 4)) - 1, max(n - 4, 0), s[2], n]
    for a, s in out.items():                                                # what saves all four registers right away takes any number of arguments
        if s[:2] == [3, 0] and len(s) == 3 and a in game.at and not game.at[a].thumb and game.words(game.at[a])[0] == 0xE92D000F:
            s.append(2)
    return out


JOURNAL = [None]                                                            # what this process has done so far, line by line


def note_down(*x):
    if JOURNAL[0]:
        with open(JOURNAL[0], 'a', encoding='utf-8') as f:
            f.write(json.dumps(x) + '\n')


def attempt(addrs, policy, tag):
    """{address: (grade, note, text)} of some functions, compiled together."""
    import abi
    import check
    game, sigs, out, texts = the_game(), program(), {}, {}
    for a in addrs:
        try:
            w = Writer(game.at[a], game, sigs, policy)
            ls = w.write()
            texts[a] = [f'extern "C" {r} {n}({", ".join(ps)});' for n, (r, ps) in w.called.items()], ls
        except Hard as x:
            out[a] = 'hard', str(x), ''
        except RecursionError:
            out[a] = 'hard', 'too deep', ''
        except Exception as x:  # noqa: BLE001
            if '--debug' in sys.argv:
                raise
            import traceback
            at = traceback.extract_tb(x.__traceback__)[-1]
            out[a] = 'error', f'{type(x).__name__} {x} in {at.name}:{at.lineno}'[:150], ''
    flags = check.FLAGS + ['-w', '-ferror-limit=0', '-I', AUTO]
    flags = [f for f in flags if not f.startswith('-std')] + ['-std=gnu++20', '-Wno-everything']
    left = dict(texts)
    for _ in range(4):
        lines, whose = ['#include "auto.hpp"'], [0]
        for a, (ds, ls) in left.items():
            block = [f'namespace n{a:08X} {{', *ds, *ls, '}']
            lines += block
            whose += [a] * len(block)
        path = f'{AUTO}/tmp/{tag}.cpp'
        with open(path, 'w', encoding='utf-8', newline='\n') as f:
            f.write('\n'.join(lines) + '\n')
        text, code, err = check.ir_of(path, False, flags)
        if not code:
            break
        wrong = {whose[int(m[1]) - 1]: m[2] for m in re.finditer(rf'{re.escape(tag)}\.cpp:(\d+):\d+: (?:fatal )?error: (.*)', err)}
        wrong.pop(0, None)
        if not wrong:
            return {**out, **{a: ('error', err[:200], '') for a in left}}
        for a, e in wrong.items():
            out[a] = 'error', e, '\n'.join(left.pop(a)[1])
    else:
        return {**out, **{a: ('error', 'does not compile', '') for a in left}}
    if not left:
        return out
    obj = f'{AUTO}/tmp/{tag}.o'
    code, err = check.build(text, obj, False, flags)
    if code:
        return {**out, **{a: ('error', err[:200], '') for a in left}}
    known_ = abi.signatures(text)
    o = check.Obj(obj)
    takes = check.load_world(o, known_)
    fns = o.functions()
    for a in left:
        name = f'auto_{a:08X}'
        t = '\n'.join(texts[a][1])
        note_down('start', f'{a:08X}', policy, t)
        try:
            grade, note, _ = check.test_with(game.at[a], fns[name][0], known_[name], o, RUNS, name, takes, 2.5)
            if grade == 'untested':
                grade, note, _ = check.test_with(game.at[a], fns[name][0], known_[name], o, 600, name, takes, 4)
        except Exception as x:  # noqa: BLE001
            grade, note = 'untested', repr(x)[:150]
        out[a] = grade, note, t
        if grade not in RETRY:
            note_down('done', f'{a:08X}', grade, note, policy, t)
    return out


RETRY = 'WRONG', 'error', 'hard', 'untested'
POLICIES = ['', 'whole', 'plain', 'plain whole', 'plain whole flat']
ORDER = ['thunk', 'equivalent', 'mocked', 'rounding', 'partial', 'untested', 'WRONG', 'error', 'hard', 'crash']


HOW = {'attempt': None, 'policies': None, 'script': os.path.abspath(__file__), 'tag': 'p', 'time': 40}     # tools/draft.py has its own


def batch(job):
    addrs, tag = job
    if os.name == 'nt':
        ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x4000)
    best = {}
    todo = list(addrs)
    for policy in HOW['policies'] or POLICIES:
        if not todo:
            break
        for a, (grade, note, text) in (HOW['attempt'] or attempt)(todo, policy, f'{tag}').items():
            if policy == 'plain' and a in best:
                note += f' | typed: {best[a][0]} {best[a][1]}'
            if a not in best or ORDER.index(grade) < ORDER.index(best[a][0]):
                best[a] = grade, note, policy, text
        todo = [a for a in todo if best[a][0] in RETRY]
    for e in ('cpp', 'o'):
        if os.path.exists(f'{AUTO}/tmp/{tag}.{e}') and best and '--keep' not in sys.argv:
            os.remove(f'{AUTO}/tmp/{tag}.{e}')
    return best


def apart(part):
    """batch() in a process of its own: what brings the checker down costs only one function."""
    tag = f'{HOW["tag"]}{os.getpid():X}_{part[0]:08X}_{len(part)}'                   # other runs may be at the same functions
    path = f'{AUTO}/tmp/{tag}.json'
    run = subprocess.Popen([sys.executable, HOW['script'], '--batch', path, tag, *(f'{a:08X}' for a in part)], stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)
    try:
        _, err = run.communicate(timeout=60 + HOW['time'] * len(part))
    except subprocess.TimeoutExpired:
        run.kill()
        _, err = run.communicate()
        err = b'took too long'
    journal, r = path + 'l', {}
    if os.path.exists(path):
        with open(path, encoding='utf-8') as f:
            r = {int(a, 16): tuple(v) for a, v in json.load(f).items()}
        os.remove(path)
        if os.path.exists(journal):
            os.remove(journal)
        return r
    last = None
    if os.path.exists(journal):
        with open(journal, encoding='utf-8') as f:
            for x in map(json.loads, f):
                last = int(x[1], 16), x[2], x[3]
                if x[0] == 'done':
                    r[last[0]], last = tuple(x[2:]), None
        os.remove(journal)
    for e in ('cpp', 'o'):
        if os.path.exists(f'{AUTO}/tmp/{tag}.{e}'):
            os.remove(f'{AUTO}/tmp/{tag}.{e}')
    if last or len(part) == 1:
        a, policy, text = last or (part[0], '', '')
        r[a] = 'crash', f'{run.returncode & 0xFFFFFFFF:#x} ' + err.decode(errors='replace')[-120:], policy, text
    left = [a for a in part if a not in r]
    if len(left) == len(part):                                              # it doesn't even get that far
        half = len(part) // 2
        return {**apart(part[:half]), **apart(part[half:])}
    return {**r, **(apart(left) if left else {})}


def translate(addrs, jobs=16, size=12, say=True, done=None):
    os.makedirs(AUTO + '/tmp', exist_ok=True)
    with open(AUTO + '/auto.hpp', 'w', encoding='utf-8', newline='\n') as f:
        f.write(PRELUDE)
    if not os.path.exists(AUTO + '/program.json'):
        analyze(jobs)
    parts, out, t = [addrs[i:i + size] for i in range(0, len(addrs), size)], {}, time.monotonic()
    if len(parts) == 1 and size > 1:
        return batch((parts[0], f'{HOW["tag"]}{os.getpid():X}_one'))
    with cf.ThreadPoolExecutor(jobs) as ex:
        for i, r in enumerate(ex.map(apart, parts)):
            out.update(r)
            if done:
                done(r)
            if say and i % 40 == 39:
                print(f'{i + 1}/{len(parts)} {time.monotonic() - t:.0f}s', dict(collections.Counter(x[0] for x in out.values())), flush=True)
    return out


def results():
    p = AUTO + '/results.json'
    return json.load(open(p, encoding='utf-8')) if os.path.exists(p) else {}


def keep(out):
    r = results()
    r.update({f'{a:08X}': v for a, v in out.items()})
    with open(AUTO + '/results.json.new', 'w', encoding='utf-8') as f:
        json.dump(r, f)
    os.replace(AUTO + '/results.json.new', AUTO + '/results.json')
    return r


def summary(r):
    game, n, b, why = the_game(), collections.Counter(), collections.Counter(), collections.Counter()
    for a, (grade, note, _, _) in r.items():
        n[grade] += 1
        b[grade] += game.at[int(a, 16)].size
        if grade in ('hard', 'error'):
            why[f'{grade}: {note[:90]}'] += 1
    total = sum(b.values()) or 1
    print(', '.join(f'{n[g]} {g} ({b[g] / total:.1%})' for g in ORDER if n[g]))
    for k, v in why.most_common(12):
        print(f'  {v:5} {k}')


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    jobs = next((int(sys.argv[i + 1]) for i, x in enumerate(sys.argv) if x == '--jobs'), 16)
    game = the_game()
    if '--jobs' in sys.argv:
        a.remove(str(jobs))
    if '--batch' in sys.argv:
        JOURNAL[0] = a[0] + 'l'
        r = batch(([int(x, 16) for x in a[2:]], a[1]))
        with open(a[0] + '.new', 'w', encoding='utf-8') as f:
            json.dump({f'{k:08X}': v for k, v in r.items()}, f)
        os.replace(a[0] + '.new', a[0])
        return
    if '--summary' in sys.argv:
        return summary(results())
    if a[:1] == ['analyze']:
        analyze(jobs)
        return
    if a[:1] == ['sample']:
        import random
        fs = [f.addr for f in game.functions if not f.thumb]
        out = translate(sorted(random.Random(int(a[2]) if len(a) > 2 else 1).sample(fs, int(a[1]))), jobs, say=False)
        summary({f'{k:08X}': v for k, v in out.items()})
        for k, v in sorted(out.items()):
            if v[0] in ('WRONG', 'error', 'untested', 'crash'):
                print(f'{k:08X} [{game.at[k].size}] {v[0]} ({v[2]}): {v[1][:170]}')
        return
    if a[:1] == ['failed']:                                                 # the ones that weren't right at the last run, in full
        bad = [int(k, 16) for k, v in results().items() if v[0] in (*RETRY, 'crash')]
        out = translate(bad[:int(a[1])] if len(a) > 1 else bad, jobs, 6)
        summary(keep(out) if '--keep' in sys.argv else {f'{k:08X}': v for k, v in out.items()})
        with open(AUTO + '/failed.txt', 'w', encoding='utf-8') as f:
            f.writelines(f'{k:08X} [{game.at[k].size}] {v[0]} ({v[2]}): {v[1]}\n' for k, v in sorted(out.items()) if v[0] in (*RETRY, 'crash'))
        return
    if a[:1] == ['all']:
        # Results are kept as they come: a run that is stopped goes on where it was.
        have = results() if '--again' not in sys.argv else {}
        fs = [f.addr for f in game.functions if not f.thumb and f'{f.addr:08X}' not in have]
        new, last = {}, time.monotonic()

        def done(r):
            nonlocal last
            new.update(r)
            if time.monotonic() - last > 60:
                keep(new)
                new.clear()
                last = time.monotonic()
        translate(fs, jobs, done=done)
        return summary(keep(new))
    if a:
        first = int(a[0], 16)
        last = int(a[1], 16) if len(a) > 1 else first
        for k, (grade, note, policy, text) in translate([f.addr for f in game.functions if first <= f.addr <= last], jobs).items():
            print(f'// {k:08X} [{game.at[k].size}] {grade}: {note} {policy}\n{text}\n')
        return
    print(__doc__)


if __name__ == '__main__':
    main()
