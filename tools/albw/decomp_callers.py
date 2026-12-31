"""What the game's functions expect of each other beyond the calling convention: writes decomp/config/callers.tsv.

  decomp_callers.py <folder with code.bin and layout.json: recomp/ctr.py> [--jobs N]

The game's compiler knew which registers a function of the same source file leaves alone, and its callers go on using
r1-r3, r12, s0-s15 or the flags after the call. The decompiled functions only keep what the calling convention says. As
long as one of the callers runs the game's own code (recompiled, or on the interpreter where a mod or cheat changes it),
such a function can only be used when its compiled code happens to leave those registers alone, too: decomp.py reads this
table and leaves the others out. It also has what callers take as a result, which a function that the sources call void
does not give.

Each line: a function's address, the registers it has to leave alone, those it returns something in ("-": none).
"""
import argparse
import collections
import concurrent.futures as cf
import json
import os
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'recomp'))
import capstone  # noqa: E402
from capstone import arm  # noqa: E402
import analyze  # noqa: E402
import generate  # noqa: E402

import decomp  # noqa: E402
from decomp import BIT, REGISTERS as NAMES  # noqa: E402

ALL = (1 << len(NAMES)) - 1
FLAGS = BIT['flags']
REG = {arm.ARM_REG_R0: BIT['r0'], arm.ARM_REG_R1: BIT['r1'], arm.ARM_REG_R2: BIT['r2'], arm.ARM_REG_R3: BIT['r3'],
       arm.ARM_REG_R12: BIT['r12'], arm.ARM_REG_CPSR: FLAGS, arm.ARM_REG_FPSCR_NZCV: 0}
for _i in range(16):
    REG[getattr(arm, 'ARM_REG_S%d' % _i)] = BIT['s%d' % _i]
for _i in range(8):
    REG[getattr(arm, 'ARM_REG_D%d' % _i)] = BIT['s%d' % (2 * _i)] | BIT['s%d' % (2 * _i + 1)]


def names(mask):
    return ' '.join(n for n in NAMES if mask & BIT[n]) or '-'


class Access:
    """(reads, writes for sure, may write, condition) of an instruction, as masks of the scratch registers."""

    def __init__(self):
        self.md = {}
        for thumb in (False, True):
            self.md[thumb] = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM)
            self.md[thumb].detail = True

    def __call__(self, data, address, thumb):
        for i in self.md[thumb].disasm(data, address, 1):
            r, w = i.regs_access()
            reads = writes = 0
            for x in r:
                reads |= REG.get(x, 0)
            for x in w:
                writes |= REG.get(x, 0)
            if i.mnemonic.startswith(('push', 'vpush')):            # (r3 and r12 are there to keep the stack aligned)
                reads = 0
            elif i.mnemonic.startswith(('vldm', 'vstm', 'vpop')):   # (their lists: capstone doesn't tell)
                listed = 0
                for o in i.operands:
                    if o.type == arm.ARM_OP_REG and o.reg in REG:
                        listed |= REG[o.reg] & ~(BIT['r0'] | BIT['r1'] | BIT['r2'] | BIT['r3'] | BIT['r12'])
                base = (reads | writes) & (BIT['r0'] | BIT['r1'] | BIT['r2'] | BIT['r3'] | BIT['r12'])
                reads, writes = (base | listed, writes & base) if i.mnemonic.startswith('vstm') else (base, writes & base | listed)
            if i.update_flags:
                writes |= FLAGS
            if i.cc not in (arm.ARM_CC_AL, arm.ARM_CC_INVALID):
                return reads | FLAGS, 0, writes, i.cc
            return reads, writes, writes, 0
        return 0, 0, 0, 0


def accesses(job):
    thumb, items = job
    access = Access()
    return thumb, [(a, access(data, a, thumb)) for a, data in items]


class Function:
    __slots__ = ('entry', 'thumb', 'order', 'read', 'write', 'may', 'next', 'call', 'ends', 'indirect', 'pred')


