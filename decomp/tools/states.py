"""The actors' states: what their constructors call them and which functions belong to them -> build/states.json.

  states.py            finds them all: {function: [class table, 'enter'/'execute'/'exit', state's name, number]}
  states.py CLASS      the states of a class

A constructor names each state ("cState_Wait") and puts pairs of a member function's address and 0 into three arrays.
"""
import collections
import concurrent.futures as cf
import functools
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import classes  # noqa: E402
import translate as T  # noqa: E402
from arm import Hard  # noqa: E402
from game import CONFIG, ROOT, the_game  # noqa: E402

OUT = os.environ.get('STATES') or ROOT + '/build/states.json'
HOW = [int(CONFIG.get('states', {}).get(k, '0'), 16) for k in ('constructor', 'name')]


def found(addrs):
    """[(function that sets them up, where the state machine lies, number, name, {kind: function})]"""
    import machines
    from draft import Draft, database
    game, sigs, db, out = the_game(), T.program(), database(), []
    was = machines.rewrite
    for a in addrs:
        rows = []
        machines.rewrite = lambda w: rows.extend(machines.find(w))
        try:
            Draft(game.at[a], game, sigs, db)
        except (Hard, RecursionError):
            pass
        whose = (db.at.get(a) or {}).get('cls')
        table = whose and db.classes[whose].get('table')
        out += [((a, table), s['at'], n, name, {k: p[0] for k, p in fs.items() if p and p[0] & ~1 in game.at and not p[1]}) for s in rows for n, name, fs in s['rows']]
    machines.rewrite = was
    return out


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    if len(sys.argv) > 1:
        k = known()
        for f, (c, kind, name, n) in sorted(k.items(), key=lambda x: (x[1][3], x[1][1])):
            if c and (c == sys.argv[1] or classes.name(c) == sys.argv[1]):
                print(f, n, name, kind)
        return
    game, k = the_game(), classes.known()
    word = lambda a: int.from_bytes(game.bytes(a, 4), 'little')
    who = [f.addr for f in game.functions if not f.thumb and any(
        w >> 24 & 15 in (10, 11) and w >> 28 < 15 and f.addr + i + 8 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000) * 4 in HOW
        for i in range(0, f.size - 3, 4) for w in [word(f.addr + i)])]
    with cf.ProcessPoolExecutor(16) as ex:
        rows = [x for r in ex.map(found, [who[i::32] for i in range(32)]) for x in r]
    out, clash, machines = {}, 0, collections.defaultdict(set)
    for (a, table), at, n, s, fs in sorted(rows, key=lambda x: (x[0][0], *x[1:3])):
        c = table or k['of'].get(f'{a:08X}')
        machines[c, at].add(n)
        for kind, f in fs.items():
            key = f'{f:08X}'
            row = [c, kind, re.sub(r'\W', '', re.sub(r'^\W*c?State(Base)?_', '', s)), n]
            if key in out and out[key][:3] != row[:3]:
                clash += 1
                if out[key][0] != c:
                    out[key][0] = None                                      # the same code for several
            out.setdefault(key, row)
    with open(OUT, 'w') as f:
        json.dump(out, f)
    with open(OUT.replace('states', 'machines'), 'w') as f:                   # [class table, where it has a machine]
        json.dump(sorted((c, at) for c, at in machines if c), f)
    print(len(who), 'functions set up', len(rows), 'states of', len(machines), 'machines;', len(out), 'functions belong to them,', clash, 'to several')


@functools.lru_cache(None)
def known():
    return json.load(open(OUT)) if os.path.exists(OUT) else {}


if __name__ == '__main__':
    main()
