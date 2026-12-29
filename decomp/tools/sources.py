"""Writes the sources: a header and a .cpp for every unit (tools/unit.py) out of the drafts (tools/draft.py) with the names that people
gave (config/types/*.txt), and compiles them all.

  sources.py [--only TEXT] [--into FOLDER]     --only: compile and report only units whose place contains the text

A unit goes where a  file  line puts it, or into Unsorted/. A struct goes with the class or the function that it was first seen with.
"""
import glob
import collections
import functools
import concurrent.futures as cf
import json
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import decl  # noqa: E402
import draft  # noqa: E402
import names  # noqa: E402
import repair  # noqa: E402
import unit  # noqa: E402
from game import CONFIG, ROOT, the_game  # noqa: E402

VARS = ROOT + '/build/vars.json'
NUMBERS = ROOT + '/build/numbers.json'                                      # variables that the plainest form of a function uses as numbers, though others only take their address
KNOWN = ROOT + '/build/includes.json'                                       # what each unit needed the last time
KINDS = (('Npc', 'Actor/Npc'), ('Obj', 'Actor/Object'), ('Moj', 'Actor/Map'), ('Mass', 'Actor/Map'), ('Map', 'Actor/Map'), ('Area', 'Actor/Area'), ('Tag', 'Actor/Area'))


def drafts(job):
    """[(address, lines, functions it names, variables)]"""
    db, out = draft.database(), []
    for a, policy, style in job:
        for s in dict.fromkeys((style, 'flat', 'plain')):
            try:
                ls, fs, vs = draft.draft(a, db, policy, s)
                out.append((a, '\n'.join(ls).split('\n'), fs, vs))
                break
            except Exception as e:  # noqa: BLE001
                last = e
        else:
            out.append((a, [f'// {a:08X}: {last}'], {}, {}))
    return out


def all_drafts(jobs):
    out = {}
    with cf.ProcessPoolExecutor(20) as ex:
        for r in ex.map(drafts, [jobs[i::160] for i in range(160)]):
            out.update((a, x) for a, *x in r)
    return out


