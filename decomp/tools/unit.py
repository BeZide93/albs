"""The work on the sources: what belongs together, how it looks now, and the names that somebody gives it.

  unit.py plan                    divides the functions into units (a class, or neighbors without one) and jobs of related units
  unit.py list [TEXT]             the jobs with their units, how much of each has names
  unit.py show UNIT...            the classes, functions and what uses them, as they would be written now: in build/shown/UNIT/
  unit.py show --job N            all units of a job: in build/shown/jobN/
  unit.py show ADDRESS...         single functions, printed
  unit.py take FILE NAME          reads somebody's lines (tools/names.py says how), checks them, adds the good ones to config/types/NAME.txt;
                                  a line about the same thing takes the old one's place, and  drop field Foo 14  takes one away
  unit.py find TEXT...            functions with a text in their code or name
  unit.py stand                   how much has a name by now

In a file for take, locals go by the names that show gives them:  local 003B7DF4 v=target v2=speed b28=position
and comments above a function or a class by  note 003B7DF4 Swings until the button is let go.
"""
import collections
import concurrent.futures as cf
import glob
import json
import os
import re
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import classes  # noqa: E402
import decl  # noqa: E402
import draft  # noqa: E402
import names  # noqa: E402
from game import ROOT, the_game  # noqa: E402

PLAN = ROOT + '/build/plan.json'
RESULTS = draft.DRAFTS + '/results.json'                                    # of the last full run of tools/draft.py
PART = 45000                                                                # characters that somebody gets at once
JOB = 200000                                                                # and characters of functions in one job


def made_by_itself(db, a):
    """What no one has to write or name: the compiler makes it from something else."""
    f = db.at.get(a)
    return a in db.thunks or a in db.freeing or bool(f) and (f.get('template') or f.get('asks') or 'derives' in f or f['name'] in ('checkDerivedRuntimeTypeInfo', 'getRuntimeTypeInfo') or f['inline'] and f['cls'] and not f.get('made'))


def plan():
    game, db, k = the_game(), draft.database(), json.load(open(ROOT + '/build/classes.json'))
    text = {int(a, 16): len(v[3]) for a, v in json.load(open(RESULTS, encoding='utf-8')).items()}
    fs = [f.addr for f in game.functions if not f.thumb]
    unit = {int(a, 16): 'C_' + u for a, u in k['unit'].items()}
    unit = {a: classes.name(int(u[2:], 16)) for a, u in unit.items()}
    first = min(a for a in fs if a >= game.statics) if hasattr(game, 'statics') else None
    loose, last = [], None
    for a in fs:
        if a in unit:
            last = None
            continue
        if last is None or sum(text.get(x, 0) for x in last) > PART or len(last) >= 60:
            last = []
            loose.append(last)
        last.append(a)
    for run in loose:
        for a in run:
            unit[a] = f'F_{run[0]:08X}'
    units = collections.defaultdict(list)
    for a in fs:
        units[unit[a]].append(a)
    nerves = collections.defaultdict(list)
    for u, to in in_host().items():                                         # the small classes for what an actor can be doing: in its file
        if u in units and to in units:
            units[to] = sorted(units[to] + units.pop(u))
            nerves[to].append(u)
    # Parents before children, neighbors together.
    def depth(u):
        return len(db.bases(u)) if u in db.classes else 50
    size = {u: sum(text.get(a, 0) for a in l if not made_by_itself(db, a)) for u, l in units.items()}
    done = {u for u in units if u in names.places() or names.renamed(u) in names.places() or u in db.classes and u not in db.made and db.classes[u].get('file')}        # somebody had it already
    children = collections.Counter(b for c in db.classes for b in db.bases(c))
    order = sorted((u for u in units if size[u] and u not in done), key=lambda u: units[u][0])
    early = [u for u in order if children[u] >= 8]
    early.sort(key=lambda u: (depth(u), units[u][0]))
    jobs = []
    for us in (early, [u for u in order if u not in set(early)]):
        cur, n = [], 0
        for u in us:
            if cur and n + size[u] > JOB:
                jobs.append(cur)
                cur, n = [], 0
            cur.append(u)
            n += size[u]
        jobs += [cur] if cur else []
    json.dump({'units': {u: [f'{a:08X}' for a in l] for u, l in units.items()}, 'jobs': jobs, 'size': size, 'nerves': nerves}, open(PLAN, 'w'), indent=0)
    print(len(units), 'units,', len(jobs), 'jobs,', sum(size.values()), 'characters')


