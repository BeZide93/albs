"""Finds what the game puts in its stack for the functions it calls and the decompiled sources don't.

  decomp_frames.py <folder with code.bin and layout.json: recomp/ctr.py> [--jobs N] [--only TEXT] [--out FILE]

A caller fills in a structure on its stack and passes its address. The decompiler left out what the caller itself never
reads, where it didn't know that the called function does. This reads the game's code for values that are stored in the
stack, never read back by the function, and there when a call gets an address at or below them; and clang's text of the
sources (decomp_extents.py) for what our function has at the same distance from what it passes to the same call.
The same for the registers: what the game sets up right before a call and nothing else reads is an argument, and our function
has to pass one there, too. The sources call many virtual functions by their place in the object's table, with no declaration
that would tell.
Each line: unit, function, then what is missing: which call, which argument, the distance, the value where it is known, and the
address of the game's instruction that stores it ("passes": the registers or words of the stack, and the call's address).
"""
import argparse
import collections
import concurrent.futures as cf
import hashlib
import inspect
import json
import os
import pathlib
import pickle
import struct
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE / 'recomp'))
import capstone  # noqa: E402
from capstone import arm  # noqa: E402
import analyze  # noqa: E402
import decomp_extents  # noqa: E402
import generate  # noqa: E402

REPO = HERE.parents[1]
SP, PC = arm.ARM_REG_SP, arm.ARM_REG_PC
CORE = [getattr(arm, f'ARM_REG_R{i}') for i in range(13)]
ARGUMENTS = CORE[:4]
COPIES = ('_Z6memcpyPvS_j', '_Z7memmovePvS_j', '_Z10copyMemoryPvS_j', '__aeabi_memcpy', '__aeabi_memcpy4', '__aeabi_memmove', 'memcpy')
PASSED = {**{r: [f'r{i}'] for i, r in enumerate(ARGUMENTS)}, **{getattr(arm, f'ARM_REG_S{i}'): [f's{i}'] for i in range(16)},
          **{getattr(arm, f'ARM_REG_D{i}'): [f's{2 * i}', f's{2 * i + 1}'] for i in range(8)}}
FAR = 0x400                                         # how far above the address that is passed


def width(name):
    if name.startswith(('ldrd', 'strd')):
        return 8
    if 'b' in name[3:5]:
        return 1
    return 2 if 'h' in name[3:5] else 4


def listed(i):
    regs = [o.reg for o in i.operands[1:]]
    return regs, sum(8 if arm.ARM_REG_D0 <= r <= arm.ARM_REG_D31 else 4 for r in regs)


