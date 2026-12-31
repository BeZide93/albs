"""Compiles the matched sources with clang and finds the function that each address stands for.

  units.py [TEXT] [--jobs N]     all sources, or those whose path contains TEXT; only what changed is compiled again

Writes build/up/<number>.o and build/units.json: {address: [object, symbol, offset, size, how]}, or [null, reason].
"""
import argparse
import collections
import concurrent.futures as cf
import hashlib
import json
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from upstream import ROOT, folders  # noqa: E402

CLANG = os.environ.get('CLANG', 'C:/msys64/ucrt64/bin/clang.exe')
UP = os.path.join(ROOT, 'upstream').replace('\\', '/')
OUT = os.path.join(ROOT, 'build', 'up').replace('\\', '/')
COPY = os.path.join(ROOT, 'build', 'src').replace('\\', '/')
FLAGS = ('--target=armv6k-none-eabihf -mcpu=mpcore -mfpu=vfpv2 -mfloat-abi=hard -marm -O2 -ffreestanding -fno-builtin '
         '-fno-exceptions -fno-rtti -fshort-wchar -fno-strict-aliasing -ffunction-sections -fdata-sections -fwrapv '
         '-fno-delete-null-pointer-checks -fno-lifetime-dse -fcheck-new -fno-threadsafe-statics -fno-use-cxa-atexit -fdeclspec '
         '-fno-strict-bool=nonzero -w -ferror-limit=1 -Wno-implicit-function-declaration -Wno-int-conversion '
         '-Wno-incompatible-pointer-types -Wno-return-type -Wno-address-of-temporary -Wno-narrowing').split()
TEXT, CODE_END = 0x100000, 0x100000 + 5841180


def readable(text):
    """What armcc takes and clang doesn't, written the way both mean it."""
    text = re.sub(r'\b(0[xX][0-9A-Fa-f]*[eE])([+-])', r'\1 \2', text)                   # 0x5E-1 is one (wrong) number in standard C
    text = re.sub(r'__asm\s*\{\s*mrc\s+p15\s*,\s*0\s*,\s*(\w+)\s*,\s*c13\s*,\s*c0\s*,\s*3\s*;?\s*\}', r'\1 = armcc_tls();', text)
    return re.sub(r'register\s+(\w+)\s+(\w+)\s+__asm\("cp15:0:c13:c0:3"\);', r'\1 \2 = armcc_tls();', text)


def copies():
    """build/src: the sources with those changes. Only files that differ are written again."""
    for base, _, names in os.walk(UP):
        rel = os.path.relpath(base, UP)
        if rel.split(os.sep)[0] not in ('src', 'shared'):
            continue
        os.makedirs(os.path.join(COPY, rel), exist_ok=True)
        for n in names:
            with open(os.path.join(base, n), encoding='utf-8', errors='replace', newline='') as f:
                text = readable(f.read())
            to = os.path.join(COPY, rel, n)
            if not os.path.exists(to) or open(to, encoding='utf-8', newline='').read() != text:
                with open(to, 'w', encoding='utf-8', newline='') as f:
                    f.write(text)


def command(path, entry, out):
    flags = entry['flags'].split()
    cpp = not path.endswith('.c') or '--cpp' in flags
    cmd = [CLANG, '-c', *FLAGS, *(['-x', 'c++', '-std=gnu++98'] if cpp else ['-x', 'c', '-std=gnu89']), '-include', ROOT + '/config/armcc.h']
    if '--fpu=softvfp' in flags or '--fpu=none' in flags:
        cmd.append('-mfloat-abi=soft')
    for d in folders(entry) + ['shared/include']:
        cmd += ['-I', COPY + '/' + d]
    return cmd + [COPY + '/' + path, '-o', out]


