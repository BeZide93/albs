"""What our headers declare: classes with their fields and virtual functions, functions and variables with their addresses.

  decl.py CLASS...           classes as the drafts see them, their parents' fields too
  decl.py --header CLASS...  the same as the text of a header, to start one from (what is known of it: tables, sizes, fields)
  decl.py --check            holds every declared class against the game: its size, its table, what overrides what

A class needs one line in config/names/ (006EC9C0 vtable for NpcHilda): the addresses of its virtual functions, of its only
constructor and of its destructor follow from the game's table and the header. Classes that no header has yet are made up from
what tools/classes.py found (C_006EC9C0 with v08, func_00123456 and unk38C).

Types are tuples: ('void',) ('int', size, signed, text) ('float', size) ('ptr', T) ('ref', T) ('class', name) ('enum', name, size)
('array', T, count) ('other', text, size). Read with clang's own Python bindings, kept in build/decl/ until a header changes.
"""
import collections
import functools
import gc
import glob
import hashlib
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from game import CONFIG, ROOT, RODATA, RODATA_END, the_game  # noqa: E402

HAND = os.environ.get('TREE', ROOT) + '/include'          # the headers written by hand, or a copy of them that is tried out
if not os.path.exists(HAND + '/Types.hpp'):
    HAND = ROOT + '/include'

UCRT = os.path.dirname(os.path.dirname(os.environ.get('CLANG', 'C:/msys64/ucrt64/bin/clang.exe')))
OUT = ROOT + '/build/decl'
ARGS = ('-x c++ --target=armv6k-none-eabihf -mcpu=mpcore -mfpu=vfpv2 -mfloat-abi=hard -std=gnu++98 -ffreestanding -fshort-wchar -fno-rtti -fno-exceptions '
        '-Wno-everything -ferror-limit=0').split() + ['-I', HAND]


@functools.lru_cache(None)
def cindex():
    if os.name == 'nt':
        os.add_dll_directory(UCRT + '/bin')
    sys.path.append(glob.glob(UCRT + '/lib/python3*/site-packages')[0])
    from clang import cindex as ci
    ci.Config.set_library_file(UCRT + '/bin/libclang.dll' if os.name == 'nt' else glob.glob(UCRT + '/lib/libclang*.so*')[0])
    return ci


def simple(t, ci):
    """A type of clang's as one of ours."""
    K = ci.TypeKind
    text = t.spelling
    t = t.get_canonical()
    k, size = t.kind, t.get_size()
    if k == K.VOID:
        return 'void',
    if k == K.BOOL:
        return 'int', 1, False, 'bool'
    if k in (K.CHAR_S, K.CHAR_U):
        return 'int', 1, False, 'char'
    if k in (K.SCHAR, K.SHORT, K.INT, K.LONG, K.LONGLONG):
        return 'int', size, True, {1: 's8', 2: 's16', 4: 's32', 8: 's64'}[size]
    if k in (K.UCHAR, K.USHORT, K.UINT, K.ULONG, K.ULONGLONG, K.WCHAR):
        return 'int', size, False, {1: 'u8', 2: 'char16' if k == K.WCHAR else 'u16', 4: 'u32', 8: 'u64'}[size]
    if k in (K.FLOAT, K.DOUBLE):
        return 'float', size
    if k == K.POINTER:
        p = t.get_pointee()
        return ('other', text, 4) if p.get_canonical().kind in (K.FUNCTIONPROTO, K.FUNCTIONNOPROTO) else ('ptr', simple(p, ci))
    if k in (K.LVALUEREFERENCE, K.RVALUEREFERENCE):
        return 'ref', simple(t.get_pointee(), ci)
    if k == K.RECORD and t.spelling.endswith('__va_list'):
        return 'other', 'va_list', 4
    if k == K.RECORD:
        return 'class', re.sub(r'\b(const|volatile|struct|class|union) ', '', t.spelling)
    if k == K.ENUM:
        return 'enum', re.sub(r'\b(const|volatile|enum) ', '', t.spelling), size
    if k == K.CONSTANTARRAY:
        return 'array', simple(t.element_type, ci), t.element_count
    return 'other', text, max(size, 0)


