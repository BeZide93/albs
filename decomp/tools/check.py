"""Compiles the decompiled units and checks every function against the game's.

  check.py                     all units, in parallel
  check.py Actor               units whose path contains the text
  check.py Actor --fn update   only functions whose name contains the text
  check.py Actor --diff update also writes both versions' instructions to build/diff/
  check.py --upstream 300      300 of the functions in upstream/, to try the checker itself

The game's version and ours run on the same made-up memory (tools/engine) and everything they do is compared: what comes
back, every changed word outside the stack, and the calls made with their arguments. Each function gets one grade:
  equivalent  no difference in any run, calls to other functions running the game's code
  mocked      the same, but only with the calls to other functions logged and answered with made-up results
  rounding    differs only in the last bits of floats
  partial     no difference found, but the runs reached less than 3/4 of the game's instructions
  untested    can't be run (the reason follows)
  WRONG       a run differed: ours is not what the game does
These are strong evidence, not proof.
"""
import argparse
import collections
import copy
import concurrent.futures as cf
import ctypes
import functools
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import time
import traceback

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone  # noqa: E402

import abi  # noqa: E402
import cxx  # noqa: E402
from arm import SVC  # noqa: E402
from game import BASE, BSS_END, CONFIG, ROOT, RODATA, RODATA_END, TEXT_END, the_game  # noqa: E402

AUTO = os.environ.get('AUTO', ROOT + '/build/auto')                          # what translate.py analyze found
CLANG = os.environ.get('CLANG', 'C:/msys64/ucrt64/bin/clang.exe')
FILT = os.path.join(os.path.dirname(CLANG), 'c++filt.exe')
FLAGS = ('--target=armv6k-none-eabihf -mcpu=mpcore -mfpu=vfpv2 -mfloat-abi=hard -marm -O2 -std=gnu++98 -ffreestanding -fno-builtin '
         '-fno-exceptions -fno-rtti -fshort-wchar -fno-strict-aliasing -ffunction-sections -fdata-sections -ffp-contract=off -fno-math-errno '
         '-finline-hint-functions -fno-strict-bool=nonzero -fwrapv -fwrapv-pointer -fno-delete-null-pointer-checks -fno-lifetime-dse -fcheck-new -fno-assume-sane-operator-new '
         '-mllvm -no-stack-coloring -Wall -Wextra -Wno-unused-parameter -Wno-long-long -Wno-c++11-long-long').split()
TREE = os.environ.get('TREE', ROOT)       # where src/ and include/ are: tools/sources.py writes them to build/tree first
SRC = TREE + '/src'
OBJ = os.environ.get('OBJ') or ROOT + '/build/obj' + '_tree' * (TREE != ROOT)
OURS, OURS_SIZE = 0x00800000, 0x100000
SANE = OURS + OURS_SIZE                 # where the version with checks goes
HEAP, STUBS, STACK, STACK_SIZE, NATIVE = 0x10000000, 0x0C000000, 0x0E000000, 0x40000, 0x0D000000
STATUS = ['ok', 'too long', 'bad address', 'bad instruction', 'bad call', 'unset stack', 'too deep']
RUNS = 160
WHAT = ['nothing', 'idiv', 'idivmod', 'udiv', 'udivmod', 'ldivmod', 'uldivmod', 'copy', 'clear', 'set_eabi', 'set', 'd2lz', 'd2ulz', 'f2lz', 'f2ulz',
        'l2d', 'ul2d', 'l2f', 'ul2f', 'lsl', 'lsr', 'asr', 'zero']
# What clang calls its helpers.
HELPERS = {'__aeabi_idiv': 'idiv', '__aeabi_idivmod': 'idivmod', '__aeabi_uidiv': 'udiv', '__aeabi_uidivmod': 'udivmod', '__aeabi_ldivmod': 'ldivmod',
           '__aeabi_uldivmod': 'uldivmod', 'memcpy': 'copy', 'memmove': 'copy', '__aeabi_memcpy': 'copy', '__aeabi_memcpy4': 'copy', '__aeabi_memcpy8': 'copy',
           '__aeabi_memmove': 'copy', '__aeabi_memmove4': 'copy', '__aeabi_memmove8': 'copy', '__aeabi_memclr': 'clear', '__aeabi_memclr4': 'clear',
           '__aeabi_memclr8': 'clear', '__aeabi_memset': 'set_eabi', '__aeabi_memset4': 'set_eabi', '__aeabi_memset8': 'set_eabi', 'memset': 'set',
           '__aeabi_d2lz': 'd2lz', '__aeabi_d2ulz': 'd2ulz', '__aeabi_f2lz': 'f2lz', '__aeabi_f2ulz': 'f2ulz', '__aeabi_l2d': 'l2d', '__aeabi_ul2d': 'ul2d',
           '__aeabi_l2f': 'l2f', '__aeabi_ul2f': 'ul2f', '__aeabi_llsl': 'lsl', '__aeabi_llsr': 'lsr', '__aeabi_lasr': 'asr', '__cxa_guard_release': 'nothing',
           '__cxa_atexit': 'zero', 'atexit': 'zero', '__aeabi_atexit': 'zero', '__cxa_guard_abort': 'nothing'}
GUARD_ACQUIRE = int(CONFIG['guard_acquire'], 16)


class Result(ctypes.Structure):
    _fields_ = [(n, ctypes.c_uint32) for n in 'status badAddr badPc r0 r1'.split()] + [('s', ctypes.c_uint32 * 4)] + [
        (n, ctypes.c_uint32) for n in 'unsetFloat calls io writes'.split()]


@functools.lru_cache(None)
def engine():
    e = ctypes.CDLL(os.environ.get('ENGINE') or ROOT + '/build/engine.dll')
    for n in ('calls', 'ios', 'writes', 'quietWrites', 'onStack', 'below', 'behindArguments'):
        getattr(e, n).restype = ctypes.c_void_p
    e.peek.restype = ctypes.c_uint32
    e.program(RODATA)
    return e


# ---------------------------------------------------------------- our object

def how_many(name):
    """How many parameters a demangled name says."""
    m, n, deep = re.search(r'\((.*)\)[^()]*$', name), 1, 0
    if not m or m[1] in ('', 'void'):
        return 0
    for c in m[1]:
        deep += (c in '(<') - (c in ')>')
        n += c == ',' and not deep
    return n


@functools.lru_cache(None)
def counts():
    """{function: how many parameters it can have}, by the headers."""
    out = {}
    for d, a in from_tables()['functions'].items():
        out.setdefault(a, set()).add(how_many(d))
    return out


def address_of(name, loose=False, tables=True):
    """The address in the game that a name stands for, or None. loose: also names that only contain one, as upstream's do. tables:
    also what follows from the game's tables of virtual functions and the headers (tools/decl.py)."""
    game = the_game()
    a = game.by_name.get(name)
    if a is None and re.search(r'[CD][12]E', name):             # a constructor's or destructor's other form (whole object, base)
        a = game.by_name.get(re.sub(r'([CD])([12])E', lambda m: f'{m[1]}{3 - int(m[2])}E', name, count=1))
    if a is None and name.startswith('_Z') and not name.startswith(('_ZTV', '_ZTI', '_ZTS', '_ZGV')) and not re.search(r'D0Ev$', name):
        d = cxx.demangle(name)
        a = game.by_name.get(cxx.norm(d))
        if a is None:
            a = game.by_name.get(cxx.bare(d))
            if a is not None and tables and how_many(cxx.norm(d)) not in counts().get(a, {how_many(cxx.norm(d))}):
                a = None                                        # another one of the same name
        if a is None and tables:
            a = from_tables()['functions'].get(cxx.norm(d))
    if a is None and tables and name.endswith('D0Ev'):
        a = from_tables().get('deletes', {}).get(cxx.demangle(name))
    if a is None and tables and not name.startswith(('_ZTV', '_ZTI', '_ZTS')):
        a = from_tables()['vars'].get(cxx.demangle(name) if name.startswith('_Z') else name)
    if a is None and tables and name.startswith(('_ZTV', '_ZZN', '_ZGVZN')):
        a = from_tables()['tables'].get(name)
    if a is None:
        m = re.fullmatch(r'(?:func|data|auto)_([0-9A-F]{8})', name) or re.match(r'_Z(?:N\w*?|L)?\d+(?:func|data)_([0-9A-F]{8})', name)
        if not m and loose:
            m = re.search(r'(?<![0-9A-Fa-f])00([1-7][0-9A-Fa-f]{5})(?![0-9A-Fa-f])', name) or re.search(r'(?:func|data|bss|G|f|sub)_0*([1-7][0-9A-Fa-f]{5})(?![0-9A-Fa-f])', name)
        a = int(m[1], 16) if m else None
    f = game.at.get(a) if a is not None else None
    return a | 1 if f and f.thumb else a


