"""Variables of decomp/'s functions that are passed on or read, and that nothing can have written.

  decomp_unfilled.py [--jobs N] [--only TEXT]

The game's compiler keeps several objects in a function's frame, and where a source has lost which one is meant, a second
variable stands in for it: declared, passed as a `const` reference, never filled. The compiler can't warn of it, because its
address is taken. decomp_extents.py leaves it alone as well: what a call through a table does with it is unknown there. An
argument that the called function takes as a pointer or reference to `const` is only read.
"""
import argparse
import concurrent.futures as cf
import os
import re
import shutil
import subprocess

import decomp_extents
from decomp_extents import REPO, parts


def constant(every):
    """{(function, argument)}: pointers and references to const"""
    tool = shutil.which('c++filt') or shutil.which('llvm-cxxfilt') or 'C:/msys64/ucrt64/bin/c++filt.exe'
    names = list(every)
    text = subprocess.run([tool], input='\n'.join(names) + '\n', capture_output=True, text=True, check=True).stdout.split('\n')
    out = set()
    for n, t in zip(names, text):
        t = t.strip()
        if '(' not in t:
            continue
        depth, at = 0, len(t)
        end = t.rfind(')')
        for i in range(end, -1, -1):
            depth += (t[i] == ')') - (t[i] == '(')
            if depth == 0:
                at = i
                break
        args = [x.strip() for x in parts(t[at + 1:end])]
        args = [] if args == ['void'] else args
        have = len(every[n][0])
        skip = have - len([x for x in args if x != '...'])
        for j, x in enumerate(args):
            if re.search(r' const ?[*&]$', x):
                out.add((n, skip + j))
        if t[end + 1:].strip().startswith('const') and skip >= 1:
            out.add((n, skip - 1))
    return out


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 4) * 5 // 8))
    p.add_argument('--work', default=REPO + '/build-decomp')
    p.add_argument('--only', default='')
    a = p.parse_args()
    with cf.ProcessPoolExecutor(a.jobs) as pool:
        every, where = decomp_extents.load(pool, a.work)
    does, touched = decomp_extents.behind(every)
    methods = decomp_extents.at_places(every)
    const = constant(every)
    # what may write behind an argument, if a const one is only read: around until nothing changes
    writes = {}
    for n, (params, _, accesses, _, _, _) in every.items():
        for what, r, o, size in accesses:
            if r[0] == 'arg' and what in ('W', 'kept') and (n, r[1]) not in const:
                writes[n, r[1]] = True

    def may(callee, j):
        if callee in every:
            return (callee, j) not in const and writes.get((callee, j), False)
        if callee.startswith('table'):
            several = methods.get(callee, ())
            return not several or any(may(m, j) for m in several if len(every[m][0]) > j)
        return True
    changed = True
    while changed:
        changed = False
        for n, (_, _, _, calls, _, _) in every.items():
            for callee, args, _ in calls:
                for j, r, o in args:
                    if r[0] == 'arg' and (n, r[1]) not in const and not writes.get((n, r[1])) and may(callee, j):
                        writes[n, r[1]] = changed = True
    found = []
    for n, (_, sizes, accesses, calls, _, copied) in every.items():
        if a.only not in where[n] and a.only not in n:
            continue
        for r, size in sizes.items():
            if any(x[1] == r and x[0] in ('W', 'kept') for x in accesses):
                continue
            uses = {(callee, j) for callee, args, _ in calls for j, q, _ in args if q == r}
            reads = any(x[1] == r for x in accesses) or any(q == r for q, _ in copied)
            if any(may(*u) for u in uses) or not uses and not reads:
                continue
            uses = {u for u in uses if u in does or u in const or u[0] not in every}
            if not uses and not reads:
                continue
            if size <= 1 and not reads:
                continue                            # (an empty class)
            found.append((where[n], n, r, size, 'read' if reads else '', ' '.join(f'{c}.{j}' for c, j in sorted(uses))[:200]))
    for x in sorted(found):
        print(*x, sep='\t')
    print(len(found), 'variables')


if __name__ == '__main__':
    main()
