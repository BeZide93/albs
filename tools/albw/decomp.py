"""Compiles the decompiled game (decomp/) for the 3DS's processor and links it into one file, decomp.bin, which the
recompiler takes in place of the game's own functions (recomp/decomp_code.py).

    decomp.py [--decomp DIR] [--out FILE] [--work DIR] [--jobs N] [--clang CLANG] [--only TEXT] [--auto]

Every function is compiled with the options its check ran with (decomp/tools/check.py) and linked at an address of its own,
from 0x01000000 on, where the game has nothing. Everything it calls or looks at that the game has an address for is the
game's: functions are called at the game's own addresses, whether they run from here or are recompiled from the player's
dump, so hooks, cheats, mods and save states see the same calls, stack and memory with either.

Left out, and recompiled as before: functions that didn't pass their check, and those that need something without an
address in the game (a variable above all: a second copy of one would be wrong).

A function's place depends on its address in the game alone, not on the functions before it: a save state made with one
version of the sources loads with another as long as the functions it stopped in are the same.

Nothing is done when the file is there and made from these sources (decomp.bin.sum beside it says from which): all packages
take the same file, so make it on one machine and copy both to the others.

Needs Python 3.8 and a recent clang with the ARM target (23 works). Reads no game file: decomp/config/symbols.tsv has the
addresses. Written: the file described at `write`.
"""
import argparse
import collections
import concurrent.futures as cf
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
VERSION = 1             # of decomp.bin's layout
BASE = 0x01000000       # where the functions go: slots of twice the size they have in the game, then what doesn't fit
GOOD = ('equivalent', 'mocked', 'rounding')
# As decomp/tools/check.py has them (its warnings aside): the checked code is the code that runs.
FLAGS = ('--target=armv6k-none-eabihf -mcpu=mpcore -mfpu=vfpv2 -mfloat-abi=hard -marm -O2 -std=gnu++98 -ffreestanding -fno-builtin '
         '-fno-exceptions -fno-rtti -fshort-wchar -fno-strict-aliasing -ffunction-sections -fdata-sections -ffp-contract=off -fno-math-errno '
         '-finline-hint-functions -fno-strict-bool=nonzero -fwrapv -fwrapv-pointer -fno-delete-null-pointer-checks -fno-lifetime-dse -fcheck-new -fno-assume-sane-operator-new '
         '-mllvm -no-stack-coloring -w').split()
NO_WINDOW = 0x08000000 if os.name == 'nt' else 0
# What clang calls by itself, and which of the game's own helpers does it (decomp/config/helpers.txt says where they are).
HELPERS = {'__aeabi_idivmod': 'idivmod', '__aeabi_uidivmod': 'udivmod', '__aeabi_idiv': 'idivmod', '__aeabi_uidiv': 'udivmod',
           '__aeabi_ldivmod': 'ldivmod', '__aeabi_uldivmod': 'uldivmod', 'memcpy': 'copy', '__aeabi_memcpy': 'copy', '__aeabi_memclr': 'clear',
           '__aeabi_memset': 'set_eabi', 'memset': 'set', '__aeabi_f2lz': 'f2lz', '__aeabi_l2f': 'l2f', '__aeabi_ul2f': 'ul2f'}


class Skip(Exception):
    """Why a function stays recompiled."""


# ---- compiling -------------------------------------------------------------------------------------------------------

def table(path):
    with open(path, encoding='utf-8') as f:
        return [line.rstrip('\n').split('\t') for line in f if not line.startswith('#') and line.strip()]