def in_host():
    """{nerve's class: the class whose file it goes into}, by their first names"""
    path = ROOT + '/build/hosts.json'
    return {classes.name(int(t, 16)): n for t, n in json.load(open(path)).items()} if os.path.exists(path) else {}


def the_plan():
    return json.load(open(PLAN))


def upstream_notes():
    out, path = collections.defaultdict(list), ROOT + '/upstream/shared/symbols.jsonl'
    for s in open(path, encoding='utf-8') if os.path.exists(path) else ():
        try:
            x = json.loads(s)
            out[int(x['addr'], 16)].append(' '.join(filter(None, (x.get('name'), x.get('notes'))))[:200])
        except (ValueError, KeyError):
            pass
    return out


def users():
    """{function: [functions that call it]}"""
    path = ROOT + '/build/calls_to.json'
    if not os.path.exists(path):
        by = collections.defaultdict(set)
        game = the_game()
        for f in game.functions:
            for i, w in enumerate(game.words(f)) if not f.thumb else ():
                if w >> 24 & 15 in (10, 11) and w >> 28 < 15:
                    t = f.addr + 4 * i + 8 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000) * 4
                    if t in game.at and t != f.addr:
                        by[t].add(f.addr)
        keep({f'{t:X}': sorted(s) for t, s in by.items()}, path)
    return {int(t, 16): s for t, s in json.load(open(path)).items()}


def called(db, a):
    f = db.at.get(a)
    return (f['cls'] + '::' if f['cls'] else '') + f['name'] if f else f'func_{a:08X}'


def one(a):
    """The text of a function now."""
    db = draft.database()
    try:
        text = '\n'.join(draft.draft(a, db)[0])
        return a, text, {n: k for n, k in draft.LOCALS.get(a, {}).items() if re.search(rf'\b{n}\b', text)}
    except Exception as e:  # noqa: BLE001
        return a, f'// {a:08X}: no draft: {e}', {}


def structs_in(text, db):
    """The structs without a table that a text names, which nobody has named yet."""
    return [n for n in dict.fromkeys(re.findall(r'\b(S_\w+)\b', text)) if n in db.classes]


def show(units, name):
    db, p, notes, by = draft.database(), the_plan(), upstream_notes(), users()
    grades = {int(a, 16): v[0] for a, v in json.load(open(RESULTS, encoding='utf-8')).items()}
    pieces = []
    todo = [int(a, 16) for u in units for a in p['units'][u] if not made_by_itself(db, int(a, 16))]
    with cf.ProcessPoolExecutor(8) as ex:
        got = list(ex.map(one, todo, chunksize=8)) if len(todo) > 40 else list(map(one, todo))
    texts = {a: s for a, s, _ in got}
    os.makedirs(ROOT + '/build/shown', exist_ok=True)
    path = f'{ROOT}/build/shown/{name}.json'
    old = json.load(open(path)) if os.path.exists(path) else {}             # names shown before stay good
    keep({f'{a:08X}': {**old.get(f'{a:08X}', {}), **x} for a, _, x in got}, path)
    told = set()
    for u in units:
        fs, unit = [int(a, 16) for a in p['units'][u]], u
        u = names.renamed(u)
        head = f'======== {unit}{" = " + u if u != unit else ""}: {len(fs)} functions, {fs[0]:08X} to {fs[-1]:08X}\n'
        if u in db.classes:
            line = [u, *db.bases(u)]
            below = [c for c in db.classes if u in db.bases(c)]
            head += f'// parents: {", ".join(line[1:]) or "none"}; children: {len(below)}{" (" + ", ".join(below[:6]) + ")" if below else ""}\n'
            head += '\n'.join(decl.skeleton(db, u)) + '\n'
        for c in p.get('nerves', {}).get(unit, ()):
            objects = [f'{a:08X}' for a, (_, t, _) in db.vars.items() if t == ('class', names.renamed(c))]
            does = [f'{a:08X}' for a in fs if db.at[a]['cls'] == names.renamed(c)]
            head += f'// nerve {c}{" = " + names.renamed(c) if names.renamed(c) != c else ""}: object {", ".join(objects) or "?"}, code {", ".join(does)}\n'
        pieces.append(head)
        for a in fs:
            if a not in texts:
                continue
            for n in structs_in(texts[a], db):
                if n not in told and len(db.classes[n]['fields']) > 0:
                    told.add(n)
                    pieces.append('\n'.join(decl.skeleton(db, n)) + '\n')
            who = [called(db, x) for x in by.get(a, ())]
            pieces.append(f'// {a:08X}{" [" + grades[a] + "]" if grades.get(a) not in ("equivalent", "mocked", "rounding", None) else ""}'
                          + (f' called by {", ".join(who[:4])}{f" and {len(who) - 4} more" if len(who) > 4 else ""}' if who else '')
                          + ''.join(f'\n// upstream: {x}' for x in notes.get(a, ())) + '\n' + texts[a] + '\n')
    parts, cur = [], []
    for x in pieces:
        if cur and sum(map(len, cur)) + len(x) > PART:
            parts.append(cur)
            cur = []
        cur.append(x)
    parts.append(cur)
    into = f'{ROOT}/build/shown/{name}'
    os.makedirs(into, exist_ok=True)
    for p in glob.glob(into + '/part*.txt'):
        os.remove(p)
    for i, x in enumerate(parts, 1):
        with open(f'{into}/part{i:02}.txt', 'w', encoding='utf-8', newline='\n') as f:
            f.write(f'// {name}, part {i} of {len(parts)}\n' + '\n'.join(x))
    print(f'{len(parts)} parts, {sum(map(len, pieces))} characters: {into}/part01.txt to part{len(parts):02}.txt')