def compile_one(job):
    path, entry, out = job
    cmd = command(path, entry, out)
    with open(COPY + '/' + path, 'rb') as f:
        key = hashlib.sha1((' '.join(cmd)).encode() + f.read() + open(ROOT + '/config/armcc.h', 'rb').read()).hexdigest()
    note = out + '.txt'
    if os.path.exists(note):
        was = open(note, encoding='utf-8').read().split('\n', 1)
        if was[0] == key and (was[1] or os.path.exists(out)):
            return path, was[1]
    if os.path.exists(out):
        os.remove(out)
    r = subprocess.run(cmd, capture_output=True, text=True, errors='replace', stdin=subprocess.DEVNULL)
    m = re.search(r'(?:error|fatal error): (.*)', r.stderr)
    error = '' if not r.returncode else (m.group(1) if m else r.stderr[:200] or 'failed')
    with open(note, 'w', encoding='utf-8') as f:
        f.write(key + '\n' + error)
    return path, error


def functions(obj):
    """[(symbol, section, offset, size, [names it refers to], place in the file)] of the functions an object defines."""
    d = open(obj, 'rb').read()
    shoff, = struct.unpack_from('<I', d, 0x20)
    n, _ = struct.unpack_from('<HH', d, 0x30)
    sec = [struct.unpack_from('<10I', d, shoff + 40 * i) for i in range(n)]
    syms, refs = [], collections.defaultdict(list)
    for s in sec:
        if s[1] == 2:
            strs = sec[s[6]][4]
            for o in range(s[4], s[4] + s[5], 16):
                nm, val, size, info, _, shndx = struct.unpack_from('<IIIBBH', d, o)
                syms.append((d[strs + nm:d.index(b'\0', strs + nm)].decode(), info, shndx, val, size))
    for s in sec:
        if s[1] == 9:
            for o in range(s[4], s[4] + s[5], 8):
                off, info = struct.unpack_from('<II', d, o)
                refs[s[7]].append((off, syms[info >> 8][0]))
    return [(nm, x, v, size, [r for off, r in refs[x] if v <= off < v + size], sec[x][4] + v) for nm, info, x, v, size in syms
            if info & 15 == 2 and x and (info >> 4 or nm.startswith(MADE))]