class Sources:
    def __init__(self, root, clang, work):
        self.root, self.clang, self.work = root.replace('\\', '/'), clang, work.replace('\\', '/')
        self.symbols = {n: int(a, 16) for n, a in table(root + '/config/symbols.tsv')}
        self.virtual = {r[0] for r in table(root + '/config/virtual.txt')}
        self.include = ['-I', self.root + '/include']
        self.taken = {}                                                     # (signatures, of what compile has seen)

    def by_table(self, text):
        """a.b.f() as (&a.b)->f() for virtual functions: the game's compiler looks into the object's table for them, clang knows
        better. (decomp/tools/check.py)"""
        out, at = [], 0
        for m in re.finditer(r'\.(\w+)\(', text):
            if m[1] not in self.virtual or m.start() < at:
                continue
            i, line = m.start(), text.rfind('\n', 0, m.start()) + 1
            while i > line:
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
            if i < at or not re.match(r'[A-Za-z_(]', name) or text[i - 1] in ')&' or name.endswith(')'):
                continue
            out += [text[at:i], f'(&{name})->{m[1]}(']
            at = m.end()
        return ''.join(out) + text[at:]

    def apart(self, text):
        """Every function and table that has an address of its own as if it were in another file: the game's compiler doesn't look
        into them either, and a hook or a mod may change what one does. (decomp/tools/check.py: opaque)"""
        # The game has one thread at a time, and looks at all of a guard.
        text = re.sub(r'%([\w.]+) = load atomic i8, ptr (@_ZGV[\w$.]+) acquire, align \d+',
                      r'%guard.\1 = load i32, ptr \2, align 4\n  %\1 = trunc i32 %guard.\1 to i8', text)

        def function(m):
            return f'define weak dso_local {m[3]}' if m[1] != 'internal ' or m[4] in self.symbols else m[0]
        text = re.sub(r'^define (internal |)(dso_local |)((?!linkonce|weak|available|private)[^@\n]*@"?([\w$.]+))', function, text, flags=re.M)
        text = re.sub(r'^(@(?!_ZTV)[\w$.]+ = )(?:dso_local |internal )(?:local_unnamed_addr |unnamed_addr )?constant (?=[\[{%<])',
                      r'\1weak dso_local constant ', text, flags=re.M)
        kept = [n for n in re.findall(r'^define linkonce_odr [^@\n]*@([\w$.]+)\(', text, flags=re.M) if n in self.symbols]
        if kept and '@llvm.used' not in text:
            text += f'\n@llvm.used = appending global [{len(kept)} x ptr] [{", ".join(f"ptr @{n}" for n in kept)}], section "llvm.metadata"\n'
        return text

    def run(self, args, text):
        r = subprocess.run([self.clang, *args], input=text, capture_output=True, text=True, encoding='utf-8', errors='replace', creationflags=NO_WINDOW)
        if r.returncode:
            raise SystemExit(f'{args[-1]}: clang failed\n{r.stderr[-3000:]}')
        return r.stdout

    def compile(self, path):
        """The object of one source: made again only when its code, headers included, or the options changed."""
        with open(path, encoding='utf-8') as f:
            text = self.by_table(f.read())
        where = path.replace('\\', '/')
        ir = self.apart(self.run([*FLAGS, *self.include, '-I', os.path.dirname(path), '-x', 'c++', '-', '-S', '-emit-llvm', '-Xclang', '-disable-llvm-passes', '-o', '-'],
                                 '#line 1 "%s"\n%s' % (os.path.relpath(where, self.root).replace('\\', '/'), text)))
        stamp = hashlib.sha256(' '.join([self.version(), *FLAGS, ir]).encode()).hexdigest()
        obj = f'{self.work}/obj/{os.path.relpath(where, self.root + "/src")[:-4]}.o'
        if not (os.path.exists(obj) and os.path.exists(obj + '.stamp') and open(obj + '.stamp').read() == stamp):
            os.makedirs(os.path.dirname(obj), exist_ok=True)
            self.run([*(f for f in FLAGS if not f.startswith('-std')), '-x', 'ir', '-', '-c', '-o', obj], ir)
            with open(obj + '.stamp', 'w') as f:
                f.write(stamp)
        self.taken.update(signatures(ir))
        return obj

    def version(self):
        if not hasattr(self, 'known'):
            self.known = subprocess.run([self.clang, '--version'], capture_output=True, text=True, creationflags=NO_WINDOW).stdout.split('\n')[0]
        return self.known


# ---- signatures ------------------------------------------------------------------------------------------------------

REGISTERS = ['r0', 'r1', 'r2', 'r3', 'r12'] + ['s%d' % i for i in range(16)] + ['flags']
BIT = {n: 1 << i for i, n in enumerate(REGISTERS)}


