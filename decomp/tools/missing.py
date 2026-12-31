"""Finds functions that hand something on to a call that they don't say they take: an argument is missing in their declaration."""
import json, multiprocessing, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import decl, draft
from flow import leaves

LAST = []
old = draft.Draft.write


def write(w):
    LAST[:] = [w]
    return old(w)


def one(a):
    db = draft.database()
    f = db.at.get(a)
    if not f or f['kind'] or f.get('variadic') or f.get('template'):
        return None
    try:
        draft.draft(a, db)
    except Exception:
        return None
    w, out = LAST[0], {}
    if w.style == 'plain':
        return None
    for b in w.each():
        for o in b.ops:
            if o[0] != 'call' or not (g := w.callee(o)):
                continue
            named = [(w.open(x), t) for x, t in w.wants(o, g)]
            for x, t in named:
                if x[0] == 'w' and x[1][0] == 'in' and x[1][2][0] in 'rs' and x[1][2] not in w.params and x not in w.assigned:
                    i = next((i for i, (y, u) in enumerate(named) if y == x and u == t), 0)
                    n = [n for n, _ in g['ps']]
                    out.setdefault(str(x[1][2]), (decl.text(t), g['name'], g['cls'], n[i - (len(named) - len(n))] if n else ''))
    return (f'{a:08X}', f['cls'], f['name'], f['virtual'], decl.parameters(f), out) if out else None


def begin():
    draft.Draft.write = write
    draft.database()


if __name__ == '__main__':
    begin()
    todo = [int(x, 16) for x in sys.argv[2:]] or sorted(set(draft.database().at) & set(draft.the_game().at))
    with multiprocessing.Pool(1 if len(todo) < 20 else 10, begin) as p:
        got = sorted(x for x in p.imap_unordered(one, todo, 32) if x)
    json.dump(got, open(sys.argv[1], 'w'), indent=0)
    print(len(got), 'functions lack an argument')