def keep(what, path):
    """Writes a file in one step: others may be reading or writing it."""
    own = f'{path}.{os.getpid()}'
    with open(own, 'w') as f:
        json.dump(what, f)
    for i in range(20):
        try:
            return os.replace(own, path)
        except PermissionError:                                             # somebody is reading it just now
            time.sleep(0.1)
    os.remove(own)


def functions(fs):
    """Prints single functions."""
    os.makedirs(ROOT + '/build/shown/functions', exist_ok=True)
    for a in fs:
        if a not in draft.the_game().at:
            print(f'// {a:08X}: no function starts there\n')
            continue
        _, text, x = one(a)
        path = f'{ROOT}/build/shown/functions/{a:08X}.json'
        keep({**(json.load(open(path)) if os.path.exists(path) else {}), **x}, path)
        print(f'// {a:08X}\n{text}\n')


def find(texts):
    """Functions as the last full run of tools/draft.py wrote them, with the names of today."""
    db, n = draft.database(), 0
    for a, v in json.load(open(RESULTS, encoding='utf-8')).items():
        name = called(db, int(a, 16))
        hits = [s.strip() for s in names.renamed(v[3]).split('\n') if all(t in s for t in texts)]
        if hits or all(t in name for t in texts):
            n += 1
            if n <= 40:
                print(a, name, *(f'\n    {s[:160]}' for s in hits[:3]))
    print(n, 'functions' + (', the first 40' if n > 40 else ''))


def stand():
    db, p, have = draft.database(), the_plan(), names.notes()
    row, total = [], collections.Counter()
    bad = re.compile(r'(func|vf|sf|data)_?[0-9A-F]{2,8}|[CSF]_[0-9A-F]{8}\w*|unk[0-9A-F]+')
    for i, us in enumerate(p['jobs']):
        c = collections.Counter()
        for u in us:
            if u in db.classes or 'C_' + u in names.classes():
                n = names.renamed(u)
                c['classes'] += 1
                c['named classes'] += not bad.match(n)
                fs = db.classes.get(n, {}).get('fields', ())
                c['fields'] += len(fs)
                c['named fields'] += sum(not bad.match(f[1]) for f in fs)
            for a in p['units'][u]:
                a = int(a, 16)
                if not made_by_itself(db, a):
                    c['functions'] += 1
                    c['named functions'] += bool(db.at.get(a)) and not bad.match(db.at[a]['name'])
                    c['with notes'] += a in have
        total.update(c)
        row.append((i, c))
    for i, c in [*row, ('all', total)]:
        print(i, ', '.join(f'{c["named " + x]} of {c[x]} {x}' for x in ('classes', 'fields', 'functions')) + f', {c["with notes"]} notes')
    ss = [n for n, d in db.classes.items() if n in db.made and n.startswith('S_')]
    print(len(ss), 'structs without a name')


def said_of(a, text, there):
    """A local line of somebody's, with what the machine code calls the variables."""
    pairs, bad, asked = [], [], re.findall(r'(\w+)=(\w+)', text)
    for old, new in asked:
        if not re.fullmatch(r'[a-z]\w*', new) or new in WORDS:
            bad.append(f'{new} is no name for a variable')
        elif new != old and new in there and there[new] != there.get(old) and new not in (x for x, _ in asked) or sum(1 for _, x in asked if x == new) > 1:
            bad.append(f'{new} is the name of another variable')
        elif old in there:
            pairs.append(f'{new}={there[old]}')
        else:
            bad.append(f'there is no variable {old}')
    return pairs, bad