class Obj:
    """A relocatable ARM object, placed at OURS with everything that has an address in the game taken from there."""
    sane = None                         # gives the same unit with checks for impossible values

    def __init__(self, path, base=OURS, loose=False, names={}):
        self.missing, self.base, self.loose, self.names, self.stubs = set(), base, loose, names, {}
        d = self.d = open(path, 'rb').read()
        shoff, = struct.unpack_from('<I', d, 0x20)
        n, strndx = struct.unpack_from('<HH', d, 0x30)
        self.sec = [dict(zip('n type flags addr off size link info align ent'.split(), struct.unpack_from('<10I', d, shoff + 40 * i))) for i in range(n)]
        self.sym, rel, at = [], [], base
        for s in self.sec:
            if s['flags'] & 2:
                at = (at + max(s['align'], 1) - 1) & -max(s['align'], 1)
                s['addr'] = at
                at += s['size']
            if s['type'] == 2:
                strs = self.sec[s['link']]['off']
                for o in range(s['off'], s['off'] + s['size'], 16):
                    nm, val, size, info, _, shndx = struct.unpack_from('<IIIBBH', d, o)
                    self.sym.append((self.cstr(strs + nm), info, shndx, val, size))
            elif s['type'] == 9:
                rel.append(s)
        cxx.demangle_all(n for n, *_ in self.sym)
        self.veneers = (at + 3) & ~3
        self.veneer_at, self.nothing = {}, 0
        self.image = bytearray(OURS_SIZE)
        for s in self.sec:
            if s['flags'] & 2 and s['type'] != 8:
                self.image[s['addr'] - base:s['addr'] - base + s['size']] = d[s['off']:s['off'] + s['size']]
        for r in rel:
            t = self.sec[r['info']]
            if t['flags'] & 2:
                own = re.fullmatch(r'\.text\.(.*)D0Ev', self.cstr(self.sec[strndx]['off'] + t['n']))
                for o in range(r['off'], r['off'] + r['size'], 8):
                    off, info = struct.unpack_from('<II', d, o)
                    sym = self.sym[info >> 8]
                    # The game's deleting destructors have the destructor inside, clang's may call it.
                    self.relocate(t['addr'] + off, info & 0xFF, sym, own and sym[2] and re.fullmatch(re.escape(own[1]) + 'D[12]Ev', sym[0]))

    def cstr(self, o):
        return self.d[o:self.d.index(b'\0', o)].decode()

    def address(self, sym):
        """Where a symbol is: in the game if it has an address there, else in our object. Thumb code has bit 0 set."""
        name, info, shndx, val, _ = sym
        if info & 15 == 3 or name.startswith(('.', '$')):
            for n, i, x, v, _ in self.sym if info & 15 == 3 and not self.sec[shndx]['flags'] & 4 else ():
                if x == shndx and i & 15 == 1 and v == 0:       # a static table or variable: the game's, when it is known where that is
                    a = address_of(n, self.loose)
                    if a is not None:
                        return a
            return self.sec[shndx]['addr'] + val
        a = self.names.get(name) or address_of(name, self.loose and not (shndx and info & 15 == 2 and not info >> 4))
        if a is not None:
            return a
        if name in HELPERS and not shndx:
            return NATIVE + 4 * WHAT.index(HELPERS[name])
        if name == '__cxa_guard_acquire':
            return GUARD_ACQUIRE | bool(the_game().at[GUARD_ACQUIRE].thumb)
        if name == '__cxa_guard_release':                       # the game's compiler has the other do all of it
            if not self.nothing:
                self.nothing = self.veneers
                struct.pack_into('<I', self.image, self.nothing - self.base, 0xE12FFF1E)
                self.veneers += 8
            return self.nothing
        if name in ('__cxa_pure_virtual', '__dso_handle', ''):
            return 0
        if shndx and shndx < 0xFF00:
            return self.sec[shndx]['addr'] + val
        if not name.startswith('_Z') or cxx.norm(cxx.demangle(name)) not in from_tables().get('shifted', ()):     # (that one the game only has with the address of a second parent)
            self.missing.add(name)
        a = STUBS + (int(hashlib.sha1(name.encode()).hexdigest()[:6], 16) & 0xFFFFFC)
        self.stubs[a] = name
        return a

    def relocate(self, at, kind, sym, own):
        o = at - self.base
        w, = struct.unpack_from('<I', self.image, o)
        s = self.sec[sym[2]]['addr'] + sym[3] if own else self.address(sym)
        if kind in (2, 38):                             # ABS32, TARGET1
            w = (w + s) & 0xFFFFFFFF
        elif kind in (3, 42):                           # REL32, PREL31
            w = (w + s - at) & 0xFFFFFFFF
        elif kind in (28, 29, 1):                       # CALL, JUMP24, PC24
            reach = abs((s & ~1) - at) < 0x1F00000
            if not reach or s & 1 and (kind == 29 or w >> 28 != 14):
                s = self.veneer(s)
            t = (s & ~1) - at - 8 + (((w & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4 + 8
            w = 0xFA000000 | (t >> 1 & 1) << 24 | (t >> 2 & 0xFFFFFF) if s & 1 else w & 0xFF000000 | (t >> 2 & 0xFFFFFF)
        elif kind != 40:                                # V4BX
            raise ValueError(f'relocation {kind} for {sym[0]}')
        struct.pack_into('<I', self.image, o, w)

    def veneer(self, target):
        if target not in self.veneer_at:
            a = self.veneer_at[target] = self.veneers
            struct.pack_into('<II', self.image, a - self.base, 0xE51FF004, target)      # ldr pc, [pc, #-4]
            self.veneers += 8
        return self.veneer_at[target]

    def functions(self):
        return {n: (self.sec[x]['addr'] + v, size) for n, info, x, v, size in self.sym if info & 15 == 2 and x and (info >> 4 or self.loose or n.startswith('_GLOBAL__sub_I'))}


# ---------------------------------------------------------------- made-up arguments

def mix(a, b):
    h = (a * 0x9E3779B97F4A7C15 ^ b * 0xC2B2AE3D27D4EB4F) & (1 << 64) - 1
    h ^= h >> 29
    h = h * 0xBF58476D1CE4E5B9 & (1 << 64) - 1
    return (h ^ h >> 32) & 0xFFFFFFFF


EDGES = [0, 0, 1, 1, -1, 2, 3, 4, 5, 6, 7, 8, 10, 16, 20, 30, 31, 32, 60, 100, 255, 0x100, 0x7FFF, -0x8000, 0x10000, 0x7FFFFFFF, -0x80000000]


def bits(x, double=False):
    return struct.unpack('<Q', struct.pack('<d', x))[0] if double else struct.unpack('<I', struct.pack('<f', x))[0]


def made_float(i, seed):
    h, v = mix(i + 700, seed), mix(i + 800, seed)
    sign = -1.0 if v >> 31 else 1.0
    return [0.0, 0.0, 1.0, sign, sign * .5, sign * (v % 4096) / 4096, sign * (v % 4096) / 4096, sign * (v % 65536) / 256, sign * (v % 65536) / 256,
            sign * (v % 64), (v % 1024) / 4, sign * (v % 1000000) / 16][h % 12]


def arguments(sig, seed):
    """(argument words, float registers, which of them): one run's arguments."""
    values, pointers = [], []
    for i, (k, d) in enumerate(sig.params):
        t = sig.types[i] if i < len(sig.types) else ''
        t = re.sub(r'\bconst\b|[*& ]', '', t)
        h, v = mix(i + 100, seed), mix(i + 200, seed)
        if k == 'result':
            values.append([HEAP + (mix(149, seed) & 0x00FFFFF0) + 8])
        elif k == 'ptr':
            same = [p for p, u in pointers if u == t and t]
            if not d[0] and not (i == 0 and sig.this) and mix(i, seed) % 12 == 0:
                values.append([0])
            elif same and mix(i, seed) % 12 == 1:               # two names for one object
                values.append([same[0]])
            else:
                values.append([HEAP + (mix(i + 50, seed) & 0x00FFFFF0)])
                pointers.append((values[-1][0], t))
        elif k in ('float', 'floats'):
            values.append([bits(made_float(i * 8 + j, seed)) for j in range(d or 1)])
        elif k in ('double', 'doubles'):
            values.append([w for j in range(d or 1) for x in [bits(made_float(i * 8 + j, seed), True)] for w in (x & 0xFFFFFFFF, x >> 32)])
        elif k == 'int':
            size, signed = d
            if size == 1:
                values.append([h & 1])
                continue
            x = EDGES[v % len(EDGES)] if h % 4 < 2 else (v >> (h >> 4 & 31)) * (-1 if h >> 9 & 1 else 1)
            if h % 16 == 3 and values and len(values[-1]) == 1:
                x = values[-1][0]                               # equal to its neighbor
            if size == 64:
                x = x * (mix(i + 300, seed) >> 8) if h & 0x800 else x
                values.append([x & 0xFFFFFFFF, x >> 32 & 0xFFFFFFFF])
                continue
            if size < 32:
                x &= (1 << size) - 1
                x -= (1 << size) if signed and x >> size - 1 else 0
            values.append([x & 0xFFFFFFFF])
        else:
            n = d * 2 if k == 'longs' else d
            values.append([mix(i * 64 + j + 400, seed) >> (mix(i * 64 + j + 500, seed) & 31) if h % 3 else bits(made_float(i * 8 + j, seed)) for j in range(n)])
    where = abi.layout(sig)
    words, floats, mask, at = [0] * (max([n + 1 for _, r, n in where if r == 'r'], default=0)), [0] * 16, 0, collections.Counter()
    for i, r, n in where:
        w = values[i][at[i]]
        at[i] += 1
        if r == 'r':
            words[n] = w
        else:
            floats[n] = w
            mask |= 1 << n
    return words, floats, mask


def taken(sig):
    """(how many words, which float registers) a function's arguments are in."""
    where = abi.layout(sig)
    return max([n + 1 for _, r, n in where if r == 'r'], default=0), functools.reduce(lambda a, b: a | b, [1 << n for _, r, n in where if r == 's'], 0)


KINDS = {(1, None): 1, (1, False): 1, (8, False): 2, (8, True): 3, (16, False): 4, (16, True): 5}


def kind_of(k, d):
    """The engine's number for a type whose values are narrower than a word."""
    return KINDS.get(d, 6 if d[0] == 64 else 0) if k == 'int' else 7 if k == 'double' else 6 if k in ('longs',) else 0


def small_on_stack(sig):
    """The bits that count of the arguments on the stack that are smaller than a word."""
    return {n - 4: (1 << sig.params[i][1][0]) - 1 for i, r, n in abi.layout(sig) if r == 'r' and n >= 4 and sig.params[i][0] == 'int' and sig.params[i][1][0] < 32}


def yes_or_no(sig):
    """The argument words that hold a bool: tools/flags.py makes sure that it is one, and any byte but 0 is a yes."""
    return {n for i, r, n in abi.layout(sig) if r == 'r' and sig.params[i][0] == 'int' and sig.params[i][1][0] == 1}


def known_objects(sig):
    """{argument word: size} of the objects that a function gets a pointer to."""
    out = {}
    for i, r, n in abi.layout(sig):
        t = sig.types[i] if i < len(sig.types) else ''
        m = re.fullmatch(r'(?:const )?([\w:<>, ]+?)(?: const)?[*&]', t)
        if sig.params[i][0] == 'ptr' and m and n < 8 and r == 'r' and (z := SIZES.get(m[1], 0)) >= 4:
            out[n] = min(z, 128)
    return out


def behind(sig, written=False):
    """{argument word: which bytes} of references to something small that the function only reads, or to what it writes."""
    out = {}
    for i, r, n in abi.layout(sig):
        k, d = sig.params[i]
        t = sig.types[i] if i < len(sig.types) else ''
        if k == 'ptr' and 0 < d[1] <= 16 and n < 8 and t.endswith('&') and written != (' const&' in t or t.startswith('const ')):
            out[n] = range(d[1])
    return out


# ---------------------------------------------------------------- which registers a function reads

NOP = 0xE1A00000                        # at the end of a function: the linker left out a jump to the next one


def jumps(image, base, addr, size):
    """The addresses that ARM code calls or jumps to outside of itself, or passes on."""
    out, at = set(), the_game().at
    for i, w in enumerate(struct.unpack_from(f'<{size // 4}I', image, addr - base)):
        if w >> 25 & 7 == 5:
            t = addr + 4 * i + 8 + (((w & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4 & 0xFFFFFFFF
            if not addr <= t < addr + size:
                out.add(t + (w >> 23 & 2 if w >> 28 == 15 else 0))
        elif w & ~1 in at:
            out.add(w & ~1)
        elif w == NOP and 4 * i + 4 == size:
            out.add(addr + size)
    return out


@functools.lru_cache(None)
def called(addr):
    game = the_game()
    f = game.at.get(addr)
    return frozenset() if not f or f.thumb else frozenset(jumps(game.image, BASE, f.addr, f.size))


def called_by_ours(obj, entry):
    """The same for ours: what our own copies of inline functions call counts too."""
    size = {a: n for a, n in obj.functions().values()}
    todo, seen, out = [entry], set(), set()
    while todo:
        a = todo.pop()
        if a in seen:
            continue
        seen.add(a)
        if a in obj.veneer_at.values():
            out.add(next(t for t, v in obj.veneer_at.items() if v == a) & ~1)
            continue
        for t in jumps(obj.image, OURS, a, size[a]) if a in size else ():
            (todo.append if OURS <= t < obj.veneers else out.add)(t)
    return out


MD = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
MD.detail = True
REGS = {getattr(capstone.arm, f'ARM_REG_R{i}'): 1 << i for i in range(4)}
REGS.update({getattr(capstone.arm, f'ARM_REG_S{i}'): 16 << i for i in range(16)})
REGS.update({getattr(capstone.arm, f'ARM_REG_D{i}'): 3 << 4 + 2 * i for i in range(8)})
ALL = (1 << 20) - 1


@functools.lru_cache(None)
def used(addr, depth=3):
    """Which of r0-r3 (bits 0-3) and s0-s15 (bits 4-19) a function of the game reads before setting them."""
    game = the_game()
    f = game.at.get(addr & ~1)
    if not f or f.thumb:
        return None
    seen, work, live = {}, [(f.addr, 0)], 0
    when, held, pool = None, 0, {}                      # set under a condition that still holds; constants
    while work:
        a, done = work.pop()
        while f.addr <= a < f.addr + f.size:
            if a in seen and seen[a] & done == seen[a]:
                break
            seen[a] = done & seen.get(a, ALL)
            ins = next(MD.disasm(game.bytes(a, 4), a, 1), None)
            if ins is None:
                break
            rd, wr = ins.regs_access()
            if ins.mnemonic.startswith(('vldm', 'vpop')):       # what it loads isn't said to be written
                into = {o.reg for o in ins.operands[0 if ins.mnemonic.startswith('vpop') else 1:]}
                rd, wr = [r for r in rd if r not in into], [*wr, *into]
            always = ins.cc in (capstone.arm.ARM_CC_AL, capstone.arm.ARM_CC_INVALID)
            text = ins.mnemonic + ' ' + ins.op_str
            reads = functools.reduce(lambda x, r: x | REGS.get(r, 0), rd, 0)
            if ins.cc != when:
                when, held = ins.cc, 0
            if not (re.match(r'(push|stmdb sp!)', text) and reads & 15 != 15):
                live |= reads & ~done & ~held
            lit = re.match(r'ldr (\w+), \[pc, #(0x[0-9a-f]+|\d+)\]', text) or re.match(r'ldr (\w+), \[pc\]()', text)
            if lit:
                at = a + 8 + int(lit[2] or '0', 0)
                pool[lit[1]] = game.u32(at) if game.contains(at, 4) else 0
            tail = re.match(r'bx (\w+)', text)
            if tail and tail[1] in pool and depth:
                live |= (used(pool[tail[1]] & ~1, depth - 1) or 0) & ~done
            m = re.match(r'(blx?|b)(\w\w)? #(0x[0-9a-f]+)', text)
            target = int(m[3], 16) if m else None
            if m and (m[1] != 'b' or not f.addr <= target < f.addr + f.size):
                live |= ((used(target, depth - 1) if depth else 0) or 0) & ~done & ~held
                if m[1] != 'b':
                    done = ALL
                elif always:
                    break
            elif m:
                work.append((target, done))
                if always:
                    break
            elif always and re.match(r'(bx |pop.*pc|ldm.*pc|ldr pc|mov pc|add pc)', text):
                break
            elif text.startswith('blx'):
                done = ALL
            if always and game.u32(a) == NOP and a + 4 == f.addr + f.size:
                live |= ((used(a + 4, depth - 1) if depth else 0) or 0) & ~done
            for r in wr:
                held |= REGS.get(r, 0)
                if always:
                    done |= REGS.get(r, 0)
            if re.match(r'(cmp|cmn|tst|teq|bl|vmrs)', text) or ins.update_flags:
                when = None
            a += 4
    return live


def words_used(addr):
    n = used(addr)
    return None if n is None else ((n & 15).bit_length(), n >> 4)


# ---------------------------------------------------------------- comparing

def word(v):
    return 'stack' if STACK <= v < STACK + STACK_SIZE else v


CALL, IO, STACKED, BEHIND, WRITE = 24, 3, 8, 288, 4             # words of the engine's records


class Did:
    """Everything a run did."""

    def __init__(self, e, r):
        def take(where, size, n):
            return struct.unpack(f'<{size * n}I', ctypes.string_at(where(), size * n * 4)) if n else ()
        self.status, self.bad, self.pc, self.r0, self.r1, self.s, self.unset_float = r.status, r.badAddr, r.badPc, r.r0, r.r1, tuple(r.s), r.unsetFloat
        c, s, u = take(e.calls, CALL, r.calls), take(e.onStack, STACKED, r.calls), take(e.below, STACKED, r.calls)
        b = ctypes.string_at(e.behindArguments(), 4 * BEHIND * r.calls) if r.calls else b''
        self.calls = [c[k:k + CALL] for k in range(0, len(c), CALL)]            # target, r0-r3, unset ones, s0-s15, unset ones, shape
        self.stack = [s[k:k + STACKED] for k in range(0, len(s), STACKED)]
        self.below = [u[k:k + STACKED] for k in range(0, len(u), STACKED)]
        self.behind = [b[k:k + 4 * BEHIND] for k in range(0, len(b), 4 * BEHIND)]
        i, w, n = take(e.ios, IO, r.io), take(e.writes, WRITE, r.writes), e.quietCount()
        self.io = [i[k:k + IO] for k in range(0, len(i), IO)]
        self.writes = {w[k]: w[k + 1:k + 4] for k in range(0, len(w), WRITE)}
        q = take(e.quietWrites, WRITE, n)
        self.quiet = {q[k]: q[k + 1] for k in range(0, len(q), WRITE)}


def unset(v):
    """Whether the game's value is what a register held that nothing set (see the engine)."""
    return 0x5AFE0004 <= v < 0x5AFE3010


def partly(v, w):
    """Whether the game stored a whole word for the sake of a byte or a halfword that is -1: the rest is what the register held."""
    return v >> 16 == 0x5AFE and (v & 0xFFFF == w & 0xFFFF == 0xFFFF or v & 0xFF == w & 0xFF == 0xFF and v >> 8 & 0xFF < 0x31)


class Returned(str):
    """A difference in what the function returns."""


class Calls(str):
    """A difference in which functions get called: it may only mean that one of the two has a function inside."""
    theirs = ours = None

    def of(self, theirs, ours):
        self.theirs, self.ours = theirs and theirs & ~1, ours and ours & ~1
        return self


class Near(str):
    """A difference in the last bits of a float."""


def as_float(v):
    return struct.unpack('<f', struct.pack('<I', v))[0]


def likely(v):
    return not v << 1 & 0xFFFFFFFF or 90 < (v >> 23 & 255) < 170


def near(a, b):
    if not likely(a) or not likely(b):
        return False
    x, y = as_float(a), as_float(b)
    return abs(x - y) <= max(abs(x), abs(y)) * 2e-6 or max(abs(x), abs(y)) < 1e-6


def same_float(a, b):
    return a == b or not (a | b) << 1 & 0xFFFFFFFF or a & 0x7FFFFFFF > 0x7F800000 and b & 0x7FFFFFFF > 0x7F800000       # 0 and -0 only where compared


def kind_of_difference(x, y, text, real=False):
    return Near(text) if real and near(x, y) else text


def same_text(a, b, obj):
    """Whether two addresses, in the game and in ours, hold the same string (or b is a copy of the game's constant)."""
    if obj is None or not OURS <= b < obj.veneers or not the_game().contains(a):
        return False
    end = obj.image.find(b'\0', b - OURS)
    n = end + 1 - (b - OURS)
    return end >= 0 and n > 0 and the_game().bytes(a, n) == bytes(obj.image[b - OURS:end + 1])


def compare(ret, a, b, name='', takes={}, lo=0, hi=0, obj=None, first=0, loose=False):
    """The first difference between the game's run and ours, or None. A difference that is only rounding comes last."""
    game = the_game()
    if b.status:
        k = next((k for k, (x, y) in enumerate(zip(a.calls, b.calls)) if x[0] & ~1 != y[0] & ~1), min(len(a.calls), len(b.calls)))
        x, y = (c[k][0] if len(c) > k else None for c in (a.calls, b.calls))
        if x or y:                                              # maybe only in something that one of the two has inside
            return Calls(f'ours stopped: {STATUS[b.status]} {b.bad:#x} at {b.pc:#x}, after call {k}').of(x, y)
        return f'ours stopped: {STATUS[b.status]} {b.bad:#x} at {b.pc:#x}'
    rounding = None

    def found(text):
        nonlocal rounding
        if isinstance(text, Near):
            rounding = rounding or text
            return None
        return text
    for k, (x, y) in enumerate(zip(a.calls, b.calls)):
        if x[0] & ~1 != y[0] & ~1 and not same_stub(x[0], y[0], obj) and one_of(x[0]) != one_of(y[0]):
            return Calls(f'call {k}: the game calls {game.name_of(x[0] & ~1) or hex(x[0])}, ours {game.name_of(y[0] & ~1) or hex(y[0])}').of(x[0], y[0])
        n, mask = takes.get(x[0] & ~1) or words_used(x[0] & ~1) or ((4, 0) if x[0] >> 28 == 15 else (int(x[1] != x[0] and x[1] != x[0] & ~1), 0))
        if y[23]:                                               # through a pointer, and ours says what it passes
            n, mask = max(n, y[23] >> 16 & 15), mask | y[23] & 0xFFFF
        who, bools = f'call {k} ({game.name_of(x[0] & ~1) or hex(x[0])})', takes.get(('bools', x[0] & ~1), ())
        for j in range(min(n, 4)):
            v, w = x[1 + j], y[1 + j]
            if x[0] >> 28 == 15 and not SVC.get(x[0] & 0xFF, 15) >> j & 1:
                continue
            if word(v) != word(w) and not x[5] >> j & 1 and not unset(v) and not same_text(v, w, obj) and not (j in bools and w == bool(v & 0xFF)):
                d = found(kind_of_difference(v, w, f'{who}: argument {j} is {v:#x} in the game, {w:#x} in ours', True))
                if d:
                    return d
        for j in range(16):
            v, w = x[6 + j], y[6 + j]
            if mask >> j & 1 and not same_float(v, w) and not x[22] >> j & 1 and not unset(v):
                d = found(kind_of_difference(v, w, f'{who}: s{j} is {as_float(v):.9g} in the game, {as_float(w):.9g} in ours', True))
                if d:
                    return d
        small = takes.get(('stack', x[0] & ~1), {})
        for j, (v, w) in enumerate(zip(a.stack[k], b.stack[k])):
            if word(v) != word(w) and (v ^ w) & small.get(j, 0xFFFFFFFF) and not unset(v) and not same_text(v, w, obj) and not (4 + j in bools and w & 0xFF == bool(v & 0xFF)):
                d = found(kind_of_difference(v, w, f'{who}: argument {4 + j} is {v:#x} in the game, {w:#x} in ours', True))
                if d:
                    return d
        for j in range(y[23] >> 21 & 15):                       # through a pointer: the words on the stack that ours says it passes
            v, w = a.below[k][j], b.below[k][j]
            if word(v) != word(w) and not unset(v) and not unset(w) and not partly(v, w) and not same_text(v, w, obj) and not same_float(v, w):
                d = found(kind_of_difference(v, w, f'{who}: argument {4 + j} is {v:#x} in the game, {w:#x} in ours', True))
                if d:
                    return d
        for j, size in takes.get(('behind', x[0] & ~1), {}).items():
            v, w = (x[1 + j], y[1 + j]) if j < 4 else (a.stack[k][j - 4], b.stack[k][j - 4])
            if word(v) == word(w) == 'stack':                   # what it points to: each has its own copy
                p, q = (struct.unpack_from('<36I', z.behind[k], 144 * j) for z in (a, b))
                for o in range(0, len(size), 4):
                    both = (p[32] & q[32]) >> o & 15                         # the bytes that both have set
                    bits = sum(255 << 8 * k for k in range(4) if both >> k & 1)
                    if both and word(p[o // 4]) != word(q[o // 4]) and (p[o // 4] ^ q[o // 4]) & bits and not unset(p[o // 4]) and not partly(p[o // 4], q[o // 4]) and not same_text(p[o // 4], q[o // 4], obj) and not same_float(p[o // 4], q[o // 4]):
                        d = found(kind_of_difference(p[o // 4], q[o // 4], f'{who}: argument {j} points to {p[o // 4]:#x} at +{o:#x} in the game, {q[o // 4]:#x} in ours', True))
                        if d:
                            return d
        for j, size in takes.get(('known', x[0] & ~1), {}).items():         # objects: what nobody can say for sure, for the place may hold leftovers
            v, w = (x[1 + j], y[1 + j]) if j < 4 else (a.stack[k][j - 4], b.stack[k][j - 4])
            if word(v) == word(w) == 'stack' and a.behind[k][144 * j:144 * j + 144] != b.behind[k][144 * j:144 * j + 144]:
                p, q = (struct.unpack_from('<36I', z.behind[k], 144 * j) for z in (a, b))
                for o in range(0, size, 4):
                    m, n = p[32 + o // 32] >> o % 32 & 15, q[32 + o // 32] >> o % 32 & 15
                    if m and not n and not unset(p[o // 4]):
                        SUSPECT.setdefault(f'{x[0]:08X}+{o:X}', 'only the game sets')
                    elif m & n == 15 and p[o // 4] != q[o // 4] and word(p[o // 4]) != word(q[o // 4]) and not unset(p[o // 4]) and not partly(p[o // 4], q[o // 4]) and not same_text(p[o // 4], q[o // 4], obj) and not same_float(p[o // 4], q[o // 4]):
                        SUSPECT.setdefault(f'{x[0]:08X}+{o:X}', 'other')
    if len(a.calls) != len(b.calls):
        n = min(len(a.calls), len(b.calls))
        return Calls(f'the game makes {len(a.calls)} calls, ours {len(b.calls)}').of(*(c[n][0] if len(c) > n else None for c in (a.calls, b.calls)))
    if a.io != b.io:
        k = next((k for k, (x, y) in enumerate(zip(a.io, b.io)) if x[:2] != y[:2] or word(x[2]) != word(y[2])), min(len(a.io), len(b.io)))
        if k < max(len(a.io), len(b.io)):
            return f'coprocessor write {k}: {[tuple(map(hex, x)) for x in a.io[k:k + 1]]} in the game, {[tuple(map(hex, x)) for x in b.io[k:k + 1]]} in ours'
    for addr in sorted(set(a.writes) | set(b.writes)):
        if addr not in a.writes and OURS <= addr < OURS + OURS_SIZE:
            continue                                            # a variable that only ours has
        if addr not in a.writes and re.search(r'D[012]Ev$', name) and (b.writes[addr][0] in made_tables() or game.name_of(b.writes[addr][0] - 8).startswith('_ZTV')):
            continue                                            # the other way around: the game's compiler saw that nobody asks for the table
        x = a.writes.get(addr) or (b.writes[addr][1],) * 2 + (0,)
        y = b.writes.get(addr) or (a.writes[addr][1],) * 2 + (0,)
        if word(x[0]) != word(y[0]) and not unset(x[0]) and not partly(x[0], y[0]):
            if (lo <= x[0] < hi or x[0] == 0xF000000) and (OURS <= y[0] < OURS + 0x200000 or unset(y[0])):
                continue                                        # a return address that a callee keeps, a constant left in a register
            if re.search(r'D[012]Ev$', name) and (game.name_of(x[0] - 8).startswith('_ZTV') or x[0] in made_tables() or loose and TEXT_END <= x[0] < BSS_END):
                continue                                        # an empty destructor: clang doesn't set the table of an object that ends
            if same_text(x[0], y[0], obj) or loose and TEXT_END <= x[0] < BSS_END and OURS <= y[0] < OURS + OURS_SIZE:
                continue                                        # upstream's tables have no names
            if x[2] and y[2] and same_float(x[0], y[0]) and x[0] << 1 & 0xFFFFFFFF:
                continue
            d = found(kind_of_difference(x[0], y[0], f'memory at {addr:#x}: {x[0]:#x} in the game, {y[0]:#x} in ours', x[2] or y[2]))
            if d:
                return d
    k, d = ret
    if k == 'void' or k == 'result':
        return rounding
    if k in ('float', 'floats'):
        for j in range(d or 1):
            if not same_float(a.s[j], b.s[j]) and not unset(a.s[j]):
                x = found(kind_of_difference(a.s[j], b.s[j], f'returns {as_float(a.s[j]):.9g} in the game, {as_float(b.s[j]):.9g} in ours', True))
                if x:
                    return Returned(x)
        return rounding
    if k in ('double', 'doubles'):
        return Returned(f'returns {a.s} in the game, {b.s} in ours') if a.s[:2] != b.s[:2] else rounding
    if k == 'int' and d[0] == 1 and bool(a.r0 & 0xFF) == bool(b.r0 & 0xFF):
        return rounding                                         # ours makes any set byte 1
    mask = (1 << d[0]) - 1 if k == 'int' and d[0] < 32 else 0xFFFFFFFF
    if a.r0 == first and k != 'ptr' and HEAP <= first < HEAP + 0x1000000:
        return rounding                                         # the game reaches the end without a return: r0 is still the first argument
    if word(a.r0 & mask) != word(b.r0 & mask) and not unset(a.r0) and not same_text(a.r0, b.r0, obj) or (kind_of(k, d) == 6 and a.r1 != b.r1):
        return Returned(f'returns {a.r0:#x} in the game, {b.r0:#x} in ours')
    return rounding


def forgiven(a, others, b):
    """The game's run with ours in place of every byte that changes in the game's version itself when what nothing had set holds
    something else. None if it then does other things altogether."""
    def bytes_of(v, vs):
        m = 0
        for w in vs:
            m |= v ^ w
        return sum(255 << i for i in (0, 8, 16, 24) if m >> i & 255)
    if b.status or len(a.calls) != len(b.calls) or any(o.status or [c[0] for c in o.calls] != [c[0] for c in a.calls] or len(o.io) != len(a.io) for o in others):
        return None

    def mix(x, xs, y):
        return tuple(v if v == w else v & ~(m := bytes_of(v, us)) | w & m for v, w, *us in zip(x, y, *xs))
    out = copy.copy(a)
    out.calls = [(x[0], *mix(x[1:5], [o.calls[k][1:5] for o in others], b.calls[k][1:5]), x[5], *mix(x[6:22], [o.calls[k][6:22] for o in others], b.calls[k][6:22]), *x[22:]) for k, x in enumerate(a.calls)]
    out.stack = [mix(x, [o.stack[k] for o in others], b.stack[k]) for k, x in enumerate(a.stack)]
    out.below = [mix(x, [o.below[k] for o in others], b.below[k]) for k, x in enumerate(a.below)]
    un = lambda z: struct.unpack(f'<{BEHIND}I', z)
    out.behind = [struct.pack(f'<{BEHIND}I', *mix(un(x), [un(o.behind[k]) for o in others], un(b.behind[k]))) for k, x in enumerate(a.behind)]
    out.writes = dict(a.writes)
    for at in set(a.writes).union(*(o.writes for o in others)):
        was = next(d.writes[at][1] for d in (a, *others) if at in d.writes)
        x = a.writes.get(at, (was, was, 0))
        out.writes[at] = (*mix(x[:1], [o.writes.get(at, (was,))[:1] for o in others], b.writes.get(at, (was,))[:1]), *x[1:])
    out.r0, out.r1 = mix((a.r0, a.r1), [(o.r0, o.r1) for o in others], (b.r0, b.r1))
    out.s = mix(a.s, [o.s for o in others], b.s)
    return out


def same_stub(a, b, obj):
    return False


def run_always(these=(), more=()):
    """Functions that run even when calls are only logged: small ones that call nothing, because they may be inside in ours, and those given."""
    e, game = engine(), the_game()
    OPENED[:] = these or OPENED
    e.alwaysRun(0, 0)
    for a in empty_ones():
        e.alwaysRun(a, a + 4)
    for a in OPENED:
        f = game.at.get(a)
        if f and f.size <= 40 and not called(a):
            e.alwaysRun(f.addr, f.addr + f.size)
    for a in {*more, *(int(x, 16) for x in CONFIG.get('always', ()))}:       # ...and those that write commands for the GPU: how many depends on where the place is
        e.alwaysRun(a, a + game.at[a].size)
    guard = game.at.get(GUARD_ACQUIRE)
    e.alwaysRun(GUARD_ACQUIRE, GUARD_ACQUIRE + (guard.size if guard and not guard.thumb else 0x12))


SIZES = {}                              # {class: how many bytes one has}, as far as tools/draft.py knows
SUSPECT = {}                            # {function + offset behind an argument: what is odd there}, of the last function that was tested
OPENED = []
CONSTRUCTORS = set()                    # and destructors, as far as tools/draft.py knows


@functools.lru_cache(None)
def empty_ones():
    """Functions with nothing in them, such as the constructor of a vector: whether they are called makes no difference."""
    game = the_game()
    return [a for a, f in game.at.items() if f.size == 4 and not f.thumb and game.u32(a) == 0xE12FFF1E]


def load_world(obj, sigs):
    """Puts the game and our code in memory; returns how many words the known functions take."""
    e, game = engine(), the_game()
    e.clearImage()
    World.count += 1
    changed = game.changed
    e.writable((ctypes.c_uint32 * len(changed))(*changed), len(changed))
    e.variablesFrom(RODATA_END)
    e.variables(1)
    e.divisions(0, 0)
    e.resultKind(0, 0)
    e.argumentWords(0, 0)
    e.floatsTaken(0, 0)
    e.outputBytes(0, 0, 0, 0)
    e.helper(0, 0)
    for a, what in game.helpers.items():
        e.helper(a, WHAT.index(what))
        if a in WAYS:
            e.helper(WAYS[a], WHAT.index(what))
    takes, own = {}, set(obj.functions())
    for name, sig in sigs.items():
        a = address_of(name, obj.loose)
        if a is None or obj.loose and name in own and not name.startswith(('func_', '_Z')):
            continue
        a &= ~1
        n, mask = takes[a] = taken(sig)
        takes['stack', a], takes['behind', a], takes['bools', a] = small_on_stack(sig), behind(sig), yes_or_no(sig)
        takes['known', a] = {j: z for j, z in known_objects(sig).items() if j not in takes['behind', a]}
        for j, which in behind(sig, True).items():
            e.outputBytes(a, j, which.start, which.stop)
        for j in behind(sig):
            e.outputBytes(a, j, 255, 0)
        e.argumentWords(a, n)
        e.floatsTaken(a, mask)
        if kind_of(*sig.ret):
            e.resultKind(a, kind_of(*sig.ret))
    e.load(BASE, game.image, len(game.image))
    these = [a & ~1 for a, n in game.symbols if re.search(r'[CD][12]E', n) or '::' in n and cxx.special(n)] + returning_first()
    if obj.loose:
        these += [address_of(n, True) for n in sigs if re.search(r'[CD][12]E', n) and address_of(n, True)]
        these += [a & ~1 for n, a in obj.names.items() if re.search(r'[CD][12]E', n)]
    these += sorted(CONSTRUCTORS)
    run_always(these)
    e.returnsThis((ctypes.c_uint32 * len(these))(*these), len(these))
    kept = keeping()
    e.keeps((ctypes.c_uint32 * len(kept))(*kept), (ctypes.c_uint32 * len(kept))(*kept.values()), len(kept))
    size = (obj.veneers - OURS + 0x7F) & ~0x7F
    e.load(OURS, bytes(obj.image[:size]), size)
    return takes


class World:
    count = 0                           # goes up when the engine's memory is set up anew


@functools.lru_cache(None)
def pool(addr):
    """The words of a function that are constants, not instructions."""
    f = the_game().at[addr]
    code, out, todo, seen = the_game().words(f), set(), [0], set()
    while todo:                                                 # what can't be reached is data
        i = todo.pop()
        while i < len(code) and i not in seen:
            seen.add(i)
            w = code[i]
            always = w >> 28 == 14
            if w >> 25 & 7 == 5 and w >> 28 < 15:
                t = i + 2 + (((w & 0xFFFFFF) ^ 0x800000) - 0x800000)
                if 0 <= t < len(code):
                    todo.append(t)
                if always and not w >> 24 & 1:
                    break
            elif w & 0x0FFFF010 == 0x008FF000 or w & 0x0FFFF010 == 0x079FF000 & 0x0FFFF010:         # a switch: add pc, pc, r, lsl #2
                n = next((code[j] & 0xFFF for j in range(i - 1, max(i - 12, -1), -1) if code[j] & 0x0FF00000 == 0x03500000), 0)
                if w & 0x0FF00000 == 0x00800000:
                    todo += range(i + 2, min(i + 3 + n, len(code)))
                else:
                    for j in range(i + 2, min(i + 3 + n, len(code))):
                        out.add(j)
                        if addr <= code[j] < addr + f.size:
                            todo.append((code[j] - addr) // 4)
                if always:
                    break
            elif always and (w & 0x0FFFFFF0 == 0x012FFF10 or w & 0x0E108000 == 0x08108000 or w & 0x0C10F000 == 0x0410F000 or w & 0x0DEFF000 == 0x01A0F000):
                if not i or code[i - 1] & 0x0FFFFFFF != 0x01A0E00F:     # after mov lr, pc it is a call
                    break
            i += 1
    return {addr + 4 * i for i in range(len(code)) if i not in seen or i in out}


@functools.lru_cache(None)
def strides(addr):
    """How far apart the items of the lists may be that a function goes through."""
    f = the_game().at[addr]
    if f.thumb:
        return []
    found, code = {}, the_game().words(f)
    multiplies = any(w & 0x0FC000F0 == 0x00000090 for w in code)
    for w in code:
        what, value = w >> 21 & 0x7F, w & 0xFF
        value = (value >> (w >> 7 & 30) | value << 32 - (w >> 7 & 30)) & 0xFFFFFFFF
        if w >> 28 == 15:
            continue
        if what == 0x14 and w >> 16 & 15 == w >> 12 & 15 and w >> 16 & 15 != 13 or what == 0x1D and multiplies:
            size = value                                        # add r, r, #n; mov r, #n
        elif w & 0x0E000070 in (0, 0x06000000) and w >> 7 & 31:
            size = 1 << (w >> 7 & 31)                           # an index that is shifted
        else:
            continue
        if 0 < size <= 0x800:
            found[max(size, 4)] = found.get(max(size, 4), 0) + 1
    return sorted(found, key=lambda n: (n % 4 != 0, -n))[:8]


@functools.lru_cache(None)
def explained():
    """{function: (which differences are meant, in which worlds, why)}."""
    path = ROOT + '/config/explained.tsv'
    rows = [line.rstrip('\n').split('\t') for line in open(path, encoding='utf-8') if '\t' in line and line[0] != '#'] if os.path.exists(path) else []
    return {name: (re.compile(what), when and compile(when, name, 'eval'), why) for name, what, when, why in rows}


def always_explained(name, diff):
    """Whether a difference in memory is meant in every world (explained.tsv: True)."""
    text = str(diff)
    return name in explained_always() and text.startswith('memory at') and bool(explained()[name][0].match(text))


@functools.lru_cache(None)
def explained_always():
    path = ROOT + '/config/explained.tsv'
    return {x[0] for x in (line.split('\t') for line in open(path, encoding='utf-8')) if len(x) > 2 and x[2] == 'True'} if os.path.exists(path) else set()


def is_explained(name, diff, e, did, args):
    if name not in explained():
        return False
    what, when, _ = explained()[name]
    return bool(what.match(diff)) and (not when or bool(eval(when, {
        'this': args[0] if args else 0, 'args': args, 'u32': lambda a: did.writes[a][1] if a in did.writes else e.peek(a) & 0xFFFFFFFF})))


def test(f, entry, sig, obj, runs=RUNS, name='', takes={}, limit=0):
    """(grade, note, coverage) of one function."""
    # What a call through a pointer returns is made up. When the code reads it as a bool or another narrow type,
    # only values of that type tell anything: those are tried when full words don't give the same result.
    first = None
    for kind, what in enumerate(('', 'bool', 'u8', 's8', 'u16', 's16')):
        engine().stubKind(kind)
        grade, note, reached = test_with(f, entry, sig, obj, runs, name, takes, limit)
        if grade == 'untested' and runs < 4000:                 # few worlds are possible, or it takes long
            grade, note, reached = test_with(f, entry, sig, obj, 2000, name, takes, limit or 20)
            if grade == 'untested':
                grade, note, reached = test_with(f, entry, sig, obj, runs // 4, name, takes, limit or 40, 100)
        if grade == 'partial' and runs < 4000:                  # much of it wasn't reached
            grade, note, reached = test_with(f, entry, sig, obj, runs * 50, name, takes, limit or 30)
            if grade == 'partial' and 'without an end' in note:
                more = test_with(f, entry, sig, obj, runs, name, takes, 60, 12)
                if more[0] != 'untested' and (more[0] != 'partial' or more[2] > reached):
                    grade, note, reached = more
        if grade != 'WRONG':
            return grade, note + (f', calls through pointers return {what}' if kind else ''), reached
        first = first or (grade, note, reached)
        if not engine().stubCalled():
            break
    engine().stubKind(0)
    return first


def test_with(f, entry, sig, obj, runs, name, takes, limit, longer=1):
    e = engine()
    SUSPECT.clear()
    start, end, hi = f.addr | f.thumb, obj.veneers, f.addr + f.size
    for t in called(f.addr):
        if t not in takes and words_used(t):
            e.argumentWords(t, words_used(t)[0])
            e.floatsTaken(t, words_used(t)[1])
    theirs, ours = called(f.addr), called_by_ours(obj, entry)
    e.guarded(0, 0, 0)
    impossible, rare, changed, doubt = [], 0, 0, []     # differences in worlds that the types rule out; explained ones; repaired worlds; worlds the game never has
    cover = (ctypes.c_uint8 * (f.size // 2 + 1))()
    good, why, forever, inlined, reached_real, rounding = {0: 0, 1: 0}, {}, 0, None, 0, None
    ret = ('void', None) if sig.params and sig.params[0][0] == 'result' else sig.ret
    e.function(f.addr, hi)
    constants = pool(f.addr) if not f.thumb else ()
    code = [a for a in range(0, f.size, 2 if f.thumb else 4) if f.addr + a not in constants]
    objects = 0
    for i in range(16):
        e.argumentKind(i, 0)
    for i, r, n in abi.layout(sig):
        k, d = sig.params[i]
        if r == 'r' and n < 16:
            if k == 'result' or k == 'ptr' and (d[0] or i == 0 and sig.this):
                objects |= 1 << n
            e.argumentKind(n, kind_of(k, d) if k == 'int' and d[0] < 32 else 0)

    def world(seed):
        args, floats, mask = arguments(sig, seed)
        e.floatArguments((ctypes.c_uint32 * 16)(*floats), mask)
        return args, (ctypes.c_uint32 * max(len(args), 1))(*args)

    def ruled_out(words, count, seed, mock):
        """Whether ours, with checks for bools, enums and indices built in, finds a value that can't be."""
        sane = obj.sane and obj.sane()
        at = sane and sane.functions().get(name)
        if not at:
            return False
        r = Result()
        e.run(at[0], words, count, seed, mock, 0, f.addr, hi, SANE, sane.veneers, 80000 * longer, None, ctypes.byref(r))
        return r.status == 3 and r.badAddr & 0xFFF000F0 == 0xE7F000F0      # what a check that fails runs into

    def repaired(words, count, seed, mock):
        """What such a world shows when the values that can't be are changed to possible ones: (Did, difference, doubtful), or None."""
        sane, r = obj.sane(), Result()
        at = sane.functions()[name][0]
        for salt in range(60):
            how = e.repair(at, words, count, seed, mock, SANE, sane.veneers, 80000 * longer, salt)
            if not how:
                return None
            e.run(start, words, count, seed, mock, 2, f.addr, hi, OURS, end, 20000 * longer, None, ctypes.byref(r))
            if r.status:
                return None
            if how == 2:
                a, doubtful, results = Did(e, r), e.sawUnset() or e.sawOdd(), e.sawUnsetResult() or r.unsetFloat
                e.run(entry, words, count, seed, mock, 0, f.addr, hi, OURS, end, 80000 * longer, None, ctypes.byref(r))
                diff = compare(ret, a, Did(e, r), name, takes, f.addr, hi, obj, words[0] if count else 0, obj.loose)
                return a, diff, bool(diff) and bool(doubtful or results and isinstance(diff, Returned))
        return None

    def judge(r, args, words, seed, mock):
        """Runs ours in the world that the game's version just ran in. Returns 'stop', 'next', or a difference that counts."""
        nonlocal changed, inlined, rare, rounding
        a, unset_read, odd = Did(e, r), e.sawUnset(), e.sawOdd()
        unset_result = r.unsetFloat if ret[0] in ('float', 'floats', 'double', 'doubles') else e.sawUnsetResult()
        e.run(entry, words, len(args), seed, mock, 0, f.addr, hi, OURS, end, 80000 * longer, None, ctypes.byref(r))
        b, nan = Did(e, r), e.sawNan()
        diff = compare(ret, a, b, name, takes, f.addr, hi, obj, args[0] if args else 0, obj.loose)
        if isinstance(diff, Near):
            rounding, diff = rounding or diff, None
        if diff and (unset_read or unset_result and isinstance(diff, Returned)):
            others = []
            for s in (0x2E51A2B4, 0x91D4C76C):
                e.salt(s)
                e.run(start, words, len(args), seed, mock, 0, f.addr, hi, OURS, end, 80000 * longer, None, ctypes.byref(r))
                others.append(Did(e, r))
            e.salt(0)
            better = forgiven(a, others, b)
            if better and not compare(ret, better, b, name, takes, f.addr, hi, obj, args[0] if args else 0, obj.loose):
                good[mock] += 1
                return None
            doubt.append(diff)
            return 'next'
        if diff and (odd or nan or ruled_out(words, len(args), seed, mock)):
            better = None if odd or nan or changed >= 4 * runs else repaired(words, len(args), seed, mock)
            if better is None or better[2]:
                impossible.append(diff)
                return 'next'
            a, diff, _ = better
            changed += 1
            if isinstance(diff, Near):
                rounding, diff = rounding or diff, None
        if diff and not isinstance(diff, Calls):                    # a made-up pointer that came out of an address on the stack: the game's own result changes with the place of the stack
            e.lowerStack(24)
            e.run(start, words, len(args), seed, mock, 0, f.addr, hi, OURS, end, 80000 * longer, None, ctypes.byref(r))
            lower = Did(e, r)
            e.lowerStack(0)
            if compare(ret, a, lower, name, takes, f.addr, hi, None, args[0] if args else 0):
                doubt.append(diff)
                return 'next'
        # A word that is always another one, and meant so: everything else has to be the same.
        while diff and always_explained(name, diff):
            at = int(str(diff).split(':')[0].split()[-1], 16)
            if a.writes.pop(at, None) is None and b.writes.pop(at, None) is None:
                break
            b.writes.pop(at, None)
            diff = compare(ret, a, b, name, takes, f.addr, hi, obj, args[0] if args else 0, obj.loose)
            if isinstance(diff, Near):
                rounding, diff = rounding or diff, None
        # One of the two may have a function inside that the other calls.
        if isinstance(diff, Calls) and (diff.theirs in theirs - ours or diff.ours in ours - theirs) and mock and good[0] >= runs // 2:
            inlined = inlined or diff
            return 'stop'
        if diff and is_explained(name, diff, e, a, args) and (explained()[name][1] or rare < runs // 16):
            impossible.append(diff)
            rare += 1
            return 'next'
        if diff:
            return f'{"mocked " if mock else ""}run {seed} ({", ".join(hex(x) for x in args)}): {diff}'
        good[mock] += 1
        return None

    for mock in (0, 1):
        if mock:
            reached_real = sum(1 for a in code if cover[a // 2]) / max(len(code), 1)
        bad, until = 0, time.process_time() + limit
        if mock and good[0] >= runs // 2 and re.search(r'D[012]Ev$', name):
            break                                               # clang leaves out calls to empty destructors
        for n in range(runs * 4):
            if n >= runs + len(impossible) or limit and time.process_time() > until:
                break
            seed, r = n * 2 + mock + 1, Result()
            args, words = world(seed)
            e.run(start, words, len(args), seed, mock, 1, f.addr, hi, OURS, end, 20000 * longer, cover, ctypes.byref(r))
            # It may be meant to go on forever: what it calls tells. (One that gets a pointer each time runs out of corrections.)
            if mock and (r.status == 1 or r.status == 2 and r.calls >= 64):
                a = Did(e, r)
                e.run(entry, words, len(args), seed, mock, 0, f.addr, hi, OURS, end, 20000 * longer, None, ctypes.byref(r))
                b = Did(e, r)
                k = min(len(a.calls), len(b.calls)) - (4 if r.status == 2 else 0)       # the last ones may be from a world that was corrected after
                if b.status == a.status and k >= 8:
                    m = min(len(a.io), len(b.io))
                    a.calls, b.calls, a.io, b.io, a.writes, b.writes, b.status = a.calls[:k], b.calls[:k], a.io[:m], b.io[:m], {}, {}, 0
                    diff = compare(('void', None), a, b, name, takes, obj=obj, loose=obj.loose)
                    if isinstance(diff, Near):
                        rounding, diff = rounding or diff, None
                    if diff and (ruled_out(words, len(args), seed, mock) or is_explained(name, diff, e, a, args)):
                        impossible.append(diff)
                        continue
                    if diff:
                        return 'WRONG', f'mocked run {seed} ({", ".join(hex(x) for x in args)}): {diff}', 0
                    forever += 1
                    good[mock] += 1
                    continue
                r.status = 1
            if r.status:
                if os.environ.get('SHOW_STOPS') and bad < 6:
                    print(f'    the game stops ({mock}): {STATUS[r.status]} {r.badAddr:08X} at {r.badPc:08X}, call {r.calls}', [hex(x[0]) for x in Did(e, r).calls[-3:]])
                why[STATUS[r.status]] = why.get(STATUS[r.status], 0) + 1
                bad += 1
                if bad >= max(24, runs // 4) and not good[mock]:
                    break                                       # it never gets anywhere in this mode
                continue
            said = judge(r, args, words, seed, mock)
            if said == 'stop':
                break
            if said and said != 'next':
                return 'WRONG', said, 0
    until = time.process_time() + (limit or 4 * max(1, min(runs / 160, 10)))
    left = ctypes.c_uint32(3000 * max(1, runs // 160))
    # Worlds made for the branches that chance didn't reach, some of them with lists whose items are all alike.
    stop = 0
    for turn, (k, n) in enumerate([(k, None) for k in range(16)] + [(k, n) for n in strides(f.addr) + [0] for k in range(4)] if not f.thumb else ()):
        wide = n is not None
        if sum(1 for a in code if cover[a // 2]) >= (0.9 if wide else 1) * len(code) and turn > 3:
            break
        if wide:
            now = time.process_time()
            stop = stop or now + (25 if runs > RUNS else 8)
            if now > stop:
                break
            left, until = ctypes.c_uint32(3000 * max(1, runs // 1600)), min(now + 3, stop)
        e.stride(n or 0, wide)
        mock = 1 - k % 2
        if inlined and mock or not good[mock] and longer == 1 or mock and re.search(r'D[012]Ev$', name):
            continue
        seed, r = k // 2 * 2 + mock + 1, Result()
        args, words = world(seed)
        e.steerBegin(turn == bool(inlined) or wide and k == 0, objects)
        e.steerFor(max(0, int((until - time.process_time()) * 1000)))
        while time.process_time() < until and e.steer(start, words, len(args), seed, mock, f.addr, hi, OURS, end, 20000 * longer, cover, ctypes.byref(left), ctypes.byref(r)):
            said = judge(r, args, words, seed, mock)
            if said == 'stop':
                break
            if said and said != 'next':
                e.stride(0, 0)
                return 'WRONG', 'steered ' + said, 0
    e.stride(0, 0)
    reached = sum(1 for a in code if cover[a // 2]) / max(len(code), 1)
    if inlined:                                                 # what only the runs with logged calls reached doesn't count
        good[1], reached = 0, reached_real
    if len(doubt) > sum(good.values()) and good[0] + good[1] < runs // 16:
        return 'WRONG', f'{len(doubt)} runs, all in worlds that the game never has: {doubt[0]}', 0
    if not sum(good.values()):
        return 'untested', f'the game never finished: {why}' if not impossible else f'all worlds impossible: {impossible[0]}', reached
    if name in explained() and sum(good.values()) < runs // 8:
        return 'WRONG', f'{len(impossible)} runs differ and only {sum(good.values())} agree, too many for "{explained()[name][2]}": {impossible[0]}', 0
    note = f'{good[0]}+{good[1]} runs, {reached:.0%} reached' + ''.join(f', {n} {what}' for n, what in (
        (len(doubt), 'not counted (unset stack, odd bools)'), (changed, 'worlds made possible'), (len(impossible), 'impossible worlds'), (forever, 'without an end')) if n)
    if SUSPECT:
        note += ', odd: ' + ' '.join(sorted(f'{k}{"=" if v == "other" else ""}' for k, v in SUSPECT.items())[:12])
    note += (f' ({explained()[name][2]})' if name in explained() else '') + (f', calls differ ({inlined})' if inlined else '')
    if reached < 0.75 or len(doubt) > sum(good.values()):
        return 'partial', note, reached
    if rounding:
        return 'rounding', f'{note}: {rounding}', reached
    return ('equivalent' if good[0] >= min(runs, RUNS) // 8 else 'mocked'), note, reached


# ---------------------------------------------------------------- units

SANITIZE = ['-fsanitize=bool,enum,bounds', '-fsanitize-trap=bool,enum,bounds']
INCLUDE = ['-I', TREE + '/include'] * (TREE != ROOT) + ['-I', ROOT + '/include']


def INCLUDE_AT(into):
    return ['-I', into + '/include', '-I', ROOT + '/include']



def ir_of(path, sane=False, flags=None):
    text = by_table(open(path, encoding='utf-8').read())
    args = [CLANG, *(flags or FLAGS + INCLUDE), *(SANITIZE if sane else []), '-I', os.path.dirname(path), '-x', 'c++', '-', '-w', '-S', '-emit-llvm', '-Xclang', '-disable-llvm-passes', '-o', '-']
    r = subprocess.run(args, input='#line 1 "' + path.replace('\\', '/') + '"\n' + text, capture_output=True, text=True, encoding='utf-8', errors='replace')
    return r.stdout, r.returncode, r.stderr


SHAPE = 0x0B000FF0
VIRTUAL = set()                         # names of virtual functions


def by_table(text):
    """a.b.f() as (&a.b)->f() for virtual functions: the game's compiler looks into the object's table for them, clang knows better."""
    if not VIRTUAL and TREE:
        VIRTUAL.update(from_tables().get('virtual', ()))
    if not VIRTUAL:
        return text
    out, at = [], 0
    for m in re.finditer(r'\.(\w+)\(', text):
        if m[1] not in VIRTUAL or m.start() < at:
            continue
        i, line = m.start(), text.rfind('\n', 0, m.start()) + 1
        while i > line:                                                     # back to where the object's name begins
            x = text[i - 1]
            if x == ']':
                depth, i = 1, i - 1
                while i > line and depth:
                    i -= 1
                    depth += {']': 1, '[': -1}.get(text[i], 0)
            elif x.isalnum() or x == '_' or x == '.':
                i -= 1
            elif text[i - 2:i] == '->':
                i -= 2
                if text[i - 1] == ')':
                    depth, i = 1, i - 1
                    while i > line and depth:
                        i -= 1
                        depth += {')': 1, '(': -1}.get(text[i], 0)
                    while text[i - 1].isalnum() or text[i - 1] in '_:.':
                        i -= 1
            else:
                break
        name = text[i:m.start()]
        if i < at or not re.match(r'[A-Za-z_(]', name) or re.match(r'\d', name) or text[i - 1] in ')&' or name.endswith(')'):
            continue
        out += [text[at:i], f'(&{name})->{m[1]}(']
        at = m.end()
    return ''.join(out) + text[at:]


def shapes(text):
    """Has every call through a pointer say first which registers its arguments are in: the checker can't know otherwise."""
    types = abi.Types(text)

    def call(m):
        depth, j = 1, m.end()
        while depth:
            depth += {'(': 1, ')': -1}.get(text[j], 0)
            j += 1
        sig = abi.Sig(('void', None), [abi.parameter(p, types) for p in abi.split(text[m.end():j - 1]) if p != '...'])
        n, mask = taken(sig)
        return f'  store volatile i32 {1 << 20 | min(n, 4) << 16 | mask | min(max(n - 4, 0), 8) << 21}, ptr inttoptr (i32 {SHAPE} to ptr), align 4\n{m[0]}'
    return re.sub(r'^  (?:%[\w.]+ = )?(?:tail |musttail |notail )?call [^@\n(]*(?:\([^()\n]*\) )?%[\w.]+\(', call, text, flags=re.M)


def build(text, obj, opaque, flags=None):
    """Makes an object from intermediate code. opaque: as if every function and table with an address of its own were in another
    file. The game's compiler doesn't look into them either; clang drops arguments and calls that it can see don't matter."""
    os.makedirs(os.path.dirname(obj), exist_ok=True)
    # The game has one thread at a time, and looks at all of a guard.
    text = re.sub(r'%([\w.]+) = load atomic i8, ptr (@_ZGV[\w$.]+) acquire, align \d+', r'%guard.\1 = load i32, ptr \2, align 4\n  %\1 = trunc i32 %guard.\1 to i8', shapes(text))
    if opaque:
        def function(m):
            return f'define weak dso_local {m[3]}' if m[1] != 'internal ' or address_of(m[4]) else m[0]
        text = re.sub(r'^define (internal |)(dso_local |)((?!linkonce|weak|available|private)[^@\n]*@"?([\w$.]+))', function, text, flags=re.M)
        text = re.sub(r'^(@(?!_ZTV)[\w$.]+ = )(?:dso_local |internal )(?:local_unnamed_addr |unnamed_addr )?constant (?=[\[{%<])', r'\1weak dso_local constant ', text, flags=re.M)
        # Those that go inside others, like the constructors of an array's elements, stay as a copy when the game has one.
        kept = [n for n in re.findall(r'^define linkonce_odr [^@\n]*@([\w$.]+)\(', text, flags=re.M) if address_of(n)]
        if kept and '@llvm.used' not in text:
            text += f'\n@llvm.used = appending global [{len(kept)} x ptr] [{", ".join(f"ptr @{n}" for n in kept)}], section "llvm.metadata"\n'
    keep, skip = [], False
    for f in flags or FLAGS:                                    # what only counts for source: some have their value after them
        if skip or f in ('-include', '-I', '-x'):
            skip = not skip
        elif not f.startswith('-std'):
            keep.append(f)
    r = subprocess.run([CLANG, *keep, '-w', '-x', 'ir', '-', '-c', '-o', obj], input=text, capture_output=True, text=True, encoding='utf-8')
    return r.returncode, r.stderr


def object_path(path, kind=''):
    return OBJ + '/' + os.path.relpath(path, SRC).replace('\\', '/').replace('../', 'up/')[:-4] + kind + '.o'


def sane_version(path, opaque=True, flags=None):
    """Gives the version of a unit with checks, made and loaded when it is asked for."""
    made = []

    def get():
        if not made:
            text, code, _ = ir_of(path, True, flags)
            obj = object_path(path, f'.sane{int(opaque)}')
            made.append(None if code or build(text, obj, opaque, flags)[0] else Obj(obj, SANE))
        o = made[0]
        if o and World.count != getattr(o, 'world', None):
            o.world = World.count
            n = (o.veneers - SANE + 0x7F) & ~0x7F
            engine().load(SANE, bytes(o.image[:n]), n)
        return o
    return get


GRADES = ['equivalent', 'mocked', 'rounding', 'partial', 'untested', 'WRONG']


@functools.lru_cache(None)
def from_tables():
    import decl
    return decl.names()


@functools.lru_cache(None)
def made_tables():
    return {(int(a, 16) if isinstance(a, str) else a) + d for a in from_tables()['tables'].values() for d in (0, 8)}


WAYS = {int(a, 16): int(b, 16) for a, b in CONFIG.get('ways', {}).items()}


def one_of(a):
    """The same destructor for all its copies, and the function itself for the ways that the game's linker has made from ARM to Thumb code."""
    a = WAYS.get(a & ~1, a & ~1)
    return from_tables().get('same', {}).get(f'{a:08X}', a)


def target_of(name):
    """The game's function a function of ours stands for."""
    a = address_of(name)
    return the_game().at.get(a & ~1) if a is not None else None


def left_out(name):
    """Whether the game has no such function because its linker left it out: a destructor that also frees the object, which nobody
    deletes that way, and a function that is only there with the address of a second parent."""
    if re.search('D[12]Ev$', name) and (name.startswith('_ZTh') or cxx.demangle(name) in from_tables().get('deletes', ())):       # only the one that frees it, too, is there
        return True
    return name.endswith('D0Ev') or cxx.norm(cxx.demangle(name)) in from_tables().get('shifted', ())


@functools.lru_cache(None)
def rules():
    """Changes when this file or the engine does: results kept before that don't count. RULES: an older check.py whose results still do."""
    h = hashlib.sha256()
    here = os.path.dirname(os.path.abspath(__file__))
    for p in (os.environ.get('RULES') or here + '/check.py', here + '/abi.py', os.environ.get('ENGINE') or here + '/engine/engine.cpp', ROOT + '/config/helpers.txt', ROOT + '/config/functions.tsv'):
        h.update(open(p, 'rb').read())
    return h.digest()


def kept_result(o, hidden, sigs):
    """The file for a unit's result: named after everything that the result comes from, so what didn't change isn't run again."""
    h = hashlib.sha256(rules() + str(RUNS).encode())
    for x in (o, hidden):
        h.update(bytes(x.image[:x.veneers - OURS]))
        h.update(repr([(s, address_of(s[0]) if s[1] >> 4 else None) for s in x.sym]).encode())
    h.update(repr([(n, sigs[n]) for n in sorted(sigs)]).encode())
    h.update(repr([explained()[n][2] for n in sorted(x.functions()) if n in explained()]).encode())
    return f'{ROOT}/build/kept/{h.hexdigest()[:40]}.json'


@functools.lru_cache(None)
def prepare():
    """What the names say about classes and functions."""
    import draft
    db = draft.database()
    SIZES.update((n, d['size']) for n, d in db.classes.items() if d['size'])
    CONSTRUCTORS.update(a for a, f in db.at.items() if f['kind'] in ('ctor', 'dtor'))
    return db


def judge(f, entry, sig, o, runs, name, takes):
    """(grade, note) of one function of ours, with everything tried that makes a fair comparison."""
    import draft
    order = GRADES.index
    grade, note, _ = test(f, entry, sig, o, runs, name, takes)
    if grade == 'untested':
        grade, note, _ = test_with(f, entry, sig, o, 600, name, takes, 4, longer=2)
    for kind, what in enumerate(('bool', 'u8', 's8', 'u16', 's16'), 1):         # what a call through a pointer returns may be of a narrow type
        if grade != 'WRONG' or not engine().stubCalled():
            break
        engine().stubKind(kind)
        g, n, _ = test_with(f, entry, sig, o, runs, name, takes, 2.5)
        if g != 'untested' and order(g) < order(grade):
            grade, note = g, f'{n}, calls through pointers return {what}'
            break
        engine().stubKind(0)
    if grade in ('WRONG', 'untested', 'partial'):               # one of the two may have another function inside: then that runs, too
        grade, note = draft.opened(prepare(), f.addr, entry, sig, o, name, takes, runs, grade, note)
    engine().stubKind(0)
    return grade, note


def missing(path, o):
    return [(os.path.basename(path), None, 'WRONG', 'no such name: ' + ', '.join(sorted(o.missing)))] if o.missing else []


def unit(path, only=None, diff=None, runs=RUNS, fresh=False):
    """[(name, address or None, grade, note)] of one unit."""
    global RUNS
    RUNS = runs
    try:
        r = subprocess.run([CLANG, *FLAGS, *['-w'] * (TREE != ROOT), *INCLUDE, '-c', path, '-o', object_path(path)], capture_output=True, text=True, encoding='utf-8', errors='replace') \
            if not os.makedirs(os.path.dirname(object_path(path)), exist_ok=True) else None
        if r.returncode:
            return [(os.path.basename(path), None, 'WRONG', 'does not compile:\n' + r.stderr)]
        text, code, err = ir_of(path)
        if code:
            return [(os.path.basename(path), None, 'WRONG', 'does not compile with calls through tables:\n' + err)]
        sigs = abi.demangled(abi.signatures(text), FILT)
        code, err = build(text, object_path(path), False)
        o = Obj(object_path(path))
        out = [('warning', None, '', r.stderr)] if r.stderr.strip() else []
        code, err = build(text, object_path(path, '.opaque'), True)
        if code:
            return out + [(os.path.basename(path), None, 'WRONG', 'the opaque version does not compile:\n' + err)]
        if not only:
            strong = {n for n, info, x, _, _ in o.sym if info == 0x12 and x}
            out += [(n, None, 'no address', 'add it to config/names') for n in sorted(strong) if target_of(n) is None and not left_out(n)]
        hidden = Obj(object_path(path, '.opaque'))
        kept = None if only or diff else kept_result(o, hidden, sigs)
        if kept and os.path.exists(kept) and not fresh:
            return out + [tuple(x) for x in json.load(open(kept, encoding='utf-8')) if x[1]] + check_data(o) + missing(path, o)
        before, best = len(out), {}
        prepare()
        for o2, strict in ((hidden, False), (o, False), (None, True)):
            flags = None
            if strict:                                          # a bool is 0 or 1: the memory made up here has other values, too
                if not any(b[1] in ('WRONG', 'partial', 'untested') for b in best.values()):
                    break
                flags = [f if not f.startswith('-fno-strict-bool') else '-fstrict-bool' for f in FLAGS + INCLUDE]
                text, code, _ = ir_of(path, False, flags)
                if code or build(text, object_path(path, '.strict'), True, flags)[0]:
                    break
                o2 = Obj(object_path(path, '.strict'))
            o2.sane = sane_version(path, o2 is not o, flags)
            takes = None
            for name, (entry, size) in o2.functions().items():
                f = target_of(name)
                if f is None or (only and only not in name) or name in best and best[name][1] in ('equivalent', 'thunk', 'mocked', 'rounding') or strict and (name not in best or best[name][1] not in ('WRONG', 'partial', 'untested')):
                    continue
                takes = load_world(o2, sigs) if takes is None else takes
                if name not in sigs and any(n in sigs and e == entry for n, (e, _) in o2.functions().items()):
                    continue                                    # a constructor's other form, which is the same code
                grade, note = judge(f, entry, sigs[name], o2, runs, name, takes) if name in sigs else ('untested', 'no signature')
                if name not in best or GRADES.index(grade) < GRADES.index(best[name][1]):
                    best[name] = f.addr, grade, note
                if diff and diff in name and o2 is o:
                    write_diff(name, f, o2, entry, size)
        out += [(name, *b) for name, b in best.items()]
        if not only:
            out += check_data(o)
            out += missing(path, o)
        if kept:
            os.makedirs(os.path.dirname(kept), exist_ok=True)
            with open(f'{kept}.{os.getpid()}', 'w', encoding='utf-8') as file:
                json.dump(out[before:], file)
            os.replace(f'{kept}.{os.getpid()}', kept)
        return out
    except Exception:
        return [(os.path.basename(path), None, 'WRONG', traceback.format_exc())]


def write_diff(name, f, o, entry, size):
    listing = lambda f: '\n'.join(f'{i.address:08X}  {i.mnemonic} {i.op_str}' for i in MD.disasm(the_game().bytes(f.addr, f.size), f.addr))
    os.makedirs(ROOT + '/build/diff', exist_ok=True)
    with open(f'{ROOT}/build/diff/{name[:120]}.txt', 'w', encoding='utf-8') as out:
        out.write('THE GAME\n' + listing(f) + '\nOURS\n')
        for i in MD.disasm(bytes(o.image[entry - OURS:entry - OURS + size]), entry):
            out.write(f'{i.address:08X}  {i.mnemonic} {i.op_str}\n')


@functools.lru_cache(None)
def destructors():
    """The addresses of all destructors."""
    return {a & ~1 for n, a in from_tables()['functions'].items() if '~' in n} | {a & ~1 for a, n in the_game().symbols if re.search(r'D[0-2]E', n) or '~' in n}


def is_explained_table(name, at):
    """Whether explained.tsv says why a table differs there."""
    return name in explained() and bool(explained()[name][0].match(f'+{at:#x}'))


def check_data(o):
    """Tables and constants of ours that have an address in the game: the bytes must be the game's."""
    game, out = the_game(), []
    for name, info, x, val, size in o.sym:
        a = address_of(name) if info & 15 == 1 and size and 0 < x < 0xFF00 and o.sec[x]['type'] != 8 else None
        if a is None or not game.contains(a, size):
            continue
        at = o.sec[x]['addr'] + val - OURS
        theirs, ours = game.bytes(a, size), bytes(o.image[at:at + size])

        def same(p, q):
            v, w = (int.from_bytes(t, 'little') for t in (p, q))
            n, m = game.name_of(v & ~1), game.name_of(w & ~1)
            return p == q or same_text(v, w, o) or not w and v & ~1 in from_tables().get('pure', ()) or re.search('D[12]Ev$', n) and n[:-3] == m[:-3] or n == m and '~' in n

        def header(k):
            """Whether ours has a function of a header there, which has no address by its name: the game's own copy may be any."""
            v, w = (int.from_bytes(t[k:k + 4], 'little') & ~1 for t in (theirs, ours))
            if name.startswith('_ZTV') and k >= 8 and not v:                    # nobody calls it: the game's linker has left it out
                return True
            if name.startswith('_ZTV') and v in destructors() and w in destructors():     # one that only calls the parent's: clang has the parent's there
                return True
            return name.startswith('_ZTV') and k >= 8 and v in game.at and OURS <= w < o.veneers and w in inline
        inline = {o.sec[x]['addr'] + v & ~1 for n, i, x, v, _ in o.sym if i & 15 == 2 and i >> 4 == 2 and 0 < x < 0xFF00}
        differ = [k for k in range(0, size, 4) if not same(theirs[k:k + 4], ours[k:k + 4])]
        k = next((k for k in differ if not header(k) and not is_explained_table(name, k)), None)
        out.append((name, None, 'data' if k is None else 'WRONG', f'{size} bytes the same' + f', {len(differ)} functions of headers or left out by the linker' * bool(differ) if k is None else f'differs from the game at +{k:#x}'))
    return out


@functools.lru_cache(None)
def returning_first():
    """The functions that return their first argument, by the game's code (translate.py analyze)."""
    p = AUTO + '/same.json'
    import classes
    made = {int(a, 16) for a, r in classes.known()['role'].items() if r == 'ctor'} if os.path.exists(classes.OUT) else set()      # so do all constructors
    return sorted({int(a, 16) for a in json.load(open(p))} | made) if os.path.exists(p) else []


@functools.lru_cache(None)
def keeping():
    """{function: which of r0-r3, s0-s15 it never touches}, by the game's code (translate.py analyze)."""
    p = AUTO + '/keeps.json'
    return {int(a, 16): m for a, m in json.load(open(p)).items()} if os.path.exists(p) else {}


def learned(f, o, name, sig, takes):
    """(name, address): the next function that ours calls by a name without an address, and what the game calls there; or None."""
    if not o.stubs:
        return None
    e, entry = engine(), o.functions()[name][0]
    for seed in range(2, 60, 2):
        args, floats, mask = arguments(sig, seed)
        e.floatArguments((ctypes.c_uint32 * 16)(*floats), mask)
        words, did = (ctypes.c_uint32 * max(len(args), 1))(*args), []
        for at, learn in ((f.addr | f.thumb, 1), (entry, 0)):
            r = Result()
            e.run(at, words, len(args), seed, 1, learn, f.addr, f.addr + f.size, OURS, o.veneers, 20000, None, ctypes.byref(r))
            did.append(Did(e, r))
        for x, y in zip(did[0].calls, did[1].calls):
            if x[0] & ~1 != y[0] & ~1:
                if y[0] in o.stubs and the_game().at.get(x[0] & ~1):
                    return o.stubs[y[0]], x[0]
                break
    return None


def upstream_function(addr, path, entry):
    """(function of the game, object, name, signature, takes) of a function of upstream's, or why it can't be had."""
    import units
    flags = units.command(path, entry, 'x')[2:-3] + ['-ffp-contract=off', '-fno-math-errno']
    source, obj = units.COPY + '/' + path, f'{ROOT}/build/obj/upstream/{addr:08X}.o'
    text, code, err = ir_of(source, False, flags)
    if code or build(text, obj, True, flags)[0]:
        return 'does not compile'
    sigs = abi.demangled(abi.signatures(text), FILT)
    o = Obj(obj, OURS, True)
    name = json.load(open(ROOT + '/build/units.json'))[f'{addr:08X}'][1]
    if name not in o.functions() or name not in sigs:
        return 'no such function'
    f, takes, names = the_game().at[addr], load_world(o, sigs), {}
    while (more := learned(f, o, name, sigs[name], takes)) is not None and len(names) < 60:
        names[more[0]] = more[1]                                # upstream's own name for a function of the game
        o = Obj(obj, OURS, True, names)
        takes = load_world(o, sigs)
    return f, o, name, sigs, takes


def upstream_one(job):
    """Runs the checker on a function of upstream's, which is known to be right."""
    try:
        t, r = time.monotonic(), upstream_function(*job)
        if isinstance(r, str):
            return job[0], 'untested', r, 0
        f, o, name, sigs, takes = r
        grade, note, _ = test(f, o.functions()[name][0], sigs[name], o, 60, name, takes, 4)
        if grade == 'WRONG' and any(s['type'] == 8 and s['size'] or s['flags'] & 3 == 3 and s['size'] for s in o.sec):
            grade, note = 'nameless', "has variables whose addresses it doesn't name: " + note
        return job[0], grade, note, time.monotonic() - t
    except Exception as x:
        return job[0], 'untested', repr(x)[:200], 0


def upstream_sample(count, only=None):
    import random
    import units
    found = json.load(open(ROOT + '/build/units.json'))
    index = json.load(open(units.UP + '/functions.json'))
    some = [int(k, 16) for k, v in found.items() if v[0] and v[4] != 'alike']
    some = [int(only, 16)] if only else random.Random(7).sample(some, count)
    return [(a, index[f'{a:08X}']['path'], index[f'{a:08X}']) for a in some]


def upstream(count, jobs, only=None):
    jobs_of, grades = upstream_sample(count, only), collections.Counter()
    with cf.ProcessPoolExecutor(jobs) as ex:
        for addr, grade, note, t in ex.map(upstream_one, jobs_of, chunksize=4):
            grades[grade] += 1
            if grade in ('WRONG', 'untested') or only or os.environ.get('SHOW') == grade:
                print(f'{addr:08X} {grade} {t:.1f}s {note[:230]}  [{next(p for a, p, _ in jobs_of if a == addr)}]')
    print(dict(grades))


def units(text=''):
    if text.endswith('.cpp') and os.path.isfile(text):
        return [os.path.abspath(text).replace('\\', '/')]
    if os.path.isdir(text):
        return sorted(os.path.join(os.path.abspath(text), n).replace('\\', '/') for n in os.listdir(text) if n.endswith('.cpp'))
    out = [os.path.join(d, n).replace('\\', '/') for d, _, names in os.walk(SRC) for n in names if n.endswith('.cpp')]
    return sorted(p for p in out if text.lower() in os.path.relpath(p, SRC).replace('\\', '/').lower())


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('unit', nargs='?', default='')
    p.add_argument('--fn')
    p.add_argument('--diff')
    p.add_argument('--jobs', type=int, default=8)
    p.add_argument('--quiet', action='store_true', help='only what is wrong, and the totals')
    p.add_argument('--runs', type=int, default=RUNS, help='runs of each function: more find rarer mistakes, and take longer')
    p.add_argument('--fresh', action='store_true', help='run everything, also what is the same as at an earlier check')
    p.add_argument('--upstream', type=int)
    a = p.parse_args()
    sys.stdout.reconfigure(encoding='utf-8')
    if os.name == 'nt':                                         # below everything else that runs on the computer
        ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x4000)
    if a.upstream:
        return upstream(a.upstream, a.jobs, a.fn)
    paths, grades, sizes, rows, game = units(a.unit), collections.Counter(), collections.Counter(), [], the_game()
    with cf.ProcessPoolExecutor(min(a.jobs, max(len(paths), 1))) as ex:
        for path, res in zip(paths, ex.map(functools.partial(unit, only=a.fn or a.diff, diff=a.diff, runs=a.runs, fresh=a.fresh), paths)):
            print(os.path.relpath(path, SRC).replace('\\', '/'))
            for name, addr, grade, note in res:
                if name == 'warning':
                    print(note)
                    continue
                size = game.at[addr].size if addr else 0
                if addr:
                    rows.append((addr, size, grade))
                grades[grade] += 1
                sizes[grade] += size
                if not a.quiet or grade in ('WRONG', 'untested', 'no address'):
                    print(f'  {grade:<11}{name:<60} {note}')
    print(', '.join(f'{n} {g} ({sizes[g]} bytes)' for g, n in sorted(grades.items())))
    if not (a.unit or a.fn or a.diff) and paths:
        with open(ROOT + '/config/progress.tsv', 'w', encoding='utf-8', newline='\n') as out:
            out.writelines(f'{addr:08X}\t{size}\t{g}\n' for addr, size, g in sorted(set(rows)))
    return 1 if grades['WRONG'] else 0


if __name__ == '__main__':
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import check                                                # the one that tools/draft.py uses, too
    sys.exit(check.main())