def signatures(ir):
    """{name: (registers it takes arguments in, registers it returns something in)} of the functions in LLVM's text."""
    types = dict(re.findall(r'^(%(?:"[^"]+"|[\w.$]+)) = type (.+)$', ir, flags=re.M))

    def parts(text):
        out, depth, quoted, at = [], 0, False, 0
        for i, ch in enumerate(text):
            if ch == '"':
                quoted = not quoted
            elif not quoted:
                depth += (ch in '([{<') - (ch in ')]}>')
                if ch == ',' and not depth:
                    out.append(text[at:i].strip())
                    at = i + 1
        return out + [text[at:].strip()] if text.strip() else []

    def first(text):
        """The type a text starts with."""
        if text[0] in '[{<':
            depth = 0
            for i, ch in enumerate(text):
                depth += (ch in '([{<') - (ch in ')]}>')
                if not depth:
                    return text[:i + 1]
        return re.match(r'%"[^"]+"|[^\s,]+', text)[0]

    def leaves(t):
        if t in types:
            return leaves(types[t])
        if m := re.fullmatch(r'\[(\d+) x (.+)\]', t):
            return leaves(m[2]) * int(m[1])
        if t[0] in '{<':
            return [x for q in parts(t.strip('<>').strip()[1:-1]) for x in leaves(q)]
        return [t]

    def place(ts):
        ints, floats, mask, open_ = 0, 0, 0, True
        for t in ts:
            q = leaves(t)
            if q and all(x == 'float' for x in q):
                n = len(q)
                at = next((k for k in range(17 - n) if not floats >> k & (1 << n) - 1), None) if open_ else None
                if at is None:
                    open_ = False
                    continue
                floats |= (1 << n) - 1 << at
            elif q and all(x == 'double' for x in q):
                n = 2 * len(q)
                at = next((k for k in range(0, 17 - n, 2) if not floats >> k & (1 << n) - 1), None) if open_ else None
                if at is None:
                    open_ = False
                    continue
                floats |= (1 << n) - 1 << at
            else:
                for x in q:
                    if x in ('i64', 'double'):
                        ints = ints + 1 & ~1
                    for _ in range(2 if x in ('i64', 'double') else 1):
                        if ints < 4:
                            mask |= BIT['r%d' % ints]
                        ints += 1
        return mask | sum(BIT['s%d' % k] for k in range(16) if floats >> k & 1)
    out = {}
    for m in re.finditer(r'^define ([^@\n]*)@"?([\w$.]+)"?\((.*)\)[^()\n]*(?:\([^()\n]*\)[^()\n]*)*\{$', ir, flags=re.M):
        t = re.sub(r'\b(?:align \d+|dereferenceable(?:_or_null)?\(\d+\)|range\([^)]*\)|nofpclass\([^)]*\))', '', m[1])
        words = [w for w in re.findall(r'%"[^"]+"|[\[{<].*[\]}>]|\S+', t) if w[0] in '%[{<' or re.fullmatch(r'void|ptr|i\d+|float|double', w)]
        args = [a for a in parts(m[3]) if a != '...']
        result = words[-1] if words else 'void'
        out[m[2]] = (place([first(a) for a in args if ' byval(' not in a]), 0 if result == 'void' else place([result]))
    return out


# ---- objects ---------------------------------------------------------------------------------------------------------

class Object:
    def __init__(self, path, unit):
        self.unit = unit
        d = self.d = open(path, 'rb').read()
        shoff, = struct.unpack_from('<I', d, 0x20)
        n, strndx = struct.unpack_from('<HH', d, 0x30)
        self.sec = [dict(zip('n type flags addr off size link info align ent'.split(), struct.unpack_from('<10I', d, shoff + 40 * i))) for i in range(n)]
        names = self.sec[strndx]['off']
        self.sym = []
        for i, s in enumerate(self.sec):
            s['name'], s['rel'], s['marks'], s['syms'] = self.text(names + s['n']), [], [], []
        for s in self.sec:
            if s['type'] == 2:
                strs = self.sec[s['link']]['off']
                for o in range(s['off'], s['off'] + s['size'], 16):
                    nm, val, size, info, _, shndx = struct.unpack_from('<IIIBBH', d, o)
                    self.sym.append((self.text(strs + nm), info, shndx, val, size))
        for name, info, x, val, size in self.sym:
            if 0 < x < 0xFF00:
                if name[:2] in ('$a', '$d', '$t') and name[2:3] in ('', '.'):
                    self.sec[x]['marks'].append((val, name[1]))
                elif name and info & 15 in (0, 1, 2):
                    self.sec[x]['syms'].append((val, name, info, size))
        for s in self.sec:
            s['marks'].sort()
            if s['type'] == 9:
                self.sec[s['info']]['rel'] = [struct.unpack_from('<II', d, o) for o in range(s['off'], s['off'] + s['size'], 8)]
            elif s['type'] == 4:
                raise SystemExit(f'{path}: relocations of a kind that ARM objects don\'t have')

    def text(self, o):
        return self.d[o:self.d.index(b'\0', o)].decode()

    def bytes(self, x):
        s = self.sec[x]
        return bytes(s['size']) if s['type'] == 8 else self.d[s['off']:s['off'] + s['size']]


