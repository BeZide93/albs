"""Arguments that a function hands on to a call without looking at them, and that the sources' declaration does not have.

  decomp_passes.py <folder with code.bin and layout.json: recomp/ctr.py> [--jobs N] [--all]

A forwarder reads nothing but its object: what it gets in r1-r3 is still there when it calls what the object holds.
Compiled from a source without those arguments, the same registers are free for anything, and the callee gets garbage.
Lists the functions with such registers, where they reach the call, and which callers set them just before (calls through
a pointer can't be followed; --all: also those that every caller seen leaves alone).
"""
import argparse
import collections
import os
import pathlib

import decomp
from decomp import BIT
from decomp_callers import ALL, FLAGS, HERE, load, names, signatures

WORDS = [BIT['r%d' % i] for i in range(4)]
FLOATS = [BIT['s%d' % i] for i in range(16)]


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('folder', type=pathlib.Path)
    p.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 4) // 2))
    p.add_argument('--all', action='store_true')
    a = p.parse_args()
    functions = load(a.folder, a.jobs)
    takes = signatures()
    called = {}
    for n, x in decomp.table(str(HERE.parents[1] / 'decomp/config/symbols.tsv')):
        called.setdefault(int(x, 16), n)
    CARE = sum(WORDS) | sum(FLOATS)
    start = {}
    for k, f in functions.items():                  # what no instruction has written yet, on some way to here
        kept = {f.entry: CARE}
        work = [f.entry]
        while work:
            x = work.pop()
            after = 0 if x in f.call or x in f.indirect else kept[x] & ~f.write[x]
            for n in f.next[x]:
                if after & ~kept.get(n, 0) or n not in kept:
                    kept[n] = kept.get(n, 0) | after
                    work.append(n)
        start[k] = kept
    # what each needs of its arguments: what it reads, and what it hands on to functions that need it
    needs = {}
    for k, f in functions.items():
        m = 0
        for x, kept in start[k].items():
            m |= f.read[x] & kept if not (f.read[x] & kept) == 0 and x not in f.call else 0
        needs[k] = m & CARE
    changed = True
    while changed:
        changed = False
        for k, f in functions.items():
            m = needs[k]
            for x, calls in f.call.items():
                if x in start[k]:
                    for t in calls:
                        m |= needs.get(t, 0) & start[k][x] & takes.get(t, CARE)
            if m != needs[k]:
                needs[k] = m
                changed = True
    # who sets a register just before it calls: a leftover is no argument
    sets = collections.defaultdict(list)
    for k, f in functions.items():
        for x, calls in f.call.items():
            m, y = 0, x
            while True:
                y -= 2 if f.thumb else 4
                if y not in f.read or y in f.call or y in f.indirect or y in f.ends or len(f.next[y]) != 1 or x - y > 0x60:
                    break
                m |= f.may[y] & CARE
            for t in calls:
                sets[t].append((k, m))
    found = 0
    for k, f in sorted(functions.items()):
        have = takes.get(k)
        if have is None:
            continue
        for x in sorted(start[k]):
            m = 0
            why = ''
            if x in f.indirect or x in f.ends and x not in f.call and f.read[x] & (BIT['r12'] | sum(WORDS)):
                m, why = start[k][x] & sum(WORDS[1:]) & ~have & ~f.read[x], 'a pointer'
                # (only without a gap: an argument comes after the one before it)
                n = 1
                while n < 4 and not (start[k][x] | have) & WORDS[n] == 0 and n < 4:
                    n += 1
                m &= sum(WORDS[1:n])
            elif x in f.call:
                for t in f.call[x]:
                    m |= start[k][x] & needs.get(t, 0) & ~have & takes.get(t, CARE)
                why = ' '.join(called.get(t[0] | t[1], '%X' % t[0])[:60] for t in f.call[x])
            if not m:
                continue
            by = [c for c in sets[k] if c[1] & m]
            if not by and sets[k] and not a.all:
                continue
            found += 1
            print('%06X %-70s passes %-12s to %s at %x; %d of %d callers set it' % (k[0], called.get(k[0] | k[1], '?')[:70], names(m), why, x, len(by), len(sets[k])))
    print(found)


if __name__ == '__main__':
    main()
