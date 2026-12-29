"""Finds the arrays of objects that a class makes in itself: what the compiler's helper gets.

    python tools/arrays.py         -> build/arrays.json: [function, offset from its first argument, constructor, size of one, how many]
"""
import concurrent.futures as cf
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import flow  # noqa: E402
import translate as T  # noqa: E402
from arm import Hard  # noqa: E402
from game import CONFIG, ROOT, the_game  # noqa: E402

OUT = ROOT + '/build/arrays.json'
MAKERS = {int(CONFIG[k], 16) for k in ('vec_ctor', 'vec_ctor_stub') if CONFIG.get(k)}


def look(some):
    game, out = the_game(), []
    sigs = T.program()
    for a in some:
        try:
            w = T.Writer(game.at[a], game, sigs)
        except (Hard, RecursionError):
            continue
        first = {o[4].get(('r', 0)): o for b in w.each() for o in b.ops if o[0] == 'call' and o[1][0] == 'c' and o[1][1] & ~1 in flow.SAME and o[2]}

        def full(e, n=0):
            """A value from what it was made of; a function that returns its first argument is that."""
            if n > 40:
                return e
            if e[0] == '+' and e[2][0] == 'c':
                x = full(e[1], n + 1)
                return ('+', x[1], ('c', x[2][1] + e[2][1] & 0xFFFFFFFF)) if x[0] == '+' and x[2][0] == 'c' else ('+', x, e[2])
            if e[0] == 'w' and e in first:
                return full(first[e][2][0], n + 1)
            if e[0] == 'w' and e[1][0] != 'in' and len(w.defs.get(e, ())) == 1:
                b, i = w.at[w.defs[e][0]]
                if b.ops[i][0] == 'set':
                    return full(dict(b.ops[i][1])[e], n + 1)
            return e
        for b in w.each():
            for o in b.ops:
                if o[0] == 'call' and o[1][0] == 'c' and o[1][1] & ~1 in MAKERS and len(o[2]) == 4:
                    at, by, size, count = (full(x) for x in o[2])
                    this = ('w', ('in', 0, ('r', 0)))
                    off = 0 if at == this else at[2][1] if at[0] == '+' and at[1] == this else None
                    if off is not None and by[0] == size[0] == count[0] == 'c':
                        out.append([f'{a:08X}', off, f'{by[1] & ~1:08X}', size[1], count[1]])
    return out


def main():
    game = the_game()
    todo = [f.addr for f in game.functions if not f.thumb and any(x >> 25 & 7 == 5 and f.addr + 4 * i + 8 + ((x & 0xFFFFFF ^ 0x800000) - 0x800000) * 4 in MAKERS for i, x in enumerate(game.words(f)))]
    with cf.ProcessPoolExecutor(12) as ex:
        out = sorted(x for r in ex.map(look, [todo[i::48] for i in range(48)]) for x in r)
    with open(OUT, 'w') as f:
        json.dump(out, f)
    print(len(todo), 'functions make arrays,', len(out), 'of them in their first argument')


if __name__ == '__main__':
    main()
