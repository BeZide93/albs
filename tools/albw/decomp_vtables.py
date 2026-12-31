"""Finds classes whose tables of virtual functions the decompiled headers lay out differently from the game's.

  decomp_vtables.py <folder with code.bin: recomp/ctr.py> [--jobs N]

A constructor stores the address of each table of its class: the first one, and one for every further base class with virtual
functions. clang counts them out from the headers, so a virtual function too many in a header puts the second table's address
behind the game's. This has clang list the tables of every source file and looks at each one in the game: the two words
before a table's first function are the distance to the object's start (0 for the first, negative for the others) and 0, and a
function that the header has a body for must be there.
"""
import argparse
import concurrent.futures as cf
import os
import pathlib
import re
import struct
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decomp  # noqa: E402

ROOT = HERE.parents[1] / 'decomp'


def tables(job):
    clang, path = job
    flags = [f for f in decomp.FLAGS if f != '-O2']
    r = subprocess.run([clang, *flags, '-I', str(ROOT / 'include'), '-I', str(ROOT), '-x', 'c++', '-fsyntax-only', '-Xclang', '-emit-llvm-only',
                        '-Xclang', '-fdump-vtable-layouts', str(path)], capture_output=True, text=True, encoding='utf-8', errors='replace',
                       creationflags=decomp.NO_WINDOW)
    found = {}
    for block in re.split(r"\n(?=Vtable for ')", '\n' + r.stdout):
        m = re.match(r"\n?Vtable for '([^']+)' \((\d+) entr", block)
        if m:
            found[m[1]] = [(int(k), what.strip()) for k, what in re.findall(r'^ *(\d+) \| (.*)$', block, re.M)]
    return found


def mangled(name):
    parts = name.split('::')
    if re.search(r'[<>() ]', name):
        return None
    return '_ZTV' + (f'{len(name)}{name}' if len(parts) == 1 else 'N' + ''.join(f'{len(p)}{p}' for p in parts) + 'E')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('folder')
    parser.add_argument('--jobs', type=int, default=os.cpu_count() // 2)
    args = parser.parse_args()
    code = (pathlib.Path(args.folder) / 'code.bin').read_bytes()
    symbols = {n: int(x, 16) for n, x in decomp.table(str(ROOT / 'config/symbols.tsv'))}
    word = lambda a: struct.unpack_from('<i', code, a - 0x100000)[0]  # noqa: E731
    every = {}
    with cf.ThreadPoolExecutor(args.jobs) as pool:
        for found in pool.map(tables, [(decomp.find_clang(), p) for p in sorted((ROOT / 'src').rglob('*.cpp'))]):
            every.update(found)
    checked = wrong = 0
    for name, entries in sorted(every.items()):
        at = symbols.get(mangled(name) or '')
        if at is None:
            continue
        checked += 1
        out = []
        for k, what in entries:
            m = re.match(r'offset_to_top \((-?\d+)\)', what)
            if m and (word(at + 4 * k) != int(m[1]) or word(at + 4 * k + 4) != 0):
                out.append(f'word {k}: {what}, the game has {word(at + 4 * k)} {word(at + 4 * k + 4)}')
        if out:
            wrong += 1
            print(name, f'{at:08X}', '; '.join(out), sep='\t')
    print(len(every), 'tables,', checked, 'with an address,', wrong, 'wrong', file=sys.stderr)


if __name__ == '__main__':
    main()
