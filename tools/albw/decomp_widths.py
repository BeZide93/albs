"""Finds fields that the decompiled functions store or load with another width than the game's.

  decomp_widths.py <folder with code.bin and layout.json: recomp/ctr.py>

For each function: the places (distance from a register other than sp, width) it stores to, in the game's code and in
decomp.bin's. Printed are the functions that write a byte or a halfword where the game writes only something wider, or the
other way around: a cast to the wrong type ("((char*)p)[172] = layout"), which check.py misses where its runs don't get to.
"""
import bisect
import collections
import json
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE / 'recomp'))
import capstone  # noqa: E402
from capstone import arm  # noqa: E402
import decomp_code  # noqa: E402

WIDTH = {'str': 4, 'strb': 1, 'strh': 2, 'strd': 8, 'vstr': 4, 'ldr': 4, 'ldrb': 1, 'ldrh': 2, 'ldrd': 8, 'vldr': 4, 'ldrsb': 1, 'ldrsh': 2}
CONDITIONS = ('eq', 'ne', 'hs', 'lo', 'mi', 'pl', 'vs', 'vc', 'hi', 'ls', 'ge', 'lt', 'gt', 'le')


def places(md, code, address):
    stores, loads = collections.Counter(), collections.Counter()
    at = 0
    while at < len(code):
        for i in md.disasm(code[at:], address + at):
            at = i.address - address + 4
            if not i.operands:
                continue
            name = i.mnemonic.split('.')[0]
            if name[-2:] in CONDITIONS and name[:-2] in WIDTH:
                name = name[:-2]
            to = loads if 'ld' in name[:4] else stores
            if name in WIDTH:
                m = next((o.mem for o in i.operands if o.type == arm.ARM_OP_MEM), None)
                if m is None or m.base in (arm.ARM_REG_SP, arm.ARM_REG_PC) or m.index:
                    continue
                w = WIDTH[name]
                if name[0] == 'v' and arm.ARM_REG_D0 <= i.operands[0].reg <= arm.ARM_REG_D31:
                    w = 8
                for k in range(0, w, 4):
                    to[(m.disp + k, min(w, 4))] += 1
        else:
            at += 4
    return stores, loads


def main():
    folder = pathlib.Path(sys.argv[1])
    data = (folder / 'code.bin').read_bytes()
    text = json.loads((folder / 'layout.json').read_text())['text']['address']
    head, blob = decomp_code.header(HERE / 'recomp' / 'decomp.bin')
    names = {}
    for line in (HERE.parents[1] / 'decomp/config/symbols.tsv').read_text(encoding='utf-8').splitlines():
        p = line.split('\t')
        if len(p) > 1:
            names.setdefault(int(p[1], 16) & ~1, p[0])
    pieces, at = {}, 0
    for address, n, marks in head['pieces']:
        pieces[address] = (blob[at:at + n], marks)
        at += n + 3 & ~3
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    md.detail = True
    found = 0
    for f in sorted(head['functions']):
        game, thumb, ours, size = f
        if thumb or ours not in pieces:
            continue
        code, marks = pieces[ours]
        s1, l1 = places(md, data[game - text:game - text + size], game)
        s2, l2 = collections.Counter(), collections.Counter()
        for (start, kind), (end, _) in zip(marks, marks[1:] + [[len(code), '']]):
            if kind == 'a':
                a, b = places(md, code[start:end], ours + start)
                s2 += a
                l2 += b
        out = []
        for what, g, o in (('stores', s1, s2), ('loads', l1, l2)):
            for (off, w) in sorted(o):
                if (off, w) in g:
                    continue
                other = [x for x in (1, 2, 4) if x != w and (off, x) in g and (off, x) not in o]
                if other:
                    out.append(f'{what} +0x{off:x}: {w} bytes, the game {other[0]}')
        if out:
            found += 1
            print(f'{game:08X}', names.get(game, '?'), '; '.join(out), sep='\t')
    print(found, 'functions', file=sys.stderr)


if __name__ == '__main__':
    main()
