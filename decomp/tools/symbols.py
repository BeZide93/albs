"""Writes config/symbols.tsv: the game's address of every name that the sources use, and config/virtual.txt: the virtual functions.

  symbols.py [--jobs N]

With them the port builds the sources (../tools/albw/decomp.py) without the analysis in build/ and without the game's code.
Run it again after changes to names or sources. An odd address is Thumb code.
"""
import concurrent.futures as cf
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check  # noqa: E402
import cxx  # noqa: E402
from game import ROOT  # noqa: E402

NAME = re.compile(r'@(?:"([^"]+)"|([\w.$]+))')


def names_of(path):
    text, code, err = check.ir_of(path)
    if code:
        raise SystemExit(f'{path} does not compile:\n{err}')
    return {a or b for a, b in NAME.findall(text)}


def main():
    jobs = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else max(1, (os.cpu_count() or 4) * 5 // 8)
    paths = sorted(os.path.join(d, f).replace('\\', '/') for d, _, fs in os.walk(check.SRC) for f in fs if f.endswith('.cpp'))
    check.by_table('')                                          # (reads the names of the virtual functions once, before the threads do)
    found = set()
    with cf.ThreadPoolExecutor(jobs) as pool:
        for names in pool.map(names_of, paths):
            found |= names
    found = {n for n in found if not n.startswith(('llvm.', '.', '__const.', 'switch.'))}
    cxx.demangle_all(found)
    out = os.environ.get('SYMBOLS_OUT') or ROOT + '/config'
    kept = {n: a for n in sorted(found) if (a := check.address_of(n)) is not None}
    with open(out + '/symbols.tsv', 'w', encoding='utf-8', newline='\n') as f:
        f.write('# name (as the compiler calls it), address in the game: tools/symbols.py\n')
        f.writelines(f'{n}\t{a:08X}\n' for n, a in kept.items())
    with open(out + '/virtual.txt', 'w', encoding='utf-8', newline='\n') as f:
        f.write('# names of virtual functions, for calls through the objects\' tables: tools/symbols.py\n')
        f.writelines(n + '\n' for n in sorted(check.VIRTUAL))
    print(f'{len(paths)} sources, {len(found)} names, {len(kept)} of them with an address')
    for n in sorted(found - set(kept)):
        print('no address:', n)


if __name__ == '__main__':
    main()
