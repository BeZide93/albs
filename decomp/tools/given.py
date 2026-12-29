"""given.py -> arguments a function hands on to a call through a pointer without looking at them, which every caller sets just for it.
Writes build/auto/given.json: [address, registers (a mask)]."""
import collections, json, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from capstone import CS_ARCH_ARM, CS_MODE_ARM, Cs
from game import CONFIG, the_game
from translate import AUTO
g = the_game(); md = Cs(CS_ARCH_ARM, CS_MODE_ARM); md.detail = True
full = {int(a, 16): s for a, s in json.load(open(AUTO + '/program.json')).items()}


def ins(ws, base, j):
    x = next(md.disasm(struct.pack('<I', ws[j]), base + 4 * j), None)
    if x is None:
        return None
    r, w = x.regs_access()
    return x.mnemonic, {md.reg_name(y) for y in r}, {md.reg_name(y) for y in w}, x


want = {}
for a, f in g.at.items():
    if f.thumb or a not in full or f'{a:08X}' in CONFIG.get('not_given', ()):
        continue
    ws, left, seen = g.words(f), {1, 2, 3}, set()
    for j in range(len(ws)):
        x = ins(ws, f.addr, j)
        if x is None:
            break
        m, r, w, i = x
        if (m == 'blx' or m == 'bx' and i.op_str != 'lr') and i.op_str[0] in 'rilas':
            regs = {q for q in left}
            # only what comes right after what it takes for sure
            n = bin(full[a][0] & 15).count('1')
            take = [q for q in range(1, 4) if q in regs and not full[a][0] >> q & 1]
            if take and take[0] == n and full[a][0] & 15 == (1 << n) - 1:
                want[a] = take
            break
        if m[:2] == 'bl' or m == 'pop' and 'pc' in i.op_str:
            break
        if m[:2] == 'bx' or m[:3] in ('pop', 'vpo'):
            continue
        if m[:4] in ('push', 'stmd'):
            if r & {'r2', 'r3'} and not r - {'r0', 'r1', 'r2', 'r3', 'sp'}:                                            # any number of arguments
                break
            continue
        left -= {q for q in left if f'r{q}' in r or f'r{q}' in w}
print(len(want), 'hand something on')
calls = collections.defaultdict(list)
for a, f in g.at.items():
    if f.thumb:
        continue
    ws = g.words(f)
    for i, w in enumerate(ws):
        if w >> 24 & 0xF in (0xA, 0xB) and w >> 28 != 15:
            o = w & 0xFFFFFF
            o -= (o >> 23) << 24
            t = f.addr + 4 * i + 8 + 4 * o
            if t in want:
                calls[t].append((f, ws, i))
out, rows = [], []
for t, m in sorted(want.items()):
    good = {q: 0 for q in m}
    for f, ws, i in calls[t]:
        need, dirty = set(m), set()
        for j in range(i - 1, max(-1, i - 14), -1):
            x = ins(ws, f.addr, j)
            if x is None or x[0][:2] == 'bl' or x[0][0] == 'b' and x[0][:3] != 'bic':
                break
            for q in list(need):
                if f'r{q}' in x[1]:
                    dirty.add(q)
                if f'r{q}' in x[2]:
                    need.discard(q)
                    good[q] += q not in dirty
    k = 0
    for q in m:
        if calls[t] and (good[q] == len(calls[t]) or good[q] > 2 and good[q] * 4 >= len(calls[t]) * 3) and q == m[0] + k:       # some set it further away
            k += 1
        else:
            break
    if any(good.values()):
        rows.append((f'{t:08X}', m, good, len(calls[t]), k))
    if k:
        out.append([f'{t:08X}', sum(1 << q for q in m[:k])])
json.dump(out, open(AUTO + '/given.json', 'w'))
print(len(out), 'get something for it:', out)
print([r for r in rows if not r[4]][:60])