ALLOC, WRITE, EXEC = 2, 1, 4


class Piece:
    """One section that goes into the image: a function, or constants that one needs."""
    __slots__ = ('obj', 'x', 'at', 'game', 'thumb', 'name', 'needs', 'fix')

    def __init__(self, obj, x):
        self.obj, self.x, self.at, self.game, self.thumb, self.name, self.needs, self.fix = obj, x, None, None, False, '', [], []

    @property
    def size(self):
        return self.obj.sec[self.x]['size']


class Linker:
    def __init__(self, src, functions, grades, guard_acquire, helpers):
        self.src, self.functions, self.grades, self.guard, self.helpers = src, functions, grades, guard_acquire, helpers
        self.pieces, self.shared, self.state = {}, {}, {}

    def thumbed(self, a):
        f = self.functions.get(a & ~1)
        return a | 1 if f and f[1] else a

    def address(self, name):
        a = self.src.symbols.get({'memmove': '_Z10moveMemoryPvS_j', '__aeabi_memmove': '_Z10moveMemoryPvS_j'}.get(name, name))
        if a is not None:
            return self.thumbed(a)
        if name in HELPERS and HELPERS[name] in self.helpers:
            return self.thumbed(self.helpers[HELPERS[name]])
        base = re.sub(r'^(__aeabi_mem(?:cpy|move|set|clr))[48]$', r'\1', name)
        if base != name:
            return self.address(base)
        if name == '__cxa_guard_acquire':
            return self.thumbed(self.guard)
        if name in ('__cxa_pure_virtual', '__dso_handle'):
            return 0
        return None

    def piece(self, obj, x):
        """The section x of an object with everything it needs, or Skip."""
        key = (id(obj), x)
        if key in self.state:
            if isinstance(self.state[key], Skip):
                raise self.state[key]
            return self.pieces[key]
        p = self.pieces[key] = Piece(obj, x)
        self.state[key] = True
        try:
            for off, info in obj.sec[x]['rel']:
                kind, sym = info & 0xFF, obj.sym[info >> 8]
                if kind != 40:                                              # (V4BX: nothing to do)
                    p.fix.append((off, kind, self.target(obj, sym)))
        except Skip as why:
            self.state[key] = why
            raise
        return p

    def target(self, obj, sym):
        """An address in the game, or (piece, offset in it)."""
        name, info, x, val, _ = sym
        if info & 15 == 3 or name.startswith(('.', '$')):                   # a section: a static variable or table is the game's if it is known where that is
            if not obj.sec[x]['flags'] & EXEC:
                for v, n, i, _ in obj.sec[x]['syms']:
                    if i & 15 == 1 and v == 0 and self.address(n) is not None:
                        return self.address(n) + val
        else:
            a = self.address(name)
            if a is not None:
                return a
            if name == '__cxa_guard_release':                               # the game's compiler has the other do all of it
                return ('nothing', 0)
        if not 0 < x < 0xFF00:
            raise Skip('needs ' + (name or 'something without a name'))
        s = obj.sec[x]
        if s['flags'] & WRITE and not s['name'].startswith('.data.rel.ro'):
            raise Skip('needs a variable without an address: ' + (name if name and name[0] not in '.$' else s['name']))
        if s['name'].startswith(('.data.rel.ro._ZTV', '.rodata._ZTV')):
            raise Skip('needs a table without an address: ' + s['name'].split('.')[-1])
        if name and info >> 4 and name[0] not in '.$':                      # the same in every object that has it
            first = self.shared.setdefault(name, (obj, x, val))
            if first[0] is not obj:
                obj, x, val = first
        return (self.piece(obj, x), val)

    def everything(self, p, seen=None):
        """A piece and all it needs; Skip if one of them can't be had (known only once all are looked at)."""
        seen = {} if seen is None else seen
        key = (id(p.obj), p.x)
        if key in seen:
            return seen
        if isinstance(self.state[key], Skip):
            raise self.state[key]
        seen[key] = p
        for _, _, t in p.fix:
            if isinstance(t, tuple) and t[0] != 'nothing':
                self.everything(t[0], seen)
        return seen