def load(folder, workers):
    """{(address, Thumb): Function} of the game"""
    an = analyze.Analyzer((folder / 'code.bin').read_bytes(), json.loads((folder / 'layout.json').read_text()))
    an.run()
    # the game's functions only: the analysis has some that are data
    real = {int(line.split('\t')[0], 16) for line in open(HERE.parents[1] / 'decomp/config/functions.tsv', encoding='utf-8')}
    # (and all of them: one that others only jump to is a part of those for the analysis)
    for x in real:
        for thumb in (False, True):
            if (x & ~1, thumb) in an.insns:
                an.entries.setdefault((x & ~1, thumb), 'function')
    regions = [r for r in generate.all_regions(an) if r.entry & ~1 in real]
    jobs = []
    for thumb in (False, True):
        todo = {}
        for r in regions:
            if bool(r.thumb) == thumb:
                for x, rec in r.insns.items():
                    todo[x] = an.code[x - an.base:x - an.base + rec['size']]
        items = sorted(todo.items())
        jobs += [(thumb, items[i:i + 20000]) for i in range(0, len(items), 20000)]
    table = {False: {}, True: {}}
    with cf.ProcessPoolExecutor(workers) as pool:
        for thumb, found in pool.map(accesses, jobs):
            table[thumb].update(found)
    functions = {}
    for r in regions:
        f = functions[(r.entry, bool(r.thumb))] = Function()
        f.entry, f.thumb = r.entry, bool(r.thumb)
        f.order = sorted(r.insns)
        f.read, f.write, f.may, f.next, f.call, f.ends, f.indirect = {}, {}, {}, {}, {}, set(), set()
        jumped_to = {t for rec in r.insns.values() for t, _ in rec['targets']}
        under = {}                                  # condition: what was set under it, the flags still the same
        for x in f.order:
            rec = r.insns[x]
            f.read[x], f.write[x], f.may[x], conditional = table[f.thumb].get(x, (0, 0, 0, 0))
            if x in jumped_to or rec['calls'] or rec['kind'] == 'icall':
                under = {}
            if conditional:
                f.read[x] &= ~under.get(conditional, 0)
                under[conditional] = under.get(conditional, 0) | f.may[x] & ~FLAGS
                f.write[x] = f.may[x] & under.get((conditional - 1 ^ 1) + 1, 0)     # (either way)
            if f.may[x] & FLAGS:
                under = {}
            after = [x + rec['size']] if x + rec['size'] in r.insns else []
            inside = [t for t, m in rec['targets'] if bool(m) == f.thumb and t in r.insns]
            outside = [(t & ~1, bool(m)) for t, m in rec['targets'] if not (bool(m) == f.thumb and t in r.insns)]
            calls = [(t & ~1, bool(m)) for t, m in rec['calls']]
            kind = rec['kind']
            if calls:
                f.call[x] = calls
                f.next[x] = after
            elif kind == 'icall':
                f.indirect.add(x)
                f.next[x] = after
            elif kind in ('return', 'ijump'):
                f.ends.add(x)
                f.next[x] = after if conditional else []
            elif rec['targets'] or kind in ('table_ldr', 'table_add'):
                f.next[x] = inside + (after if conditional or kind not in ('jump', 'branch', 'table_ldr', 'table_add') else [])
                extra = [t for t, _ in an.table_targets.get((x, f.thumb), ())]
                f.next[x] = list({*f.next[x], *(t for t in extra if t in r.insns)})
                if outside:                         # a call at the end: control comes back to this one's caller
                    f.call[x] = outside
                    f.ends.add(x)
            else:
                f.next[x] = after
    kinds = collections.Counter(rec['kind'] for r in regions for rec in r.insns.values())
    print(len(functions), 'functions;', dict(kinds))
    return functions


