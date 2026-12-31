"""What two games of the same makers have in common: functions with the same machine code but for the addresses in it.

  siblings.py OTHER [ADDRESS...]      OTHER is the other game's decomp folder. Prints ADDRESS_THERE ADDRESS_HERE for each function
                                      that is there once and here once; without addresses for all of them
"""
import collections
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from game import BASE, BSS_END, the_game  # noqa: E402


def shape(game, f):
    """A function's code without what depends on where things lie."""
    out, words, pool = [], game.words(f), set()
    for i, w in enumerate(words):
        if w & 0x0F7F0000 == 0x051F0000 or w & 0x0F3F0F00 == 0x0D1F0A00:                                # loads from its constants
            n = i + 2 + ((w & 0xFFF) // 4 if w & 0x0E000000 != 0x0C000000 else w & 0xFF) * (1 if w & 0x800000 else -1)
            pool.add(n)
    for i, w in enumerate(words):
        if i in pool:
            out.append('@' if BASE <= w < BSS_END else w)
        elif w & 0x0F000000 == 0x0B000000 or w & 0x0F000000 == 0x0A000000 and not 0 <= i + 2 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000) < len(words):
            out.append(('b', w >> 24))
        else:
            out.append(w)
    return tuple(out)


def shapes(game):
    by = collections.defaultdict(list)
    for f in game.functions:
        if not f.thumb and f.size >= 8:
            by[shape(game, f)].append(f.addr)
    return by


if __name__ == '__main__':
    import json
    if sys.argv[1] == '--shapes':
        print(json.dumps([[str(k), v] for k, v in shapes(the_game()).items()]))
    else:
        there = dict(json.loads(subprocess.run([sys.executable, sys.argv[1] + '/tools/siblings.py', '--shapes'], capture_output=True, text=True, check=True).stdout))
        want = {int(a, 16) for a in sys.argv[2:]}
        for k, v in shapes(the_game()).items():
            t = there.get(str(k), ())
            if len(t) == 1 == len(v) and (not want or t[0] in want):
                print(f'{t[0]:08X} {v[0]:08X} {len(k) * 4}')
