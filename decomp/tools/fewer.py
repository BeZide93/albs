"""Finds arguments that a function doesn't have although its code seems to look at them: what the register held is only used behind the
same condition that sets it, or only fills up a word of which a byte counts. Writes [address, how many registers are arguments]."""
import collections, json, multiprocessing, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import draft, flow, spots
from flow import leaves

NOT = {'eq': 'ne', 'hi': 'ls', 'gt': 'le', 'ge': 'lt', 'cs': 'cc', 'hs': 'lo', 'mi': 'pl', 'vs': 'vc'}
NOT |= {v: k for k, v in NOT.items()}


class Stop(Exception):
    pass


def turned(cd):
    return ('cond', NOT[cd[1]], *cd[2:]) if cd[0] == 'cond' and cd[1] in NOT else None


def known(cd, facts):
    return True if cd in facts else False if turned(cd) in facts else None


def looks(e, k, facts):
    if not isinstance(e, tuple):
        return False
    if e == k:
        return True
    if e and e[0] == 'sel' and len(e) == 4 and (t := known(e[1], facts)) is not None:
        return looks(e[2 if t else 3], k, facts)
    return any(looks(x, k, facts) for x in e[1:]) if e else False


def needs(w, k):
    """Whether what the register holds at the beginning is looked at on some way through the function."""
    blocks = {b.key: b for b in w.each()}
    first = next(iter(w.each())).key
    todo, seen = [(first, ())], set()
    while todo:
        key, facts = todo.pop()
        if (key, facts) in seen:
            continue
        seen.add((key, facts))
        if len(seen) > 4000:
            return True
        b, gone = blocks[key], False
        for o in b.ops:
            if any(looks(e, k, facts) for e in [*flow.exprs(o), *(o[2:] if o[0] == 'copy' else ())]):
                return True
            sets = {x for x, _ in o[1]} if o[0] == 'set' else set(o[4].values()) if o[0] == 'call' else set(o[3]) if o[0] == 'raw' else set()
            if o[0] in ('st', 'call', 'raw', 'copy'):
                facts = tuple(f for f in facts if 'ld' not in str(f))
            if sets and facts:
                facts = tuple(f for f in facts if not sets & set(leaves(f, ('w',))))
            if k in sets:
                gone = True
                break
        if gone:
            continue
        conds = b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else []
        if any(looks(e, k, facts) for e in conds):
            return True
        t = b.term
        if t[0] == 'if' and len(t) == 4 and len(conds) == 1 and conds[0][0] == 'cond':
            truth = known(conds[0], facts)
            for to, cd, on in ((t[2], conds[0], True), (t[3], turned(conds[0]), False)):
                if truth is None or truth == on:
                    todo.append((to, (*(f for f in facts if f != cd), cd)[-4:] if cd else facts))
        else:
            todo += [(x, facts) for y in t[1:] for x in (y if isinstance(y, (list, tuple)) and y and isinstance(y[0], tuple) else [y]) if isinstance(x, tuple) and x in blocks]
    return False


def types(w):
    if w.style == 'plain':
        raise Stop
    n = given = (w.sig[0] & 15).bit_length()
    f = w.db.at.get(w.f.addr)
    low = 0 if not f or f['static'] or not f['cls'] else 1
    if not w.sig[1]:
        while n > low:
            k = ('w', ('in', 0, ('r', n - 1)))
            if not any(k in leaves(e, ('w',)) for b in w.each() for o in b.ops for e in [*flow.exprs(o), *(o[2:] if o[0] == 'copy' else ())] if isinstance(e, tuple)) and \
                    not any(k in leaves(e, ('w',)) for b in w.each() for e in (b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else [])):
                if (w.f.addr, n) not in PASSED:
                    if n == given and not PASSED:
                        raise Idle(n)                                       # nobody looks at it: that may be on purpose
                    break
                n -= 1                                                      # it was only for one that turned out not to have it
                continue
            w.scan()
            w.minus_ones(n - 1)
            spots.pruned(w)
            if needs(w, k):
                break
            n -= 1
    raise Found(n) if n < given else Stop


class Found(Exception):
    pass


class Idle(Exception):
    pass


PASSED = set()                                                              # (function, argument) that some code looked at in the first round


def one(a):
    db = draft.database()
    f = db.at.get(a)
    if f and (f['virtual'] or f['kind'] or f.get('variadic')):
        return None
    try:
        draft.draft(a, db)
    except Found as e:
        return a, e.args[0]
    except Idle as e:
        return a, None
    except Exception as e:
        return None if isinstance(e, Stop) else (a, repr(e)[:80])


def begin(passed=()):
    PASSED.update(passed)
    draft.Draft.types = types
    draft.database()


if __name__ == '__main__':
    begin()
    db = draft.database()
    first, passed = not os.path.exists(sys.argv[1]), ()
    if not first:
        idle = set(json.load(open(sys.argv[1] + '.idle')))
        passed = {(a, n) for a in db.at if a not in idle for n in range(1, 5)}
    todo = [int(x, 16) for x in sys.argv[2:]] or sorted(set(db.at) & set(draft.the_game().at))
    with multiprocessing.Pool(1 if len(todo) < 20 else 12, begin, (passed,)) as p:
        got = [x for x in p.imap_unordered(one, todo, 32) if x]
    old = {a: n for a, n in json.load(open(sys.argv[1]))} if os.path.exists(sys.argv[1]) else {}
    new = {f'{a:08X}': n for a, n in got if isinstance(n, int)}
    out = sorted((old | new).items())
    if first:
        json.dump(sorted(a for a, n in got if n is None), open(sys.argv[1] + '.idle', 'w'))
    got = [x for x in got if x[1] is not None]
    bad = collections.Counter(n for a, n in got if not isinstance(n, int))
    json.dump(out, open(sys.argv[1], 'w'))
    print(len(todo), 'functions,', len(new), 'more have fewer arguments,', len(out), 'in all;', bad.most_common(5))
