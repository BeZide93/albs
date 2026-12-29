"""What people found out about the classes, functions and variables that no header has yet: config/types/*.txt, one file for
each area. Every line renames something everywhere at once; the drafts (tools/draft.py) and the checker know the names.

  class 006E34E8 EventPlayer                                       a class with a table of virtual functions, by the table
  class S_0014B1B0 HintMgr                                         a struct, by the name it was given before
  field EventPlayer 14 bool mActive                                what lies at an offset (hexadecimal)
  parent C_006E71B4 BossEvent                                      a class's parent, when the tools didn't find it
  size LayoutAnim C                                                how many bytes one has (hexadecimal), if the made-up struct has more
  func 00352210 void EventPlayer::update(bool active, f32 frame)   a function; a free one if there is no such class
  func 0015F0C4 static Player* Player::get()                       one without an object
  slot EventPlayer 0C bool onEnd(s32 kind)                         a virtual function, by its place in the table; for all children too
  template 0010BB50 void StateMachine<T>::change(s32 state)        a function of a header's template: T is what its object says
  var 0070FB60 PlayerMgr* sPlayerMgr
  local 001E64E4 count=21,0.5.r0 position=b28                      a local variable, by what the machine code calls it: tools/unit.py writes these
  enum Actor/Enemy/AttackKind u8 { cAttackKind_Sword = 1, cAttackKind_Bomb = 2 }     named numbers, in a header of their own
  same S_004F7CE4 EnemyBase                                        a made-up struct that is really a class with a name
  note 001E64E4 Turns the wheel until it stops.                    what a function or a class does, for the comment above it
  file C_006E34E8 Actor/EventPlayer                                where a unit of tools/unit.py goes: include/Actor/EventPlayer.hpp and src/Actor/EventPlayer.cpp

Types: s8 to u64, f32, f64, bool, char, void, classes (by the old name or the new one), *, & and [N].

  names.py              reads all lines and says what is wrong with them
"""
import functools
import glob
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from game import ROOT  # noqa: E402