# ---- what the game's own code expects of a function (config/callers.tsv, decomp_callers.py) ---------------------------

ALL = (1 << len(REGISTERS)) - 1


def changes(data, marks):
    """(scratch registers that a piece of code writes itself, whether it calls through a pointer), its bl and b left out."""
    import capstone
    from capstone import arm
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    md.detail = True
    reg = {getattr(arm, 'ARM_REG_' + n.upper()): BIT[n] for n in REGISTERS if n != 'flags'}
    reg |= {getattr(arm, 'ARM_REG_D%d' % i): BIT['s%d' % (2 * i)] | BIT['s%d' % (2 * i + 1)] for i in range(8)}
    out, pointer = 0, False
    for (start, kind), (end, _) in zip(marks, marks[1:] + [(len(data), '')]):
        if kind != 'a':
            continue
        at = start
        for i in md.disasm(data[start:end], start):
            at = i.address + 4
            if i.mnemonic.startswith(('blx', 'svc')) or i.mnemonic.startswith('bx') and i.op_str != 'lr' or \
                    i.mnemonic.startswith('ldr') and i.op_str.startswith('pc') and not i.op_str.startswith('pc, [pc'):
                pointer |= not i.op_str.startswith('#')                     # (a switch, too: rare enough)
            if i.mnemonic.startswith(('vldm', 'vpop')):
                for o in i.operands:
                    out |= reg.get(o.reg, 0) if o.type == arm.ARM_OP_REG else 0
            elif not i.mnemonic.startswith(('push', 'vpush')):
                for x in i.regs_access()[1]:
                    out |= reg.get(x, 0)
            if i.update_flags or i.mnemonic.startswith(('vmrs', 'cmp', 'cmn', 'tst', 'teq')):
                out |= BIT['flags']
        if at < end:
            return ALL, True
    return out, pointer


def honor(linker, chosen, why, expected):
    """Takes out of `chosen` the functions that change what callers with the game's own code go on using, or that don't return
    what those take from them."""
    own = {}

    def reached(p):
        """(what p and the pieces it needs write, the game's functions that they reach)"""
        key = (id(p.obj), p.x)
        if key not in own:
            s = p.obj.sec[p.x]
            own[key] = (0, False, [], []) if not s['flags'] & EXEC else (
                *changes(p.obj.bytes(p.x), s['marks'] or [(0, 'a')]),
                [t & ~1 for _, k, t in p.fix if k in (28, 29, 1) and not isinstance(t, tuple)],
                [t[0] for _, k, t in p.fix if k in (28, 29, 1) and isinstance(t, tuple) and t[0] != 'nothing'])
        return own[key]

    def writes(p):
        seen, work, out = {id(p)}, [p], 0
        while work:
            w, pointer, calls, pieces = reached(work.pop())
            if pointer:
                return ALL
            out |= w
            for t in calls:
                if t in chosen:
                    pieces = pieces + [chosen[t][0]]
                else:
                    out |= ALL & ~expected.get(t, (0, 0))[0]                # (it keeps what its callers expect)
            for q in pieces:
                if id(q) not in seen:
                    seen.add(id(q))
                    work.append(q)
        return out
    names = REGISTERS
    while True:
        out = {}
        for a in chosen.keys() & expected.keys():
            keep, result = expected[a]
            gives = linker.src.taken.get(chosen[a][1], (0, 0))[1]
            if result & ~gives:
                out[a] = 'callers take a result in ' + ' '.join(n for n in names if result & ~gives & BIT[n])
            elif keep & ~gives and (bad := writes(chosen[a][0]) & keep & ~gives):
                out[a] = 'callers go on using ' + ' '.join(n for n in names if bad & BIT[n])
        if not out:
            return
        for a, w in out.items():
            del chosen[a]
            why[a] = w