WORDS = set('int float double char bool short long unsigned signed void this new delete default switch case if else for while do return goto break continue class struct union enum template '
            'typename const static virtual public private protected operator sizeof true false s8 u8 s16 u16 s32 u32 s64 u64 f32 f64 namespace using inline extern volatile friend'.split())


def subject(s, new):
    """What a line is about: a later line about the same thing takes its place."""
    kind, key, *rest = s.split(' ', 2)
    if kind in ('field', 'slot'):
        return kind, new.get(key, key), int((rest[0] if rest else '0').split(' ')[0], 16)
    return kind, key if kind in ('class', 'local', 'same') else new.get(key, key)          # many structs can be the same class


def merged(old, more):
    """A local line with what a later one adds."""
    was = dict(reversed(x.split('=')) for x in old.split(' ')[2:])
    was.update(reversed(x.split('=')) for x in more.split(' ')[2:])
    return ' '.join(old.split(' ')[:2] + [f'{n}={k}' for k, n in was.items()])


def take(path, name):
    """Checks somebody's lines one by one and adds the good ones to config/types/NAME.txt. What is wrong is said."""
    into, there = f'{names.PLACE}/{name}.txt', {}
    singles = [f'{ROOT}/build/shown/functions/{a}.json' for a in set(re.findall(r'^local\s+([0-9A-F]{8})\b', open(path, encoding='utf-8').read(), re.M))]
    for p in sorted(glob.glob(ROOT + '/build/shown/*.json') + [p for p in singles if os.path.exists(p)], key=os.path.getmtime):
        x = json.load(open(p))
        for a, x in x.items() if p not in singles else [(os.path.basename(p)[:8], x)]:
            there.setdefault(a, {}).update(x)
    more, bad = [], []
    for i, s in enumerate(open(path, encoding='utf-8'), 1):
        s = re.sub(r'\s+#.*', '', s.rstrip()) if not s.startswith('note ') else s.rstrip()
        s = re.sub(r'^(\w+)\s+(\S+)\s+', r'\1 \2 ', s)
        kind, _, rest = s.partition(' ')
        if not s or s.startswith('#'):
            continue
        if kind == 'local':
            a, _, rest = rest.partition(' ')
            if a not in there:
                bad.append(f'{i}: {a} was not shown')
                continue
            pairs, wrong = said_of(a, rest, there[a])
            bad += [f'{i}: local {a}: {x}' for x in wrong]
            if pairs:
                more.append(f'local {a} ' + ' '.join(pairs))
        elif kind not in ('class', 'field', 'func', 'slot', 'var', 'note', 'file', 'drop', 'enum', 'same', 'size', 'struct', 'template', 'plain', 'parent') or len(s.split(' ')) < 3 - s.startswith('plain '):
            bad.append(f'{i}: {s[:80]}: no such line')
        elif kind in ('field', 'slot') and not re.fullmatch(r'[0-9A-Fa-f]+', s.split(' ')[2]):
            bad.append(f'{i}: {s[:80]}: no offset')
        elif kind in ('func', 'var', 'template') and not re.fullmatch(r'[0-9A-Fa-f]{8}', s.split(' ')[1]):
            bad.append(f'{i}: {s[:80]}: no address')
        else:
            more.append(s)
    lock = ROOT + '/build/take.lock'                                        # one at a time
    while True:
        try:
            os.mkdir(lock)
            break
        except FileExistsError:
            if os.path.exists(lock) and time.time() - os.path.getmtime(lock) > 900:
                os.rmdir(lock)
            time.sleep(1)
    try:
        kept(more, bad, into, name)
    finally:
        os.rmdir(lock)


