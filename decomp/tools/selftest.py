"""Does check.py notice mistakes? Changes one instruction of compiled functions at a time, the way a slip in the source
would (another condition, operation, constant or offset), and counts how many of the changes come out WRONG.

  selftest.py [unit] [--each N]     our units
  selftest.py --upstream N          N functions of upstream/
"""
import argparse
import concurrent.futures as cf
import os
import random
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check  # noqa: E402
from check import OURS, Obj, load_world, object_path, sane_version, target_of, test, units  # noqa: E402


def spoil(w, rng):
    """The instruction with one plausible mistake, or None."""
    cond, kind = w >> 28, w >> 25 & 7
    ways = []
    if cond < 14:
        ways.append(w ^ 1 << 28)                                    # the opposite condition
        if cond >= 8:
            ways.append(w & 0x0FFFFFFF | {8: 2, 9: 3, 10: 12, 11: 13, 12: 10, 13: 11}[cond] << 28)     # > for >=
    if cond > 14:
        return None
    if kind == 1 and w >> 23 & 3 != 2 and w & 0xF000 != 0xD000 and w >> 16 & 15 != 13:
        ways.append(w ^ 1)                                          # a constant off by one
    if kind == 1 and w >> 20 & 0x1F == 0x15:
        ways.append(w ^ 1)
    if kind in (0, 1) and w >> 21 & 15 in (2, 4) and not (kind == 0 and w & 0x90 == 0x90) and w >> 16 & 15 != 13:
        ways.append(w ^ 6 << 21)                                    # + for -
    if kind == 2 and w >> 16 & 15 not in (13, 15) and w >> 24 & 1:
        ways.append(w ^ 4)                                          # the field next to it
    if kind == 6 and w & 0xF00 == 0xA00 and w >> 16 & 15 not in (13, 15) and w >> 24 & 1:
        ways.append(w ^ 1)                                          # the float next to it
    if kind == 7 and w & 0x0F000F10 == 0x0E000A00 and w >> 20 & 0xB == 3:
        ways.append(w ^ 0x40)                                       # + for - of floats
    return rng.choice(ways) if ways else None


def spoiled(f, o, name, sigs, takes, each, rng, runs, limit):
    out, (entry, size) = [], o.functions()[name]
    clean = bytes(o.image)
    spots = [(a, spoil(struct.unpack_from('<I', clean, a - OURS)[0], rng)) for a in range(entry, entry + size, 4)]
    spots = [s for s in spots if s[1] is not None]
    if test(f, entry, sigs[name], o, runs, name, takes, limit)[0] == 'WRONG':
        return []
    for a, w in rng.sample(spots, min(each, len(spots))):
        o.image[:] = clean
        struct.pack_into('<I', o.image, a - OURS, w)
        load_world(o, sigs)
        grade, note, _ = test(f, entry, sigs[name], o, runs, name, takes, limit)
        out.append((name, f'+{a - entry:#x}: {struct.unpack_from("<I", clean, a - OURS)[0]:08x} -> {w:08x}', grade))
    o.image[:] = clean
    return out


def one(job):
    what, each = job
    rng = random.Random(1)
    if isinstance(what, tuple):
        r = check.upstream_function(*what)
        return [] if isinstance(r, str) else spoiled(*r, each, rng, 60, 4)
    text, code, _ = check.ir_of(what)
    if code or check.build(text, object_path(what, '.opaque'), True)[0]:
        return [(what, 'does not compile', '')]
    o, out = Obj(object_path(what, '.opaque')), []
    o.sane = sane_version(what)
    sigs = check.abi.demangled(check.abi.signatures(text), check.FILT)
    for name in o.functions():
        f = target_of(name)
        if f and name in sigs and 'D0E' not in name:
            out += spoiled(f, o, name, sigs, load_world(o, sigs), each, rng, check.RUNS, 0)
    return out


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('unit', nargs='?', default='')
    p.add_argument('--each', type=int, default=4, help='changes to a function')
    p.add_argument('--upstream', type=int)
    p.add_argument('--jobs', type=int, default=8)
    a = p.parse_args()
    noticed = missed = 0
    with cf.ProcessPoolExecutor(a.jobs) as pool:
        for res in pool.map(one, [(u, a.each) for u in (check.upstream_sample(a.upstream) if a.upstream else units(a.unit))]):
            for name, what, grade in res:
                if grade == 'WRONG':
                    noticed += 1
                else:
                    missed += 1
                    print(f'missed: {name} {what} ({grade})')
    print(f'{noticed} of {noticed + missed} planted mistakes noticed')


if __name__ == '__main__':
    main()
