"""Pairs of functions and data that this game and another one of the same makers share, though they were compiled years apart.

  kin.py OTHER      OTHER is the other game's decomp folder -> build/kin.json: {"functions": {here: [there, how alike (0-1)]}, "data": {here: there}}

It begins with functions whose code is the same but for addresses and is there once in each game, and goes on from there: what stands at the
same place of a pair's calls, constants and tables is a pair, too, if its code is alike.
"""
import collections, difflib, json, os, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from game import BASE, BSS_END, TEXT_END, the_game
from siblings import shape


def branch(i, w):
    return i + 2 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000)


def outline(game, f):
    """What a function is made of: its instructions without registers and addresses, its calls, its constants."""
    ws, code, calls, consts, pool = game.words(f), [], [], [], set()
    for i, w in enumerate(ws):
        if w & 0x0F7F0000 == 0x051F0000 or w & 0x0F3F0F00 == 0x0D1F0A00:
            pool.add(i + 2 + ((w & 0xFFF) // 4 if w & 0x0E000000 != 0x0C000000 else w & 0xFF) * (1 if w & 0x800000 else -1))
    for i, w in enumerate(ws):
        if i in pool:
            continue
        if w & 0x0F7F0000 == 0x051F0000 or w & 0x0F3F0F00 == 0x0D1F0A00:
            n = i + 2 + ((w & 0xFFF) // 4 if w & 0x0E000000 != 0x0C000000 else w & 0xFF) * (1 if w & 0x800000 else -1)
            v = ws[n] if 0 <= n < len(ws) else 0
            consts.append(v)
            code.append('@' if BASE <= v < 0x8000000 else f'={v:X}')
        elif w & 0x0F000000 == 0x0B000000 or w & 0xFE000000 == 0xFA000000 or w & 0x0F000000 == 0x0A000000 and not 0 <= branch(i, w) < len(ws):
            t = f.addr + 4 * branch(i, w)
            calls.append(t)
            code.append('call')
        elif w & 0x0F000000 == 0x0A000000:
            code.append(f'b{w >> 28}')
        elif w >> 25 & 7 in (2, 3):                                         # loads and stores: kind and distance
            code.append(f'm{w >> 20 & 0x7F:X}+{w & 0xFFF:X}')
        elif w >> 25 & 7 == 6:
            code.append(f'v{w >> 20 & 0x1B:X}+{w & 0xFF:X}')
        elif w >> 25 & 7 == 4:
            code.append(f's{bin(w & 0xFFFF).count("1")}')
        elif w >> 25 & 7 == 1:
            code.append(f'i{w >> 21 & 15:X}#{w & 0xFFF:X}')
        else:
            code.append(f'o{w >> 20 & 0xFF:X}.{w >> 4 & 15:X}')
    return code, calls, consts


def everything():
    g = the_game()
    out, by = {}, collections.defaultdict(list)
    for f in g.functions:
        if not f.thumb:
            out[f.addr] = outline(g, f)
            if f.size >= 8:
                by[str(shape(g, f))].append(f.addr)
    # tables: runs of words that are functions
    data, at = {}, set(out)
    a = TEXT_END + 3 & ~3
    img = g.image
    import struct
    words = struct.unpack_from(f'<{(len(img) - (a - BASE)) // 4}I', img, a - BASE)
    return {'code': {str(k): v for k, v in out.items()}, 'same': by, 'words': [a, list(words)], 'ends': [BASE, BSS_END]}


def main():
    here = everything()
    there = json.loads(subprocess.run([sys.executable, sys.argv[1] + '/tools/kin.py', '--mine'], capture_output=True, text=True, check=True).stdout) if os.path.exists(sys.argv[1] + '/tools/kin.py') else None
    H, T = ({int(k): v for k, v in x['code'].items()} for x in (here, there))
    how, back, dat, dback = {}, {}, {}, {}
    todo = []

    def alike(a, b):
        p, q = H[a][0], T[b][0]
        if not p or not q or max(len(p), len(q)) > 3 * min(len(p), len(q)) + 4:
            return 0
        if p == q:
            return 1
        return difflib.SequenceMatcher(None, p, q, autojunk=False).ratio()

    def pair(a, b, r):
        if a in how or b in back:
            return
        how[a], back[b] = (b, r), a
        todo.append((a, b))
    for k, v in here['same'].items():
        t = there['same'].get(k, ())
        if len(v) == 1 == len(t) and len(H[v[0]][0]) > 5:
            pair(v[0], t[0], 1)
    print(len(how), 'the same')
    # the same instructions but for registers, once in each game
    a_, b_ = collections.defaultdict(list), collections.defaultdict(list)
    for a, x in H.items():
        a_[tuple(x[0])].append(a)
    for b, x in T.items():
        b_[tuple(x[0])].append(b)
    for k, v in a_.items():
        if len(k) >= 12 and len(v) == 1 == len(b_.get(k, ())):
            pair(v[0], b_[k][0], 1)
    print(len(how), 'with those that only use other registers')
    wa, wh = here['words']
    wb, wt = there['words']
    word_h = lambda x: wh[(x - wa) // 4] if x % 4 == 0 and 0 <= (x - wa) // 4 < len(wh) else None
    word_t = lambda x: wt[(x - wb) // 4] if x % 4 == 0 and 0 <= (x - wb) // 4 < len(wt) else None
    votes = collections.defaultdict(collections.Counter)

    def table(x, y):
        """Two tables of functions: slot by slot."""
        for i in range(80):
            p, q = word_h(x + 4 * i), word_t(y + 4 * i)
            if p is None or q is None or p not in H and p or q not in T and q or not p and not q and i > 40:
                break
            if p and q:
                yield p, q
    while todo:
        while todo:
            a, b = todo.pop()
            for i in (1, 2):
                p, q = H[a][i], T[b][i]
                if len(p) != len(q):                                        # line up what is around them
                    sm = difflib.SequenceMatcher(None, H[a][0], T[b][0], autojunk=False)
                    ip = [k for k, c in enumerate(H[a][0]) if (c == 'call') == (i == 1) and (i == 1 or c == '@' or c[0] == '=')]
                    iq = [k for k, c in enumerate(T[b][0]) if (c == 'call') == (i == 1) and (i == 1 or c == '@' or c[0] == '=')]
                    pos = {x + n: y + n for x, y, z in sm.get_matching_blocks() for n in range(z)}
                    two = [(p[m], q[iq.index(pos[k])]) for m, k in enumerate(ip) if m < len(p) and k in pos and pos[k] in iq and iq.index(pos[k]) < len(q)]
                else:
                    two = list(zip(p, q))
                for x, y in two:
                    if x in H and y in T:
                        votes[x][y] += 1
                    elif x not in H and y not in T and here['ends'][0] <= x < here['ends'][1] and there['ends'][0] <= y < there['ends'][1]:
                        votes[-x][y] += 1
        for x, c in list(votes.items()):
            (y, n), *rest = c.most_common(2)
            if rest and rest[0][1] * 2 > n:
                continue
            if x < 0:
                if -x not in dat and y not in dback:
                    dat[-x], dback[y] = y, -x
                    for p, q in table(-x, y):
                        if p not in how and q not in back and (r := alike(p, q)) > 0.6:
                            pair(p, q, r)
            elif x not in how and y not in back:
                r = alike(x, y)
                if r > 0.7 or r > 0.45 and n > 1 and len(H[x][0]) > 8:
                    pair(x, y, r)
    print(len(how), 'functions,', len(dat), 'pieces of data')
    json.dump({'functions': {f'{a:08X}': [f'{b:08X}', round(r, 2)] for a, (b, r) in sorted(how.items())}, 'data': {f'{a:08X}': f'{b:08X}' for a, b in sorted(dat.items())}},
              open('build/kin.json', 'w'), indent=0)


if __name__ == '__main__':
    if sys.argv[1] == '--mine':
        print(json.dumps(everything()))
    else:
        main()