def signatures():
    """{(address, Thumb): the registers of its arguments}: what the sources say (decomp.py, its last whole build)"""
    takes = {}
    symbols = {n: int(x, 16) for n, x in decomp.table(str(HERE.parents[1] / 'decomp/config/symbols.tsv'))}
    for name, (taken, _) in json.loads((HERE.parents[1] / 'build-decomp/signatures.json').read_text()).items():
        if name in symbols:
            takes[(symbols[name] & ~1, bool(symbols[name] & 1))] = taken | takes.get((symbols[name] & ~1, bool(symbols[name] & 1)), 0)
    print(len(takes), 'signatures')
    return takes


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('folder', type=pathlib.Path)
    p.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 4) // 2))
    p.add_argument('--out', type=pathlib.Path, default=HERE.parents[1] / 'decomp/config/callers.tsv')
    a = p.parse_args()
    functions = load(a.folder, a.jobs)
    takes = signatures()
    ARGUMENTS = ALL & ~FLAGS & ~BIT['r12']

    # what each may write, what it calls included (an unknown one: everything)
    may = {}
    for k, f in functions.items():
        m = ALL if f.indirect else 0
        for x in f.order:
            m |= f.may[x]
        may[k] = m
    users = collections.defaultdict(set)
    for k, f in functions.items():
        for calls in f.call.values():
            for t in calls:
                users[t].add(k)
    work = set(functions)
    while work:
        k = work.pop()
        m = may[k]
        for calls in functions[k].call.values():
            for t in calls:
                m |= may.get(t, ALL)
        if m != may[k]:
            may[k] = m
            work |= users[k]

    # which are used after each function returns, and at its start: around until nothing changes
    at_start = dict.fromkeys(functions, 0)
    at_end = dict.fromkeys(functions, 0)
    work = list(functions)
    queued = set(work)
    rounds = 0
    while work:
        k = work.pop()
        queued.discard(k)
        rounds += 1
        f = functions[k]
        live = {}
        changed = True
        while changed:
            changed = False
            for x in reversed(f.order):
                out = 0
                for n in f.next[x]:
                    out |= live.get(n, 0)
                if x in f.ends:
                    out |= at_end[k]
                if x in f.call:
                    before = 0
                    for t in f.call[x]:
                        if t in functions:
                            if out & ~at_end[t]:
                                at_end[t] |= out
                                if t not in queued:
                                    queued.add(t)
                                    work.append(t)
                            before |= at_start[t] | out & ~may[t]
                    now = before | f.read[x]
                elif x in f.indirect:
                    now = f.read[x]
                else:
                    now = f.read[x] | out & ~f.write[x]
                if now != live.get(x, 0):
                    live[x] = now
                    changed = True
        s = live.get(f.entry, 0) & takes.get(k, ARGUMENTS)
        if s != at_start[k]:
            at_start[k] = s
            for u in users[k]:
                if u not in queued:
                    queued.add(u)
                    work.append(u)

    # An argument of a call through a pointer that was set before another call: what is called is unknown, but a register
    # that is set, not used and not an argument of the first call has to be one of the second's.
    more = 0
    for k, f in functions.items():
        for x in f.indirect:
            passed, y = 0, x
            seen = []
            while True:                             # the straight way back from it
                y -= 2 if f.thumb else 4
                if y not in f.read or y in f.ends or x - y > 0x80 or f.next[y] and len(f.next[y]) != 1:
                    break
                if y in f.call or y in f.indirect:
                    if y in f.indirect or len(seen) >= 2:
                        break
                    seen.append(y)
                    continue
                w = f.write[y] & (BIT['r1'] | BIT['r2'] | BIT['r3']) & ~passed
                if seen and w:
                    used = 0
                    for z in range(y + (2 if f.thumb else 4), x, 2 if f.thumb else 4):
                        used |= f.read.get(z, 0) | (0 if z not in f.call else at_start.get(f.call[z][0], ALL))
                    for z in seen:
                        t = f.call[z][0]
                        if t in functions and w & ~used & ~may[t] & ~at_end[t]:
                            at_end[t] |= w & ~used & ~may[t]
                            more += 1
                passed |= f.may[y]
    # (one that is written on some way through the function, and used on some way after it, is no result but in these)
    RESULTS = sum(BIT[n] for n in ('r0', 'r1', 's0', 's1', 's2', 's3', 'flags'))
    lines = []
    for k in sorted(functions):
        keep, result = at_end[k] & ~may[k], at_end[k] & may[k] & RESULTS
        if keep or result:
            lines.append('%08X\t%s\t%s\n' % (k[0] | k[1], names(keep), names(result)))
    with open(a.out, 'w', encoding='utf-8', newline='\n') as out:
        out.write('# function in the game, what it has to leave alone, what it returns something in: tools/albw/decomp_callers.py\n')
        out.writelines(lines)
    print('%d looked at; %d that callers expect to leave registers alone (%d more by arguments of calls through pointers), '
          '%d with a result in the flags' % (rounds, sum('\t-\t' not in x for x in lines), more,
                                             sum('flags' in x.split('\t')[2] for x in lines)))


if __name__ == '__main__':
    main()
