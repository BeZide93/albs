"""Results that the game's functions give and the sources' declaration does not have.

  decomp_returns.py <folder with code.bin and layout.json: recomp/ctr.py> [--jobs N]

Where the callers are known, decomp_callers.py sees what they take. A function that is only called through a pointer (a
virtual one, a factory, a callback) has no such callers. But no compiler writes a register for nothing: a value that is put
in r0 or s0, that nothing in the function reads and that is there at its end, is its result. The same for a new object that
is there at the end: a factory. Lists the functions that the sources call void, that do one of the two and that something
points to; of the virtual ones only those at a place in the table where some caller takes a result.
"""
import argparse
import json
import os
import pathlib
import re
import struct
import subprocess
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent / 'recomp'))
import capstone  # noqa: E402
from capstone import arm  # noqa: E402

import decomp  # noqa: E402
from decomp import BIT  # noqa: E402
from decomp_callers import HERE, load  # noqa: E402


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('folder', type=pathlib.Path)
    p.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 4) // 2))
    p.add_argument('--all', action='store_true', help='also the virtual ones whose result no caller seen takes')
    a = p.parse_args()
    functions = load(a.folder, a.jobs)
    root = HERE.parents[1]
    symbols, called = {}, {}
    for n, x in decomp.table(str(root / 'decomp/config/symbols.tsv')):
        symbols[n] = int(x, 16)
        called.setdefault(int(x, 16), n)
    gives = {}
    for n, (_, result) in json.loads((root / 'build-decomp/signatures.json').read_text()).items():
        if n in symbols:
            gives[symbols[n]] = gives.get(symbols[n], 0) | result
    R0, S0 = BIT['r0'], BIT['s0']
    code = (a.folder / 'code.bin').read_bytes()
    md = {m: capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if m else capstone.CS_MODE_ARM) for m in (False, True)}
    for q in md.values():
        q.detail = True
    # Where the callers through a pointer take a result: the places in the tables, and whether any does with a bare pointer.
    places = {}
    for line in subprocess.run(['git', 'grep', '--no-index', '-hoE', r'// [0-9A-F]{8} v[0-9A-F]{2,3}', '--', '.'], cwd=root / 'decomp/include',
                               capture_output=True, text=True).stdout.splitlines():
        _, x, place = line.split()
        places.setdefault(int(x, 16) & ~1, set()).add(int(place[1:], 16))
    wanted = {R0: set(), S0: set()}
    for f in functions.values():
        for x in f.indirect:
            i = next(md[f.thumb].disasm(code[x - 0x100000:x - 0x100000 + 4], x, 1), None)
            target, y, slot = i.op_str if i else '', x, None
            for _ in range(24):
                y -= 2 if f.thumb else 4
                if y not in f.read:
                    break
                q = next(md[f.thumb].disasm(code[y - 0x100000:y - 0x100000 + 4], y, 1), None)
                if q and q.op_str.startswith(target + ','):
                    m = re.match(r'\w+, \[\w+(?:, #(\w+))?\]$', q.op_str)
                    slot = int(m[1] or '0', 0) if m and q.mnemonic.startswith('ldr') else None
                    break
            for bit in wanted:
                seen, todo = set(), list(f.next[x])
                while todo:
                    y = todo.pop()
                    if y in seen:
                        continue
                    seen.add(y)
                    if f.read[y] & bit and not (y in f.call or y in f.indirect):
                        wanted[bit].add(slot)
                        break
                    if not (f.write[y] & bit or y in f.call or y in f.indirect):
                        todo += f.next[y]
    pointers = set(struct.unpack('<%dI' % (len(code) // 4), code[:len(code) // 4 * 4]))
    direct = {t for f in functions.values() for calls in f.call.values() for t in calls}
    found = 0
    for k, f in sorted(functions.items()):
        at = k[0] | k[1]
        name = called.get(at, '?')
        if at not in gives or any(c in name for c in ('C1E', 'C2E', 'D0E', 'D1E', 'D2E', '_GLOBAL__')):
            continue
        for bit, reg in ((R0, 'r0'), (S0, 's0')):
            if gives[at] & bit or bit == S0 and gives[at] & R0:
                continue
            why = []
            for x in f.order:
                if x in f.call or x in f.indirect:
                    if x in f.ends or not x in f.call or bit != R0:
                        if x in f.call and x in f.ends and bit == R0 and any('C1E' in called.get(t[0] | t[1], '') or 'C2E' in called.get(t[0] | t[1], '') for t in f.call[x]):
                            why.append('%x ends in %s' % (x, called.get(f.call[x][0][0] | f.call[x][0][1])[:40]))
                        continue
                    if not any(c in called.get(t[0] | t[1], '') for t in f.call[x] for c in ('C1E', 'C2E')):
                        continue
                elif not f.write[x] & bit or x in f.ends:   # (not one under a condition: what reads it then is under the same)
                    continue
                else:                                       # (for the flags; a loop's or a list's pointer that goes on; a nop)
                    i = next(md[k[1]].disasm(code[x - 0x100000:x - 0x100000 + 4], x, 1), None)
                    if i is None or i.update_flags or i.cc not in (arm.ARM_CC_AL, arm.ARM_CC_INVALID) or f.read[x] & bit and (
                             i.mnemonic.startswith(('ldm', 'stm', 'vldm', 'vstm', 'mov')) or '!' in i.op_str or '], #' in i.op_str):
                        continue
                seen, todo, read, end = set(), list(f.next[x]), False, False
                while todo and not read:
                    y = todo.pop()
                    if y in seen:
                        continue
                    seen.add(y)
                    if f.read[y] & bit or y in f.indirect or y in f.call:
                        read = y in f.call and y in f.ends or f.read[y] & bit or read
                        if y in f.indirect or y in f.call:
                            # an argument of what is called: read, unless a call takes nothing in it
                            read = True
                        continue
                    if y in f.ends:
                        i = next(md[k[1]].disasm(code[y - 0x100000:y - 0x100000 + 4], y, 1), None)
                        if i and i.mnemonic.startswith('bx') and i.op_str != 'lr':      # (a call through a pointer, the last thing)
                            read = True
                            continue
                        end = True
                    if f.write[y] & bit:
                        continue
                    todo += f.next[y]
                if end and not read:
                    why.append('%x' % x)
            if at not in pointers and k in direct:
                continue
            taken = '' if k[0] not in places or places[k[0]] & wanted[bit] else ' (nobody seen takes it)'
            if taken and not a.all:
                continue
            if why:
                found += 1
                print('%08X %-90s %s %s %s' % (at, name[:90], reg, ' '.join('v%X' % s for s in sorted(places.get(k[0], ()))) or '-', ', '.join(why[:4]) + taken))
    print(found)


if __name__ == '__main__':
    main()