class Tree:
    """What goes where."""

    def __init__(self, texts):
        self.db, self.game, self.texts = draft.database(), the_game(), texts
        db = self.db
        self.places, taken = names.places(), set()
        self.in_host = unit.in_host()
        p = {u: list(l) for u, l in unit.the_plan()['units'].items()}
        home = {int(a, 16): u for u, l in p.items() for a in l}              # functions found after the plan was made: to their class, or to what lies before them
        class_home = {db.at[a]['cls']: u for a, u in home.items() if a in db.at and db.at[a]['cls']}
        near, last = {}, None
        for a in sorted({*home, *texts}):
            last = home.get(a, last)
            if a not in home:
                near[a] = class_home.get(db.at[a]['cls'] if a in db.at else None) or last
        for a, u in near.items():
            p[u].append(f'{a:08X}')
        if near:
            print(len(near), 'functions that the plan does not know', flush=True)
        self.unit_of = {int(a, 16): u for u, l in p.items() for a in l}
        self.functions = {u: [int(a, 16) for a in l if int(a, 16) in texts] for u, l in p.items()}
        new = names.classes()
        self.old = {n: o for o, n in new.items()}
        first = {}                                                          # what belongs to a header of the library goes together
        for u in [u for u in p if u in db.classes and u not in db.made and db.classes[u].get('file')]:
            to = first.setdefault(db.classes[u]['file'], u)
            if to != u:
                self.functions[to] = sorted(self.functions[to] + self.functions.pop(u))
        self.unit_of = {a: u for u, l in self.functions.items() for a in l} | {a: u for a, u in self.unit_of.items() if u in self.functions and a not in texts}
        self.library_units = set(first.values())
        self.home = {}                                                      # class or struct -> unit
        for n in db.made:
            self.home[n] = self.owner(self.old.get(n, n))
        for n in [n for n in db.made if n in self.places and self.home[n] != self.places[n]]:       # a struct with a place of its own
            if self.old.get(n, n)[:2] == 'S_':
                self.home[n] = n
        self.split()
        self.contents = collections.defaultdict(list)
        for n in db.classes:                                                # in the order of the database: parents first
            if n in db.made:
                self.contents[self.home[n]].append(n)
        self.kinds = collections.defaultdict(list)                          # place -> its enumerations
        for place, size, n, values in self.db.kinds.values():
            self.kinds[place] += ['', *decl.enumeration(n, size, values)]
        self.place, self.cpp, sources = {}, {}, set()                    # unit -> its header's place, its source's
        for u in sorted({*self.functions, *self.contents}, key=lambda u: (u[:2] in ('C_', 'S_', 'F_'), u)):
            if not self.functions.get(u) and not self.contents.get(u):
                continue
            n = where = new.get(u, u)
            where = self.places.get(n) or self.usual(n)
            area, first = where.rpartition('/')[0], where
            if where.lower() in taken:                                      # after what it holds, then
                own = [re.sub('.*::', '', x) for x in self.contents.get(u, ()) if x[:2] not in ('S_', 'C_') and '<' not in x]
                last = 'Parts' if self.functions.get(u) else 'Types'
                where = next(x for x in (*(f'{area}/{x}' for x in own), first + last, *(f'{first}{last}{i}' for i in range(2, 99))) if x.lower() not in taken and x not in self.kinds)
            taken.add(where.lower())
            self.place[u] = where
            if self.functions.get(u):
                self.cpp[u] = first if first.lower() not in sources else next(x for x in (where, *(f'{first}{i}' for i in range(2, 99))) if x.lower() not in sources)
                sources.add(self.cpp[u].lower())
        self.free = collections.defaultdict(set)                            # function's name -> units: some have the same name
        for a, f in db.at.items():
            if not f['cls'] and a in self.unit_of and not f.get('file'):
                self.free[f['name']].add(self.unit_of[a])
        whole = {(c, decl.heading(s)) for c, ss in getattr(db, 'insides', {}).items() for s in ss}
        self.in_header = {a for a, f in db.at.items() if (f['cls'], decl.heading_of(f)) in whole}          # names.py's  inside  lines
        self.own = collections.defaultdict(list)                            # variables that one function calls something else than the rest does: declared next to it
        for a, (ls, fs, vs) in list(texts.items()):
            named = lambda v: v[1] if v[0] != 'made' else re.findall(r'\w+', v[2].split('[')[0])[-1]
            other = {x: v for x, v in vs.items() if x in db.vars and named(v) != db.vars[x][0].split('::')[-1] and (v[0] == 'made' or v[1] != db.vars[x][0])}
            if other:
                self.own[a] = [f'extern {array};' if t == 'made' else f'extern {t} {n}{"[]" if array else ""};' for t, n, array in other.values()]
                texts[a] = (ls, fs, {x: v for x, v in vs.items() if x not in other})
        used = collections.defaultdict(collections.Counter)
        for a, (_, _, vs) in texts.items():
            for x in vs:
                used[x][self.unit_of[a]] += 1
        self.vars = {x: c.most_common(1)[0][0] if len(c) > 1 else None for x, c in used.items()}    # variable -> unit whose header has it
        self.var_text, self.var_unit = {}, {}
        for a, (_, _, vs) in texts.items():
            for x, (t, n, array) in vs.items():
                s = f'extern {array};' if t == 'made' else f'extern {t} {n}{"[]" if array else ""};'
                self.var_text.setdefault(x, s)
                self.var_unit[n if t != 'made' else db.vars[x][0] if x in db.vars else re.findall(r'\w+', array.split('[')[0])[-1]] = self.vars[x]

    def owner(self, n):
        """The unit that a class or a struct (by its first name) belongs to."""
        n = self.in_host.get(n, n)
        if n[:2] == 'C_' or n[:2] != 'S_':
            return n
        m = re.match(r'S_(C_)?([0-9A-F]{8})', n)
        if m and m[1]:
            return self.of_class(int(m[2], 16))
        if m:
            return self.unit_of.get(int(m[2], 16)) or n
        m = re.match(r'S_(.+?)(_[0-9A-F]+)*_*$', n)
        return m[1] if m and m[1] in self.db.classes else n

    def of_class(self, t):
        import classes
        n = classes.name(t)
        return self.old.get(n, n)

    def usual(self, n):
        """Where a unit goes that nobody has put anywhere."""
        db = self.db
        if n in db.classes and n not in db.made and db.classes[n].get('file'):
            return db.classes[n]['file'][:-4]
        area = next((p for k, p in KINDS if re.match(k + '[A-Z]', n)), None)
        for b in db.bases(n) if n in db.classes and not area else ():
            if b in self.places:
                area = self.places[b].rpartition('/')[0]
                break
        return f'{area or "Unsorted"}/{re.sub(r"[^A-Za-z0-9_]", "_", n)}'

    def inside(self, n):
        """The classes that have to be declared in full before this one."""
        d = self.db.classes[n]
        out = [b for b, _ in d['bases']]
        for _, _, t, _ in d['fields']:
            while t[0] == 'array':
                t = t[1]
            if t[0] == 'class':
                out.append(t[1])
        return out

    def split(self):
        """Structs of units that would include each other in a circle get headers of their own."""
        while True:
            to = collections.defaultdict(set)
            for n in self.home:
                for m in self.inside(n):
                    if m in self.home and self.home[m] != self.home[n]:
                        to[self.home[n]].add(self.home[m])
            index, low, stack, on, bad = {}, {}, [], set(), []

            def visit(v):
                todo = [(v, iter(sorted(to.get(v, ()))))]
                index[v] = low[v] = len(index)
                stack.append(v)
                on.add(v)
                while todo:
                    v, it = todo[-1]
                    w = next(it, None)
                    if w is None:
                        todo.pop()
                        if todo:
                            low[todo[-1][0]] = min(low[todo[-1][0]], low[v])
                        if low[v] == index[v]:
                            part = []
                            while True:
                                w = stack.pop()
                                on.discard(w)
                                part.append(w)
                                if w == v:
                                    break
                            if len(part) > 1:
                                bad.append(set(part))
                    elif w not in index:
                        index[w] = low[w] = len(index)
                        stack.append(w)
                        on.add(w)
                        todo.append((w, iter(sorted(to.get(w, ())))))
                    elif w in on:
                        low[v] = min(low[v], index[w])
            for v in list(to):
                if v not in index:
                    visit(v)
            if not bad:
                return
            for part in bad:
                for n in [n for n, h in self.home.items() if h in part]:
                    for m in self.inside(n):
                        if m in self.home and self.home[m] in part and self.home[m] != self.home[n] and self.old.get(m, m)[:2] == 'S_':
                            self.home[m] = m

    # ---- text

    def mentioned(self, text):
        """(classes of ours, headers of the library) that a text names."""
        text = re.sub(r'//.*|"(?:[^"\\]|\\.)*"', '', text)
        ours, library = set(), set()
        for w in set(re.findall(r'\b[A-Za-z_]\w*(?:::\w+)*', text)):
            while w:
                if w in self.db.made:
                    ours.add(w)
                    break
                if w in self.library:
                    library.add(self.library[w])
                    break
                w = w.rpartition('::')[0]
        if re.search(r'\bnew[ (]', text):
            library.add('System/Heap.hpp')
        if re.search(r'\b(?:[su](?:8|16|32|64)|f(?:32|64)|char16|NULL|size_t)\b', text):
            library.add('Types.hpp')
        if re.search(r'\bva_list\b', text):
            library.add('stdarg.h')
        return ours, library

    def prepare(self):
        lib = self.library = {}
        self.spans = {}
        for n, d in self.db.classes.items():
            if n not in self.db.made and d.get('file'):
                lib.setdefault(re.sub(r'<.*', '', n), d['file'])
        for f in self.db.everything:
            if f.get('file') and not f['cls'] and f['name'][:8] != 'operator':
                lib.setdefault(f['name'], f['file'])
        for w, h in (('SEAD_RTTI_OVERRIDE', 'System/RuntimeTypeInfo.hpp'), ('SEAD_RTTI_BASE', 'System/RuntimeTypeInfo.hpp'), ('StateMachine', 'System/StateMachine.hpp')):
            lib[w] = h
        self.guards = {h: re.findall(r'^class (\w+)', open(f'{ROOT}/include/{h}', encoding='utf-8').read(), re.M) for h in decl.headers()}
        for h in ('Raw.hpp', 'Math/Angle.hpp'):
            for w in re.findall(r'(?:inline|#define)[^\n(]*?\b(\w+)\(', open(f'{ROOT}/include/{h}', encoding='utf-8').read()):
                lib.setdefault(w, h)
        lib.update(Member='Raw.hpp', F2='Raw.hpp', F3='Raw.hpp', F4='Raw.hpp')
        for place, _, n, values in self.db.kinds.values():
            lib.update({x: place + '.hpp' for x in (n, *values.values())})
        self.heads = {u: self.header(u) for u in self.place}
        self.has_head = {u for u, s in self.heads.items() if s}

    def file(self, u):
        return self.place[u] + ('Functions.hpp' if u in self.library_units else '.hpp')

    def header(self, u):
        """(lines without the includes, units it has to include, library headers) or None."""
        db, body, need = self.db, [], set()
        notes = names.notes()
        mine = self.contents.get(u, [])
        done = set()

        def put(n):
            if n in done:
                return
            done.add(n)
            for m in self.inside(n):
                if self.home.get(m) == u:
                    put(m)
                elif m in self.home:
                    need.add(self.home[m])
            body.append('')
            if n in notes:
                body.append(f'// {notes[n]}')
            body.extend(decl.skeleton(db, n))
        for n in mine:
            put(n)
        inline = [a for n in mine for f in db.of_class[n] if f['kind'] == 'dtor' and db.classes[n].get('inside') for a in [db.where.get(id(f))] if a in self.texts and a not in db.same]
        for a in inline:
            ls, fs, vs = self.texts[a]
            body.append('')
            body += draft.externs(fs, {})
            body += [self.var_text[x] for x in sorted(vs)]
            body += ['inline ' + ls[0], *ls[1:]]
        self.inline = getattr(self, 'inline', set()) | set(inline)
        frees = []
        for a in self.functions.get(u, ()):
            f = db.at.get(a)
            if f and not f['cls'] and not f.get('file'):
                s = decl.prototype(f['ret'], f['name'], decl.parameters(f))
                if '::' not in f['name'] and a in draft.bodies() and (m := re.search(r'^(?!extern|static|[A-Z_]+ )(\w[^\n;{}=]*\b' + re.escape(f['name']) + r'\([^\n;{}]*\))\n\{', '\n'.join(self.texts[a][0]) if a in self.texts else '', re.M)):
                    s = m[1]                                                # by hand: as it is written there
                frees.append(s + ';' * (s[-1:] != '}') + f' // {a:08X}')
        if frees:
            body += ['', *frees]
        vs = [self.var_text[x] for x, h in sorted(self.vars.items()) if h == u]
        if vs:
            body += ['', *vs]
        if not body and self.place[u] not in self.kinds:
            return None
        ours, library = self.mentioned('\n'.join(body))
        library.discard(self.file(u))
        ahead = sorted(n for n in ours if self.home[n] != u and self.home[n] not in need)
        later = [n for n in mine]
        head = [decl.forward(n) for n in sorted({*ahead, *(later if len(later) > 1 or frees else [n for n in later if '::' in n])})]
        return head, body, need, library

    @functools.cached_property
    def writes(self):
        """{library function written by hand: the type of its first argument, a text that it writes to}"""
        out = {}
        for a in draft.bodies():
            f = self.db.at.get(a)
            m = f and not f['cls'] and a in self.texts and re.search(r'^(?!extern|static)\w[^\n;{}=]*\b' + re.escape(f['name']) + r'\((char(?:16)?\*) ', '\n'.join(self.texts[a][0]), re.M)
            if m:
                out[f['name']] = m[1]
        return out

    @functools.cached_property
    def pointed(self):
        """{name of a field or variable: the classes that ones of this name are or point to}"""
        out = collections.defaultdict(set)

        def note(name, t):
            while t and t[0] in ('ptr', 'ref', 'array'):
                t = t[1]
            if t and t[0] == 'class' and t[1] in self.home:
                out[name].add(t[1])
        for d in self.db.classes.values():
            for f in d['fields']:
                note(f[1], f[2])
        for v in self.db.vars.values():
            note(v[0], v[1])
        return out

    def apart(self, n, up):
        """Whether an object's part that is an `up` lies somewhere behind the start of an `n`."""
        bases = [b[0] for b in self.db.classes[n]['bases']] if n in self.db.classes else []
        return any(b == up or up in self.db.bases(b) for b in bases[1:]) or bool(bases) and self.apart(bases[0], up)

    def whole(self, text):
        """The classes that the compiler has to know in full, though it doesn't say so: those of objects that are deleted, and of pointers
        that become ones to another parent than the first."""
        local = collections.defaultdict(set)
        for t, x in re.findall(r'\b([A-Za-z_][\w:]*)\s*[*&]+\s*(?:const )?(\w+)\b', text):
            if t in self.home:
                local[x].add(t)
        what = lambda x: local.get(x) or self.pointed.get(x, ())
        out = set()
        for x in re.findall(r'\bdelete (?:\(\([\w:]+\*\))?(?:\w+(?:\[\w+\])?(?:->|\.))*(\w+)', text):
            out |= set(what(x))
        for up, x in re.findall(r'\(([A-Za-z_][\w:]*)\s*[&*]\)\s*[*&(]*(?:\w+(?:\[\w+\])?(?:->|\.))*(\w+)\b', text):
            if up in self.home:
                out |= {n for n in what(x) if self.apart(n, up)}
        return out

    def lines_of_header(self, u, more=()):
        head, body, need, library = self.heads[u]
        incs = sorted(f'#include "{x}"' if x != 'stdarg.h' else '#include <stdarg.h>' for x in {*library, *(self.file(h) for h in {*need, *more} if h != u)})
        kinds = self.kinds.get(self.place[u], ()) if self.file(u) == self.place[u] + '.hpp' else ()     # first, so that headers in a circle have them
        return ['#pragma once', *(['', '#include "Types.hpp"', *kinds] if kinds else []), '', *(x for x in incs if not kinds or x != '#include "Types.hpp"'), *([''] if head else []), *head, *body]

    def source(self, u, more=()):
        db, notes, body, vs, need, fs_, spans = self.db, names.notes(), [], {}, set(), {}, []
        helpers = set()
        for a in self.functions.get(u, ()):
            if a in self.inline or a in self.in_header or a in db.same:
                continue
            ls, fs, v = self.texts[a]
            if a in draft.bodies():
                ls = draft.helpers_once(ls, helpers)
            else:                                                           # what the library writes to isn't const there
                ls = [re.sub(r'(?<![\w:.>])(' + '|'.join(self.writes) + r')\((?:\(const char(?:16)?\*\))?(?=\S)', lambda m: f'{m[1]}(({self.writes[m[1]]})', x) for x in ls] if self.writes else ls
            vs.update(v)
            draft.join(fs_, {n: x for n, x in fs.items() if n.split('(')[0] not in self.free})
            body += ['', *([f'// {notes[a]}'] if a in notes else []), *ls]
            spans.append((len(body) - len(ls), len(body), a))
        if not body:
            return None
        text = '\n'.join(body)
        alone = draft.externs(fs_, {})
        alone += [self.var_text[x] for x in sorted(vs) if not self.vars[x]]
        alone += dict.fromkeys(s for a in self.functions[u] for s in self.own.get(a, ()))
        ours, library = self.mentioned('\n'.join([text, *alone]))
        need = {self.home[n] for n in ours} | {h for w in set(re.findall(r'\b\w+(?:::\w+)*(?=\()|&\w+(?:::\w+)*', text)) for w in [w.lstrip('&')] if w in self.free for h in self.free[w]}
        need |= {h for x in vs for h in [self.vars[x]] if h}
        need |= {h for a in self.functions[u] for n in self.texts[a][1] if n.split('(')[0] in self.free for h in self.free[n.split('(')[0]]}
        need |= {self.home[n] for n in self.whole(text) if n in self.home}
        need = {h for h in need | set(more) if h in self.has_head and h != u}
        own = [f'#include "{self.file(u)}"', ''] if u in self.has_head else []
        alone = [f'struct {n};' for n in sorted({n for s in alone for n in re.findall(r'\bS_\w+', s) if n not in db.classes})] + alone
        incs = sorted(f'#include "{x}"' if x != 'stdarg.h' else '#include <stdarg.h>' for x in {*library, *(self.file(h) for h in need)})
        head = [*own, *incs, *([''] if alone else []), *alone]
        self.spans[u] = [(i + len(head), j + len(head), a) for i, j, a in spans]
        return [*head, *body]