# ---- the image -------------------------------------------------------------------------------------------------------

def link(linker, objects, base, text_end, expected, keep):
    chosen, why = {}, {}
    for obj in objects:
        for x, s in enumerate(obj.sec):
            if not (s['flags'] & EXEC and s['flags'] & ALLOC):
                continue
            for val, name, info, size in s['syms']:
                if info & 15 != 2:
                    continue
                a = linker.src.symbols.get(name)
                f = linker.functions.get(a & ~1) if a is not None else None
                if f is None or val:
                    continue
                a &= ~1
                if any(a <= k < a + f[0] for k in keep):
                    why[a] = 'decomp_keep.txt'
                    continue
                if linker.grades.get(a) not in GOOD:
                    why.setdefault(a, 'its check: ' + linker.grades.get(a, 'none'))
                    continue
                if a in chosen and (chosen[a][2] >= (info >> 4 == 2)):
                    continue
                try:
                    p = linker.piece(obj, x)
                    linker.everything(p)
                except Skip as e:
                    why[a] = str(e)
                    continue
                why.pop(a, None)
                chosen[a] = (p, name, info >> 4 == 2)
    honor(linker, chosen, why, expected)
    spill = BASE + 2 * (text_end - base)
    top, order, extra = spill, [], []
    owner = {}
    for a in sorted(chosen):
        p, name, _ = chosen[a]
        key = (id(p.obj), p.x)
        if key in owner:                                                    # two of the game's functions that are one here
            order.append((a, p, name))
            continue
        owner[key] = p
        slot = BASE + 2 * (a - base)
        p.game, p.name = a, name
        if p.size <= 2 * linker.functions[a][0]:
            p.at = slot
        else:
            p.at, top = top, top + (p.size + 7 & ~7)
        order.append((a, p, name))
    for a in sorted(chosen):
        for key, p in linker.everything(chosen[a][0]).items():
            if key not in owner:
                owner[key] = p
                s = p.obj.sec[p.x]
                align = max(s['align'], 4)
                top = (top + align - 1) & -align
                p.at, top = top, top + p.size
                p.name = next((n for v, n, i, _ in s['syms'] if v == 0), s['name'])
                extra.append(p)
    top = (top + 7) & ~7
    nothing, top = top, top + 8
    veneers = {}
    out = []                                                                # (address, bytes, marks)

    def value(t):
        return nothing if t[0] == 'nothing' else t[0].at + t[1]
    for p in {id(p): p for p in [q for _, q, _ in order] + extra}.values():
        b = bytearray(p.obj.bytes(p.x))
        for off, kind, t in p.fix:
            w, = struct.unpack_from('<I', b, off)
            s, at = value(t) if isinstance(t, tuple) else t, p.at + off
            if kind in (2, 38):                                             # ABS32, TARGET1
                w = (w + s) & 0xFFFFFFFF
            elif kind in (3, 42):                                           # REL32, PREL31
                w = (w + s - at) & 0xFFFFFFFF
            elif kind in (28, 29, 1):                                       # CALL, JUMP24, PC24
                add = ((w & 0xFFFFFF ^ 0x800000) - 0x800000) * 4 + 8
                if s & 1 and (kind == 29 or w >> 28 != 14):                 # no instruction for it: over a jump of its own
                    if s not in veneers:
                        veneers[s], top = top, top + 8
                    s = veneers[s]
                d = (s & ~1) + add - at - 8
                if not -0x2000000 <= d < 0x2000000:
                    raise SystemExit(f'{p.name}: {s:#x} is too far away')
                w = 0xFA000000 | (d >> 1 & 1) << 24 | d >> 2 & 0xFFFFFF if s & 1 else w & 0xFF000000 | d >> 2 & 0xFFFFFF
            else:
                raise SystemExit(f'{p.name}: relocation {kind}')
            struct.pack_into('<I', b, off, w)
        s = p.obj.sec[p.x]
        marks = s['marks'] if s['flags'] & EXEC else [(0, 'd')]
        out.append((p.at, bytes(b), marks or [(0, 'a')], p.name))
    out.append((nothing, struct.pack('<I', 0xE12FFF1E), [(0, 'a')], '__cxa_guard_release'))
    out += [(v, struct.pack('<II', 0xE51FF004, s), [(0, 'a'), (4, 'd')], f'veneer_{s & ~1:08X}') for s, v in veneers.items()]
    out.sort(key=lambda r: r[0])
    for (a, b, _, n), (c, _, _, m) in zip(out, out[1:]):
        if a + len(b) > c:
            raise SystemExit(f'{n} and {m} overlap')
    return [(a, p.at, name) for a, p, name in order], out, why, top


