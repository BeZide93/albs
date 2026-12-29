"""Finds the parameters, fields and variables that are true or false: what goes on to a parameter that is a bool.

    python tools/flags.py          -> build/flags.json, which decl.py reads
"""
import concurrent.futures as cf
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import decl  # noqa: E402
import draft  # noqa: E402
import names  # noqa: E402
from game import the_game  # noqa: E402


def look(some):
    db = draft.database()
    draft.FLAGS = out = set()
    for a in some:
        try:
            draft.draft(a, db)
        except (draft.Hard, RecursionError):
            pass
    return out


def main():
    was = {n: o for o, n in reversed(names.classes().items())}
    have = {tuple(x) for x in json.load(open(decl.FLAGS))} if os.path.exists(decl.FLAGS) else set()
    fs = [a for a in the_game().at if not the_game().at[a].thumb]
    for i in range(6):                                                      # each one found may lead to the next
        with cf.ProcessPoolExecutor(20) as ex:
            new = {(k, was.get(c, c) if k == 'field' else c, x) for some in ex.map(look, [fs[i::160] for i in range(160)]) for k, c, x in some}
        more = new - have
        print(f'round {i + 1}: {len(more)} more, {sum(k == "param" for k, _, _ in more)} parameters, {sum(k == "field" for k, _, _ in more)} fields', flush=True)
        if not more:
            break
        have |= more
        json.dump(sorted(have, key=str), open(decl.FLAGS, 'w'), indent=0)
        draft.database.cache_clear()


if __name__ == '__main__':
    main()