TREE = None


def settle_variables(texts):
    """One type for each variable: what some use as a number and others only by its address is that number."""
    by = collections.defaultdict(collections.Counter)
    for _, _, vs in texts.values():
        for x, (t, n, array) in vs.items():
            by[x][t, array] += 1
    out = {}
    size = {'s32': 4, 'u32': 4, 'f32': 4, 'u8': 1, 's8': 1, 'u16': 2, 's16': 2, 's64': 8, 'u64': 8, 'f64': 8, 'bool': 1, 'void*': 4}
    for x, c in by.items():
        if len(c) > 1 and not any(t == 'made' for t, _ in c):
            t = max((k for k in c if not k[1]), key=lambda k: (c[k], k[0]), default=None) or max(c, key=lambda k: (c[k], k[0]))
            if t[0] in size and t[0] in names.INTS:
                out[f'{x:08X}'] = t[0]
    return out


def compiled(job):
    import check
    path, into = job
    r = subprocess.run([check.CLANG, *check.FLAGS, *check.INCLUDE_AT(into), '-w', '-ferror-limit=0', '-fsyntax-only', path], capture_output=True, text=True, encoding='utf-8', errors='replace')
    return path, [s for s in r.stderr.split('\n') if ' error: ' in s or 'fatal error' in s], r.stderr