def write(path, functions, functions_size, pieces, thumb, top, sha256):
    """decomp.bin: "ALBSDCMP", the version, the length of a JSON header, the header, then the bytes of all pieces (both zlib).
    The header: base, end, code_sha256 (the game code it is for), functions [address in the game, thumb, address here,
    size in the game], pieces [address, size, marks]; marks: where code ("a") and constants ("d") begin."""
    blob = b''.join(b + bytes(-len(b) % 4) for _, b, _, _ in pieces)
    head = json.dumps({'base': BASE, 'end': top, 'code_sha256': sha256, 'functions': [[a, int(a in thumb), at, functions_size[a]] for a, at, _ in functions],
                       'pieces': [[a, len(b), [[o, k] for o, k in marks]] for a, b, marks, _ in pieces]}, separators=(',', ':')).encode()
    head, blob = zlib.compress(head, 9), zlib.compress(blob, 9)
    data = b'ALBSDCMP' + struct.pack('<III', VERSION, len(head), len(blob)) + head + blob
    if not os.path.exists(path) or open(path, 'rb').read() != data:
        os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
        with open(path + '.new', 'wb') as f:
            f.write(data)
        os.replace(path + '.new', path)
    return len(data)


def sources(root):
    """One number for everything decomp.bin is made from (line endings aside)."""
    h = hashlib.sha256()
    files = [HERE + '/decomp.py', HERE + '/decomp_keep.txt']
    for part in ('config', 'include', 'src'):
        files += sorted(os.path.join(d, f).replace('\\', '/') for d, _, fs in os.walk(root + '/' + part) for f in fs)
    for f in files:
        h.update(f.rsplit(root, 1)[-1].encode() if f.startswith(root) else os.path.basename(f).encode())
        with open(f, 'rb') as q:
            h.update(q.read().replace(b'\r\n', b'\n'))
    return h.hexdigest()


def digest(path):
    with open(path, 'rb') as f:
        return hashlib.sha256(f.read()).hexdigest()


def find_clang():
    for c in (shutil.which('clang'), 'C:/msys64/ucrt64/bin/clang.exe', 'C:/msys64/clang64/bin/clang.exe', '/opt/homebrew/opt/llvm/bin/clang', '/usr/local/opt/llvm/bin/clang'):
        if c and os.path.exists(c) and knows(c):
            return c
    return None


