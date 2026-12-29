"""Compares two call logs (PWR_CALL_LOG, native/runtime/dispatch.cpp): one with the decompiled functions, one without.

  decomp_trace.py <new> <old> [--thread N] [--at FUNCTION] [--show N]

Shows where the game's functions are called in another order or with other arguments. A call that one of the two has inside
its caller is no difference: such ones are skipped until both go on alike. The arguments compared are those the sources say
a function takes (build-decomp/signatures.json); addresses on the stack count as equal.
"""
import argparse
import collections
import json
import pathlib

import numpy as np

import decomp

ROOT = pathlib.Path(__file__).resolve().parents[2]


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('new')
    p.add_argument('old')
    p.add_argument('--thread', type=int, default=0)
    p.add_argument('--at', default='', help='start where both first call this function (its address)')
    p.add_argument('--show', type=int, default=25)
    p.add_argument('--window', type=int, default=400)
    a = p.parse_args()
    entries = np.array(sorted(int(r[0], 16) for r in decomp.table(str(ROOT / 'decomp/config/functions.tsv'))), dtype='<u4')
    symbols = {}
    for n, x in decomp.table(str(ROOT / 'decomp/config/symbols.tsv')):
        symbols.setdefault(int(x, 16) & ~1, []).append(n)
    taken = json.loads((ROOT / 'build-decomp/signatures.json').read_text())
    takes = {x: max((taken[n][0] for n in ns if n in taken), default=None) for x, ns in symbols.items()}

    def read(path):
        d = np.fromfile(path, dtype='<u4')
        d = d[:len(d) // 9 * 9].reshape(-1, 9)
        d = d[d[:, 0] == a.thread]
        return d[np.isin(d[:, 1] & ~np.uint32(1), entries)]
    new, old = read(a.new), read(a.old)
    x, y = (new[:, 1] & ~np.uint32(1)).tolist(), (old[:, 1] & ~np.uint32(1)).tolist()
    name = lambda f: (symbols.get(f) or ['?'])[0]  # noqa: E731
    print(len(x), 'calls in the new one,', len(y), 'in the old')
    i = j = shown = same = 0
    if a.at:
        i, j = x.index(int(a.at, 16)), y.index(int(a.at, 16))
    skipped = collections.Counter()

    def stack(v, row):
        return abs(int(v) - int(row[6])) < 0x4000 or 0x0FFF0000 <= v < 0x10000000
    while i < len(x) and j < len(y):
        if x[i] == y[j]:
            same += 1
            mask = takes.get(x[i])
            if mask is not None:
                bad = [k for k in range(4) if mask >> k & 1 and new[i][2 + k] != old[j][2 + k] and not (stack(new[i][2 + k], new[i]) and stack(old[j][2 + k], old[j]))
                       and not (0x01B00000 <= new[i][2 + k] < 0x02000000 and old[j][2 + k] < 0x00700000)]        # a constant of ours
                if mask & decomp.BIT['s0'] and new[i][8] != old[j][8]:
                    bad.append('s0')
                if bad:
                    print('%8d %8d  %06X %s: %s' % (i, j, x[i], name(x[i])[:70], ', '.join(
                        's0 %08x (was %08x)' % (new[i][8], old[j][8]) if k == 's0' else 'r%d %08x (was %08x)' % (k, new[i][2 + k], old[j][2 + k]) for k in bad)))
                    shown += 1
            i, j = i + 1, j + 1
        else:                                       # the nearest place where three calls in a row are the same again
            best = None
            for total in range(1, a.window):
                for di in range(total + 1):
                    dj = total - di
                    if x[i + di:i + di + 3] == y[j + dj:j + dj + 3] and len(x[i + di:i + di + 3]) == 3:
                        best = (di, dj)
                        break
                if best:
                    break
            if not best:
                print('%8d %8d  they part: new %s | old %s' % (i, j, [f'{f:06X} {name(f)[:40]}' for f in x[i:i + 6]], [f'{f:06X} {name(f)[:40]}' for f in y[j:j + 6]]))
                break
            for f in x[i:i + best[0]]:
                skipped['+', f] += 1
            for f in y[j:j + best[1]]:
                skipped['-', f] += 1
            if best[0] and skipped['+', x[i]] == 1:
                print('%8d %8d  only in the new one: %s' % (i, j, [f'{f:06X} {name(f)[:40]}' for f in x[i:i + best[0]]][:4]))
                shown += 1
            i, j = i + best[0], j + best[1]
        if shown >= a.show:
            break
    print(same, 'the same; the new one at', i, 'of', len(x), 'the old one at', j)
    print('most left out in the new one:', [(f'{f:06X} {name(f)[:40]}', n) for (s, f), n in skipped.most_common(400) if s == '-'][:8])


if __name__ == '__main__':
    main()