def kept(more, bad, into, name):
    text = open(into, encoding='utf-8').read() if os.path.exists(into) else ''
    new = {**names.classes(), **{('C_' + k if len(k) == 8 else k): v for k, v in (s.split(' ')[1:3] for s in more if s.startswith('class '))}}
    before = {subject(s, new): s for s in text.split('\n') if s}
    now = dict(before)
    for s in more:
        if s.startswith('drop '):
            if now.pop(subject(s[5:], new), None) is None:
                bad.append(f'{s}: there is no such line')
            continue
        k = subject(s, new)
        now[k] = merged(now[k], s) if s.startswith('local ') and k in now else s

    def write(lines):
        with open(into, 'w', encoding='utf-8', newline='\n') as f:
            f.write(''.join(s + '\n' for s in lines))
    order = ('class', 'parent', 'same', 'enum', 'struct', 'size', 'plain', 'file', 'note', 'field', 'slot', 'func', 'template', 'var', 'local')
    while True:                                                             # what doesn't fit goes out again
        keys = sorted(now, key=lambda k: order.index(k[0]))
        write(now[k] for k in keys)
        r = subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'names.py'), '--compile', ROOT + '/build/taken/all.hpp'], capture_output=True, text=True, encoding='utf-8',
                           env={**os.environ, 'LAST': name + '.txt', 'PYTHONIOENCODING': 'utf-8'})
        wrong = {int(m[1]): m[2] for m in re.finditer(rf'^{re.escape(name)}\.txt:(\d+): (.*)', r.stdout, re.M)}
        if r.returncode and not wrong and not re.search(r'^\w+\.txt:\d+: ', r.stdout, re.M):               # somebody else's line may be wrong just now
            write([text.rstrip('\n')] if text else [])
            return print('nothing was kept:', (r.stderr or r.stdout)[-1500:])
        if not wrong and (said := re.findall(r'^COMPILE error: (.*)', r.stdout, re.M)):          # one of the new ones declares something twice, or as something else
            called = set(re.findall(r'\w{4,}', ' '.join(re.findall(r'^COMPILE .*\| (.*)', r.stdout, re.M)))) - WORDS
            guilty = [k for k in now if (k not in before or before[k] != now[k]) and k[0] in ('func', 'slot', 'field', 'template', 'parent', 'struct', 'size', 'same')]
            most = max((sum(x in called for x in re.findall(r'\w{4,}', now[k])) for k in guilty), default=0)
            guilty = [k for k in guilty if sum(x in called for x in re.findall(r'\w{4,}', now[k])) == most and most]
            if not guilty:
                bad.append(f'the headers do not compile, but not because of these lines: {said[0]}')
                break
            for k in guilty:
                bad.append(f'{now[k]}: with it the headers do not compile: {said[0]}')
                if k in before:
                    now[k] = before[k]
                else:
                    del now[k]
            continue
        if not wrong:
            break
        bad += wrong.values()
        for i in wrong:
            k = keys[i - 1]
            if k in before and before[k] != now[k]:
                now[k] = before[k]
            else:
                del now[k]
    print(f'config/types/{name}.txt has {len(now)} lines, {len(now) - len(before)} more than before', *(['wrong:'] + bad if bad else []), sep='\n')


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    say = sys.argv[1:]
    job = int(say.pop(say.index('--job') + 1)) if '--job' in say else None
    say = [x for x in say if x != '--job']
    if say[:1] == ['plan']:
        plan()
    elif say[:1] == ['list']:
        p = the_plan()
        for i, us in enumerate(p['jobs']):
            if len(say) < 2 or any(say[1] in u for u in us):
                print(i, sum(p['size'][u] for u in us), len(us), ' '.join(us[:8]), '...' if len(us) > 8 else '')
    elif say[:1] == ['show']:
        p = the_plan()
        old = {names.renamed(u): u for u in p['units']}
        if job is None and all(re.fullmatch(r'[0-9A-Fa-f]{8}', x) for x in say[1:]):
            functions([int(x, 16) for x in say[1:]])
        elif job is not None:
            show(p['jobs'][job], f'job{job}')
        else:                                                               # units, and functions by their address
            at = [x for x in say[1:] if x not in old and x not in p['units'] and re.fullmatch(r'[0-9A-Fa-f]{8}', x)]
            if wrong := [u for u in say[1:] if u not in old and u not in p['units'] and u not in at]:
                print('there is no unit', *wrong)
            if us := [old.get(u, u) for u in say[1:] if u not in wrong and u not in at]:
                if len(us) > 1:
                    print('all in the folder of', us[0])
                show(us, re.sub(r'\W', '_', us[0]))
            if at:
                functions([int(x, 16) for x in at])
    elif say[:1] == ['find']:
        find(say[1:])
    elif say[:1] == ['stand']:
        stand()
    elif say[:1] == ['take']:
        take(say[1], say[2] if len(say) > 2 else os.path.basename(say[1]).split('.')[0])
    else:
        print(__doc__)