def effects(i, regs, word):
    """(regs after, loads, stores): both are lists of (offset, size, value); an offset of None: somewhere above its size."""
    regs = dict(regs)
    n, ops = i.mnemonic, i.operands
    loads, stores = [], []
    always = i.cc in (arm.ARM_CC_AL, arm.ARM_CC_INVALID)

    def at(r):
        v = regs.get(r)
        return v[1] if v and v[0] == 'sp' else None

    def drop():
        for r in i.regs_access()[1]:
            regs.pop(r, None)
    if n.startswith(('push', 'vpush')):
        size = sum(8 if arm.ARM_REG_D0 <= o.reg <= arm.ARM_REG_D31 else 4 for o in ops)
        if at(SP) is not None:
            regs[SP] = ('sp', at(SP) - size)
        return regs, loads, stores
    if n.startswith(('pop', 'vpop')):
        size, sp = sum(8 if arm.ARM_REG_D0 <= o.reg <= arm.ARM_REG_D31 else 4 for o in ops), at(SP)
        for o in ops:
            regs.pop(o.reg, None)
        if sp is not None:
            regs[SP] = ('sp', sp + size)
        return regs, loads, stores
    if n.startswith(('ldm', 'stm', 'vldm', 'vstm')):
        base, (names, size) = ops[0].reg, listed(i)
        o = at(base)
        if o is not None:
            down = 'db' in n or 'da' in n
            first = o - size if 'db' in n else o - size + 4 if 'da' in n else o + 4 if 'ib' in n else o
            if 'ldm' in n:
                loads.append((first, size, None))
            else:
                for r in names:
                    w = 8 if arm.ARM_REG_D0 <= r <= arm.ARM_REG_D31 else 4
                    stores.append((first, w, regs.get(r)))
                    first += w
        if 'ldm' in n:
            for r in names:
                regs.pop(r, None)
        if i.writeback:
            regs.pop(base, None)
            if o is not None:
                regs[base] = ('sp', o - size if down else o + size)
        return regs, loads, stores
    m = next((o for o in ops if o.type == arm.ARM_OP_MEM), None)
    if m is not None and n.startswith(('ldr', 'str', 'vldr', 'vstr')):
        base, o, first = m.mem.base, at(m.mem.base), ops[0].reg
        size = (8 if arm.ARM_REG_D0 <= first <= arm.ARM_REG_D31 else 4) if n[0] == 'v' else width(n)
        post = len(ops) > (3 if size == 8 and n[0] != 'v' else 2)
        indexed = m.mem.index != 0
        where = None if o is None else o if post else o + m.mem.disp
        value = regs.get(first)
        other = regs.get(ops[1].reg) if size == 8 and n[0] != 'v' else None
        loading = 'ldr' in n
        if where is not None:
            if loading:
                loads.append((None if indexed else where, where if indexed else size, None))
            elif not indexed:
                if other is not None or size == 8 and n[0] != 'v':
                    stores += [(where, 4, value), (where + 4, 4, other)]
                else:
                    stores.append((where, size, value))
        if loading:
            place = m.mem.disp if where is None and not indexed and not post and base != PC and always else None
            drop()
            if place is not None:
                regs[first] = 'fn', place
            if base == PC and not indexed:
                x = word((i.address + (4 if i.size == 2 else 8) & ~3) + m.mem.disp)
                if x is not None and always and size == 4:
                    regs[first] = ('is', x)
        if (i.writeback or post) and base != PC:
            regs.pop(base, None)
            step = m.mem.disp if not post else ops[-1].imm if ops[-1].type == arm.ARM_OP_IMM else None
            if o is not None and step is not None and not indexed:
                regs[base] = ('sp', o + step)
        return regs, loads, stores
    new = None
    if ops and ops[0].type == arm.ARM_OP_REG:
        a = ops[1:]
        if n in ('add', 'adds', 'sub', 'subs', 'addw', 'subw') and a:
            if len(a) == 1:
                a = [ops[0], a[0]]
            o = at(a[0].reg) if a[0].type == arm.ARM_OP_REG else None
            if o is not None and a[1].type == arm.ARM_OP_IMM and len(a) == 2:
                new = 'sp', o + (a[1].imm if n.startswith('add') else -a[1].imm)
        elif n in ('mov', 'movs', 'vmov', 'vmov.f32') and len(a) == 1:
            if a[0].type == arm.ARM_OP_REG:
                new = regs.get(a[0].reg)
            elif a[0].type == arm.ARM_OP_IMM:
                new = 'is', a[0].imm & 0xFFFFFFFF
            elif a[0].type == arm.ARM_OP_FP:
                new = 'is', struct.unpack('<I', struct.pack('<f', a[0].fp))[0]
        elif n in ('mvn', 'mvns') and len(a) == 1 and a[0].type == arm.ARM_OP_IMM:
            new = 'is', ~a[0].imm & 0xFFFFFFFF
    drop()
    if new and (always or new[0] == 'sp'):          # (addne r1, sp, #8; blne: the address is there when the call is made)
        regs[ops[0].reg] = new
    return regs, loads, stores