def read(paths):
    """The declarations of some files, as something that JSON can hold."""
    ci = cindex()
    os.makedirs(OUT, exist_ok=True)
    main = f'{OUT}/all.{os.getpid()}.cpp'
    source = ''.join(f'#include "{p}"\n' for p in paths)
    tu = ci.Index.create().parse(main, args=ARGS, unsaved_files=[(main, source)])
    C = ci.CursorKind
    errors = [f'{os.path.relpath(d.location.file.name, ROOT) if d.location.file else ""}:{d.location.line}: {d.spelling}' for d in tu.diagnostics if d.severity >= 3]
    classes, functions, variables, enums = {}, [], [], {}

    def function(c, owner):
        ps = [[p.spelling, simple(p.type, ci)] for p in c.get_arguments()]
        name = c.spelling
        fixed = [p.type.get_pointee().is_const_qualified() if p.type.kind in (ci.TypeKind.POINTER, ci.TypeKind.LVALUEREFERENCE) else False for p in c.get_arguments()]
        return {'m': c.mangled_name, 'fixed': fixed, 'name': name, 'cls': owner, 'ps': ps, 'ret': ['void'] if c.kind in (C.CONSTRUCTOR, C.DESTRUCTOR) else simple(c.result_type, ci),
                'static': owner == '' or c.is_static_method(), 'virtual': c.is_virtual_method() if c.kind != C.DESTRUCTOR else None,
                'kind': {C.CONSTRUCTOR: 'ctor', C.DESTRUCTOR: 'dtor'}.get(c.kind, ''), 'const': c.is_const_method() if c.kind == C.CXX_METHOD else False,
                'inline': c.is_definition(), 'variadic': c.type.is_function_variadic() if c.type.kind == ci.TypeKind.FUNCTIONPROTO else False,
                'file': os.path.relpath(c.location.file.name, HAND).replace('\\', '/') if c.location.file else ''}

    def record(c, name):
        t = c.type
        if name in classes or not c.is_definition():
            return
        d = classes[name] = {'size': t.get_size(), 'bases': [], 'fields': [], 'methods': [], 'file': os.path.relpath(c.location.file.name, HAND).replace('\\', '/')}
        for x in c.get_children():
            if x.kind == C.CXX_BASE_SPECIFIER:
                d['bases'].append([re.sub(r'\b(struct|class) ', '', x.type.get_canonical().spelling), x.type.get_size()])
            elif x.kind == C.FIELD_DECL:
                off = t.get_offset(x.spelling) if x.spelling else -1
                if off >= 0 and not x.is_bitfield():
                    d['fields'].append([off // 8, x.spelling, simple(x.type, ci), max(x.type.get_size(), 0)])
                r = x.type.get_canonical()
                e = r
                while e.kind == ci.TypeKind.CONSTANTARRAY:
                    e = e.element_type.get_canonical()
                if e.kind == ci.TypeKind.RECORD:
                    q = e.get_declaration()
                    record(q, re.sub(r'\b(const|volatile|struct|class|union) ', '', e.spelling))
            elif x.kind in (C.CXX_METHOD, C.CONSTRUCTOR, C.DESTRUCTOR):
                f = function(x, name)
                functions.append(f)
                d['methods'].append([f['name'], f['m'], f['virtual'], f['kind'], [p[1] for p in f['ps']]])
            elif x.kind in (C.STRUCT_DECL, C.CLASS_DECL, C.UNION_DECL):
                if x.is_anonymous() if hasattr(x, 'is_anonymous') else not x.spelling:
                    for y in x.get_children():                              # an unnamed union's members count as ours
                        if y.kind == C.FIELD_DECL and (off := t.get_offset(y.spelling)) >= 0:
                            d['fields'].append([off // 8, y.spelling, simple(y.type, ci), max(y.type.get_size(), 0)])
                else:
                    record(x, f'{name}::{x.spelling}')
            elif x.kind == C.VAR_DECL:
                variables.append([x.mangled_name, f'{name}::{x.spelling}', simple(x.type, ci), max(x.type.get_size(), 0)])
            elif x.kind == C.ENUM_DECL:
                enumeration(x, name + '::')
        d['fields'].sort(key=lambda f: f[0])

    def enumeration(c, scope):
        n = scope + c.spelling
        enums[n] = {str(x.enum_value): scope + x.spelling for x in reversed(list(c.get_children())) if x.kind == C.ENUM_CONSTANT_DECL}

    def walk(c, scope):
        for x in c.get_children():
            if x.kind == C.NAMESPACE:
                walk(x, scope + x.spelling + '::')
            elif x.kind in (C.LINKAGE_SPEC, C.UNEXPOSED_DECL):
                walk(x, scope)
            elif x.kind in (C.STRUCT_DECL, C.CLASS_DECL, C.UNION_DECL):
                record(x, scope + x.spelling)
            elif x.kind == C.FUNCTION_DECL:
                functions.append({**function(x, ''), 'name': scope + x.spelling, 'static': True})
            elif x.kind == C.VAR_DECL:
                variables.append([x.mangled_name, scope + x.spelling, simple(x.type, ci), max(x.type.get_size(), 0)])
            elif x.kind == C.ENUM_DECL:
                enumeration(x, scope)
    walk(tu.cursor, '')
    todo = [t for d in classes.values() for t in [f[2] for f in d['fields']]] + [t for f in functions for t in [f['ret'], *(p[1] for p in f['ps'])]]
    return {'classes': classes, 'functions': functions, 'variables': variables, 'enums': enums, 'errors': errors, 'todo': len(todo)}


def tup(x):
    return tuple(tup(y) if isinstance(y, list) else y for y in x) if isinstance(x, (list, tuple)) else x


@functools.lru_cache(None)
def state_rows():
    """What tools/states.py found, and what it found later, when more was known (without what says otherwise)."""
    import classes
    a = json.load(open(classes.STATES)) if os.path.exists(classes.STATES) else {}
    p = ROOT + '/build/states_more.json'
    return a, {x: r for x, r in json.load(open(p)).items() if x not in a} if os.path.exists(p) else {}


class Decl:
    def __init__(self, raw, whole=True):
        from check import address_of
        import cxx
        self.classes, self.enums, self.errors, self.states = raw['classes'], raw['enums'], raw['errors'], {}
        self.hosts = {}
        self.first, self.made_vars, self.same, self.thunks = {}, set(), {}, {}
        self.kinds = {}                                                     # enumerations from config/types: {name: (place, size, type, {value: name})}
        for d in self.classes.values():
            d['fields'] = [(o, n, tup(t), s) for o, n, t, s in d['fields']]
        cxx.demangle_all(f['m'] for f in raw['functions'])
        self.at, self.named, self.vars = {}, {}, {}
        game = the_game()
        for f in raw['functions']:
            f['ret'], f['ps'] = tup(f['ret']), [(n, tup(t)) for n, t in f['ps']]
            self.named.setdefault(f['cls'] + '::' + f['name'] if f['cls'] else f['name'], f)
            a = address_of(f['m'], tables=False)
            if a is not None and a & ~1 in game.at:
                self.at.setdefault(a & ~1, f)
        for m, n, t, s in raw['variables']:
            a = address_of(m, tables=False)
            if a is not None and a not in self.vars:
                self.vars[a] = (n, tup(t), s)
        self.var_starts = sorted(self.vars)
        self._slots, self.made, self.table = {}, set(), {}
        self.in_headers = {re.sub('<.*', '', n): d['file'] for n, d in self.classes.items() if d.get('file')}
        for h in headers():                                                 # templates that nobody uses yet are taken, too
            for t, n in re.findall(r'^(template <.*>\s*)?(?:class|struct) (\w+)', open(f'{HAND}/{h}', encoding='utf-8').read(), re.M):
                if t:
                    self.in_headers.setdefault('sead::' + n if '::' not in n else n, h)
        self.everything = list({id(f): f for f in self.named.values()}.values())
        self.everything += [f for f in raw['functions'] if f not in self.everything]
        self.place()
        if whole:
            self.make_up()

    def place(self):
        """The addresses that follow from the tables of virtual functions."""
        import classes
        import cxx
        game, k = the_game(), classes.known()
        for n in [n for a, x in game.symbols if x.startswith('_ZTV') and '<' in (n := classes.demangled(x))]:
            self.instance(n)
        by = collections.defaultdict(list)
        for f in self.everything:
            by[f['cls']].append(f)
        self.found = {}

        def give(f, a):
            if a and a & ~1 in game.at:
                self.at.setdefault(a & ~1, f)
                self.found.setdefault(cxx.norm(cxx.demangle(f['m'])), a)
        for n in list(self.classes):
            t = game.by_name.get(cxx.table(n))
            if t is None or f'{t + 8:08X}' not in k['classes']:
                continue
            c = k['classes'][f'{t + 8:08X}']
            self.table[t + 8] = n
            tables = [(0, c['slots'])]
            for b, _ in self.classes[n]['bases'][1:]:
                off = self.base_offset(n, b)
                u = c['also'].get(f'{off:X}')
                if u and u in k['classes']:
                    tables.append((off, k['classes'][u]['slots']))
            for off, slots in tables:
                b = n if not off else next(b for b, _ in self.classes[n]['bases'] if self.base_offset(n, b) == off)
                for (m, owner, kind, ps), a in zip(self.slots(b), slots):
                    f = next((f for f in by[n] if f['kind'] == 'dtor'), None) if kind in ('dtor', 'delete') else \
                        next((f for f in by[n] if f['name'] == m and [p[1] for p in f['ps']] == list(ps)), None)
                    if f and kind != 'delete' and (off == 0 or owner != n):
                        give(f, int(a, 16))
            for a, s in k['states'].items():
                if s[0] == f'{t + 8:08X}':
                    fs = [f for f in by[n] if f['name'] == s[1] + s[2]]
                    if len(fs) == 1:
                        give(fs[0], int(a, 16))
            for kind in ('ctor', 'dtor'):
                fs = [f for f in by[n] if f['kind'] == kind and not f['inline']]
                at = [int(a, 16) for a, r in k['role'].items() if r == kind and k['of'].get(a) == f'{t + 8:08X}']
                if len(fs) == 1 and len(at) == 1:
                    give(fs[0], at[0])

    def make_up(self):
        """Classes for the tables that no header has: enough for the drafts to say this->unk38C and v2C()."""
        import classes
        import translate as T
        game, k, sigs = the_game(), classes.known(), T.program()
        import rtti
        said = rtti.said_by(k)
        cs, role = k['classes'], k['role']
        mine = collections.defaultdict(list)
        for a, c in k['of'].items():
            mine[c].append(a)
        end = {}

        def reach(t):
            """Where a class ends, as far as is known."""
            if t not in end:
                c = cs[t]
                n = self.table.get(int(t, 16))
                up = reach(c['parent']) if c['parent'] else 4
                kids = [cs[x] for x in self.below(t, cs)]
                most = min([x['size'] for x in kids if x['size']] + [int(o, 16) for x in kids for o in x['also'] if o not in c['also']] + [1 << 30])
                size = c['size'] if c['size'] and c['size'] <= most else 0     # a parent whose constructor is a part of its child's looks as big
                end[t] = self.classes[n]['size'] if n else size or min(max([up, c['end']] + [int(o, 16) + 4 for o in c['also']]), most)
                if t in names.parents() and not n and not size:
                    end[t] = min(max([end[t]] + [int(x.split()[0], 16) + 4 for x in c['fields']]), most)
                end[t] = max(end[t] + 3 & ~3, up)
            return end[t]

        import infer
        import names
        import rtti
        hints = infer.known()
        older = rtti.known().get('older')
        roots = set()                                                       # who begins the functions that say what a class is
        for t in k['types']:
            while t in cs and cs[t]['parent']:
                t = cs[t]['parent']
            roots.add(t)
        INFO = 'ptr', ('class', 'sead::RuntimeTypeInfo::Interface')

        def signature(a, member=True, like=()):
            s = sigs.get(a)
            if not s:
                return [], ('int', 4, True, 's32')
            whole = max((s[0] & 15).bit_length(), int(member))
            h = [hints['param'].get(f'{x:08X}', {}) for x in (a, *like)]
            of = lambda i: next((x[i] for x in h if i in x), ('int', 4, True, 's32'))
            ps = [(f'a{i}', of(i)) for i in range(int(member), whole)] + [(f'f{i}', ('float', 4)) for i in range((s[0] >> 4).bit_length())]
            ps += [(f'a{4 + i}', ('int', 4, True, 's32')) for i in range(s[1])]
            back = next((t for x in (a, *like) if (t := hints['ret'].get(f'{x:08X}'))), ('int', 4, True, 's32'))
            back = ('int', 8, True, 's64') if s[2] & 3 == 3 and ('long' not in hints or f'{a:08X}' in hints['long']) else back
            return ps, back if s[2] & 1 else ('float', 4) if s[2] & 0xF0 == 16 else ('other', *MANY[s[2] >> 4]) if s[2] >> 4 in MANY else ('void',)

        def widest(t, i):
            """The parameters of a virtual function: what any of its versions looks at."""
            fs = {int(cs[x]['slots'][i], 16) for x in [t] + self.below(t, cs) if i < len(cs[x]['slots'])} - {0}
            who = sorted(a for a in fs if a in sigs)
            fs = [sigs[a] for a in who]
            if not fs:
                return [], ('int', 4, True, 's32')
            s = [functools.reduce(lambda x, y: x | y, (x[0] for x in fs)), max(x[1] for x in fs), max((x[2] for x in fs), key=lambda b: sum(1 for x in fs if x[2] == b))]
            sigs[-1] = s
            key = f'{classes.name(t)} {i}'
            back = hints['sret'].get(key)
            if back:
                s[2] = {'n': 0, 'i': s[2] & 3 or 1, 'f': s[2] & 0xF0 or 16}[back]
            if key in hints['sargs']:                                       # nobody gives it more than that
                s[0] &= ~15 | (1 << hints['sargs'][key]) - 1
            hints['param']['FFFFFFFF'] = hints['slot'].get(key, {})
            return signature(-1, True, [0xFFFFFFFF, *who[:1]])
        W = {'w': ('int', 4, True, 's32'), 'f': ('float', 4), 'd': ('float', 8), 'u8': ('int', 1, False, 'u8'), 's8': ('int', 1, True, 's8'), 'u16': ('int', 2, False, 'u16'), 's16': ('int', 2, True, 's16')}
        size = {'w': 4, 'f': 4, 'd': 8, 'u8': 1, 's8': 1, 'u16': 2, 's16': 2}
        order, seen = [], set()

        def visit(t):
            if t in seen or t in seconds:
                return
            seen.add(t)
            if cs[t]['parent']:
                visit(cs[t]['parent'])
            for o in cs[t]['second']:
                if twin.get((t, o)):
                    visit(twin[t, o])
            order.append(t)
        # Second parents: the class whose table has the same functions, or one made up from the table.
        head = lambda x: classes.word(game, x - 8)
        words = lambda x: [int(a, 16) for a in cs[x]['slots']]
        seconds, twin, prefix = {u for c in cs.values() for u in c['second'].values()}, {}, {}
        line = lambda t: [t] + (line(cs[t]['parent']) if cs[t]['parent'] else [])
        for t, c in cs.items():
            for o, u in c['second'].items():
                if any(o in cs[x]['second'] for x in line(t)[1:]) or u not in cs:
                    continue
                best, most = c.get('seconds', {}).get(o), 0
                for x in cs if not best else ():
                    if x in seconds or head(int(x, 16)) or x == t or cs[x]['parent'] or x in line(t) or int(x, 16) in self.table or len(cs[x]['slots']) > len(cs[u]['slots']) + 1:
                        continue
                    pairs = list(zip(words(x), words(u)))
                    n = sum(a == b != 0 for a, b in pairs)
                    if n > most and all((not a) == (not b) for a, b in pairs) and n * 2 >= sum(a != 0 for a, _ in pairs):
                        best, most = x, n
                twin[t, o] = best
                if best:
                    prefix.update({x: 'sf' for x in line(best) if x not in line(t)})
        for t in cs:
            visit(t)
        self.of_class = collections.defaultdict(list)
        for f in self.everything:
            self.of_class[f['cls']].append(f)
        shifted = {x for u in seconds if u in cs for x in words(u)} - {x for t in cs if t not in seconds for x in words(t)}

        # Destructors that somebody recognized: their place in the table is one from the first class that has it.
        import names
        import translate
        unmakes, told, texts = {}, names.destructors(), translate.results()
        freed = f'    func_{int(CONFIG.get("free", "0"), 16):08X}(a0);'
        unmakes.update(CONFIG.get('destructors', {}))                       # a table's place whose function isn't in the game
        for t, c in cs.items():
            for i, a in enumerate(c['slots']):
                if (a in told or role.get(a) == 'dtor') and t not in seconds:
                    p = next(x for x in reversed(line(t)) if len(cs[x]['slots']) > i)
                    frees = i and i >= len(cs[cs[p]['parent']]['slots'] if cs[p]['parent'] else ()) + 1 and c['slots'][i - 1] == '00000000' and \
                        freed in texts.get(a, ('',))[-1].rstrip().split('\n')[-3:]
                    if (frees or i + 1 >= len(c['slots']) or c['slots'][i + 1] == '00000000') and not any(role.get(cs[p]['slots'][j]) == 'dtor' or unmakes.get(p) == j for j in (i - 1, i) if j >= 0):
                        unmakes[p] = i - 1 if frees else i

        def jump(a):
            w = classes.word(game, a)
            return a + 8 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000) * 4 if w >> 24 == 0xEA else None

        def moved(a, b, o):
            """Whether a does for the part of an object at o what b does for the whole."""
            if k['pairs'].get(f'{a:08X}') == f'{b:08X}':
                return True
            x, y = game.at.get(a), game.at.get(b)
            if not x or not y or x.thumb or y.thumb or x.size != y.size or x.size > 12:
                return False
            p, q = game.words(x), game.words(y)                             # a short one: the compiler put it in, with other offsets
            return p[1:] == q[1:] and p[0] >> 12 == q[0] >> 12 and p[0] >> 16 & 0xFFF in (0x590, 0x5D0) and (q[0] & 0xFFF) - (p[0] & 0xFFF) == o
        def through(a):
            """The compiler's own function in a second parent's table: it moves the object back and calls what the object's own table has in the place that is returned."""
            x = game.at.get(a)
            w = game.words(x) if x and not x.thumb and x.size == 12 else (0, 0, 0)
            r = w[0] >> 12 & 15
            return (w[1] & 0xFFF) // 4 if w[0] & 0xFFFF0000 == 0xE5300000 and w[1] & 0xFFFFF000 == 0xE5900000 | r << 16 | r << 12 and w[2] == 0xE12FFF10 | r else None

        def falls(a):
            """The compiler's own function that moves the object back and runs on into the real one, which comes right after it: that one's address."""
            x = game.at.get(a)
            w = [y for y in game.words(x) if y != 0xE1A00000] if x and not x.thumb and x.size <= 12 else ()
            return f'{a + x.size:08X}' if w and all(y & 0xFFFFF000 == 0xE2400000 for y in w) else None
        self.second_at, self.shared, self.linked = {}, set(), {}            # {function: (second parent, place)}; names that are a second parent's; functions with another name than its place
        self.mates = {}                                                     # (class, place): the (second parent, place) whose function it is
        self.same = {}                                                      # destructors that only jump to the real one
        for a, r in role.items():
            if r == 'dtor' and (b := jump(int(a, 16))) and role.get(f'{b:08X}') == r and k['of'].get(f'{b:08X}') == k['of'].get(a):
                self.same[int(a, 16)] = b
        self.thunks = {}                                                    # the compiler's own: they move the object back and jump on
        for a in shifted:
            if a in game.at and game.at[a].size == 8 and classes.word(game, a) & 0xFFFFF000 == 0xE2400000 and (b := jump(a + 4)):
                self.thunks[a] = b
        for c in cs.values():
            for u in c['second'].values():
                for a in words(u) if u in cs else ():
                    if (i := through(a)) is not None and i < len(c['slots']) and int(c['slots'][i], 16):
                        self.thunks.setdefault(a, int(c['slots'][i], 16))
                    elif falls(a) in c['slots']:
                        self.thunks[a] = int(falls(a), 16)
        import translate
        free = f'func_{int(CONFIG.get("free", "0"), 16):08X}(a0);'
        for a, v in translate.results().items():                            # whole destructors that free the object after, and those that only set tables
            a, ls = int(a, 16), v[3].split('\n')[2:-1] if v[3] else []
            ls = [s.strip() for s in ls if s.strip() and not s.strip().startswith(('s32 a0 = (s32)p0', 'return'))]
            if not 0 < len(ls) < 8:
                continue
            m = re.fullmatch(r'func_([0-9A-F]{8})\(a0(?: - 0x[0-9A-F]+)?\);', ls[0 if len(ls) == 2 and ls[1] == free else -1])
            if m and role.get(m[1]) == 'dtor' and (len(ls) == 2 and ls[1] == free or a in shifted and ' - ' in m[0] and
                                                   all(re.fullmatch(r'field<s32>\(a0, -?(0x)?[0-9A-F]+\) = 0x[0-9A-F]{6};', s) for s in ls[:-1])):
                self.thunks[a] = int(m[1], 16)
                role.pop(f'{a:08X}', None)
        for n, s in hints['structs'].items():                               # objects without a table, from tools/structs.py
            self.classes[n] = {'size': s['size'], 'bases': [], 'fields': [(o, f'unk{o:X}', t, z) for o, t, z in s['fields']], 'methods': [], 'file': '', 'table': None}
            self._slots[n] = []
            self.made.add(n)
        for t in order:
            if int(t, 16) in self.table:
                continue
            c, n = cs[t], classes.name(t)
            up = c['parent']
            more = []
            for o, u in c['second'].items():
                if (t, o) in twin:
                    b = twin[t, o]
                    if b:
                        b = self.table.get(int(b, 16)) or classes.name(b)
                    else:                                                   # nothing but its table is known
                        b = f'{n}_{o}'
                        self.of_class[b], self.classes[b] = [], {'size': 4, 'bases': [], 'fields': [], 'methods': [], 'file': '', 'table': None}
                        self._slots[b] = []
                        for i, a in enumerate(cs[u]['slots']):
                            if self._slots[b] and self._slots[b][-1][2] == 'dtor':
                                self._slots[b].append(('~' + b, b, 'delete', ()))
                                continue
                            f = {'m': '', 'name': f'sf{4 * i:02X}_{o}', 'cls': b, 'ps': [], 'ret': ('void',), 'static': False, 'virtual': True, 'kind': '', 'const': False, 'inline': False,
                                 'variadic': False, 'file': ''}
                            if role.get(a) == 'dtor':
                                f.update(name='~' + b, kind='dtor', inline=True)
                            self.of_class[b].append(f)
                            self.everything.append(f)
                            self.first[b, i] = f
                            self._slots[b].append((f['name'], b, f['kind'], ()))
                        self.made.add(b)
                    more.append((int(o, 16), b))
            un = self.table.get(int(up, 16), classes.name(up)) if up else None
            start, stop = (reach(up) if up else 4), reach(t)
            bases = [[un, start]] if up else []
            for o, b in sorted(more):
                if o != sum(s for _, s in bases):                           # what lies between is not known
                    if not bases or o < start or up and self.made.isdisjoint([un]):
                        continue
                    last = bases[-1]
                    last[1] += o - sum(s for _, s in bases)
                    self.classes[last[0]]['size'] = last[1]
                bases.append([b, self.classes[b]['size']])
                start = o + self.classes[b]['size']
            stop = max(stop, start)
            uses = collections.defaultdict(dict)
            for x in [t] + self.below(t, cs):
                for key, cnt in cs[x]['fields'].items():
                    o, s = key.split()
                    o = int(o, 16)
                    if start <= o < stop:
                        uses[o][s] = uses[o].get(s, 0) + cnt
            for o in list(uses):                                            # a byte that is only stored: signed or not, who knows
                for s, both in (('b', ('u8', 's8')), ('h', ('u16', 's16'))):
                    if (cnt := uses[o].pop(s, 0)) and not any(q in uses[o] for q in both):
                        uses[o][both[0]] = cnt
                uses[o] = {s: cnt for s, cnt in uses[o].items() if s in size}
                if not uses[o]:
                    del uses[o]
            fields, at = [], start
            named = {int(x, 16): self.at[int(a, 16)]['cls'] for x, a in c.get('members', {}).items() if int(a, 16) in self.at}
            for o in [o for o, m in named.items() if m == 'StateMachineBase' and o + 0x24 <= stop and not any(o < x < o + 0x24 for x in named)]:
                named[o] = self.machine(self.owner(t, cs) or n)
            lies = hints['embeds'].get(n, {})
            for o in sorted(set(uses) | set(named) | set(lies) | {int(x, 16) for x in c['parts']} | {int(x, 16) for x in c['also']}):
                if o < at or o >= stop:
                    continue
                p = c['parts'].get(f'{o:X}')
                if o in named and o + self.classes[named[o]]['size'] <= stop:
                    fields.append((o, f'unk{o:X}' if '<' not in named[o] or any(f[1] == 'mStateMachine' for f in fields) else 'mStateMachine', ('class', named[o]), self.classes[named[o]]['size']))
                    at = o + self.classes[named[o]]['size']
                elif o in lies and not p and o + lies[o][1] <= stop:
                    fields.append((o, f'unk{o:X}', *lies[o]))
                    at = o + lies[o][1]
                elif p and o + reach(p) <= stop and p != t:
                    pn = self.table.get(int(p, 16), classes.name(p))
                    fields.append((o, f'unk{o:X}', ('class', pn), reach(p)))
                    at = o + reach(p)
                elif o in uses:
                    s = max(uses[o], key=lambda s: (uses[o][s], size[s]))
                    h = hints['field'].get(n, {}).get(o)
                    s = 'f' if s == 'w' and 'f' in uses[o] and not h else s
                    fields.append((o, f'unk{o:X}', h if h and s == 'w' else W[s], size[s]))
                    at = o + size[s]
            pslots = self.slots(un) if un else []
            slots = list(pslots)
            own = self.of_class[n]

            def add(name, a, kind='', virtual=False, ps=None, ret=None):
                qs, r = signature(a) if ps is None else (ps, ret)
                if kind == 'dtor':
                    qs = []
                if kind and (f := next((f for f in own if f['kind'] == kind and [p[1] for p in f['ps']] == [p[1] for p in qs]), None)):
                    if kind == 'dtor' and a in game.at:                     # the same again: a copy
                        self.at[a] = f
                        self.same[a] = next(x for x, g in self.at.items() if g is f)
                        return f
                    name, kind = f'func_{a:08X}', ''
                f = {'m': '', 'name': name, 'cls': n, 'ps': qs, 'ret': ('void',) if kind else r, 'static': False, 'virtual': virtual, 'kind': kind, 'const': False,
                     'inline': False, 'variadic': False, 'file': ''}
                own.append(f)
                self.everything.append(f)
                if a and a in game.at:
                    a = self.same.get(a, a) if kind == 'dtor' else a
                    self.at.setdefault(a, f)
                    for x, y in self.same.items() if kind == 'dtor' else ():
                        if y == a:
                            self.at.setdefault(x, f)
                return f
            # What it does in its second parents' places, and which of its own functions that is.
            theirs, mate, left, twice = [], {}, set(), {}
            for o, u in c['second'].items():
                b = next((b for q, b in more if q == int(o, 16)), None) or (self.second(un).get(int(o, 16)) if un else None)
                from_ = next((cs[x]['second'][o] for x in line(t)[1:] if o in cs[x]['second']), None) or twin.get((t, o))
                was = words(from_) if from_ in cs else []
                for i, a in enumerate(words(u) if u in cs and b else ()):
                    f = self.first.get((b, i)) or (next((f for f in self.of_class[b] if f['kind'] == 'dtor'), None) if i < len(self.slots(b)) and self.slots(b)[i][2] == 'dtor' else None)
                    h = self.at.get(a) if a and a in game.at and game.at[a].size == 4 else None
                    if h and f and h['cls'] and h['cls'] != n and h['name'] == f['name']:           # an empty function of the parent's own
                        continue
                    if a and f and a in game.at and (i >= len(was) or was[i] != a):
                        theirs.append((a, f, int(o, 16)))
                        self.second_at[a] = b, i
            fresh = range(len(pslots), len(c['slots']))
            at_ = c.get('says_at', 0)
            says = ({at_: 'getRuntimeTypeInfo'} if older else {at_: 'checkDerivedRuntimeTypeInfo', at_ + 1: 'getRuntimeTypeInfo'}) if t in k['types'] or t in roots else {}
            for a, f, o in theirs:
                if f['kind'] == 'dtor':
                    continue
                i = i if (i := through(a)) is not None and i < len(c['slots']) else c['slots'].index(falls(a)) if falls(a) in c['slots'] else next((i for i, s in enumerate(c['slots']) if s != '00000000' and moved(a, int(s, 16), o)), None)
                if i is not None and i in fresh:
                    mate[i] = f
                elif i is not None:
                    twice[a] = i                                            # a function of both parents: the first one's place has it
            holes = [i for i in fresh if c['slots'][i] == '00000000' and i not in mate and not game.u32(int(t, 16) + 4 * i)]      # what is only declared has a word there
            def placed(a, name):
                """Whether it has its place in the first parent's table already. Made-up names can be the same by chance."""
                return any(s[0] == name and (not re.fullmatch(r'[vs]f[0-9A-F]+', name) or s[1] not in self.made or any(self.mates.get((b, i)) == self.second_at[a] for b in [un, *self.bases(un)])) for i, s in enumerate(pslots))
            rest = [(a, f, o) for a, f, o in theirs if f['kind'] != 'dtor' and a not in twice and not any(g is f for g in mate.values()) and not placed(a, f['name'])]
            rest.sort(key=lambda x: sum(f'{x[0]:08X}' in cs[u]['slots'] for u in seconds if u in cs) > 6)       # one that many have is the parent's own
            mate.update(zip(holes, [f for _, f, _ in rest]))
            left = {(o, f['name']) for _, f, o in rest[len(holes):]}
            for i, a in enumerate(c['slots']):
                v = int(a, 16)
                if i < len(pslots):
                    m, owner, kind, ps = pslots[i]
                    if v and k['of'].get(a) == t:
                        base = next((f for f in self.of_class[owner] if f['name'] == m and [p[1] for p in f['ps']] == list(ps)), None) if owner not in self.made else self.first.get((owner, i))
                        if kind == 'dtor' or role.get(a) == 'dtor':
                            add('~' + n, v, 'dtor')
                        elif kind != 'delete':
                            f = self.first[n, i] = add(m, v, '', True, base['ps'] if base else None, base['ret'] if base else None)
                            if base and base['const']:
                                f.update({x: base[x] for x in ('const', 'inline', 'fixed') if x in base})
                            slots[i] = (m, n, '', ps)
                    continue
                if slots and slots[-1][2] == 'dtor':
                    slots.append(('~' + n, n, 'delete', ()))
                    continue
                if (role.get(a) == 'dtor' or unmakes.get(t) == i) and not any(s[2] == 'dtor' for s in slots):
                    if not v and i + 1 < len(c['slots']) and role.get(c['slots'][i + 1]) == 'dtor':        # only the one that frees the object, too, is in the game
                        a = c['slots'][i + 1]
                        v = int(a, 16)
                    f = add('~' + n, v if k['of'].get(a) == t else 0, 'dtor')
                    slots.append(('~' + n, n, 'dtor', ()))
                    continue
                g = mate.get(i)
                if g and (b := next(((b, j) for (b, j), h in self.first.items() if h is g), None)):
                    self.mates[n, i] = b
                if g:                                                       # a second parent's, which this class has its own of
                    name = g['name']
                    if any(s[0] == name for s in slots):                    # a made-up one that the first parent has, too
                        name = f'{name}_{next((o for _, h, o in theirs if h is g), 0):X}'
                    self.shared.add((n, name))
                    f = add(name, v, '', True, g['ps'], g['ret'])
                    if name != g['name'] and (n, i) in self.mates:
                        self.linked.setdefault(self.mates[n, i], []).append(f)
                elif i in says:
                    f = add(says[i], v if k['of'].get(a) == t else 0, '', True, [('typeInfo', INFO)] if says[i][0] == 'c' else [], ('int', 1, False, 'bool') if says[i][0] == 'c' else INFO)
                    f.update(const=True, inline=True, fixed=[True])
                else:
                    f = add(f'{prefix.get(t, "vf")}{4 * i:02X}', v if k['of'].get(a) == t else 0, '', True, *widest(t, i))
                self.first[n, i] = f
                slots.append((f['name'], n, '', tuple(p[1] for p in f['ps'])))
            for a, f, o in theirs:
                name, up_ = f['name'], [n, *self.bases(un), un] if un else [n]
                there = any(s[0] == name for s in slots)
                if f['kind'] != 'dtor' and there and not any((x, name) in self.shared for x in up_):       # both parents have one of that name, but it isn't the same
                    name = f'{name}_{o:X}'
                g = next((g for g in own if g['kind'] == 'dtor' or g['name'] == name and g['virtual'] if (g['kind'] == 'dtor') == (f['kind'] == 'dtor')), None)
                if a in twice:
                    g = self.at.get(int(c['slots'][twice[a]], 16))
                elif not g and f['kind'] != 'dtor' and (o, f['name']) not in left:
                    g = add(name, 0, '', True, f['ps'], f['ret'])
                    self.shared.add((n, name))
                if g and a not in self.at:
                    if name != f['name']:
                        self.linked.setdefault(self.second_at[a], []).append(g)
                    self.at[a] = g = {**g, 'shift': o}                      # it gets the address of that part of its object
                    if name != f['name']:
                        self.linked[self.second_at[a]].append(g)
                    self.everything.append(g)
            for a in [x for x, c in k['alone'].items() if c == t]:
                self.at[int(a, 16)] = {'m': '', 'name': f'func_{a}', 'cls': '', 'ps': [('typeInfo', INFO)], 'ret': ('int', 1, False, 'bool'), 'fixed': [True], 'static': True, 'virtual': False,
                                       'kind': '', 'const': False, 'inline': False, 'variadic': False, 'file': '', 'made': True, 'asks': n}
            for a in k['copies'].get(t, ()):                                  # the compiler's own, for every place that asks a class directly
                if f := next((f for f in own if f['name'] == 'checkDerivedRuntimeTypeInfo'), None):
                    self.at[int(a, 16)] = f
            for a in mine[t]:
                v = int(a, 16)
                if v in self.at or v in shifted:
                    continue
                r = role.get(a)
                s = k['states'].get(a)
                m = s[1] + s[2] if s and s[0] == t else f'func_{a}'
                if any(f['name'] == m for f in self.of_class[n]):
                    m += f'_{a}'
                add(n if r == 'ctor' else '~' + n if r == 'dtor' else m, v, r or '', False, *(self.state_function(s[1]) if s and s[0] == t and not r else ()))
            self.made.add(n)
            self.classes[n] = {'size': stop, 'bases': bases, 'says': (rtti.base(k, t) and (names.renamed(classes.name(rtti.base(k, t))) if t in CONFIG.get('parents', {}) else un) or '') if t in k['types'] else names.renamed(classes.name(k['classes'][said[t]]['parent'])) if t in said else None, 'inside': c['inside'], 'fields': fields, 'methods': [], 'file': '', 'table': t}
            self._slots[n] = slots

        for a in game.at:                                                   # and every other function
            if a not in self.at and not game.at[a].thumb:
                qs, r = signature(a, False)
                if sigs.get(a) and sigs[a][2] & ~19 and (sigs[a][2] & 15 or sigs[a][2] >> 4 not in MANY):
                    continue                                                # more than one thing comes back
                self.at[a] = {'m': '', 'name': f'func_{a:08X}', 'cls': '', 'ps': qs, 'ret': r, 'static': True, 'virtual': False, 'kind': '', 'const': False, 'inline': False,
                              'variadic': False, 'file': '', 'made': True}
        import translate
        for a in translate.thumb():
            if a not in self.at:
                self.at[a] = {'m': '', 'name': f'func_{a:08X}', 'cls': '', 'ps': [], 'ret': ('int', 4, True, 's32'), 'static': True, 'virtual': False, 'kind': '', 'const': False, 'inline': False,
                              'variadic': False, 'file': '', 'made': True}
        for a, t in hints['var'].items():
            if a not in self.vars:
                self.vars[a] = (f'data_{a:08X}', t, 4)
                self.made_vars.add(a)
        for t, kind, state, i in (*state_rows()[0].values(), *(x for x in state_rows()[1].values() if x[0] not in {y[0] for y in state_rows()[0].values()})):     # the actors' states by name
            n = t and (self.table.get(int(t, 16)) or classes.name(t))
            if n in self.made and state:
                self.states.setdefault(n, {})[i] = 'cState_' + state
        self.states = {n: s for n, s in self.states.items() if len(set(s.values())) == len(s)}
        for n, s in self.states.items():
            self.enums[f'{n}::State'] = {str(i): f'{n}::{x}' for i, x in s.items()}
        for a, t in k.get('objects', {}).items():                               # small objects without a name: they go by their class
            n = self.table.get(int(t, 16)) or classes.name(t)
            if n in self.classes and int(a, 16) >= RODATA:
                self.vars[int(a, 16)] = ('s' + n.split('::')[-1] if n[:2] != 'C_' else f'data_{a}', ('class', n), 4)
                self.made_vars.add(int(a, 16))
        if 'actor_ids' in CONFIG:                                           # a number for each kind of actor, one after the other
            many = collections.Counter(x['name'] for x in k['actors'])
            for x in k['actors']:
                a = int(CONFIG['actor_ids'], 16) + 4 * x['id']
                self.vars[a] = f'cActorId_{x["name"]}' if x['name'] and many[x['name']] == 1 else f'cActorId_{x["name"]}{x["id"]}', ('int', 4, True, 's32'), 4
                self.made_vars.add(a)
        import names
        self.flags()
        names.apply(self)
        for a, o in rtti.known().get('derives', {}).items():                 # the older kind's own functions
            self.at[int(a, 16)] = {'m': '', 'name': f'func_{a}', 'cls': '', 'ps': [('typeInfo', ('ptr', ('class', 'sead::RuntimeTypeInfo::Interface'))), ('other', ('ptr', ('class', 'sead::RuntimeTypeInfo::Interface')))],
                                   'ret': ('int', 1, False, 'bool'), 'fixed': [True, True], 'static': True, 'virtual': False, 'kind': '', 'const': False, 'inline': False, 'variadic': False,
                                   'file': '', 'made': True, 'derives': next((self.table.get(int(t, 16)) or names.renamed(classes.name(t)) for t, x in k['types'].items() if x == o), '')}
        self.unmakers = {int(a, 16): next(f for f in self.of_class[c] if f['kind'] == 'dtor') for a, c in CONFIG.get('unmakers', {}).items()}       # all that an inline destructor does
        self.states_of_nobody()
        has = {id(f) for f in self.at.values()}
        for a, f in list(self.at.items()):                                  # somebody has said whose it is: it stands in that class's table
            if f['cls'] in self.made and not f['virtual'] and not f['kind']:
                g = next((g for g in self.of_class[f['cls']] if g['virtual'] and g['name'] == f['name'] and id(g) not in has and [t for _, t in g['ps']] == [t for _, t in f['ps']]), None)
                if g:
                    self.at[a] = g
                    self.of_class[f['cls']] = [x for x in self.of_class[f['cls']] if x is not f]
                else:
                    self.overrides(a, f)
        self.arrays()
        self.grow()
        self.settle()
        self.parents_own()
        for t, n in names.hosts().items():
            for a in cs.get(t, {'slots': ()})['slots']:
                if int(a, 16) in game.at and k['of'].get(a) == t and n in self.classes:
                    self.hosts[int(a, 16)] = n
        for f in {id(f): f for f in [*self.everything, *self.at.values()]}.values():        # a::B::B and a::B::~B
            if f['kind'] and '::' in f['name'] and '<' not in f['name'] and f['cls'] in self.made:
                f['name'] = '~' * (f['kind'] == 'dtor') + f['name'].split('::')[-1]
        if os.path.exists(ROOT + '/build/vars.json'):                       # tools/sources.py: variables that not all see the same way
            for x, t in json.load(open(ROOT + '/build/vars.json')).items():
                if int(x, 16) not in self.vars:
                    self.vars[int(x, 16)] = f'data_{x}', names.INTS[t], names.INTS[t][1]
                    self.made_vars.add(int(x, 16))
        self.var_starts = sorted(self.vars)

    def overrides(self, a, f):
        """Somebody gave a class a function that has the name of a virtual one of its parents: it is that one, unless the class's table says no."""
        ps = tuple(t for _, t in f['ps'])
        i = next((i for i, (m, _, kind, qs) in enumerate(self.slots(f['cls'])) if kind == '' and m == f['name'] and tup(qs) == tup(ps)), None)
        if i is None or f['static']:
            return
        t = self.classes[f['cls']].get('table')
        t = int(t, 16) if isinstance(t, str) else t or next((x for x, n in self.table.items() if n == f['cls']), None)
        if t and t < RODATA_END and int.from_bytes(the_game().bytes(t + 4 * i, 4), 'little') not in (0, a):
            return
        base = next((g for c in self.bases(f['cls']) for g in self.of_class[c] if g['virtual'] and g['name'] == f['name'] and [t for _, t in g['ps']] == [t for _, t in f['ps']]), None)
        f['virtual'] = True
        if base:
            f.update(ret=base['ret'], const=base['const'])
        if f['cls'] in self._slots:
            self._slots[f['cls']][i] = f['name'], f['cls'], '', ps
        self.first[f['cls'], i] = f

    @functools.cached_property
    def deletes(self):
        """Destructors that free the object at their end."""
        import translate
        texts, freed = translate.results(), f'    func_{int(CONFIG.get("free", "0"), 16):08X}(a0);'
        return {a for a, f in self.at.items() if f['kind'] == 'dtor' and freed in texts.get(f'{a:08X}', ('',))[-1].rstrip().split('\n')[-3:]}

    @functools.cached_property
    def freeing(self):
        """{address: class} of the destructors that only call the real one and free the object, known by their place in the table."""
        out = {}
        for n, d in self.classes.items():
            ss = self.slots(n) if re.fullmatch('[0-9A-F]{8}', d.get('table') or '') else ()
            for i in range(1, len(ss)):
                if ss[i][0][:1] == '~' == ss[i - 1][0][:1] and (a := in_table(self, n, i)) and a not in self.deletes and a in the_game().at and the_game().at[a].size in (4, 12, 16, 20) \
                        and (self.at.get(a) or {'name': 'func_'})['name'].startswith('func_'):
                    out[a] = n
        return out

    def parents_own(self):
        """A virtual function that stands in a parent's table, too, is the parent's."""
        where = {id(f): a for a, f in self.at.items() if a not in self.same}
        self.moved = {}                                                     # {address: what has been done, or what stands in the way}
        for n in sorted((c for c in self.made if self.classes[c].get('table')), key=lambda c: len(self.bases(c))):
            for i, (name, owner, kind, types) in enumerate(self.slots(n)):
                f = next((f for f in self.of_class[n] if f['name'] == name and [p[1] for p in f['ps']] == list(types)), None) if owner == n and not kind else None
                a = in_table(self, n, i) if f and id(f) not in where else None
                o = self.at.get(a)
                if not o or o['kind'] or o['cls'] not in self.made or n not in self.bases(o['cls']) or where.get(id(o)) != a:
                    continue
                old, theirs = o['cls'], self.slots(o['cls'])
                if i >= len(theirs) or theirs[i][:2] != (o['name'], old):
                    continue
                if o['name'] != name or [p[1] for p in o['ps']] != list(types):
                    self.moved[a] = f'{n}::{name} is declared otherwise than {old}::{o["name"]}, which stands in its table'
                    continue
                self.of_class[old] = [x for x in self.of_class[old] if x is not o]
                self.of_class[n] = [o if x is f else x for x in self.of_class[n]]
                self.everything[:] = [x for x in self.everything if x is not f]
                o['cls'] = n
                for c in self.made:
                    s = self._slots.get(c)
                    if s and i < len(s) and tuple(s[i][:2]) == (name, old):
                        s[i] = (name, n, *s[i][2:])
                self.first.pop((old, i), None)
                self.first[n, i] = o
                self.moved[a] = f'{n}::{name}, not {old}'

    @functools.cached_property
    def where(self):
        return {id(f): a for a, f in self.at.items() if a not in self.same}

    def arrays(self):
        """Arrays of objects, from tools/arrays.py: what the compiler's helper for them got. What somebody has named stays."""
        said, helpers = self.__dict__.setdefault('said_fields', set()), {f'S_{int(v, 16):08X}' for k, v in CONFIG.items() if k.startswith('vec_')}
        for n in self.made:                                                 # all of them are no one struct
            d = self.classes[n]
            if any(f[2] == ('class', h) and (n, f[0]) not in said for f in d['fields'] for h in helpers):
                d['fields'] = [f for f in d['fields'] if f[2][0] != 'class' or f[2][1] not in helpers or (n, f[0]) in said]
        if not os.path.exists(ROOT + '/build/arrays.json'):
            return
        import names
        for a, off, by, size, many in json.load(open(ROOT + '/build/arrays.json')):
            f, g = self.at.get(int(a, 16)), self.at.get(int(by, 16))
            if not f or not g:
                continue
            c = f['cls'] if f['cls'] and not f['static'] else f['ps'][0][1][1][1] if f['ps'] and f['ps'][0][1][0] == 'ptr' and f['ps'][0][1][1][0] == 'class' else None
            t = ('class', g['cls']) if g['cls'] and not g['static'] else g['ps'][0][1][1] if g['ps'] and g['ps'][0][1][0] == 'ptr' else None
            if t and t[0] == 'class' and t[1] in self.made and self.size(t) != size:    # one lies next to the other: that is how long it is
                try:
                    names.shorter(self, t[1], size)
                except names.Bad:
                    pass
            if c not in self.made or not t or self.size(t) != size or t == ('class', c):
                continue
            if t[0] == 'class' and not g['kind'] and g['name'].startswith('func_') and t[1] in self.made and not any(x['kind'] == 'ctor' and not x['ps'] for x in self.of_class[t[1]]):
                if g in self.of_class.get(g['cls'], ()):                    # it makes the elements: that is what a constructor is
                    self.of_class[g['cls']].remove(g)
                g.pop('made', None)
                g.update(name=t[1].split('::')[-1], cls=t[1], ps=[], fixed=[], ret=('void',), static=False, virtual=False, kind='ctor')
                self.of_class[t[1]].append(g)
                if not any(x is g for x in self.everything):
                    self.everything.append(g)
            t, end = ('array', t, many), off + size * many
            d = self.classes[c]
            if any(x[0] < end and off < x[0] + x[3] and ((c, x[0]) in said or x[2] == t) for x in d['fields']):
                continue
            had = d['fields']
            try:
                names.field(self, c, off, t, f'unk{off:X}')
                said.discard((c, off))
            except names.Bad:
                d['fields'] = had

    def flags(self):
        """What tools/flags.py found to be true or false."""
        import names
        new, bool_ = names.classes(), ('int', 1, False, 'bool')
        for kind, key, what in json.load(open(FLAGS)) if os.path.exists(FLAGS) else ():
            if kind == 'param':
                f = self.at.get(int(key, 16))
                if f and re.match('func_|[A-Z]_[0-9A-F]{8}$', f['name']) and not f['file'] and not f['virtual']:
                    f['ps'] = [(n, bool_ if n == what and t[0] == 'int' and t[1] in (1, 4) else t) for n, t in f['ps']]
            elif kind == 'field':
                if d := self.classes.get(new.get(key, key)):
                    d['fields'] = [(o, n, bool_, z) if o == what and z == 1 and n[:3] == 'unk' and t[0] == 'int' else (o, n, t, z) for o, n, t, z in d['fields']]
            elif int(key, 16) not in self.vars or int(key, 16) in self.made_vars and self.vars[int(key, 16)][1][0] == 'int':
                self.vars[int(key, 16)] = f'data_{key}', bool_, 1
                self.made_vars.add(int(key, 16))

    def grow(self):
        """A parent that got longer moves the beginning of its children's own fields."""
        done = set()

        def one(n):
            if n in done or n not in self.made:
                return
            done.add(n)
            d = self.classes[n]
            for b, _ in d['bases']:
                one(b)
            if d['bases'] and d['bases'][-1][0] in self.made and (size := self.classes[d['bases'][-1][0]]['size']) > d['bases'][-1][1]:
                d['bases'][-1] = [d['bases'][-1][0], size]
                start = sum(s for _, s in d['bases'])
                d['fields'] = [f for f in d['fields'] if f[0] >= start]
                d['size'] = max(d['size'], start)
        for n in list(self.made):
            one(n)

    def settle(self):
        """A class whose size became known later: what holds it reaches further, or less far, than when its line was read."""
        self.clash = []
        for _ in range(6):
            some = False
            for n in self.made:
                d = self.classes[n]
                if not any(f[2][0] in ('class', 'array') for f in d['fields']):
                    continue
                fields = sorted(d['fields'], key=lambda f: f[0])
                for i, (o, name, t, z) in enumerate(fields):
                    if t[0] not in ('class', 'array') or not (now := self.size(t)) or now == z:
                        continue
                    if f_ := [f for f in fields[i + 1:] if f[0] < o + now]:     # what nobody has named is a part of it
                        if all(re.fullmatch(r'unk[0-9A-F]+', f[1]) for f in f_):
                            fields = fields[:i] + [(o, name, t, now)] + [f for f in fields[i + 1:] if f[0] >= o + now]
                            some = True
                            break
                    end = fields[i + 1][0] if i + 1 < len(fields) else None
                    if end is not None and o + now > end:
                        self.clash.append((n, name, z, now, end - o))
                        if t[0] == 'array' and (one := self.size(t[1])) and (end - o) // one > 1:
                            t = ('array', t[1], (end - o) // one)
                            now = self.size(t)
                        else:
                            continue
                    fields[i] = (o, name, t, now)
                    some = True
                if some:
                    d['fields'] = fields
                    if fields:
                        d['size'] = max(d['size'] or 0, fields[-1][0] + fields[-1][3])
            if not some:
                break

    stock = ()

    def words(self):
        """The names of global variables, which no local may have."""
        if not hasattr(self, '_words') or self._words[0] != len(self.vars):
            self._words = len(self.vars), {v[0].split('::')[-1] for v in self.vars.values()}
        return self._words[1]

    def functions_of(self, n):
        return [*self.of_class.get(n, ()), *(f for f in self.stock if f['cls'] == n)]

    def overloaded(self, f):
        """Whether another function has the same name, so that its address needs a type."""
        if '_names' not in self.__dict__:
            self._names = collections.Counter((g['cls'], g['name']) for g in self.at.values())
        return self._names[f['cls'], f['name']] > 1

    def instance(self, n):
        """Makes a class of one of the headers' templates known."""
        if n in self.classes:
            return True
        self.stock = self.stock or []
        if m := re.fullmatch(r'sead::(W?)(FixedSafeString|FixedSafeStringBase|FormatFixedSafeString)<(\d+)>', n):
            wide, count = m[1], int(m[3])
            size = 12 + (count * (2 if wide else 1) + 3 & ~3)
            like = {'methods': [], 'file': 'System/SafeString.hpp', 'table': None, 'size': size}
            self.stock.append({'m': '', 'name': wide + m[2], 'cls': n, 'ps': [], 'ret': ('void',), 'static': False, 'virtual': False, 'kind': 'ctor', 'const': False, 'inline': True, 'variadic': False,
                               'file': 'System/SafeString.hpp', 'fixed': []})
            if m[2][:2] == 'Fo':
                self.instance(f'sead::{wide}FixedSafeStringBase<{count}>')
                self.classes[n] = {**like, 'bases': [[f'sead::{wide}FixedSafeStringBase<{count}>', size]], 'fields': []}
                return True
            ch = ('int', 2, False, 'char16') if wide else ('int', 1, False, 'char')
            self.classes[n] = {**like, 'bases': [[f'sead::{wide}BufferedSafeString', 12]], 'fields': [(12, 'mBuffer', ('array', ch, count), count * ch[1])]}
            return True
        if (m := re.fullmatch(r'sead::PtrArray<([\w:]+)>', n)) and (m[1] in self.classes or m[1] in ('f32', 's32', 'u8')):
            t = ('class', m[1]) if m[1] in self.classes else {'f32': ('float', 4), 's32': ('int', 4, True, 's32'), 'u8': ('int', 1, False, 'u8')}[m[1]]
            self.classes[n] = {'size': 12, 'bases': [['sead::PtrArrayImpl', 12]], 'methods': [], 'file': 'System/Container.hpp', 'table': None,
                               'fields': [(8, 'ptrs()', ('ptr', ('ptr', t)), 4)]}
            self._slots[n] = []
            return True
        if (m := re.fullmatch(r'sead::Buffer<([\w:]+)>', n)) and (m[1] in self.classes or m[1] in ('f32', 's32', 'u8')):
            t = ('class', m[1]) if m[1] in self.classes else {'f32': ('float', 4), 's32': ('int', 4, True, 's32'), 'u8': ('int', 1, False, 'u8')}[m[1]]
            self.classes[n] = {'size': 8, 'bases': [], 'methods': [], 'file': 'System/Container.hpp', 'table': None,
                               'fields': [(0, 'mSize', ('int', 4, True, 's32'), 4), (4, 'mBuffer', ('ptr', t), 4)]}
            self._slots[n] = []
            return True
        if (m := re.fullmatch(r'StateMachine<(\w+)>', n)) and m[1] in self.classes:
            return bool(self.machine(m[1]))
        return False

    def machine(self, n):
        """A class's kind of state machine."""
        m = f'StateMachine<{n}>'
        if m not in self.classes:
            of = lambda x: ('ptr', ('other', f'{m}::{x}', 8))
            self.classes[m] = {'size': 0x24, 'bases': [['StateMachineBase', 0x14]], 'methods': [], 'file': 'System/StateMachine.hpp', 'table': None,
                               'fields': [(0x14, 'mOwner', ('ptr', ('class', n)), 4), (0x18, 'mEnter', of('Enter'), 4), (0x1C, 'mExecute', of('Execute'), 4), (0x20, 'mExit', of('Exit'), 4)]}
            self._slots[m] = []
        return m

    def owner(self, t, cs):
        """The one class that sets up the states of a parent's machine: the parent is a template made for it."""
        import classes
        who = {r[0] for rows in state_rows() for r in rows.values()}
        below = [x for x in self.below(t, cs) if x in who] if t not in who else []
        return (self.table.get(int(below[0], 16)) or classes.name(below[0])) if len(below) == 1 else None

    def states_of_nobody(self):
        """A function that a machine has for a state belongs to the machine's owner, though nothing else said so."""
        import classes
        import names
        p = ROOT + '/build/machines_more.json'
        for t, at in json.load(open(p)) if os.path.exists(p) else ():
            n = self.table.get(int(t, 16)) or names.renamed(classes.name(t))
            if n in self.made and not any(o <= at < o + s for b, s, o in self.parts_of(n)) and not any(f[0] <= at < f[0] + f[3] and f[2][0] == 'class' for f in self.classes[n]['fields']):
                try:
                    names.field(self, n, at, ('class', self.machine(n)), 'mStateMachine' if not any(f[1] == 'mStateMachine' for f in self.classes[n]['fields']) else f'unk{at:X}')
                except (names.Bad, KeyError, ValueError):
                    pass
        for a, (t, kind, state, _) in (*state_rows()[0].items(), *state_rows()[1].items()):
            f, n = self.at.get(int(a, 16)), t and (self.table.get(int(t, 16)) or names.renamed(classes.name(t)))
            if f and f['static'] and f['cls'] == n and not f['ps']:         # it only doesn't look at its object
                f['static'] = False
                continue
            if f and f['cls'] and f['cls'] == n and not f['static'] and not f['virtual'] and not f['kind'] and len(f['ps']) != len(self.state_function(kind)[0]):
                f.update(ps=self.state_function(kind)[0], ret=('void',))    # it is called with nothing else
                continue
            if not f or f['cls'] or f['kind'] or f['virtual'] or n not in self.made:
                continue
            what = f['name'][:1].lower() + f['name'][1:] if not f['name'].startswith('func_') else kind + state
            if any(g['name'] == what for g in self.of_class[n]):
                what += f'_{a}'
            f.update(name=what, cls=n, static=False, ps=self.state_function(kind)[0], ret=('void',))
            f.pop('made', None)
            self.of_class[n].append(f)

    def parts_of(self, n):
        at = 0
        for b, size in self.classes[n]['bases']:
            yield b, size, at
            at += size

    @staticmethod
    def state_function(kind):
        return ([('next', ('int', 4, True, 's32'))] if kind == 'exit' else []), ('void',)

    _below = {}

    @staticmethod
    def below(t, cs):
        if t in Decl._below:
            return Decl._below[t]
        kids = Decl.kids(cs)
        out, todo = [], list(kids[t])
        while todo:
            x = todo.pop()
            out.append(x)
            todo += kids[x]
        Decl._below[t] = out
        return out

    @staticmethod
    def kids(cs):
        if not hasattr(Decl, '_kids'):
            Decl._kids = collections.defaultdict(list)
            for t, c in cs.items():
                Decl._kids[c['parent']].append(t)
        return Decl._kids

    def size(self, t):
        k = t[0]
        return t[1] if k in ('int', 'float') else 4 if k in ('ptr', 'ref') else self.classes.get(t[1], {}).get('size', 0) if k == 'class' else \
            self.size(t[1]) * t[2] if k == 'array' else t[2] if k in ('enum', 'other') else 0

    @functools.cached_property
    def returned(self):
        """Classes that functions return as a whole."""
        return {f['ret'][1] for f in self.everything if f['ret'][0] == 'class'}

    def can_declare(self, name):
        """Whether a variable of a class can be declared without arguments."""
        fs = [f for f in self.functions_of(name) if f['kind'] == 'ctor'] if hasattr(self, 'of_class') else []
        d = self.classes.get(name)
        inside = [f[2][1] for f in d['fields'] if f[2][0] == 'class' and f[2][1] != name] if d and name in self.made else []
        if name in getattr(self, 'plain', ()):
            return True
        return bool(d) and (any(not f['ps'] for f in fs) if fs else all(self.can_declare(b) for b in [b for b, _ in d['bases']] + inside))

    def bases(self, name):
        out, todo = [], [name]
        while todo:
            n = todo.pop(0)
            for b, _ in self.classes.get(n, {}).get('bases', ()):
                out.append(b)
                todo.append(b)
        return out

    def derives(self, a, b):
        return a == b or b in self.bases(a)

    @functools.lru_cache(None)
    def begins(self, a, b):
        """Whether an object of class a has the one of its parent b at its beginning."""
        while a != b and a in self.classes and self.classes[a]['bases']:
            a = self.classes[a]['bases'][0][0]
        return a == b

    @functools.lru_cache(None)
    def fields(self, name):
        """All fields, the parents' too, by offset: (offset, name, type, size)."""
        d = self.classes.get(name)
        if not d:
            return []
        out, at, own = [], 0, {f[1] for f in d['fields']}                   # a name that a child has, too, needs its class
        for b, size in d['bases']:
            shift = at
            x = self.classes.get(b)
            if at and x:                                                    # a second parent begins where its first field or table does
                shift = self.base_offset(name, b)
            out += [(o + shift, n if not at and n not in own or '::' in n else f'{b}::{n}', t, s) for o, n, t, s in self.fields(b)]
            at += size
        if name.startswith('sead::PtrArray<'):                              # the same words, but it knows what they point to
            out = [f for f in out if f[0] != 8]
        return sorted(out + d['fields'], key=lambda f: f[0])

    @functools.lru_cache(None)
    def second(self, name):
        """{offset: class} of the second parents, the parents' too."""
        d = self.classes.get(name)
        if not d or not d['bases']:
            return {}
        out = dict(self.second(d['bases'][0][0]))
        out.update((self.base_offset(name, b), b) for b, _ in d['bases'][1:])
        return out

    def base_offset(self, name, base):
        at = 0
        for b, size in self.classes[name]['bases']:
            if b == base:
                return at
            at = (at + size + 3) & ~3
        return at

    @functools.lru_cache(None)
    def root(self, name, i):
        """The class that a virtual function comes from."""
        while self.classes[name]['bases'] and len(self.slots(self.classes[name]['bases'][0][0])) > i:
            name = self.classes[name]['bases'][0][0]
        return name

    def teller(self, name):
        """The topmost parent that says what an object is; not always the first one's line."""
        up = [b for b, _ in self.classes[name]['bases'] if self.classes.get(self.teller(b), {}).get('says') is not None]
        return self.teller(up[0]) if up else name if self.classes[name].get('says') is not None else self.root(name, 0)

    def slots(self, name):
        """The functions of the (first) table of virtual functions: [(name, declaring class, kind)]."""
        d = self.classes.get(name)
        if name in self._slots:
            return self._slots[name]
        if not d:
            return []
        out = list(self.slots(d['bases'][0][0])) if d['bases'] else []
        virtual_parent = any(k == 'dtor' for _, _, k, _ in out)
        for n, m, v, kind, ps in d['methods']:
            if kind == 'dtor':
                f = self.named.get(f'{name}::{n}')
                if not virtual_parent and self.is_virtual_dtor(name):
                    out += [(n, name, 'dtor', ()), (n, name, 'delete', ())]
                continue
            if not v:
                continue
            i = next((i for i, (x, _, k, qs) in enumerate(out) if x == n and k == '' and tup(qs) == tup(ps)), None)
            if i is None:
                out.append((n, name, '', tup(ps)))
            else:
                out[i] = (n, name, '', tup(ps))
        return out

    def is_virtual_dtor(self, name):
        return name in self.virtual_dtors

    @functools.cached_property
    def virtual_dtors(self):
        """Classes whose own destructor is the first virtual one (the bindings don't tell): the header says so."""
        out = set()
        for n, d in self.classes.items():
            try:
                text = header(d['file'])
            except OSError:
                continue
            if re.search(r'virtual\s+~' + re.escape(n.split('::')[-1]) + r'\s*\(', text):
                out.add(n)
        return out


FLAGS = ROOT + '/build/flags.json'                                             # from tools/flags.py: what is true or false


@functools.lru_cache(None)
def header(file):
    return open(f'{HAND}/{file}', encoding='utf-8').read()


def headers():
    """The headers written by hand (config/headers.txt); tools/sources.py writes the others."""
    return sorted(s.strip() for s in open(ROOT + '/config/headers.txt', encoding='utf-8') if s.strip() and s[0] != '#')


def state():
    """(what everything here depends on, what clang's part does) as hashes."""
    import infer
    import names
    paths = headers()
    h = hashlib.sha1(b''.join(open(f'{os.path.dirname(os.path.abspath(__file__))}/{x}.py', 'rb').read() for x in ('decl', 'classes', 'rtti', 'names')))
    for p in paths:
        h.update(p.encode() + open(f'{HAND}/{p}', 'rb').read())
    g = h.copy()
    for p in sorted(glob.glob(ROOT + '/config/names/*.txt')) + names.files() + [infer.OUT, ROOT + '/build/classes.json', ROOT + '/build/rtti2.json', ROOT + '/build/states.json', ROOT + '/build/states_more.json', ROOT + '/build/machines_more.json', ROOT + '/build/hosts.json', ROOT + '/build/vars.json', ROOT + '/build/arrays.json', FLAGS, (os.environ.get('AUTO') or ROOT + '/build/auto') + '/program.json', (os.environ.get('AUTO') or ROOT + '/build/auto') + '/fewer.json', ROOT + '/config/fewer.json', ROOT + '/config/floats.json', ROOT + '/config/game.json', ROOT + '/config/thumb.txt', ROOT + '/config/functions.tsv']:
        if os.path.exists(p):
            g.update(open(p, 'rb').read())
    return g.hexdigest()[:16], h.hexdigest()[:16]


def settle(made, kept):
    """Puts a finished file in its place, unless another process was faster."""
    try:
        os.replace(made, kept)
    except PermissionError:
        if not os.path.exists(kept):
            raise
        os.remove(made)


def database():
    """Everything that include/ declares."""
    import pickle
    whole, part = state()
    if '--fresh' in sys.argv:
        return made(part)
    path = f'{OUT}/{whole}.db'
    if not os.path.exists(path):
        db = made(part)
        for old in glob.glob(OUT + '/*.db'):
            if os.path.getmtime(old) < __import__('time').time() - 3600:
                try:
                    os.remove(old)
                except OSError:                                             # somebody reads it
                    pass
        with open(f'{path}.{os.getpid()}', 'wb') as f:
            pickle.dump({k: v for k, v in db.__dict__.items() if k not in ('where', '_address', '_listed')}, f, -1)      # those go by id()
        settle(f'{path}.{os.getpid()}', path)
        return db
    db = Decl.__new__(Decl)
    gc.disable()
    with open(path, 'rb') as f:
        db.__dict__.update(pickle.load(f))
    gc.enable()
    try:
        os.utime(path)                                                      # still in use
    except OSError:
        pass
    return db


def made(part):
    paths = headers()
    kept = f'{OUT}/{part}.json'
    if not os.path.exists(kept):
        raw = read(paths)
        for old in glob.glob(OUT + '/*.json'):
            if os.path.getmtime(old) < __import__('time').time() - 3600:
                os.remove(old)
        with open(f'{kept}.{os.getpid()}', 'w') as f:
            json.dump(raw, f)
        settle(f'{kept}.{os.getpid()}', kept)
    return Decl(json.load(open(kept)))


def by_hand():
    """{address: name with parameters} of the library's functions that are written by hand: the headers declare them as they are written there."""
    where, out = ROOT + '/config/bodies', {}
    kinds = {'s8': 'signed char', 'u8': 'unsigned char', 's16': 'short', 'u16': 'unsigned short', 's32': 'int', 'u32': 'unsigned int', 's64': 'long long', 'u64': 'unsigned long long',
             'f32': 'float', 'f64': 'double', 'char16': 'wchar_t', 'va_list': 'std::__va_list'}
    for n in os.listdir(where) if os.path.isdir(where) else ():
        f = database().at.get(int(n[:8], 16)) if n.endswith('.cpp') else None
        m = f and not f['cls'] and re.search(r'^(?!extern|static)\w[^\n;{}=()]*\b(' + re.escape(f['name']) + r')\(([^\n;{}()]*)\)\n\{', open(f'{where}/{n}', encoding='utf-8').read(), re.M)
        if not m:
            continue
        ps = []
        for p in filter(None, (x.strip() for x in m[2].split(','))):
            q = re.fullmatch(r'(const )?([\w:]+)([*&]*) ?\w*', p)
            ps.append(p if not q else kinds.get(q[2], q[2]) + ' const' * bool(q[1] and q[3]) + q[3])
        out[int(n[:8], 16)] = f'{m[1]}({", ".join(ps)})'
    return out


def names():
    """{'functions': {name with parameters: address}, 'tables': {table's name: address}}: what the headers and the game's tables give."""
    h, _ = state()
    kept = f'{OUT}/{h}.names.json'
    if not os.path.exists(kept):
        import cxx
        db = database()
        fs = dict(db.found)
        away = {}                                                           # destructors that also free the object: the compiler's own kind
        shifted = sorted({cxx.norm(f'{f["cls"]}::{f["name"]}({types(f)})') for f in db.at.values() if f.get('shift')})     # only there for the second parent's table
        for a, f in db.at.items():
            if a in db.deletes:
                n = f'{f["cls"]}::{f["name"]}()'
                away[n] = away.get(n, a) if a in db.same else a             # of two copies the one in the table
            if a in db.same or a in db.deletes:
                continue
            fs.setdefault(cxx.norm(('non-virtual thunk to ' if f.get('shift') else '') + (f['cls'] + '::' if f['cls'] else '') + f['name'] + '(' + types(f) + ')'), a)
        for a, n in by_hand().items():
            fs.setdefault(cxx.norm(n), a)
        for a, n in db.freeing.items():
            away.setdefault(f'{n}::~{n.split("::")[-1]}()', a)
        if 'free' in CONFIG:
            fs.setdefault(cxx.norm('operator delete(void*)'), int(CONFIG['free'], 16))
        import classes
        ts = {cxx.table(n): t - 8 for t, n in db.table.items()}
        ts.update((cxx.table(classes.name(t)), int(t, 16) - 8) for t in classes.known()['classes'] if int(t, 16) not in db.table)
        import rtti
        ts.update((n, a) for a, n in rtti.symbols())
        vs = {n: a for a, (n, _, _) in db.vars.items()}
        with open(f'{kept}.{os.getpid()}', 'w') as f:
            json.dump({'functions': fs, 'tables': ts, 'vars': vs, 'deletes': away, 'same': {f'{a:08X}': b for a, b in db.same.items()}, 'shifted': shifted, 'pure': PURE, 'virtual': sorted({f['name'] for f in db.at.values() if f['virtual'] and not f['kind']})}, f)
        settle(f'{kept}.{os.getpid()}', kept)
    return json.load(open(kept))


def everything(db, path):
    """All classes that no header has, as one header: to compile drafts with before there are headers."""
    out, done = ['#pragma once', *(f'#include "{h}"' for h in headers()), '', *(forward(n) for n in sorted(db.made)), '', *(s for _, size, n, v in db.kinds.values() for s in enumeration(n, size, v))], set()

    def put(n):
        if n in done or n not in db.made:
            return
        done.add(n)
        d = db.classes[n]
        for b, _ in d['bases']:
            put(b)
        for _, _, t, _ in d['fields']:
            while t[0] == 'array':
                t = t[1]
            if t[0] == 'class':
                put(t[1])
        out.extend(skeleton(db, n))
        if n[:2] == 'S_':
            out.append(f'#ifdef CHECK_LAYOUT\nstatic_assert(sizeof({n}) == {d["size"]}, "");')
            out.extend(f'static_assert(__builtin_offsetof({n}, {f}) == {o}, "");' for o, f, _, _ in d['fields'])
            out.append('#endif')
    for n in db.classes:
        put(n)
    new = f'{path}.{os.getpid()}'                                           # another run may be reading it
    with open(new, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(out) + '\n')
    os.replace(new, path)


def parameters(f):
    """A function's parameters as its declaration has them."""
    fixed = f.get('fixed') or [False] * len(f['ps'])
    many = (', ' if f['ps'] else '') + '...' if f.get('variadic') else ''
    return ', '.join(('const ' if q and not text(t, n).startswith('const ') else '') + text(t, n) for (n, t), q in zip(f['ps'], fixed)) + many


def types(f):
    """The same without names."""
    return parameters({**f, 'ps': [('', t) for _, t in f['ps']]})


MANY = {3: ('F2', 8), 7: ('F3', 12), 15: ('F4', 16)}                                 # what comes back in several float registers


def enumeration(name, size, values):
    return [f'enum {name}{"" if size[1] == 4 else " : " + size[3]}', '{', *(f'    {x} = {v},' for v, x in sorted(values.items(), key=lambda x: int(x[0]))), '};']


def text(t, name=''):
    """A type as C++ writes it, with the name of what has it."""
    k = t[0]
    if k == 'ptr' and t[1][3:] in (('char',), ('char16',)):
        return f'const {t[1][3]}*{" " if name and name[0] not in "*&" else ""}{name}'
    if k == 'array':
        return text(t[1], f'{name}[{t[2]}]')
    if k in ('ptr', 'ref'):
        inner = ('*' if k == 'ptr' else '&') + name
        if k == 'ref' and t[1] in (('class', 'sead::SafeString'), ('class', 'sead::WSafeString')):            # nobody changes one through a reference
            return 'const ' + text(t[1], inner)
        return text(t[1], f'({inner})' if t[1][0] == 'array' else inner)
    s = 'void' if k == 'void' else t[3] if k == 'int' else {4: 'f32', 8: 'f64'}[t[1]] if k == 'float' else t[1]
    m = re.match(r'[*&]+', name)
    return f'{s}{m[0]} {name[m.end():]}'.rstrip() if m else f'{s} {name}'.rstrip()


def keyword(n):
    return 'struct' if n.startswith('S_') else 'class'


def forward(n):
    """The declaration of a class before its own."""
    *spaces, last = n.split('::')
    return ''.join(f'namespace {s} {{ ' for s in spaces) + f'{keyword(n)} {last};' + ' }' * len(spaces)


def prototype(ret, name, ps):
    """A function's declaration without the semicolon, in its namespace."""
    *spaces, last = name.split('::')
    return ''.join(f'namespace {s} {{ ' for s in spaces) + text(ret, f'{last}({ps})') + (';' + ' }' * len(spaces)) * bool(spaces)


def in_memory(db, n):
    """Whether a class of up to four floats is what a function returns."""
    d = db.classes[n]
    return n in db.made and not d['bases'] and 0 < len(d['fields']) <= 4 and all(f[2][0] == 'float' and f[2][1] == 4 for f in d['fields']) and n in db.returned


def in_table(db, n, i):
    """What the table of a class holds in a place."""
    return int.from_bytes(the_game().bytes(int(re.sub(r'^\w_', '', str(db.classes[n]['table'])), 16) + 4 * i, 4), 'little') & ~1


def left_out(f):
    """Nothing calls it, so the game's linker has left it out, and nobody knows what it did."""
    kind = f['ret'][0]
    value = '' if kind == 'void' else ' return NULL; ' if kind == 'ptr' else ' return 0.0f; ' if kind == 'float' else ' return false; ' if f['ret'][3:] == ('bool',) else ' return 0; ' if kind == 'int' else None
    return (';', ' //') if value is None else (' {' + value + '}', ' // never called: not in the game,')


def also_left_out(db, n):
    """A parent's pure functions of which this class had a version that nothing calls, or that only calls one of the parent's."""
    if not db.classes[n].get('table') or not db.classes[n]['bases']:
        return
    for i, (name, owner, kind, types) in enumerate(db.slots(n)):
        if owner == n or kind or not db.classes[owner].get('table') or in_table(db, owner, i) not in PURE:
            continue
        v = in_table(db, n, i)
        if v and not ((o := db.at.get(v)) and not o['virtual'] and not o['kind'] and not o['static'] and o['cls'] in db.bases(n)):
            continue                                                        # (what isn't 0 is a function that has its own declaration, or one of a parent's under another name)
        up = db.classes[n]['bases'][0][0]
        while up != owner and not db.classes[up].get('table') and db.classes[up]['bases']:
            up = db.classes[up]['bases'][0][0]
        if db.classes[up].get('table') and i < len(db.slots(up)) and in_table(db, up, i) not in PURE:
            continue                                                        # a parent has one
        f = next((f for f in db.of_class[owner] if f['name'] == name and tup([p[1] for p in f['ps']]) == tup(types)), None)
        if f:
            yield i, f


def as_variables(db):
    """The classes that variables are declared with: C++ doesn't allow that of an abstract one."""
    if getattr(db, 'whole', None) is None or db.whole[0] != len(db.vars):
        inner = lambda t: t[1] if t[0] == 'class' else next((x for y in t if isinstance(y, tuple) and (x := inner(y))), None) if t[0] not in ('ptr', 'ref') else None
        db.whole = len(db.vars), {inner(v[1]) for v in db.vars.values()} - {None}
    return db.whole[1]


def in_second_tables(db):
    """(class, name) of the functions that are only in a second parent's table: they get the address of that part of their object."""
    if getattr(db, 'seconds_', None) is None or db.seconds_[0] != len(db.at):
        db.seconds_ = len(db.at), {(f['cls'], f['name']) for f in db.at.values() if f.get('shift')}
    return db.seconds_[1]


def nobody_s(db, n, i, f):
    """What stands behind a virtual function that has no address of its own: (how its declaration ends, what is said about it); None: it need not be declared."""
    if not db.classes[n].get('table'):
        kids = [c for c, d in db.classes.items() if any(b == n for b, _ in d['bases'])]
        return ' = 0;' if n not in as_variables(db) and all(any(x['name'] == f['name'] for x in db.of_class[c]) for c in kids) else left_out(f)[0], ' //'
    at = lambda c: in_table(db, c, i)
    v = at(n)
    if v in PURE:
        j = next((j for j, s in enumerate(db.slots(n)) if s[2] == 'delete'), None)
        if j is not None and in_table(db, n, j):                                         # clang has no deleting destructor for an abstract class, but the game has one here
            return left_out(f)[0], ' // pure in the game,'
        return ' = 0;' if n not in as_variables(db) else left_out(f)[0], ' //'
    if not v:
        return (';', ' //') if (n, f['name']) in in_second_tables(db) else left_out(f)
    up = db.classes[n]['bases'][0][0] if db.classes[n]['bases'] else None
    if up and i < len(db.slots(up)) and db.classes[up].get('table') and at(up) == v and db.slots(up)[i][0] == f['name']:
        return None, ''
    void = f['ret'][0] == 'void'
    if void and v in the_game().at and the_game().at[v].size == 4 and not the_game().at[v].thumb:       # shared with a stranger: it only comes back
        return ' {}', f' // {v:08X},'
    o = db.at.get(v)
    if not o or o['kind'] or o['virtual'] or o['cls'] and o['cls'] != n and o['cls'] not in db.bases(n):
        return ';', ' //'
    if not o['cls'] and re.fullmatch(r'func_[0-9A-F]{8}', o['name']):       # nobody has named it, or the compiler makes it: no header has it
        return ';', f' // {v:08X},'
    args = [x for x, _ in f['ps']]
    args = args[:len(o['ps'])] if o['cls'] else (['this'] + args)[:len(o['ps'])]
    if len(args) < len(o['ps']):
        return ';', ' //'
    back = '' if 'void' in (f['ret'][0], o['ret'][0]) else 'return '
    return f' {{ {back}{o["cls"] + "::" if o["cls"] else ""}{o["name"]}({", ".join(args)}); }}', f' // {v:08X},'


PURE = tuple(int(a, 16) & ~1 for a in CONFIG.get('pure', ('00100ABA', '00100AB8')))                                                   # __cxa_pure_virtual


def first_virtual(db, n):
    """What stands first in the table of a class that has only empty places there: what a child puts there says it."""
    for c, d in db.classes.items():
        if d['bases'] and d['bases'][0][0] == n and (s := db.slots(c)):
            if s[0][2] == 'dtor':
                return f'~{n.split("::")[-1]}() {{}}'
            for f in db.of_class[c]:
                if f['name'] == s[0][0] and not f['kind'] and tup(s[0][3]) == tuple(p[1] for p in f['ps']):
                    return text(f['ret'], f'{f["name"]}({parameters(f)})') + (' const' if f['const'] else '')
    return 'void vf00()'


def heading(s):
    """(name, how many parameters) of a function that a line declares."""
    m = re.search(r'(~?\w+|operator\S+?)\s*\(', s)
    deep, commas, any_ = 0, 0, False
    for c in s[m.end():]:
        if c in '(<':
            deep += 1
        elif c in ')>':
            if not deep:
                break
            deep -= 1
        commas += c == ',' and not deep
        any_ = any_ or c != ' '
    if re.match(rf'\s*const (\w+::)*{re.escape(m[1])}& \w+\)', s[m.end():]):       # another of its kind to copy: not to be mixed up with one that has one parameter
        return m[1], 'copy'
    return m[1], commas + 1 if any_ else 0


def heading_of(f):
    """The same of a function that is known."""
    return f['name'], 'copy' if f['kind'] == 'ctor' and len(f['ps']) == 1 and f['ps'][0][1] == ('ref', ('class', f['cls'])) else len(f['ps'])


def skeleton(db, n):
    """A class as a header would declare it."""
    d = db.classes[n]
    up = ', '.join('public ' + b for b, _ in d['bases'])
    out = [f'// {d["size"]:#x} bytes' + ('' if n not in db.made else ', as far as is known' if not the_size(db, n) else ''), f'{keyword(n)} {n}{" : " + up if up else ""}', '{'] + ['public:'] * (keyword(n) == 'class')
    if n in db.states:
        out += ['    enum State {', *(f'        {x} = {i},' for i, x in sorted(db.states[n].items())), '    };', '']
    k = len(db.slots(d['bases'][0][0])) if d['bases'] else 0
    place = {}                                                              # virtual functions stand in the order of the table
    for f in db.of_class[n]:
        at = [i for i, (m, o, kind, _) in enumerate(db.slots(n)) if o == n and (m == f['name'] and kind == '' or kind == 'dtor' == f['kind'])]
        same = [i for i in at if f['kind'] or tup(db.slots(n)[i][3]) == tuple(p[1] for p in f['ps'])]
        place[id(f)] = (same or at * (sum(g['name'] == f['name'] for g in db.of_class[n]) == 1) or [None])[0]
    fs = sorted(db.of_class[n], key=lambda f: (0, 0) if f['kind'] == 'ctor' else (2, place[id(f)]) if place[id(f)] is not None else (1 if f['kind'] else 3, 0))
    whole = {heading(s): s for s in getattr(db, 'insides', {}).get(n, ())}
    begins = [s for (m, _), s in whole.items() if m == n.split('::')[-1]]
    if n in db.made and n not in getattr(db, 'passes', {}) and not begins and not any(f['kind'] == 'ctor' for f in fs) and not all(db.can_declare(b) for b, _ in d['bases']):
        out.append(f'    {n.split("::")[-1]}();')                              # nobody has seen how it begins
    where = db.where
    fs = [f for f in fs if where.get(id(f)) not in db.freeing]
    if any(f['kind'] == 'dtor' and where.get(id(f)) for f in fs):             # of the two places of a destructor only one has a function
        fs = [f for f in fs if f['kind'] != 'dtor' or where.get(id(f))]
    for f in getattr(db, 'passes', {}).get(n, ()):
        if (n.split('::')[-1], len(f['ps'])) in whole:
            continue
        out.append(f'    {n.split("::")[-1]}({parameters(f)}) : {d["bases"][0][0]}({", ".join(x for x, _ in f["ps"])}) {{}}')
    if n in getattr(db, 'plain', ()) or in_memory(db, n):
        out.append(f'    {n.split("::")[-1]}() {{}}')
    if in_memory(db, n):                                                    # with a constructor of its own for copies it comes back in memory, not in float registers
        fs_ = [f[1] for f in db.fields(n)]
        out.append(f'    {n.split("::")[-1]}(const {n.split("::")[-1]}& other) : {", ".join(f"{x}(other.{x})" for x in fs_)} {{}}')
    if n in db.made and not db.slots(n) and (d.get('table') or n in db.table.values()):      # its table has only empty places
        out.append(f'    virtual {first_virtual(db, n)};')
    mine = {heading_of(f) for f in fs}
    out.extend(f'    {s}' for k, s in whole.items() if k not in mine)
    says, says_at = '', -1
    if d.get('says') is not None:
        says = f'    SEAD_RTTI_OVERRIDE({n}, {d["says"]});' if d['says'] else f'    SEAD_RTTI_BASE({n});'
        fs = [f for f in fs if f['name'] not in ('checkDerivedRuntimeTypeInfo', 'getRuntimeTypeInfo')]
        s = [x[0] for x in db.slots(n)]
        if 'checkDerivedRuntimeTypeInfo' in s and 'getRuntimeTypeInfo' not in s and n in db.made and (i := s.index('checkDerivedRuntimeTypeInfo') + 1) < len(s) and s[i] == f'vf{4 * i:02X}' and not in_table(db, n, i):
            fs = [f for f in fs if f['name'] != s[i]]                       # the other one of the two, which nothing calls
        says_at = next((i for i, s in enumerate(db.slots(n)) if s[0] in ('checkDerivedRuntimeTypeInfo', 'getRuntimeTypeInfo')), 0)
        if says_at == 0 or d['bases'] and any(s[0] in ('checkDerivedRuntimeTypeInfo', 'getRuntimeTypeInfo') for s in db.slots(d['bases'][0][0])):
            out.append(says)
            says = ''
    for f in fs:
        i = place[id(f)]
        if says and (i is not None and i > says_at or i is None and not f['kind']):     # its functions have their place in the table, too
            out.append(says)
            says = ''
        s = f'{f["name"]}({parameters(f)})'
        s = s if f['kind'] else text(f['ret'], s) + (' const' if f['const'] else '')
        a = where.get(id(f))
        if heading_of(f) in whole:
            out.append(f'    {"virtual " if i is not None or f["virtual"] else ""}{whole[heading_of(f)]}' + (f' // {a:08X}' if a else ' //' if i is not None else '') + (f' v{4 * i:02X}' if i is not None else ''))
            continue
        end, said = (' {}' if f['kind'] == 'dtor' and not a else ';'), f' // {a:08X}' if a else ' //' if i is not None else ''
        if i is not None and not a and not f['kind']:
            end, said = nobody_s(db, n, i, f)
            if end is None:
                continue
        out.append(f'    {"static " if f["static"] else "virtual " if i is not None or f["virtual"] else ""}{s}{end}{said}' + (f' v{4 * i:02X}' if i is not None else ''))
    for i, f in also_left_out(db, n):
        end, said = nobody_s(db, n, i, f)
        if end is None:
            continue
        out.append(f'    virtual {text(f["ret"], f"{f['name']}({parameters(f)})")}{" const" if f["const"] else ""}{end}{said} v{4 * i:02X}')
    if says:
        out.append(says)
    if fs:
        out.append('')
    at = sum(s for _, s in d['bases']) if d['bases'] else 4 if db.slots(n) or any(f['virtual'] for f in db.functions_of(n)) or n in db.made and (d.get('table') or n in db.table.values()) else 0
    for o, f, t, s in d['fields']:
        if o > at:
            out.append(f'    u8 unk{at:X}[{o - at:#x}];')
        out.append(f'    {text(t, f)}; // {o:X}')
        at = o + s
    if d['size'] > at:
        out.append(f'    u8 unk{at:X}[{d["size"] - at:#x}];')
    return out + ['};']


def the_size(db, n):
    import classes
    t = db.classes[n].get('table')
    return t and classes.known()['classes'][t]['size']


def check(db):
    """What the headers say against what the game's tables say."""
    import classes
    cs, wrong = classes.known()['classes'], 0
    for t, n in sorted(db.table.items()):
        c, d = cs[f'{t:08X}'], db.classes[n]
        say = []
        if c['size'] and c['size'] != d['size']:
            say.append(f'is {d["size"]:#x} bytes, the game makes room for {c["size"]:#x}')
        s = db.slots(n)
        if len(s) < len(c['slots']):
            say.append(f'has {len(s)} virtual functions, the game\'s table has {len(c["slots"])}')
        up = d['bases'][0][0] if d['bases'] else None
        ut = next((x for x, m in db.table.items() if m == up), None)
        us = cs[f'{ut:08X}']['slots'] if ut else []
        for i, (a, x) in enumerate(zip(c['slots'], s)):
            own = i >= len(us) or us[i] != a
            if own and int(a, 16) and x[1] != n and int(a, 16) not in the_game().helpers and ut:
                f = db.at.get(int(a, 16))
                if not f or f['cls'] == n:
                    say.append(f'does not declare {x[0]} (v{4 * i:02X}, {a}), but the game\'s class has its own')
            if not own and x[1] == n and x[2] == '' and int(a, 16):
                say.append(f'declares {x[0]} (v{4 * i:02X}), but the game\'s class uses its parent\'s')
        for x in say:
            print(f'{d["file"]}: {n} {x}')
        wrong += len(say)
    print(len(db.table), 'classes with a table,', wrong, 'things to look at')


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    db = database()
    print('\n'.join('// ' + e for e in db.errors[:20]), end='\n' if db.errors else '')
    if '--check' in sys.argv:
        check(db)
    if '--everything' in sys.argv:
        everything(db, sys.argv[-1])
        sys.exit()
    if '--header' in sys.argv:
        for n in sys.argv[1:]:
            if n[0] != '-':
                n = next((m for m, d in db.classes.items() if m == n or d.get('table') == n.upper().zfill(8)), n)
                print('\n'.join(skeleton(db, n)) + '\n')
        sys.exit()
    for n in (n for n in sys.argv[1:] if n[0] != '-'):
        d = db.classes[n]
        print(n, ':', ', '.join(db.bases(n)), hex(d['size']))
        for o, f, t, s in db.fields(n):
            print(f'  {o:4X} {text(t, f)}')
        for i, (m, c, k, _) in enumerate(db.slots(n)):
            print(f'  v{4 * i:02X} {c}::{m} {k}')