def targets(code, addr, size):
    """Addresses that the game's function calls or names."""
    out = set()
    for i, w in enumerate(struct.unpack_from(f'<{size // 4}I', code, addr - TEXT)):
        if w >> 25 & 7 == 5:
            t = addr + 4 * i + 8 + (((w & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4
            if not addr <= t < addr + size:
                out.add(t)
        elif TEXT <= w < 0x800000:
            out.add(w & ~1)
    return out


def address_in(name):
    m = re.search(r'(?<![0-9A-Fa-f])0*([1-7][0-9A-Fa-f]{5})(?![0-9A-Fa-f])', name)
    return int(m.group(1), 16) if m else None


MADE = ('_GLOBAL__sub_I_', '__cxx_global_array_dtor', '__cxx_global_var_init', '__dtor_')    # what clang makes by itself, local to the object


def bind(addr, size, obj, code, taken):
    """Which of an object's functions an address is: and how that is known: its name says so, it is the only
    one, or (right about 9 times in 10, so check.py has to confirm it) it looks most like the game's."""
    places = {}                                                 # a constructor's two names are one function
    for f in functions(obj):
        places.setdefault((f[1], f[2]), []).append(f)
    fs = [min(v, key=lambda f: (address_in(f[0]) != addr, f[0])) for v in places.values()]
    named = [f for f in fs if address_in(f[0]) == addr and not f[0].startswith(MADE)]
    exact = [f for f in named if re.match(r'(_Z\d+)?(func|fn|f|sub)_', f[0])]
    for some in (exact, named):
        if len(some) == 1 and not re.search(r'D[012]Ev$', some[0][0]):
            return some[0], 'named'
    made = [f for f in fs if f[0].startswith(MADE)]
    if INITIALIZERS[0] <= addr < INITIALIZERS[1]:
        whole = [f for f in made if f[0].startswith(MADE[0])]
        if len(whole) == 1:
            return whole[0], 'only'
    want = targets(code, addr, size)
    own = [f for f in fs if f not in made]
    rest = named or [f for f in own if address_in(f[0]) is None or address_in(f[0]) not in taken]
    if not rest:
        rest = [f for f in made if not f[0].startswith(MADE[0])]
    if len(rest) == 1:
        return rest[0], 'named' if named else 'only'
    if not rest:
        return None

    d = open(obj, 'rb').read()
    game = marks(code[addr - TEXT:addr - TEXT + size])

    def likeness(f):
        have = {address_in(r) for r in f[4]} - {None}
        ours = marks(d[f[5]:f[5] + f[3]])
        same = sum((game & ours).values()) / max(sum((game | ours).values()), 1)
        return len(want & have) - len(have - want) + 4 * same
    order = sorted(((likeness(f), f) for f in rest), key=lambda x: x[0], reverse=True)
    return (order[0][1], 'alike') if order[0][0] > order[1][0] + 0.25 else None     # a narrow lead proves nothing


def marks(code):
    """What stays the same whichever compiler made the code: the offsets of loads and stores, constants, returns and calls."""
    out = collections.Counter()
    for w, in struct.iter_unpack('<I', code[:len(code) & ~3]):
        k = w >> 25 & 7
        if w >> 28 == 15:
            continue
        if k in (2, 6) and w >> 16 & 15 not in (13, 15):        # ldr, str, vldr, vstr: not the stack or a constant pool
            out['load' if w >> 20 & 1 else 'store', w & 0xFFF if k == 2 else (w & 0xFF) * 4] += 1
        elif k == 1 and w >> 21 & 15 == 10:
            out['compare', w & 0xFFF] += 1
        elif k == 5 and w >> 24 & 1 or w & 0x0FFFFFF0 == 0x012FFF30:
            out['call'] += 1
    return out


INITIALIZERS = (0x590000, 0x610000)


def sizes():
    """{address: size}: a function reaches to the next one's start."""
    def listed(name):
        with open(f'{UP}/shared/{name}', encoding='utf-8') as f:
            return {int(m.group(1), 16) for m in (re.match(r'\s*(?:0x)?([0-9A-Fa-f]{6,8})\b', line) for line in f) if m}
    st = set(json.load(open(UP + '/funcs.json'))['starts']) | listed('extra_starts.txt')
    st = sorted(a for a in st - listed('not_starts.txt') if TEXT <= a < CODE_END)
    return {a: b - a for a, b in zip(st, st[1:] + [CODE_END])}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('text', nargs='?', default='')
    ap.add_argument('--jobs', type=int, default=24)
    a = ap.parse_args()
    index = {int(k, 16): e for k, e in json.load(open(UP + '/functions.json')).items()}
    code, size = open(ROOT + '/orig/code.bin', 'rb').read(), sizes()
    os.makedirs(OUT, exist_ok=True)
    copies()
    builds = {}                                                 # a source built with other flags is another object
    for addr, e in sorted(index.items()):
        if e.get('path') and a.text in e['path']:
            builds.setdefault((e['path'], e['flags']), []).append(addr)
    names = {k: f'{OUT}/{hashlib.sha1(repr(k).encode()).hexdigest()[:12]}.o' for k in builds}
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        errors = dict(zip(builds, (r[1] for r in ex.map(compile_one, [(k[0], index[v[0]], names[k]) for k, v in builds.items()]))))
    out, why = {}, collections.Counter()
    for k, addrs in builds.items():
        for addr in addrs:
            if errors[k]:
                out[f'{addr:08X}'] = [None, 'does not compile: ' + errors[k]]
                why[re.sub(r"'[^']*'", "'..'", errors[k])] += 1
                continue
            f, how = bind(addr, size.get(addr, 0), names[k], code, index) or (None, None)
            out[f'{addr:08X}'] = [os.path.basename(names[k]), f[0], f[2], f[3], how] if f else [None, 'no single function fits']
            why['' if f else 'no single function fits'] += 1
    if not a.text:
        json.dump(out, open(ROOT + '/build/units.json', 'w'), indent=0)
    good = why.pop('', 0)
    by = sum(size.get(int(k, 16), 0) for k, v in out.items() if v[0])
    print(f'{len(builds)} objects, {sum(not e for e in errors.values())} compiled; {good} of {len(out)} functions found in them, {by:,} bytes of the game')
    for how in ('named', 'only', 'alike'):
        some = [k for k, v in out.items() if v[0] and v[4] == how]
        print(f'{len(some):6}  {how}, {sum(size.get(int(k, 16), 0) for k in some):,} bytes')
    for k, n in why.most_common(16):
        print(f'{n:6}  {k[:130]}')


if __name__ == '__main__':
    main()