def knows(clang):
    """Whether a clang has the ARM target and all of FLAGS."""
    try:
        r = subprocess.run([clang, *FLAGS, '-x', 'c++', '-', '-S', '-o', '-'], input='int f(int a) { return a; }\n', capture_output=True, text=True, creationflags=NO_WINDOW)
    except OSError:
        return False
    return not r.returncode and 'bx' in r.stdout


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--decomp', default=REPO + '/decomp')
    p.add_argument('--out', default=HERE + '/recomp/decomp.bin')
    p.add_argument('--work', default=REPO + '/build-decomp')
    p.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 4) * 5 // 8))
    p.add_argument('--clang', default='')
    p.add_argument('--only', default='', help='only the sources whose path has this text (a test)')
    p.add_argument('--probe', action='store_true', help='only say whether this machine can (exit code)')
    p.add_argument('--auto', action='store_true', help='where this machine can\'t, leave no file and no error: all of the game is recompiled then')
    a = p.parse_args()
    a.decomp = a.decomp.replace('\\', '/').rstrip('/')
    made = sources(a.decomp) if not a.only else ''
    if made and os.path.isfile(a.out) and os.path.isfile(a.out + '.sum') and not a.probe:
        with open(a.out + '.sum', encoding='utf-8') as f:
            if f.read().split() == [made, digest(a.out)]:
                print('decomp.py: up to date')
                return 0
    clang = a.clang if a.clang and knows(a.clang) else '' if a.clang else find_clang()
    if not clang and a.auto and not a.probe:
        for f in (a.out, a.out + '.sum'):                                   # (of other sources)
            if os.path.exists(f):
                os.remove(f)
        print('decomp.py: no recent clang with the ARM target: the game\'s code is recompiled only')
        return 0
    if not clang:
        print('decomp.py: needs a recent clang with the ARM target (--clang)', file=sys.stderr)
        return 1
    if a.probe:
        print(clang)
        return 0
    root = a.decomp.replace('\\', '/')
    config = json.load(open(root + '/config/game.json', encoding='utf-8'))
    base, text_end = int(config['base'], 16), int(config['text_end'], 16)
    functions = {int(r[0], 16): (int(r[1]), r[2] == 'T') for r in table(root + '/config/functions.tsv')}
    grades = {int(r[0], 16): r[2] for r in table(root + '/config/progress.tsv')}
    helpers = {}
    for line in open(root + '/config/helpers.txt', encoding='utf-8'):
        q = line.split('#')[0].split()
        if q:
            helpers.setdefault(q[1], int(q[0], 16))
    src = Sources(root, clang, os.path.abspath(a.work))
    src.version()
    paths = sorted(os.path.join(d, f).replace('\\', '/') for d, _, fs in os.walk(root + '/src') for f in fs if f.endswith('.cpp'))
    paths = [q for q in paths if a.only in q]
    with cf.ThreadPoolExecutor(a.jobs) as pool:
        done = list(pool.map(src.compile, paths))
    if not a.only:                                                          # (for decomp_callers.py)
        with open(os.path.join(a.work, 'signatures.json'), 'w', encoding='utf-8', newline='\n') as f:
            json.dump(src.taken, f, indent=0)
    objects = [Object(o, q) for o, q in zip(done, paths)]
    linker = Linker(src, functions, grades, int(config['guard_acquire'], 16), helpers)
    mask = lambda names: sum(BIT[n] for n in names.split() if n != '-')  # noqa: E731
    expected = {int(r[0], 16) & ~1: (mask(r[1]), mask(r[2])) for r in table(root + '/config/callers.tsv')}
    keep = [int(r[0].split()[0], 16) for r in table(HERE + '/decomp_keep.txt')]
    chosen, pieces, why, top = link(linker, objects, base, text_end, expected, keep)
    for f in functions:
        why.setdefault(f, '')
    taken = {c[0] for c in chosen}
    why = {f: w or 'not in the sources by itself' for f, w in why.items() if f not in taken}
    size = write(a.out, chosen, {f: n for f, (n, _) in functions.items()}, pieces, {f for f, (_, t) in functions.items() if t}, top, config['text_sha256'])
    if made:
        with open(a.out + '.sum', 'w', encoding='utf-8', newline='\n') as f:
            f.write(f'{made} {digest(a.out)}\n')
    code = sum(functions[f][0] for f in taken)
    with open(os.path.join(a.work, 'decomp.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.writelines(f'{x:08X}\t{functions[x][0]}\t{w}\n' for x, w in sorted(why.items()))
    with open(os.path.join(a.work, 'decomp.map'), 'w', encoding='utf-8', newline='\n') as f:
        f.writelines(f'{x:08X}\t{len(b)}\t{n}\n' for x, b, _, n in pieces)
    print(f'{len(taken):,} of {len(functions):,} functions, {code:,} of {sum(s for s, _ in functions.values()):,} bytes of the game\'s code; {len(pieces) - len({c[1] for c in chosen}):,} more pieces; '
          f'up to {top:#x}; {size:,} bytes')
    reasons = collections.Counter((re.sub(r':.*', '', w) if w.startswith('needs a') else re.sub(r'^(callers .* )(?:in|using) .*', r'\1...', w), ) for w in why.values())
    for (w,), n in reasons.most_common(25):
        print(f'  {n:6,} {w}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
