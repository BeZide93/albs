"""narrow.py OUT.txt -> lines for amend.py: named functions whose parameter is a plain number although it goes on as true or false, or as a smaller number."""
import collections, concurrent.futures as cf, glob, json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import draft, names
from game import the_game


def look(some):
    db = draft.database()
    draft.FLAGS = out = set()
    for a in some:
        try:
            draft.draft(a, db)
        except (draft.Hard, RecursionError):
            pass
        except Exception as x:  # noqa: BLE001
            print(f'{a:08X}', type(x).__name__, x)
    return out


if __name__ == '__main__':
    fs = [a for a in the_game().at if not the_game().at[a].thumb]
    found = set()
    with cf.ProcessPoolExecutor(20) as ex:
        for s in ex.map(look, [fs[i::200] for i in range(200)]):
            found |= s
    print(len(found), collections.Counter(x[0] for x in found))
    json.dump(sorted(found), open('build/flagged.json', 'w'))
    new = collections.defaultdict(set)
    for kind, key, what in found:
        if kind == 'param':
            new[key, what].add('bool')
        elif kind == 'narrow':
            n, t = what.split(' ', 1)
            new[key, n].add(t)
    print(sum(len(v) > 1 for v in new.values()), 'mean more than one type')
    db = draft.database()
    slots = {}                                                              # which slot line names a virtual function
    for c in db.made:
        for i, s in enumerate(db.slots(c)):
            f = db.first.get((c, i))
    out = []
    by, done = collections.defaultdict(dict), set()
    for (key, n), ts in new.items():
        if len(ts) == 1:
            by[key][n] = next(iter(ts))
    for p in sorted(glob.glob(names.PLACE + '/*.txt')):
        for l in open(p, encoding='utf-8'):
            l = l.rstrip('\n')
            m = re.match(r'(func|template) (\w{8}) ', l)
            if not m or m[2] not in by:
                continue
            s = l
            for n, t in by[m[2]].items():
                s = re.sub(rf'(?<=[(,] )(?:s32|u32) (?={n}[,)])|(?<=\()(?:s32|u32) (?={n}[,)])', t + ' ', s)
            if s != l:
                out.append(f'{os.path.basename(p)}\t{l}\t{s}')
                done.add(m[2])
    open(sys.argv[1], 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
    rest = {k: v for k, v in by.items() if k not in done}
    print(len(out), 'lines;', len(rest), 'functions left:', list(rest.items())[:12])
    json.dump(rest, open('build/flag_rest.json', 'w'))