def write(into, only=''):
    global TREE
    res = json.load(open(unit.RESULTS, encoding='utf-8')) if os.path.exists(unit.RESULTS) else {}
    db, game = draft.database(), the_game()
    pieces = {int(a, 16) for k in ('pieces', 'ways') for a in CONFIG.get(k, ())}                 # assembly of the library that takes and leaves its values in registers of its own: inside the function it belongs to
    fs = [f.addr for f in game.functions if (not f.thumb or f.addr in draft.bodies()) and f.addr not in pieces and not unit.made_by_itself(db, f.addr)]
    jobs = []
    for a in fs:
        v = res.get(f'{a:08X}', ('', '', '', ''))
        plain = (v[2] == 'plain' or v[1].startswith('plain:')) and not (db.at.get(a) or {}).get('cls')          # members stay members: somebody has to look at them
        jobs.append((a, v[2] if v[2] not in ('', 'plain') else None, 'plain' if plain else ''))
    if os.path.exists(VARS) and '--kept' not in sys.argv:
        os.remove(VARS)
    import pickle
    cache = ROOT + '/build/texts.pkl'
    if '--kept' in sys.argv:
        texts, many = pickle.load(open(cache, 'rb'))
    else:
        texts = all_drafts(jobs)
        many = settle_variables(texts)
    if os.path.exists(NUMBERS):
        many.update({x: t for x, t in json.load(open(NUMBERS)).items() if any(int(x, 16) in vs for _, _, vs in texts.values())})
    json.dump(many, open(VARS, 'w'))
    draft.database.cache_clear() if hasattr(draft.database, 'cache_clear') else None
    who = {int(x, 16) for x in many}
    again = [j for j in jobs if who & set(texts[j[0]][2])]
    if '--kept' not in sys.argv:
        texts.update(all_drafts(again))
        pickle.dump((texts, many), open(cache, 'wb'))
    print(len(texts), 'functions,', len(many), 'variables of several types,', len(again), 'functions written again', flush=True)
    raw = open(ROOT + '/include/Raw.hpp', encoding='utf-8').read()                                 # a jump into the library: the file names what it leads to
    for a, b in ((int(a, 16), int(b, 16)) for a, b in CONFIG.get('ways', {}).items()):
        name, real = (db.at.get(a) or {}).get('name'), game.name_of(b)
        if name and real and re.search(rf'\b{real}\(', raw):
            for x, (lines, *rest) in list(texts.items()):
                if any(re.search(rf'(?<![\w:]){name}\(', l) for l in lines):
                    for r in rest:
                        if isinstance(r, dict):
                            for k in [k for k in r if isinstance(k, str) and k.split('(')[0] == name]:
                                del r[k]
                    texts[x] = ([re.sub(rf'(?<![\w:]){name}\(', f'{real}(', l) for l in lines], *rest)
    TREE = t = Tree(texts)
    t.prepare()
    more = {u: {h for h in x if h in t.place} for u, x in json.load(open(KNOWN)).items() if u.removeprefix('h ') in t.place} if os.path.exists(KNOWN) else {}      # some have another name now
    byclass, numbers = t.home, json.load(open(NUMBERS)) if os.path.exists(NUMBERS) else {}
    os.makedirs(into, exist_ok=True)
    kept = set()

    def put(path, lines):
        path = f'{into}/{path}'
        kept.add(path)
        text = '\n'.join(lines) + '\n'
        if not os.path.exists(path) or open(path, encoding='utf-8').read() != text:
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, 'w', encoding='utf-8', newline='\n') as f:
                f.write(text)
    for u in t.has_head:
        put('include/' + t.file(u), t.lines_of_header(u, more.get('h ' + u, ())))
    for place in t.kinds.keys() - {t.file(u)[:-4] for u in t.has_head}:
        put(f'include/{place}.hpp', ['#pragma once', '', '#include "Types.hpp"', *t.kinds[place]])
    todo = [u for u in t.place if only in t.place[u]]
    policy, styles = {a: p for a, p, _ in jobs}, {a: s for a, _, s in jobs}
    heads = [u for u in todo if u in t.has_head]
    for what, us in (('h ', heads), ('', todo)):
        left, final, tries = us, {}, {}
        for n in range(16):
            paths = {}
            for u in left:
                if what:
                    put('include/' + t.file(u), t.lines_of_header(u, more.get('h ' + u, ())))
                    paths[f'{into}/include/{t.file(u)}'] = u
                elif s := t.source(u, more.get(u, ())):
                    put(f'src/{t.cpp[u]}.cpp', s)
                    paths[f'{into}/src/{t.cpp[u]}.cpp'] = u
            wrong, said = {}, {}
            with cf.ThreadPoolExecutor(20) as ex:
                for p, e, all_ in ex.map(compiled, [(p, into) for p in paths]):
                    if e:
                        wrong[paths[p]], said[paths[p]] = e, all_
            print(f'{"headers" if what else "sources"}, round {n + 1}: {len(paths)} compiled, {len(wrong)} with errors', flush=True)
            left, redo = [], {}
            for u in paths.values():
                final.pop(u, None)
            final.update(wrong)
            for u, es in wrong.items():
                add = set()
                for c in re.findall(r"cannot convert argument of incomplete type '(?:const )?([\w:]+) \*'", said[u]):       # of overloaded functions only the notes say it
                    if c in byclass:
                        add.add(byclass[c])
                for e in es:
                    for c in re.findall(r"'([\w:]+)(?: \*| &)?'", e):
                        if c in byclass and ('incomplete' in e or 'incompatible operand types' in e or 'forward' in e or 'not derived' in e or 'cannot initialize' in e or 'no matching' in e or 'cannot convert' in e or 'distinct pointer' in e or 'incompatible pointer' in e or 'no viable' in e or 'static_cast' in e or 'undeclared' in e or 'non-static' in e):
                            add.add(byclass[c])
                add -= more.get(what + u, set()) | {u}
                if add:
                    more.setdefault(what + u, set()).update(add)
                    left.append(u)
                elif not what:                                              # then casts and the like, then the functions a little less nicely
                    lines = {int(m[1]) for e in es for m in [re.search(r'\.cpp:(\d+):\d+:', e)] if m}
                    says = repair.errors(said[u], t.cpp[u].rpartition('/')[2])
                    for i, j, a in t.spans[u]:
                        mine = [(n - 1 - i, col, msg, notes) for n, col, msg, notes in says if i < n <= j]
                        if mine and tries.get(a, 0) < 6 and styles.get(a, '') != 'plain' and (r := repair.repair(t.texts[a][0], mine)):
                            t.texts[a] = r[0], *t.texts[a][1:]
                            if a not in draft.bodies():
                                repair.keep(a, r[1])
                            tries[a] = tries.get(a, 0) + 1
                            left.append(u)
                            continue
                        s = {'': 'flat', 'flat': 'plain'}.get(styles.get(a, ''))
                        if any(i < x <= j for x in lines) and s:
                            redo[a] = styles[a] = s
                            left.append(u)
            if redo:
                new = all_drafts([(a, policy[a], s) for a, s in redo.items()])
                texts.update(new)
                for a, (_, _, vs) in new.items():                           # what only the plainer form mentions
                    for x, (ty, nm, array) in vs.items():
                        if ty in names.INTS and not array and '[]' in t.var_text.get(x, ''):
                            numbers[f'{x:08X}'] = ty
                        if x in t.vars and not t.vars[x] and not any(b != a and x in t.texts[b][2] for b in t.functions[t.unit_of[a]] if b in t.texts):
                            t.var_text[x] = f'extern {array};' if ty == 'made' else f'extern {ty} {nm}{"[]" if array else ""};'
                        if x not in t.vars:
                            t.vars[x] = None
                            t.var_text[x] = f'extern {array};' if ty == 'made' else f'extern {ty} {nm}{"[]" if array else ""};'
            left = list(dict.fromkeys(left))
            if not left:
                break
        json.dump({u: sorted(x) for u, x in more.items()}, open(KNOWN, 'w'))
        json.dump(numbers, open(NUMBERS, 'w'))
        c = collections.Counter(re.sub(r"'[^']*'", "'..'", e.split('error: ')[1])[:110] for es in final.values() for e in es)
        print(f'  {len(final)} with errors in the end')
        for e, n in c.most_common(12):
            print(f'  {n} {e}')
        with open(f'{into}/{"headers" if what else "sources"}.err', 'w', encoding='utf-8') as f:
            f.writelines(e + '\n' for es in final.values() for e in es)
    if not only:
        leave_out(into)
    return t


def leave_out(into):
    """Headers that only hold tables and structs that no code uses and nobody has a name for say nothing."""
    text = {p.replace('\\', '/'): open(p, encoding='utf-8').read() for p in glob.glob(f'{into}/**/*.[hc]pp', recursive=True)}
    words = {p: set(re.findall(r'\w+', s)) for p, s in text.items()}
    uses = collections.Counter(w for x in words.values() for w in x)
    todo = {}
    for p, s in text.items():
        made = re.findall(r'^(?:class|struct|union|enum) ([\w:]+)(?: : .*)?\n\{', s, re.M)
        if p.endswith('.hpp') and made and all(re.fullmatch(r'(S_)?[CS]_[0-9A-F]{8}\w*', c) for c in made):
            todo[p] = [*made, os.path.basename(p)[:-4]]
    while gone := [p for p, made in todo.items() if all(uses[c] <= (c in words[p]) for c in made)]:
        for p in gone:
            os.remove(p)
            uses.subtract(words[p])
            del todo[p]
        print(f'{len(gone)} headers of nothing that is used left out', flush=True)


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    say = sys.argv[1:]
    opt = lambda n, d: say[say.index(n) + 1] if n in say else d
    write(opt('--into', ROOT + '/build/tree'), opt('--only', ''))