PLACE = os.environ.get('TYPES') or ROOT + '/config/types'
INTS = {n: ('int', int(n[1:]) // 8, n[0] == 's', n) for n in ('s8', 'u8', 's16', 'u16', 's32', 'u32', 's64', 'u64')}
INTS.update({'bool': ('int', 1, False, 'bool'), 'char': ('int', 1, False, 'char'), 'f32': ('float', 4), 'f64': ('float', 8), 'void': ('void',),
             'F2': ('other', 'F2', 8), 'F3': ('other', 'F3', 12), 'F4': ('other', 'F4', 16), 'char16': ('int', 2, False, 'char16'), 'int': ('int', 4, True, 's32'), 'float': ('float', 4)})


class Bad(Exception):
    pass


def files():
    def order(p):
        n = os.path.basename(p)
        m = re.match(r'job(\d+)', n)
        return n == os.environ.get('LAST'), n[:3] == 'fix', int(m[1]) + 1 if m else 0, n      # the first rounds first: later ones know more
    return sorted(glob.glob(PLACE + '/*.txt'), key=order)     # a new one goes last: what doesn't fit is said of it


@functools.lru_cache(None)
def lines():
    """[(file, line number, kind, key, rest)]"""
    out = []
    for p in files():
        for i, s in enumerate(open(p, encoding='utf-8'), 1):
            s = re.sub(r'\s#.*', '', s.rstrip()) if not s.startswith(('#', 'note ')) else '' if s[0] == '#' else s.rstrip()
            if s:
                k, _, rest = s.partition(' ')
                key, _, rest = rest.strip().partition(' ')
                out.append((os.path.basename(p), i, k, key, rest.strip()))
    return out


@functools.lru_cache(None)
def classes():
    """{old name: new name}"""
    from classes import demangled
    from game import the_game
    out = {f'C_{a + 8:08X}': demangled(n) for a, n in the_game().symbols if n.startswith('_ZTV')}        # those that have a header by now
    out.update((('C_' + key if re.fullmatch(r'[0-9A-F]{8}', key) else key), rest) for _, _, k, key, rest in lines() if k == 'class')
    out.update((a, out.get('C_' + b if re.fullmatch(r'[0-9A-F]{8}', b) else b, b)) for a, b in same().items())
    return out


@functools.lru_cache(None)
def same():
    """{made-up struct: what it really is}"""
    return {key: rest for _, _, k, key, rest in lines() if k == 'same' and re.fullmatch(r'S_\w+', key)}


def renamed(text):
    """Text with the new names of classes."""
    new = classes()
    return re.sub(r'\b[CS]_\w+', lambda m: new.get(m[0], m[0]), text) if new else text


@functools.lru_cache(None)
def locals_():
    """{address: {key: name}}"""
    out = {}
    for _, _, k, key, rest in lines():
        if k == 'local':
            out.setdefault(int(key, 16), {}).update((v, n) for n, _, v in (x.partition('=') for x in re.findall(r'\w+=\S(?:[^=]*\S)?(?=\s+\w+=|$)', rest)))
    return out


@functools.lru_cache(None)
def destructors():
    """Addresses (as text) of the functions that somebody named as destructors."""
    out = set()
    for p in glob.glob(PLACE + '/*.txt'):
        out.update(re.findall(r'^func (\w{8}) (?:virtual |void )*(?:\w+::)*(\w+)::~\2\(', open(p, encoding='utf-8').read(), re.M))
    return {a for a, _ in out}


def parents():
    """{class table: its parent's}: what the tables themselves don't show, because the parent's constructor stands inside the class's own."""
    by = {rest: key.removeprefix('C_') for _, _, k, key, rest in lines() if k == 'class'}
    of = lambda n: by.get(n, n).removeprefix('C_')
    return {of(key): of(rest) for _, _, k, key, rest in lines() if k == 'parent'}


@functools.lru_cache(None)
def notes():
    """{function's address or class: what it does}"""
    return {int(key, 16) if re.fullmatch(r'[0-9A-Fa-f]{8}', key) else renamed(key): rest for _, _, k, key, rest in lines() if k == 'note'}


def key(w):
    """A value of the machine code, as a local line has it: where it is made, or a place on the stack."""
    if w[0] == 'buf':
        return f'b{-w[1]:x}'
    if len(w[1]) == 4:                                                      # what two values are swapped over
        _, i, r, n = w[1]
        return f'temp{i}.{n}.{r[0]}{r[1]}'
    p, i, r = w[1]
    p = p if not isinstance(p, tuple) else f'{p[0]:x},{p[1]}' if isinstance(p[0], int) else ','.join(map(str, p))
    return f'{p}.{i}.{r[0]}{r[1]}'


@functools.lru_cache(None)
def hosts():
    """{table of a nerve: the class it works for}: tools/nerves.py finds them."""
    import json
    p = ROOT + '/build/hosts.json'
    return {t: renamed(n) for t, n in json.load(open(p)).items()} if os.path.exists(p) else {}


def places():
    """{unit: Area/Name}"""
    return {renamed(key): rest for _, _, k, key, rest in lines() if k == 'file'}


def variables():
    """[(address, name)]"""
    return [(int(key, 16), re.sub(r'\[.*', '', rest).split()[-1].lstrip('*&')) for _, _, k, key, rest in lines() if k == 'var' and rest]


def a_type(s, known):
    """(type, what comes after it) for the beginning of a declaration."""
    s = re.sub(r'\b(const|struct|class|enum|volatile)\b', '', s).strip()
    m = re.match(r'((?:::)?\w+(?:::\w+)*(?:\s*<[^<>]*>)?(?:::\w+)?)\s*', s)
    if not m:
        raise Bad(f'no type in "{s}"')
    n = renamed(m[1])
    t = INTS.get(n) or (('other', 'va_list', 4) if n == 'va_list' else known(n))
    if not t:
        raise Bad(f'{n} is not known')
    s = s[m.end():]
    while s[:1] in ('*', '&'):
        t = ('ptr' if s[0] == '*' else 'ref', t)
        s = s[1:].lstrip()
    return t, s


def variable(s, known):
    """(type, name) of a declaration."""
    t, rest = a_type(s, known)
    m = re.fullmatch(r'(\w*)((?:\s*\[\w+\])*)', rest.strip())
    if not m:
        raise Bad(f'"{rest}" is no name')
    for n in reversed(re.findall(r'\[(\w+)\]', m[2])):
        t = ('array', t, int(n, 0))
    return t, m[1]


def function(s, known):
    """{'static', 'ret', 'name', 'ps'} of a declaration; constructors and destructors have no type."""
    m = re.fullmatch(r'(static\s+|virtual\s+)?(.*?)((?:\w+(?:<[^<>]*>)?::)*~?\w+)\s*\((.*)\)\s*(?:const)?;?', s.strip())
    if not m:
        raise Bad(f'"{s}" is no function')
    ps, fixed, many = [], [], m[4].rstrip().endswith('...')
    for i, p in enumerate(x for x in re.split(r',(?![^<]*>)', m[4]) if x.strip() not in ('', '...') and x.strip() != 'void'):
        t, n = variable(p.strip(), known)
        ps.append((n or f'a{i + 1}', t))
        fixed.append(t[0] == 'ref' and p.strip().startswith('const '))
    ret = None
    if m[2].strip():
        ret, rest = a_type(m[2], known)
        if rest.strip():
            raise Bad(f'"{rest}" after the type')
    return {'static': (m[1] or '').strip() == 'static', 'ret': ret, 'name': renamed(m[3]), 'ps': ps, 'fixed': fixed, 'variadic': many}


def apply(db):
    """Puts everything into the declarations of tools/decl.py; what doesn't fit is said in db.errors."""
    def known(n):
        if n in db.classes or '<' in n and db.instance(n):
            return ('class', n)
        if n in db.enums:
            return ('enum', n, db.kinds[n][1][1] if n in db.kinds else 4)
        return None
    taken, said, places_taken, vars_taken = {}, {}, {}, {}

    def once(what, name):
        """Two people may not call one thing by two names."""
        old, by = said.setdefault(what, (name, file))
        if old != name:
            raise Bad(f'{by} calls it {old}')
    for file, i, k, key, rest in lines():                                   # first, for the others may use them
        try:
            if k == 'enum':
                enumeration(db, key, rest)
            elif k == 'size':
                shorter(db, renamed(key), int(rest, 16))
        except (Bad, ValueError) as e:
            db.errors.append(f'{file}:{i}: {k} {key} {rest}: {e}')
    for file, i, k, key, rest in lines():                                   # structs that no function takes, so that the tools don't know them
        if k == 'struct':
            m, up = re.fullmatch(r'([0-9A-Fa-f]+)(?:\s+(\S+))?', rest), None
            if m and m[2]:
                up = renamed(m[2])
            if not m or not re.fullmatch(r'([a-z]\w*::)*[A-Z]\w*', key) or key in db.classes or up and up not in db.classes or up and db.classes[up]['size'] > int(m[1], 16):
                db.errors.append(f'{file}:{i}: {k} {key} {rest}: should be a new name, its size and, if it has one, its parent')
                continue
            db.classes[key] = {'size': int(m[1], 16), 'bases': [[up, db.classes[up]['size']]] if up else [], 'fields': [], 'methods': [], 'file': '', 'table': None}
            db._slots[key] = list(db.slots(up)) if up else []
            db.made.add(key)
            if up:
                inside_of(db).setdefault(up, set()).add(key)
    called = {(renamed(key), int(rest.partition(' ')[0], 16)) for _, _, k, key, rest in lines() if k == 'field' and re.match(r'[0-9A-Fa-f]+ ', rest) and not re.search(r'\bunk[0-9A-F]+(\[\w*\])*$', rest)}
    later = []
    better = {key for _, _, k, key, rest in lines() if k == 'func' and not re.search(r'\bfunc_[0-9A-F]{8}\(', rest)}      # somebody has a name for it
    for file, i, k, key, rest in lines():
        try:
            if k == 'func' and key in better and re.search(r'\bfunc_[0-9A-F]{8}\(', rest):
                continue
            if k == 'class':
                if not re.fullmatch(r'([a-z]\w*::)*[A-Z]\w*', rest):
                    raise Bad(f'"{rest}" is no name for a class')
                if rest in db.in_headers:
                    raise Bad(f'{rest} is there already' + (f': same {key} {rest}' if key[:2] == 'S_' else f', in include/{db.in_headers[rest]}'))
                if taken.setdefault(rest, key) != key or len([n for n in (rest,) if n in db.classes and n not in db.made]):
                    raise Bad(f'{rest} is taken')
                once(('class', key), rest)
                if rest not in db.classes:
                    raise Bad('there is no such class')
            elif k == 'field':
                off, _, what = rest.partition(' ')
                t, n = variable(what, known)
                at = renamed(key), int(off, 16)
                if re.fullmatch(r'unk[0-9A-F]+', n):                        # only a type: it doesn't stand in the way of a name
                    if at in called:
                        continue
                else:
                    once(('field', *at), n)
                field(db, renamed(key), int(off, 16), t, n)
            elif k == 'func':
                new = function(rest, known)
                once(('func', int(key, 16)), new['name'])
                named(db, int(key, 16), new)
            elif k == 'template':
                template(db, int(key, 16), rest, known)
            elif k == 'slot':
                off, _, what = rest.partition(' ')
                slot(db, renamed(key), int(off, 16) // 4, function(what, known))
            elif k == 'var':
                t, n = variable(rest, known)
                once(('var', int(key, 16)), n)
                if (a := vars_taken.setdefault(n, key)) != key:
                    raise Bad(f'{n} is the variable at {a}')
                db.vars[int(key, 16)] = n, t, db.size(t)
                db.made_vars.add(int(key, 16))
            elif k == 'file':
                if not re.fullmatch(r'([A-Z]\w*/)+[A-Z]\w*', rest):
                    raise Bad(f'"{rest}" is no place: Area/Name')
                once(('file', renamed(key)), rest)
                if places_taken.setdefault(rest.lower(), renamed(key)) != renamed(key):
                    raise Bad(f'{rest} is taken by {places_taken[rest.lower()]}')
            elif k == 'same':
                if not re.fullmatch(r'S_\w+', key):
                    raise Bad('only a made-up struct can turn out to be something else')
                if not known(renamed(rest)) or renamed(rest) in db.enums:
                    raise Bad(f'there is no class {rest}')
                fitted(db, renamed(rest))
            elif k == 'passes':                                             # hands on to its parent what it gets
                c, f = renamed(key), db.at.get(int(rest, 16))
                if c not in db.classes or not db.classes[c]['bases'] or not f or f['kind'] != 'ctor' or f['cls'] not in db.bases(c):
                    raise Bad('should be a class and the constructor of one of its parents')
                db.__dict__.setdefault('passes', {}).setdefault(c, []).append(f)
            elif k == 'inside':                                             # a short function that stands in the header
                c = renamed(key)
                if c not in db.made or not re.search(r'\w\(.*\).*\{.*\}$', rest):
                    raise Bad('should be a class without a header of its own and a whole function')
                db.__dict__.setdefault('insides', {}).setdefault(c, []).append(rest)
            elif k == 'plain':
                c = renamed(key)
                fs = [f for f in db.of_class.get(c, ()) if f['kind'] == 'ctor']
                if c not in db.made or not fs or any(not f['ps'] for f in fs):
                    raise Bad('should be a class whose constructors all take arguments')
                db.__dict__.setdefault('plain', set()).add(c)
            elif k == 'parent':
                a, b = (renamed('C_' + x if re.fullmatch(r'[0-9A-F]{8}', x) else x) for x in (key, rest))
                if a not in db.classes or b not in db.classes or a == b or not db.derives(a, b):
                    raise Bad(f'{a} can not be a {b}')
            elif k == 'under':                                              # a parent without a table in the game: an interface
                later.append((file, i, key, rest))
            elif k not in ('local', 'note', 'enum', 'size', 'struct', 'inside'):
                raise Bad(f'"{k}" is not known')
        except (Bad, ValueError, KeyError) as e:
            db.errors.append(f'{file}:{i}: {k} {key} {rest}: {e}')
    kids = {}
    for file, i, key, rest in later:
        try:
            under(db, renamed(key), renamed(rest))
            kids.setdefault(renamed(rest), []).append(renamed(key))
        except (Bad, KeyError) as e:
            db.errors.append(f'{file}:{i}: under {key} {rest}: {e}')
    for face, cs in kids.items():
        faces_own(db, face, cs)
    for f in db.at.values():                                                # what overrides a parent's function has its types
        if not f['virtual'] or f['kind'] or f['cls'] not in db.made:
            continue
        for b in db.bases(f['cls'])[::-1]:
            g = next((g for g in db.of_class.get(b, ()) if g['name'] == f['name'] and g['virtual'] and not g['kind'] and len(g['ps']) == len(f['ps'])), None)
            if g:
                f['ret'], f['ps'] = g['ret'], [(n, t) for (n, _), (_, t) in zip(f['ps'], g['ps'])]
                break
    tightened(db)


def tightened(db):
    """Structs whose end the hints only took from something inside them that is shorter than they thought: they end where it does."""
    import json

    import infer
    if not os.path.exists(infer.OUT):
        return
    with open(infer.OUT, encoding='utf-8') as f:
        hints = json.load(f)['structs']
    told = {renamed(key) for _, _, k, key, _ in lines() if k in ('size', 'struct')}
    ends = {}                                                               # {class: [(what is inside, its length in the hints, where that ends)]}
    for s, v in hints.items():
        c = renamed(s)
        if c in db.made and c not in told and not db.classes[c].get('table'):
            ends.setdefault(c, []).extend((renamed(t[1]), z, o + z) for o, t, z in v['fields'] if t[0] == 'class' and o + z >= v['size'])
    db.tightened = {}
    for _ in range(12):
        more = 0
        for c, xs in ends.items():
            d = db.classes[c]
            if not d['fields'] or not any(end >= d['size'] and x in db.classes and db.classes[x]['size'] < z for x, z, end in xs):
                continue
            o, _, t, z = max(d['fields'], key=lambda f: f[0])
            end = o + (min(z, db.classes[t[1]]['size']) if t[0] == 'class' and t[1] in db.classes else z)
            end = max(end + 3 & ~3 if d['size'] % 4 == 0 else end, sum(s for _, s in d['bases']))
            if end < d['size']:
                db.tightened.setdefault(c, d['size'])
                shorter(db, c, end)
                more += 1
        if not more:
            break


def enumeration(db, key, rest):
    m = re.fullmatch(r'(?:([su](?:8|16|32))\s*)?\{(.*?),?\s*\}', rest.strip())
    if not m or not re.fullmatch(r'([A-Z]\w*/)+[A-Z]\w*', key):
        raise Bad('should be: enum Area/Name u8 { cName_First = 0, cName_Second = 1 }')
    n, values = key.split('/')[-1], {}
    if n in db.enums or n in db.classes:
        raise Bad(f'{n} is taken')
    for x in m[2].split(','):
        q = re.fullmatch(r'(c[A-Z]\w*)\s*=\s*(-?(?:0x[0-9A-Fa-f]+|\d+))', x.strip())
        if not q:
            raise Bad(f'"{x.strip()}" should be cName_What = number')
        if str(int(q[2], 0)) in values or any(q[1] in v[3].values() for v in db.kinds.values()) or q[1] in values.values():
            raise Bad(f'{q[1]}: a name or a number twice')
        values[str(int(q[2], 0))] = q[1]
    db.kinds[n] = key, INTS[m[1] or 's32'], n, values
    db.enums[n] = values


def parents_all(db, c):
    while db.classes[c]['bases'] and db.classes[c]['bases'][0][0] in db.classes:
        c = db.classes[c]['bases'][0][0]
        yield c


def field(db, c, off, t, name):
    if c not in db.classes:
        raise Bad(f'there is no class {c}')
    if c not in db.made:
        raise Bad(f'{c} has a header: change it there')
    d, size = db.classes[c], db.size(t)
    start = sum(s for _, s in d['bases'])
    if off < start:
        if any(f[0] == off and f[1] == name for b in parents_all(db, c) for f in db.classes[b]['fields']):
            return                                                          # said of both
        up = next((b for b in parents_all(db, c) if b in db.made and sum(s for _, s in db.classes[b]['bases']) <= off), None)
        if up and d.get('table') in parents() and (up, off) not in db.__dict__.get('said_fields', ()):
            return field(db, up, off, t, name)                              # it was said before the parent was known
        raise Bad(f'{off:X} belongs to a parent, which has {start:#x} bytes')
    if not size:
        raise Bad('has no size')
    if any(f[1] == name and f[0] != off for f in d['fields']):
        raise Bad(f'{name} is taken')
    said = db.__dict__.setdefault('said_fields', set())
    for f in d['fields']:
        if f[0] < off + size and off < f[0] + f[3] and f[0] != off and (c, f[0]) in said:
            raise Bad(f'overlaps {f[1]} at {f[0]:X}, which has {f[3]:#x} bytes' + (f' (if {f[2][1]} is really shorter, say so: size {f[2][1]} {off - f[0]:X})' if f[2][0] == 'class' and f[2][1] in db.made and off > f[0] else ''))
    if off + size > d['size']:
        longer(db, c, off + size)
    said.add((c, off))
    d['fields'] = sorted([f for f in d['fields'] if f[0] + f[3] <= off or f[0] >= off + size] + [(off, name, t, size)], key=lambda f: f[0])
    if t[0] == 'class':
        if t[1] == c or holds(db, t[1], c):
            raise Bad(f'{t[1]} has a {c} inside itself')
        inside_of(db).setdefault(t[1], set()).add(c)


def fitted(db, c):
    """Where a struct lay that turned out to be this class: does it fit there?"""
    size = db.classes[c]['size']
    for m in sorted(inside_of(db).get(c, ())):
        d = db.classes[m]
        for i, f in enumerate(d['fields']):
            if f[2] == ('class', c) and f[3] != size:
                end = next((g[0] for g in d['fields'][i + 1:] if not re.fullmatch(r'unk[0-9A-F]+', g[1])), None)
                if end is not None and f[0] + size > end:
                    raise Bad(f'{c} has {size:#x} bytes, but {m} has room for {end - f[0]:#x} at {f[0]:X}')
                if f[0] + size > d['size']:
                    longer(db, m, f[0] + size)
                d['fields'] = [(*g[:3], size) if g[0] == f[0] else g for g in d['fields'] if g[0] <= f[0] or g[0] >= f[0] + size]
                return fitted(db, c)


def shorter(db, c, size):
    """Somebody knows better where a class ends than the hints did."""
    if c not in db.made:
        raise Bad(f'there is no class {c}' if c not in db.classes else f'{c} has a header: change it there')
    d, old = db.classes[c], db.classes[c]['size']
    if size >= old:
        return size > old and longer(db, c, size)
    if size < sum(s for _, s in d['bases']):
        raise Bad(f'its parents have more')
    d['fields'], d['size'] = [f for f in d['fields'] if f[0] + f[3] <= size], size
    for m in inside_of(db).get(c, ()):
        if any(b == c for b, _ in db.classes[m]['bases']):
            db.classes[m]['bases'] = [[b, size if b == c else s] for b, s in db.classes[m]['bases']]
        db.classes[m]['fields'] = [(*f[:3], size) if f[2] == ('class', c) else f for f in db.classes[m]['fields']]


def holds(db, a, b, n=0):
    """Whether an a has a b inside."""
    d = db.classes.get(a) or {'bases': (), 'fields': ()}
    return n < 20 and any(x == b or holds(db, x, b, n + 1) for x in [x for x, _ in d['bases']] + [f[2][1] for f in d['fields'] if f[2][0] == 'class'])


def inside_of(db):
    """{class: classes that have one inside, as a member or a parent}"""
    if 'inside_' not in db.__dict__:
        db.inside_ = {}
        for n in db.made:
            d = db.classes[n]
            for x in [f[2][1] for f in d['fields'] if f[2][0] == 'class'] + [b for b, _ in d['bases']]:
                db.inside_.setdefault(x, set()).add(n)
    return db.inside_


def longer(db, c, size, apply=True, within=()):
    """A class gets longer: so do those that have one inside, if there is room."""
    if c in within:
        raise Bad(f'{c} would contain itself')
    size = size + 3 & ~3 if db.classes[c]['size'] % 4 == 0 else size
    todo, said = [], db.__dict__.setdefault('said_fields', set())
    for m in sorted(inside_of(db).get(c, ())):
        d = db.classes[m]
        start = sum(s for _, s in d['bases'])
        for i, f in enumerate(d['fields']):
            if f[2] == ('class', c):
                end = next((g[0] for g in d['fields'][i + 1:] if (m, g[0]) in said or not re.fullmatch(r'unk[0-9A-F]+', g[1])), None)
                if end is not None and f[0] + size > end:
                    raise Bad(f'{c} would have {size:#x} bytes, but {m} has one at {f[0]:X} and something else at {end:X}')
                todo.append((m, f[0], f[0] + size))
        at = 0
        for i, (b, s) in enumerate(d['bases']):
            if b == c:
                first = next((g[0] for g in d['fields'] if g[0] >= start and (m, g[0]) in said), None)
                if i + 1 < len(d['bases']) or first is not None and at + size > first:
                    raise Bad(f'{c} would have {size:#x} bytes, but its child {m} has something of its own at {at + s if i + 1 < len(d["bases"]) else first:X}')
                todo.append((m, None, at + size))
            at += s
    for m, off, end in todo:
        if end > db.classes[m]['size']:
            longer(db, m, end, True, (*within, c))
    for m, off, end in todo:
        d = db.classes[m]
        if off is None:
            d['bases'][-1] = [c, size]
            d['fields'] = [f for f in d['fields'] if f[0] >= end]
        else:
            d['fields'] = [(*f[:3], size) if f[0] == off else f for f in d['fields'] if f[0] <= off or f[0] >= end]
    db.classes[c]['size'] = size


@functools.lru_cache(None)
def fewer():
    p = (os.environ.get('AUTO') or ROOT + '/build/auto') + '/fewer.json'
    return {int(a, 16): n for q in (p, ROOT + '/config/fewer.json') if os.path.exists(q) for a, n in json.load(open(q))}       # the second: found by hand


def enough(db, a, new, member):
    """Whether a function has all arguments that its code looks at."""
    import translate
    s = translate.program().get(a)
    if not s or new['variadic'] or os.path.exists(f'{ROOT}/config/bodies/{a:08X}.cpp'):
        return
    first = int(member) + (new['ret'] is not None and new['ret'][0] == 'class' and db.size(new['ret']) > 4)
    if (n := fewer().get(a)) is not None and all(t[0] == 'float' or t[0] != 'class' and db.size(t) != 8 for _, t in new['ps']):
        keep = max(n - first, 0)                                            # arguments that aren't any
        whole = [p for p in new['ps'] if p[1][0] != 'float']
        new['ps'] = [p for p in new['ps'] if p[1][0] == 'float' or whole.index(p) < keep]
    ints, floats = int(member) + (new['ret'] is not None and new['ret'][0] == 'class' and db.size(new['ret']) > 4), 0
    for _, t in new['ps']:
        if t[0] == 'float' and t[1] == 4:
            floats += 1
        else:
            ints += max((db.size(t) + 3) // 4, 1) if t[0] == 'class' else 2 if db.size(t) == 8 else 1
    if ints < (n := (s[0] & 15).bit_length()):
        raise Bad(f'the code looks at {n - int(member)} arguments that are no floats, and the line has {ints - int(member)}')
    if floats < (n := (s[0] >> 4).bit_length()):
        raise Bad(f'the code looks at {n} floats, and the line has {floats}')


def named(db, a, new):
    f = db.at.get(a)
    if not f:
        raise Bad('there is no such function')
    cls, _, name = new['name'].rpartition('::')
    if cls not in db.classes:
        cls, name = '', new['name']
    elif cls not in db.made and f['cls'] != cls:
        raise Bad(f'{cls} has a header: declare it there')
    last = re.sub(r'<.*', '', cls).split('::')[-1]
    kind = 'ctor' if name == last else 'dtor' if name == '~' + last else ''
    if f['cls'] != cls and db.at.get(db.same.get(a)) is f:                  # a copy of a function shares its entry with the first one, which stays where it is
        f = db.at[a] = dict(f, copy=a)
        db.same.pop(a)
        db.everything.append(f)
    if f['cls'] != cls:
        if f in db.of_class.get(f['cls'], ()):
            db.of_class[f['cls']].remove(f)
        if cls:
            db.of_class[cls].append(f)
    if new['ret'] is None and not kind:
        raise Bad('has no type')
    enough(db, a, new, bool(cls) and not new['static'])
    if cls and f.get('shift') and not kind and not new['static'] and a in db.second_at:                          # it names the place in its second parent's table
        b, i = db.second_at[a]
        if i < len(db.slots(b)) and re.match(r'[vs]f[0-9A-F]+(_[0-9A-F]+)?$', db.slots(b)[i][0]):
            try:
                slot(db, b, i, {**new, 'name': name})
            except Bad:
                pass
    if cls and f['cls'] == cls and f['virtual'] and not kind and not new['static'] and re.match(r'[vs]f[0-9A-F]+$', f['name']):       # the first one with its place in the table
        i = next((i for i, s in enumerate(db.slots(cls)) if s[0] == f['name'] and s[1] == cls), None)
        if i is not None and db.root(cls, i) == cls:
            slot(db, cls, i, {**new, 'name': name})
            f.pop('made', None)
            return
    f.pop('made', None)
    if not hasattr(db, 'taken_names'):
        db.taken_names = {}
    if (b := db.taken_names.setdefault((cls, name, tuple(t for _, t in new['ps'])), a)) != a:                 # the game has some functions twice
        if kind:                                                            # a constructor has no other name
            db.of_class[cls].remove(f)
            db.at[a], db.same[a] = db.at[b], db.same.get(b, b)
            return
        name += f'_{a:08X}'
    f.update(name=name, cls=cls, ps=new['ps'], fixed=new['fixed'], ret=new['ret'] or ('void',), static=new['static'] or not cls, kind=kind, variadic=new['variadic'])
    if f['static']:
        f.update(virtual=False, const=False)
    if not cls:
        f['made'] = f['said'] = True
    if '_listed' not in db.__dict__:
        db._listed = {id(g) for g in db.everything}
    if id(f) not in db._listed:
        db._listed.add(id(f))
        db.everything.append(f)


def template(db, a, text, known):
    """A function that a header's template has whole. With T: all functions with the same code."""
    from game import the_game
    game = the_game()
    if '<T>' not in text:
        new = function(text, lambda n: known(n) or (db.instance(n) and ('class', n) or None))
        cls = new['name'].rpartition('::')[0]
        if not db.instance(cls):
            raise Bad(f'{cls} is not known')
        return stands(db, a, new, cls)
    import infer
    params = infer.known()['param']
    want, n = code(game, a), 0
    for f in game.functions:
        if f.thumb or f.size != game.at[a].size or code(game, f.addr) != want:
            continue
        t = params.get(f'{f.addr:08X}', {}).get(0)
        m = re.fullmatch(r'\w+<(\w+)>', t[1][1]) if t and t[0] == 'ptr' and t[1][0] == 'class' else None
        if m:
            new = function(text.replace('<T>', f'<{m[1]}>'), known)
            cls = new['name'].rpartition('::')[0]
            if db.instance(cls):
                stands(db, f.addr, new, cls)
                n += 1


def code(game, a):
    """A function's machine code with the places that it calls instead of how far they are."""
    f = game.at[a]
    return [w if w >> 24 & 15 != 11 or w >> 28 == 15 else ('bl', (f.addr + 4 * i + 8 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000) * 4) & 0xFFFFFFFF) for i, w in enumerate(game.words(f))]


def stands(db, a, new, cls):
    f = db.at.get(a) or {'m': '', 'virtual': False, 'const': False, 'inline': True, 'variadic': False, 'file': '', 'cls': '', 'static': True}
    if f in db.of_class.get(f['cls'], ()):
        db.of_class[f['cls']].remove(f)
    name = new['name'].rpartition('::')[2]
    last = re.sub(r'<.*', '', cls).split('::')[-1]
    if cls.startswith('StateMachine<') and name in ('change', 'changeTo') and len(new['ps']) == 1:       # as the header has them
        new = {**new, 'ps': [(new['ps'][0][0], ('int', 4, True, 's32'))], 'ret': ('int', 1, False, 'bool') if name == 'changeTo' else ('void',)}
    f = {**f, 'name': name, 'cls': cls, 'ps': new['ps'], 'fixed': new['fixed'], 'ret': new['ret'] or ('void',), 'static': False, 'virtual': False, 'inline': True, 'template': True, 'variadic': new['variadic'],
         'kind': 'ctor' if name == last else 'dtor' if name == '~' + last else ''}
    f.pop('made', None)
    db.at[a] = f
    db.of_class[cls].append(f)
    db.everything.append(f)


def below(db, root):
    """A class and all that come from it."""
    if db.__dict__.get('_below', (0,))[0] != len(db.classes):
        out = {}
        for n in db.classes:
            for b in {n, *db.bases(n)}:
                out.setdefault(b, []).append(n)
        db._below = len(db.classes), out
    return db._below[1].get(root, [root])


def interface(db, c, i):
    """A class whose table isn't in the game, for only its children's are: as many functions as somebody names."""
    s = db._slots.setdefault(c, [])
    for k in range(len(s), i + 1):
        n = f'vf{4 * k:02X}'
        f = {'m': '', 'name': n, 'cls': c, 'ps': [], 'ret': ('int', 4, True, 's32'), 'static': False, 'virtual': True, 'kind': '', 'const': False, 'inline': False, 'variadic': False, 'file': ''}
        db.of_class.setdefault(c, []).append(f)
        db.everything.append(f)
        db.first[c, k] = f
        s.append((n, c, '', ()))
    d = db.classes[c]
    d['fields'] = [x for x in d['fields'] if x[0]]                          # the place of the table
    d['size'] = max(d['size'] or 0, 4)


def under(db, c, face):
    """A class gets a parent whose own table isn't in the game."""
    if c not in db.made or face not in db.made or db.classes[c]['bases'] or db.classes[face].get('table') or [f for f in db.classes[face]['fields'] if f[0]]:
        raise Bad('should be two made-up classes, the parent only an interface')
    mine, its = db.slots(c), db.slots(face)
    if not its or len(mine) < len(its):
        raise Bad(f'{len(mine)} functions for {len(its)}')
    bad = []
    for i, (n, _, kind, ps) in enumerate(its):
        old, owner, k, qs = mine[i]
        if k or kind:
            continue
        f = db.first.get((c, i)) or next((f for f in db.of_class[c] if f['name'] == old and f['virtual']), None)
        if re.match(r'[vs]f[0-9A-F]+$', n) and old != n and f:
            bad.append(f'{4 * i:02X} is {old}')
            continue
        if f and len(f['ps']) != len(ps):
            bad.append(f'{4 * i:02X} {old} takes {len(f["ps"])}, {n} {len(ps)}')
            continue
        if f:
            if old != n and any(g['name'] == n and g is not f for g in db.of_class[c]):
                bad.append(f'{n} is taken')
                continue
            f['name'] = n
        mine[i] = (n, c, '', tuple(ps))
    if bad:
        raise Bad('; '.join(bad))
    db.classes[c]['bases'] = [[face, 4]]
    inside_of(db).setdefault(face, set()).add(c)


def faces_own(db, face, kids):
    """What all children have at the same address is the interface's own function."""
    from game import the_game
    word = lambda c, i: int.from_bytes(the_game().bytes(int(str(db.classes[c]['table']).split('_')[-1], 16) + 4 * i, 4), 'little') & ~1
    if len(kids) < 2 or not all(db.classes[c].get('table') for c in kids):
        return
    for i in range(len(db.slots(face)), min(len(db.slots(c)) for c in kids)):
        a = word(kids[0], i)
        f = db.at.get(a)
        if not f or not f['virtual'] or any(word(c, i) != a for c in kids) or i != len(db.slots(face)):
            break
        for c in kids:
            for g in [g for g in db.of_class[c] if g['name'] == db.slots(c)[i][0] and g is not f]:
                db.of_class[c].remove(g)
                db.everything.remove(g)
            db.first.pop((c, i), None)
        if f in db.of_class[f['cls']]:
            db.of_class[f['cls']].remove(f)
        f['cls'] = face
        db.of_class.setdefault(face, []).append(f)
        db.first[face, i] = f
        for c in (face, *kids):
            s = db._slots.setdefault(c, [])
            s[i:i + 1] = [(f['name'], face, '', tuple(t for _, t in f['ps']))]


def slot(db, c, i, new):
    if c not in db.classes:
        raise Bad(f'there is no class {c}')
    if i >= len(db.slots(c)) and c in db.made and not db.classes[c].get('table') and not any(b == c for d in db.classes.values() for b, _ in d['bases']):
        interface(db, c, i)
    if i >= len(db.slots(c)):
        raise Bad(f'the table of {c} has {len(db.slots(c))} functions')
    root = db.root(c, i)
    if (root, i) in db.mates:
        root, i = db.mates[root, i]
    if root not in db.made:
        raise Bad(f'{root} has a header: change it there')
    old, _, kind, took = db.slots(root)[i]
    if kind:
        raise Bad('is the destructor')
    if old == new['name'] or not re.match(r'[vs]f[0-9A-F]+', old):
        if old != new['name']:
            raise Bad(f'has a name already: {old}')
    if '_address' not in db.__dict__:
        db._address = {id(f): a for a, f in db.at.items()}
    def this_one(n, f):
        """Overloads have one name: which of them the place in the table is."""
        s = db.slots(n)
        return sum(x[0] == old for x in s) < 2 or i < len(s) and s[i][3] == tuple(t for _, t in f['ps'])
    def another(n):
        """Whether the class has that name from another parent."""
        j = next((j for j, s in enumerate(db.slots(n)) if s[0] == old), None)
        return j is not None and (r := db.root(n, j)) != root and db.mates.get((r, j)) != (root, i) and (n, old) not in db.shared and (r, old) not in db.shared
    mine = [f for n in below(db, root) if not another(n) for f in db.of_class.get(n, ()) if f['name'] == old and f['virtual'] and this_one(n, f)]
    more = [*db.linked.get((root, i), ()), *(db.first[k] for k, x in db.mates.items() if x == (root, i) and k in db.first),
            *(db.at[a] for a, x in db.second_at.items() if x == (root, i) and db.at.get(a, {}).get('shift') and db.at[a]['name'] == old)]
    for f in more:
        if f['name'].startswith(old) and not any(f is g for g in mine):
            mine.append(f)
    few, all_ = [], 0
    for f in mine:
        if db.at.get(db._address.get(id(f))) is f and not f.get('shift'):
            all_ += 1
            try:
                enough(db, db._address[id(f)], new, True)
            except Bad as e:
                few.append(f'{db._address[id(f)]:08X}: {e}')
    if len(few) * 2 > all_:                                                 # one or two may just pass on what lies in the registers
        raise Bad(few[0])
    for f in mine:
        if any(g['name'] == new['name'] and g['virtual'] and [t for _, t in g['ps']] == [t for _, t in new['ps']] and not any(g is x for x in mine) for g in db.of_class.get(f['cls'], ())):
            raise Bad(f'{f["cls"]} has another {new["name"]} already')
    for f in mine:
        f.update(name=new['name'], ps=new['ps'], fixed=new['fixed'], ret=new['ret'])
    for (n, j), x in db.mates.items():
        if x == (root, i) and j < len(db._slots.get(n, ())) and (db._slots[n][j][0] == old or db._slots[n][j][0].startswith(old + '_')):
            db._slots[n][j] = (new['name'], *db._slots[n][j][1:3], tuple(t for _, t in new['ps']))
    for n in below(db, root):
        s = db._slots.get(n, ())
        if len(s) > i and s[i][0] == old:
            s[i] = (new['name'], s[i][1], s[i][2], tuple(t for _, t in new['ps']))
        for j, x in enumerate(s):                                           # a second parent's, which has a place of its own here
            if (j != i and x[0] == old or x[0].startswith(old + '_') and any(db.mates.get((b, j)) == (root, i) for b in [n, *db.bases(n)])) and (old != new['name'] or x[3] == took and len(db.slots(root)) <= j) and db.derives(x[1], root):
                s[j] = (new['name'], x[1], x[2], tuple(t for _, t in new['ps']))


if __name__ == '__main__':
    import decl
    e = decl.database().errors
    print('\n'.join(e) or f'{len(lines())} lines, nothing wrong')
    if '--compile' in sys.argv:                                   # and do the headers that come from them compile?
        import check
        import subprocess
        p = sys.argv[sys.argv.index('--compile') + 1]
        os.makedirs(os.path.dirname(p), exist_ok=True)
        decl.everything(decl.database(), p)
        with open(p[:-4] + '.cpp', 'w') as f:
            f.write(f'#include "{os.path.basename(p)}"\n')
        r = subprocess.run([check.CLANG, *check.FLAGS, *check.INCLUDE, '-w', '-fsyntax-only', '-fno-caret-diagnostics', p[:-4] + '.cpp'], capture_output=True, text=True, encoding='utf-8', errors='replace')
        if r.returncode:
            text = open(p, encoding='utf-8').read().split('\n')
            for m in list(re.finditer(r'[^:\n]*\.[hc]pp:(\d+):\d+: (error|note): ([^\n]*)', r.stderr))[:8]:
                print(f'COMPILE {m[2]}: {m[3]} | {text[int(m[1]) - 1].strip() if int(m[1]) <= len(text) else ""}')
            sys.exit(2)
    sys.exit(bool(e))
