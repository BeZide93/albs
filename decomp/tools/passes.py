"""Finds the classes nobody has seen being made on their own: a child's constructor calls the one of its parent's parent.

    python tools/passes.py [jobs] > config/types/passes.txt
"""
import multiprocessing
import sys

import draft


def look(part):
    out = set()
    db = draft.database()
    for a in part:
        draft.FLAGS = set()
        try:
            draft.draft(a, db, None, '')
        except Exception:  # noqa: BLE001
            pass
        for x in draft.FLAGS:
            if x[0] == 'passes':
                out.add(x[1:])
    return out


def main():
    jobs = int(sys.argv[1]) if len(sys.argv) > 1 else 12
    db = draft.database()
    todo = [a for a, f in db.at.items() if f['kind'] == 'ctor' and f['cls'] in db.classes and len(db.bases(f['cls'])) > 1 and a in draft.the_game().at]
    parts = [todo[i::jobs * 4] for i in range(jobs * 4)]
    with multiprocessing.Pool(jobs) as pool:
        out = set().union(*pool.map(look, parts))
    print('// classes that hand their parent what they get: only their children are ever made')
    have = {}
    for up, cls, f, a in sorted(out):
        have.setdefault((up, f), []).append(a)
    more = {}
    for (up, f), who in have.items():                                       # every class between the two has to
        c = up
        while c != db.at[f]['cls']:
            more.setdefault((c, f), []).extend(who)
            c = db.classes[c]['bases'][0][0]
    mine = lambda c: {tuple(t for _, t in g['ps']) for g in db.functions_of(c) if g['kind'] == 'ctor'}
    for (c, f), who in sorted(more.items()):
        if tuple(t for _, t in db.at[f]['ps']) not in mine(c) and db.at[f]['ps']:
            print(f'passes {c} {f:08X}')


if __name__ == '__main__':
    main()