def frame(job):
    """(entry, [(distance, value, address of the store, {(what is called, which argument): distance from what is passed})],
    [(address of a call, what is called, registers set up for it, words of the stack)]) of one function"""
    entry, thumb, code, low, text, copies = job

    def word(x):
        return struct.unpack_from('<I', text, x - low)[0] if 0 <= x - low <= len(text) - 4 else None
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM)
    md.detail = True
    ins = {}
    for x, (data, after, called, icall) in code.items():
        i = next(md.disasm(data, x, 1), None)
        if i is not None:
            ins[x] = i
    access = {}
    for x, i in ins.items():
        r, w = i.regs_access()
        if i.mnemonic.startswith(('vldm', 'vstm', 'vpush', 'vpop')):    # (their lists: capstone doesn't tell)
            names = [o.reg for o in i.operands if o.reg not in CORE and o.reg != SP]
            r, w = (list(r) + names, w) if i.mnemonic.startswith(('vst', 'vpu')) else (r, list(w) + names)
        r, w = {n for y in r for n in PASSED.get(y, ())}, {n for y in w for n in PASSED.get(y, ())}
        access[x] = (r | w, set()) if i.update_flags else (r, w)        # (for the flags, perhaps)
    before, todo, turns = {entry: {SP: ('sp', 0), 'fresh': frozenset()}}, [entry], 0
    loads, stores, passes = {}, {}, {}
    while todo and turns < 40 * len(code) + 100:
        turns += 1
        x = todo.pop()
        if x not in ins:
            continue
        regs, r, w = effects(ins[x], before[x], word)
        regs['fresh'] = before[x]['fresh'] - access[x][0] | access[x][1]
        _, after, called, icall = code[x]
        loads[x], stores[x] = r, w
        if called or icall:
            got = {j: before[x][g][1] for j, g in enumerate(ARGUMENTS) if before[x].get(g, ('',))[0] == 'sp'}
            if icall and ins[x].operands and ins[x].operands[0].type == arm.ARM_OP_REG:
                v = before[x].get(ins[x].operands[0].reg)
                icall = f'table:{v[1]:x}' if v and v[0] == 'fn' else 'table'
            size = before[x].get(CORE[2], ('',))
            if size[0] == 'is':
                got['size'] = size[1]
            passes[x] = called or icall, before[x]['fresh'] - access[x][0], got, before[x].get(SP, ('', None))[1]
            regs = {k: v for k, v in regs.items() if k in CORE[4:12] or k == SP}
            regs['fresh'] = frozenset()
        for y in after:
            old = before.get(y)
            new = regs if old is None else {k: v for k, v in old.items() if regs.get(k) == v or k == 'fresh'}
            if old is not None:
                new['fresh'] = old['fresh'] & regs['fresh']
            if new != old:
                before[y] = new
                todo.append(y)
    lowest = min([o for w in stores.values() for o, _, _ in w] + [0])
    if not passes or lowest == 0:
        return entry, [], [(x, to, fresh, frozenset(), {}) for x, (to, fresh, _, _) in passes.items()]

    def mask(o, size):
        a, b = (o - lowest) // 4, (o + max(size, 1) - 1 - lowest) // 4
        return (1 << b + 1) - (1 << a) if a >= 0 else (1 << max(b, 0) + 1) - 1
    everything = mask(lowest, -lowest)
    live, back = {}, collections.defaultdict(list)
    for x in before:
        for y in code[x][1]:
            back[y].append(x)
    used, killed = {}, {}
    for x in before:
        u = k = 0
        for o, size, _ in loads.get(x, ()):
            u |= everything & ~(mask(lowest, size - lowest) if size > lowest else 0) if o is None else mask(o, size)
        if x in ins and ins[x].cc in (arm.ARM_CC_AL, arm.ARM_CC_INVALID):
            for o, size, _ in stores.get(x, ()):
                if size >= 4:
                    k |= mask(o, size)
        used[x], killed[x] = u, k
    todo = sorted(before)
    waiting = set(todo)
    out = {}
    while todo:
        x = todo.pop()
        waiting.discard(x)
        o = 0
        for y in code[x][1]:
            o |= live.get(y, 0)
        out[x] = o
        new = o & ~killed[x] | used[x]
        if new != live.get(x, 0):
            live[x] = new
            for y in back[x]:
                if y not in waiting:
                    waiting.add(y)
                    todo.append(y)
    found, on_stack = [], collections.defaultdict(set)
    kept = {v[1] for w in stores.values() for _, _, v in w if v and v[0] == 'sp'}               # (addresses that are in memory, too)
    structures = min([a for _, _, got, _ in passes.values() for j, a in got.items() if j != 'size'] + [0])       # (what is passed in the stack is below)
    for x, w in stores.items():
        for o, size, value in w:
            if o >= 0:
                continue
            # (one that the function reads itself, too, counts if what is called reads it for sure)
            own = bool(out.get(x, 0) & mask(o, size) or any(a <= o < a + 12 for a in kept))
            seen, todo, given = {x}, [(y, True) for y in code[x][1]], {}
            while todo and len(seen) < 4000:
                y, first = todo.pop()               # first: no call since the store
                if y in seen or y not in ins:
                    continue
                seen.add(y)
                if y in passes:
                    to, _, got, sp = passes[y]
                    for j, a in got.items():
                        if j == 1 and 'size' in got and to[0] in copies and o >= a + got['size']:
                            continue
                        if j != 'size' and a <= o < a + FAR:
                            given[to, j] = o - a
                    if sp is not None and 0 <= o - sp < 32 and o < structures and first:
                        on_stack[y].add((o - sp) // 4)
                if killed[y] & mask(o, size):
                    continue
                todo += [(z, first and y not in passes) for z in code[y][1]]
            if given:
                found.append((o, value[1] if value and value[0] == 'is' else None, x, given, own))
    return entry, found, [(x, to, fresh, frozenset(on_stack[x]), {j: a for j, a in got.items() if j != 'size'}) for x, (to, fresh, got, _) in passes.items()]


def game(folder, pool, jobs, only=''):
    """frame() of the functions: of all, kept in a file, since the game doesn't change"""
    code = (folder / 'code.bin').read_bytes()
    kept = REPO / 'build-decomp/frames.pickle'
    key = hashlib.sha256(b''.join([code, *(inspect.getsource(f).encode() for f in (game, frame, effects, width, listed))])).hexdigest()
    if kept.exists():
        old, got = pickle.loads(kept.read_bytes())
        if old == key:
            return got
    an = analyze.Analyzer(code, json.loads((folder / 'layout.json').read_text()))
    an.run()
    real = {int(line.split('\t')[0], 16) for line in open(REPO / 'decomp/config/functions.tsv', encoding='utf-8')}
    todo = []
    with open(REPO / 'decomp/config/symbols.tsv', encoding='utf-8') as f:
        copies = {int(q[1], 16) for q in (line.split('\t') for line in f) if q[0] in COPIES}
    for x in real:                                  # (one that others only jump to is a part of those for the analysis)
        for thumb in (False, True):
            if (x & ~1, thumb) in an.insns:
                an.entries.setdefault((x & ~1, thumb), 'function')
    for r in generate.all_regions(an):
        if r.entry & ~1 not in real or only and '%x' % r.entry not in only:
            continue
        code = {}
        for x, rec in r.insns.items():
            called = tuple(sorted(t & ~1 for t, _ in rec['calls']))
            after = set() if rec['ends'] else {x + rec['size']} & r.insns.keys()
            if not called and rec['kind'] != 'icall':
                targets = {*rec['targets'], *(an.table_targets.get((x, bool(r.thumb))) or ())}
                after |= {t for t, m in targets if bool(m) == bool(r.thumb) and t in r.insns}
                called = tuple(sorted(t & ~1 for t, m in rec['targets'] if t not in r.insns))
            pointer = rec['kind'] == 'icall' or rec['kind'] == 'ijump' and rec['mnemonic'].startswith('bx')     # (a call as the last thing)
            code[x] = an.code[x - an.base:x - an.base + rec['size']], sorted(after), called, 'table' if pointer else ''
        low, high = min(r.insns) & ~3, max(r.insns) + 0x1010
        todo.append((r.entry, bool(r.thumb), code, low, an.code[low - an.base:high - an.base], copies))
    todo.sort(key=lambda j: -len(j[2]))
    n = jobs * 12
    got = [x for part in pool.map(several, [todo[i::n] for i in range(n)]) for x in part]
    if not only:
        kept.write_bytes(pickle.dumps((key, got)))
    return got


def several(jobs):
    return [frame(j) for j in jobs]


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('folder', type=pathlib.Path)
    p.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 4) // 2))
    p.add_argument('--work', default=str(REPO / 'build-decomp'))
    p.add_argument('--only', default='')
    p.add_argument('--maybe', action='store_true', help='also where the called function passes the address on to an unknown one')
    p.add_argument('--out')
    a = p.parse_args()
    names, address = collections.defaultdict(list), {}
    with open(REPO / 'decomp/config/symbols.tsv', encoding='utf-8') as f:
        for line in f:
            q = line.split('\t')
            if len(q) == 2:
                address[q[0]] = int(q[1], 16) & ~1
                names[int(q[1], 16) & ~1].append(q[0])
    with cf.ProcessPoolExecutor(a.jobs) as pool:
        every, where = decomp_extents.load(pool, a.work)
        frames = game(a.folder, pool, a.jobs)
    does, touched = decomp_extents.behind(every)
    methods = decomp_extents.at_places(every)
    copies = {address[n] for n in COPIES if n in address}

    def reads(to, j, d, own):
        """Whether what is called (one of the methods at that place) reads the word at this distance behind its argument j."""
        called = methods.get(to, ()) if isinstance(to, str) else [n for x in to for n in names.get(x, ()) if n in every]
        if any(d & ~3 in touched[n, j][0] for n in called if (n, j) in touched):
            return True
        return a.maybe and not own and any((n, j) in does and does[n, j][3] for n in called)
    result = []
    for entry, found, passes in frames:
        name = next((n for n in names.get(entry & ~1, ()) if n in every), None)
        if not name or a.only not in name:
            continue
        _, sizes, accesses, calls, passed, copied = every[name]
        written, all_over, own_stores = collections.defaultdict(set), set(), collections.defaultdict(set)
        for what, r, o, size in accesses:
            if what == 'W':
                if o is None:
                    all_over.add(r)
                else:
                    written[r].update(range(o & ~3, o + size, 4))
                    own_stores[r].update(range(o & ~3, o + size, 4))
        by = collections.defaultdict(set)           # {(variable, distance): the functions that write there}
        for callee, args, _ in calls:
            for j, r, o in args:
                g = does.get((callee, j))
                if o is None:
                    all_over.add(r)
                elif g and g[2]:
                    for w in range(o + g[0] & ~3, o + g[2], 4):
                        written[r].add(w)
                        by[r, w].add(callee)

        def target(callee):
            return (address[callee],) if callee in address else callee or 'table'
        ours = collections.defaultdict(set)         # {(address or 'table:98', which argument): distances that are written}
        free = set()
        setters = collections.defaultdict(set)      # {(the same, distance): the functions that write there, None: this one itself}
        for callee, args, _ in calls:
            for j, r, o in args:
                for w in written[r]:
                    setters[(target(callee), j), w - (o or 0)] |= by[r, w] | ({None} if w in own_stores[r] else set())
                ours[target(callee), j].update(w - (o or 0) for w in written[r])
                if r in all_over or o is None:
                    free.add((target(callee), j))
        for r, o in copied:
            ours['copy', 1].update(w - (o or 0) for w in written[r])
            if r in all_over or o is None:
                free.add(('copy', 1))
        for (to, j), w in list(ours.items()):
            if isinstance(to, tuple) and to[0] in copies and j == 1:
                ours['copy', 1] |= w
                free |= {('copy', 1)} if (to, j) in free else set()
        notes = collections.defaultdict(list)
        for o, value, x, given, own in found:
            given = {(('copy' if isinstance(to, tuple) and to[0] in copies and j == 1 else to), j): d for (to, j), d in given.items()}
            known = [(k, d) for k, d in given.items() if k in ours]
            # A constructor or the like that the game calls, too, and whose value it then replaces: ours has to do that as well.
            first = set()
            for y, to, _, _, got in passes:
                if y < x and not isinstance(to, str):
                    for j, at in got.items():
                        for n in names.get(to[0], ()):
                            g = does.get((n, j))
                            if g and g[2] and at + g[0] <= o < at + g[2]:
                                first.add(n)
            if not known or any(k in free or d & ~3 in ours[k] and (not setters[k, d & ~3] or setters[k, d & ~3] - first) for k, d in known):
                continue
            known = [(k, d) for k, d in known if k[0] == 'copy' and not own or reads(*k, d, own)]
            if known:
                (to, j), d = min(known, key=lambda q: q[1])
                what = to if isinstance(to, str) else names.get(to[0], ['%X' % to[0]])[0]
                notes[f'{what}.{j}'].append(f'+{d:#x}' + ('' if value is None else f'={value:#x}') + f' ({x:x})')
        mine = collections.defaultdict(list)
        for callee, regs, stack in passed:
            mine[target(callee)].append((regs, stack))
        local = {k for k in ours}
        if a.maybe:                                             # one that passes less than any of the game's may hide behind another one
            more = collections.defaultdict(list)
            for x, to, fresh, stack, _ in passes:
                if isinstance(to, str) and to != 'table':
                    more[to].append((len(fresh) + next(i for i in range(9) if i not in stack), x))
            for to, xs in more.items():
                least, n = min(xs), min((len(regs) + n for regs, n in mine.get(to, ())), default=9)
                if n < least[0]:
                    notes[f'{to} least'].append(f'{least[0]} words ({least[1]:x}), ours {n}')
        for x, to, fresh, stack, got in passes:
            if to in mine and to != 'table' and not (isinstance(to, tuple) and to[0] in copies):
                for j in got:
                    if (to, j) not in local and f'r{j}' in fresh:
                        what = to if isinstance(to, str) else names.get(to[0], ['%X' % to[0]])[0]
                        notes[f'{what}.{j}'].append(f'no variable of ours ({x:x})')
            if not isinstance(to, str):                             # (of its own functions, the compiler knew what they leave alone)
                continue
            words = next(i for i in range(9) if i not in stack)
            # (a place in a table that ours doesn't call, or one that isn't known: any of our calls through a pointer may be it)
            passed = mine[to] if to in mine and to != 'table' else [q for k, v in mine.items() if isinstance(k, str) for q in v]
            if passed and not any(fresh <= regs and words <= n for regs, n in passed):
                regs, n = max(passed, key=lambda q: len(q[0] & fresh))
                what = to if isinstance(to, str) else names.get(to[0], ['%X' % to[0]])[0]
                notes[f'{what} passes'].append(' '.join(sorted(fresh - regs)) + (f' {words - n} words' if words > n else '') + f' ({x:x})')
        if notes:
            result.append((where[name], name, [k + ' ' + ' '.join(v) for k, v in sorted(notes.items())]))
    result.sort()
    out = open(a.out, 'w', encoding='utf-8', newline='\n') if a.out else sys.stdout
    for w, n, notes in result:
        print(w, n, *notes, sep='\t', file=out)
    print(f'{len(result)} functions of {len(frames)}')


if __name__ == '__main__':
    main()
