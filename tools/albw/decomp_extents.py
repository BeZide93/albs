"""Finds variables of decomp/'s functions that are too small for what the functions they are passed to do with them.

  decomp_extents.py [--jobs N] [--only TEXT] [--out FILE]

In the game's stack, a header that is read into `s32 a[2]` also fills the array that comes after it, and the sources may show
that as two variables: right in the game's frame, and wrong in every other. What each function does behind each pointer it gets
is read out of clang's text of the sources (its own accesses and those of what it calls), and compared with the variables that
are passed:
  past    a callee reads (R) or writes (W) behind the end of the variable, or before its start
  size    the same for a call through a pointer with the size as the next argument
  unset   a word of a variable is read that nothing writes: neither the function nor anything it passes the variable to
  part    the same, read by a callee that is passed the variable while other words of it are set
  virtual a method that may be the one called through an object's table reads or writes behind the end of a
          variable, or reads a word of it that is never set
Results are places to look at: a callee may do so only for other callers' sake.
"""
import argparse
import collections
import concurrent.futures as cf
import hashlib
import inspect
import os
import pickle
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import decomp  # noqa: E402

REPO = os.path.dirname(os.path.dirname(HERE))
NAME = r'%(?:"[^"]+"|[-\w.$]+)'
FUNCTION = r'@(?:"[^"]+"|[-\w.$]+)'
LONG = 0x10000
WORDS = 0x1000      # single words are followed this far


def parts(text):
    out, depth, quoted, at = [], 0, False, 0
    for i, ch in enumerate(text):
        if ch == '"':
            quoted = not quoted
        elif not quoted:
            if ch in '([{<':
                depth += 1
            elif ch in ')]}>':
                depth -= 1
            elif ch == ',' and not depth:
                out.append(text[at:i].strip())
                at = i + 1
    last = text[at:].strip()
    return out + [last] if last else out


def closed(text, at):
    """Where the bracket at `at` closes."""
    depth, quoted = 0, False
    for i in range(at, len(text)):
        ch = text[i]
        if ch == '"':
            quoted = not quoted
        elif not quoted:
            depth += (ch in '([{<') - (ch in ')]}>')
            if not depth:
                return i
    return len(text)


class Types:
    def __init__(self, text):
        self.named = dict(re.findall(r'^(%(?:"[^"]+"|[\w.$]+)) = type (.+)$', text, flags=re.M))
        self.known = {}

    def of(self, t):
        """(size, alignment)"""
        t = t.strip()
        if t not in self.known:
            self.known[t] = self.make(t)
        return self.known[t]

    def make(self, t):
        if t in self.named:
            return self.of(self.named[t])
        if t in ('ptr', 'float'):
            return 4, 4
        if t == 'double':
            return 8, 8
        if m := re.fullmatch(r'i(\d+)', t):
            n = max(1, int(m[1]) + 7 >> 3)
            n = 1 << (n - 1).bit_length()
            return n, min(n, 8)
        if m := re.fullmatch(r'\[(\d+) x (.+)\]', t):
            size, align = self.of(m[2])
            return size * int(m[1]), align
        if t.startswith('<{'):
            return sum(self.of(x)[0] for x in parts(t[2:-2])), 1
        if m := re.fullmatch(r'<(\d+) x (.+)>', t):
            return self.of(m[2])[0] * int(m[1]), 4
        if t.startswith('{'):
            at, most = 0, 1
            for x in parts(t[1:-1]):
                size, align = self.of(x)
                at = (at + align - 1 & -align) + size
                most = max(most, align)
            return at + most - 1 & -most, most
        return 0, 1


def first(text):
    if text[0] in '[{<':
        return text[:closed(text, 0) + 1]
    return re.match(r'%"[^"]+"|[^\s,]+', text)[0]


def registers(args):
    """(the registers that hold these arguments, how many words of the stack), by the calling convention; args: clang's text"""
    core, single, stack, used = 0, 0, 0, set()
    for x in args:
        t = first(x)
        m = re.fullmatch(r'\[(\d+) x (\w+)\]', t)
        n, t = (int(m[1]), m[2]) if m else (1, t)
        if t in ('float', 'double'):
            size = n * (1 if t == 'float' else 2)
            single += single & 1 if t == 'double' else 0
            if single + size <= 16:
                used |= {f's{single + i}' for i in range(size)}
                single += size
                continue
            single = 16
        else:
            size = n * (2 if t == 'i64' else 1)
            if t == 'i64':
                core += core & 1
            if core + size <= 4 or core < 4 and stack == 0 and m:
                used |= {f'r{core + i}' for i in range(size) if core + i < 4}
                stack += max(core + size - 4, 0)
                core += size
                continue
            core = 4
            if t == 'i64':
                stack += stack & 1
        stack += size
    return frozenset(used), stack


def functions(text):
    """{name: (params, {variable: size}, accesses, calls, passed, copied)} of one unit; accesses: (what, root, offset, size), calls: (callee,
    [(j, root, offset)], sizes), passed: (callee, registers()), copied: (root, offset) that memory is copied from."""
    types, out = Types(text), {}
    for m in re.finditer(r'^define ([^\n]*?)(' + FUNCTION + r')\(([^\n]*)\) [^\n]*\{\n((?s:.*?))^\}', text, flags=re.M):
        name = m[2][1:].strip('"')
        values = {}
        params = parts(m[3])
        for i, p in enumerate(params):
            n = re.search(r'(' + NAME + r')$', p)
            values[n[1] if n else f'%{i}'] = {(('arg', i), 0)}
        lines, sizes = [], {}
        for line in m[4].split('\n'):
            line = line.strip()
            if d := re.match(r'(' + NAME + r') = alloca (.+?)(?:, align \d+)?$', line):
                t = first(d[2])
                rest = d[2][len(t):]
                sizes[d[1]] = types.of(t)[0] if not rest.strip(', ') else 0
                values[d[1]] = {(d[1], 0)}
            elif line and line[0] != ';':
                lines.append(line)

        def value(x):
            x = x.strip()
            x = x.split(' ')[-1] if ' ' in x and not x.endswith(')') else x
            return values.get(x, ())

        def moved(v, by):
            return {(r, None if o is None or by is None else o + by) for r, o in v}

        def put(n, v):
            old = values.get(n, set())
            new = old | set(v)
            roots = collections.Counter(r for r, _ in new)
            for r, c in roots.items():
                if c > 10:
                    new = {x for x in new if x[0] != r} | {(r, None)}
            if new != old:
                values[n] = new
                return True
            return False
        # what each value may point to
        for turn in range(12):
            changed = False
            for line in lines:
                d = re.match(r'(' + NAME + r') = (\w+) (.*)', line)
                if not d:
                    continue
                n, op, rest = d.groups()
                if op == 'getelementptr':
                    q = parts(re.sub(r'^(?:inbounds |nuw |nusw |nsw |inrange\([^)]*\) )+', '', rest))
                    base = value(q[1])
                    if not base:
                        continue
                    size, by, t = types.of(q[0])[0], 0, q[0]
                    for k, x in enumerate(q[2:]):
                        x = x.split(' ')[-1]
                        c = int(x) if re.fullmatch(r'-?\d+', x) else None
                        if k == 0:
                            by = None if c is None else c * size
                        else:
                            t = types.named.get(t, t)
                            if a := re.fullmatch(r'\[(\d+) x (.+)\]', t):
                                t = a[2]
                                by = None if by is None or c is None else by + c * types.of(t)[0]
                            else:
                                by = None
                                break
                    changed |= put(n, moved(base, by))
                elif op in ('ptrtoint', 'inttoptr', 'bitcast', 'freeze', 'addrspacecast'):
                    changed |= put(n, value(rest.split(' to ')[0]))
                elif op in ('add', 'sub', 'or'):
                    q = parts(re.sub(r'^(?:nuw |nsw |disjoint )+', '', rest))
                    a, b = value(q[0]), values.get(q[1], ())
                    c = int(q[1]) if re.fullmatch(r'-?\d+', q[1]) else None
                    if a:
                        changed |= put(n, moved(a, None if c is None else -c if op == 'sub' else c))
                    if b and op != 'sub':
                        changed |= put(n, moved(b, None))
                elif op == 'phi':
                    for x in re.findall(r'\[ ([^,\]]+), %', rest):
                        changed |= put(n, value(x))
                elif op == 'select':
                    for x in parts(rest)[1:3]:
                        changed |= put(n, value(x))
                elif op in ('call', 'tail', 'notail', 'musttail'):
                    c = re.search(r'(' + FUNCTION + r')\(', rest)
                    if c and re.match(r'_Z\d+fieldI', c[1][1:]):            # field<T>(p, offset): a reference to what is there
                        q = parts(rest[c.end():closed(rest, c.end() - 1)])
                        x = q[1].split(' ')[-1]
                        changed |= put(n, moved(value(q[0]), int(x) if re.fullmatch(r'-?\d+', x) else None))
            if not changed:
                break
        accesses, calls, passed, copied = set(), [], [], set()
        made = dict(re.match(r'(' + NAME + r') = (.*)', x).groups() for x in lines if re.match(NAME + ' = ', x))

        def slot(x):
            """The place in an object's table that a called pointer was read from."""
            m = re.match(r'load ptr, ptr (' + NAME + ')', made.get(x, ''))
            m = m and (re.match(r'getelementptr (?:inbounds )?(?:nuw )?(i8|ptr), ptr ' + NAME + r', i32 (\d+)', made.get(m[1], '')) or 0)
            return None if m is None else 'table:0' if m == 0 else f'table:{int(m[2]) * (4 if m[1] == "ptr" else 1):x}'
        for line in lines:
            if d := re.match(r'(?:' + NAME + r') = load (?:atomic )?(?:volatile )?(.*)', line):
                t = first(d[1])
                for r, o in value(parts(d[1][len(t) + 1:])[0]):
                    accesses.add(('R', r, o, types.of(t)[0]))
            elif d := re.match(r'store (?:atomic )?(?:volatile )?(.*)', line):
                q = parts(d[1])
                for r, o in value(q[1]):
                    accesses.add(('W', r, o, types.of(first(q[0]))[0]))
                for r, o in value(q[0]):
                    accesses.add(('kept', r, o, 0))
            elif d := re.match(r'ret (.*)', line):
                for r, o in value(d[1]) if d[1] != 'void' else ():
                    accesses.add(('kept', r, o, 0))
            elif re.search(r'\bcall\b', line[:80]):
                c = re.search(r'\bcall\b[^@%]*?(?:%"[^"]+"|%[\w.]+)?[^@%(]*(?:\([^)]*\) )?(' + FUNCTION + '|' + NAME + r')\(', line)
                if not c:
                    continue
                q = parts(line[c.end():closed(line, c.end() - 1)])
                callee = c[1][1:].strip('"') if c[1][0] == '@' else slot(c[1]) or ''
                if callee.startswith(('llvm.lifetime', 'llvm.dbg', 'llvm.assume')) or re.match(r'_Z\d+fieldI', callee):
                    continue
                number = [int(x.split(' ')[-1]) if re.fullmatch(r'-?\d+', x.split(' ')[-1]) else None for x in q]
                if callee.startswith('_Z5vcallI') and number[1] is not None:        # vcall<T>(object, place, arguments)
                    callee = f'table:{number[1]:x}'
                    del q[1], number[1]
                passed.append((callee, *registers(q)))
                if d := re.match(r'llvm\.(memcpy|memmove|memset)|(__aeabi_mem|mem)(cpy|move|set|clr)', callee):
                    k = 1 if callee in ('__aeabi_memset', '__aeabi_memset4', '__aeabi_memset8') or 'memclr' in callee else 2
                    n = number[k] if k < len(number) else None
                    for r, o in value(q[0]):
                        accesses.add(('W', r, o if n is not None else None, n or 0))
                    if 'set' not in callee and 'clr' not in callee:
                        for r, o in value(q[1]):
                            accesses.add(('R', r, o if n is not None else None, n or 0))
                            copied.add((r, o))
                    continue
                args = [(j, r, o) for j, x in enumerate(q) for r, o in value(x)]
                if args:
                    calls.append((callee, args, number))
        out[name] = params, sizes, accesses, calls, passed, copied
    return out


def unit(job):
    path, clang, work = job
    src = decomp.Sources(REPO + '/decomp', clang, work)
    where = path.replace('\\', '/')
    with open(path, encoding='utf-8') as f:
        text = src.by_table(f.read())
    flags = [f for f in decomp.FLAGS if f != '-O2'] + ['-O1', '-fno-inline', '-fno-discard-value-names']
    made = subprocess.run([clang, *flags, *src.include, '-I', os.path.dirname(path), '-x', 'c++', '-', '-E', '-P', '-o', '-'], input=text, capture_output=True,
                          text=True, encoding='utf-8', creationflags=decomp.NO_WINDOW).stdout
    key = hashlib.sha256('\n'.join([*flags, made, *map(inspect.getsource, (functions, registers, Types, parts, closed, first))]).encode()).hexdigest()
    kept = f'{work}/extents/{os.path.relpath(where, REPO + "/decomp/src")[:-4]}.pickle'
    if os.path.exists(kept):
        with open(kept, 'rb') as f:
            old, got = pickle.load(f)
        if old == key:
            return path, got
    ir = src.run([*flags, '-x', 'c++', '-', '-S', '-emit-llvm', '-o', '-'], made)
    got = functions(ir)
    os.makedirs(os.path.dirname(kept), exist_ok=True)
    with open(kept, 'wb') as f:
        pickle.dump((key, got), f)
    return path, got


def load(pool, work):
    """({name: what functions() has}, {name: unit}) of all the sources"""
    root = REPO + '/decomp/src'
    paths = sorted(os.path.join(d, f) for d, _, fs in os.walk(root) for f in fs if f.endswith('.cpp'))
    clang, every, where = decomp.find_clang(), {}, {}
    for path, got in pool.map(unit, [(x, clang, os.path.abspath(work).replace('\\', '/')) for x in paths], chunksize=8):
        for n, f in got.items():
            every.setdefault(n, f)
            where.setdefault(n, os.path.relpath(path, root).replace('\\', '/'))
    # a constructor is called by the name of the one for whole objects (C1), and is written once, as the one for a base (C2)
    for f in every.values():
        f[3][:] = [(callee if callee in every else re.sub(r'([CD])1(?=E)', r'\g<1>2', callee), args, number) for callee, args, number in f[3]]
    # the game's own memcpy and the like: as much as the call says. A question whose answer is longer for one of the things asked.
    copies = {'_Z6memcpyPvS_j': 2, '_Z7memmovePvS_j': 2, '_Z6memsetPvij': 2}
    for n, (params, sizes, accesses, calls, _, copied) in every.items():
        left = []
        for callee, args, number in calls:
            if callee in copies:
                size = number[2] if len(number) > 2 else None
                accesses |= {('RW'[j == 0], r, o if size is not None else None, size or 0) for j, r, o in args if j < 2}
                if callee != '_Z6memsetPvij':
                    copied |= {(r, o) for j, r, o in args if j == 1}
            elif re.match(r'(_Z\d+)?__aeabi_vec_(ctor|dtor)', callee) and len(number) > 3:   # (array, function, an element's size, their number)
                size = number[2] * number[3] if None not in number[2:4] else None
                accesses |= {('WR'['dtor' in callee[:28]], r, o if size is not None else None, size or 0) for j, r, o in args if j == 0}
            elif callee.startswith('_Z24nngxGetCmdlistParameter'):
                accesses |= {('W', r, o, 4) for _, r, o in args if o is not None}
            else:
                left.append((callee, args, number))
        calls[:] = left
    return every, where


def behind(every):
    """({(function, i): [lowest, end read, end written, unknown things happen]}, {(function, i): (words read, words written)})"""
    # what each function does behind each argument: {(function, i): [lowest, end read, end written, unknown things happen]}
    does, touched = {}, {}                          # touched: {(function, i): (words read, words written)}
    for n, (params, _, accesses, calls, _, _) in every.items():
        for what, r, o, size in accesses:
            if r[0] == 'arg':
                e = does.setdefault((n, r[1]), [0, 0, 0, False])
                if o is None or what == 'kept':
                    e[3] = True
                elif abs(o) < LONG:
                    touched.setdefault((n, r[1]), (set(), set()))[what == 'W'].update(range(o & ~3, o + min(size, WORDS), 4))
                    e[0] = min(e[0], o)
                    e[1 + (what == 'W')] = max(e[1 + (what == 'W')], o + size)
    for turn in range(40):
        changed = False
        for n, (params, _, _, calls, _, _) in every.items():
            for callee, args, number in calls:
                known = callee in every
                for j, r, o in args:
                    if r[0] != 'arg':
                        continue
                    e = does.setdefault((n, r[1]), [0, 0, 0, False])
                    g = does.get((callee, j), [0, 0, 0, False]) if known else [0, 0, 0, True]
                    if o is not None and known and (callee, j) in touched:
                        mine = touched.setdefault((n, r[1]), (set(), set()))
                        for to, more in zip(mine, touched[callee, j]):
                            more = {o + w for w in more if abs(o + w) < WORDS} - to
                            if more:
                                to |= more
                                changed = True
                    if o is None:
                        new = [e[0], e[1], e[2], True]
                    else:
                        new = [min(e[0], o + g[0]) if g[0] else e[0], max(e[1], o + g[1]) if g[1] else e[1], max(e[2], o + g[2]) if g[2] else e[2], e[3] or g[3]]
                    if new != e and max(new[1], new[2], -new[0]) < LONG:
                        does[n, r[1]] = new
                        changed = True
        if not changed:
            break
    return does, touched


def at_places(every):
    """{'table:98': the methods that objects' tables have at that place}"""
    methods = collections.defaultdict(set)
    at = {}
    with open(REPO + '/decomp/config/symbols.tsv', encoding='utf-8') as f:
        for line in f:
            if '\t' in line:
                at.setdefault(line.split('\t')[1].strip(), []).append(line.split('\t')[0])
    for d, _, fs in os.walk(REPO + '/decomp/include'):
        for x in fs:
            with open(os.path.join(d, x), encoding='utf-8') as f:
                for address, place in re.findall(r'// ([0-9A-F]{8}) v([0-9A-F]+)', f.read()):
                    methods['table:' + place.lower()].update(m for m in at.get(address, ()) if m in every)
    return methods


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 4) * 5 // 8))
    p.add_argument('--work', default=REPO + '/build-decomp')
    p.add_argument('--only', default='', help='only show functions whose unit or name has this text')
    p.add_argument('--out')
    a = p.parse_args()
    with cf.ProcessPoolExecutor(a.jobs) as pool:
        every, where = load(pool, a.work)
    does, touched = behind(every)
    methods = at_places(every)
    found = []
    for n, (params, sizes, accesses, calls, _, _) in every.items():
        if a.only not in where[n] and a.only not in n:
            continue
        notes = set()
        written, everywhere = collections.defaultdict(set), set()
        for what, r, o, size in accesses:
            if r in sizes:
                if what == 'W' and o is not None:
                    written[r].update(range(o, o + size))
                elif what != 'R' or o is None and what == 'W':
                    everywhere.add(r)
                if o is not None and what in 'RW' and (o < 0 or o + size > sizes[r]) and sizes[r]:
                    notes.add(f'past {what} {r}[{sizes[r]:#x}] itself at {o:#x}')
        for callee, args, number in calls:
            for j, r, o in args:
                if r not in sizes:
                    continue
                if callee in methods and o is not None:
                    may = [(does[m, j][2 if what == 'W' else 1], what, m) for m in methods[callee] if (m, j) in does and len(every[m][0]) == len(number) for what in 'RW']
                    may = [x for x in may if o + x[0] > sizes[r]]
                    if may:
                        everywhere.add(r)
                        notes.add(f'virtual {r}[{sizes[r]:#x}] at {o:#x}, {callee}.{j}: ' + ' '.join(f'{what}{size:#x}:{m}' for size, what, m in sorted(may)[:12]))
                if callee not in every or o is None:
                    everywhere.add(r)
                    size = number[j + 1] if j + 1 < len(number) else None
                    if o is not None and size and 4 < size < LONG and o + size > sizes[r] and size % 4 == 0:
                        notes.add(f'size {r}[{sizes[r]:#x}] at {o:#x}, {size:#x} long, {callee}')
                    continue
                g = does.get((callee, j))
                if not g:
                    continue
                if g[3]:
                    everywhere.add(r)
                written[r].update(range(o + g[0], o + g[2]))
                for k, what in ((1, 'R'), (2, 'W')):
                    if g[k] and (o + g[k] > sizes[r] or o + g[0] < 0):
                        notes.add(f'past {what} {r}[{sizes[r]:#x}] at {o:#x}, {g[0]:#x}..{g[k]:#x} {callee}.{j}')
        for callee, args, number in calls:
            for j, r, o in args:
                if r in sizes and o is not None and callee in methods and written[r]:
                    may = collections.defaultdict(list)
                    for m in methods[callee]:
                        if (m, j) in touched and len(every[m][0]) == len(number):
                            for w in touched[m, j][0] - touched[m, j][1]:
                                if 0 <= w + o < sizes[r] and not written[r] & set(range(w + o, w + o + 4)):
                                    may[w].append(m)
                    if may:
                        notes.add(f'virtual {r}[{sizes[r]:#x}] at {o:#x}, {callee}.{j}: never set ' + ' '.join(f'{w:#x}:{ms[0]}' for w, ms in sorted(may.items())))
                if r in sizes and o is not None and r not in everywhere and (callee, j) in touched and not does[callee, j][3]:
                    reads, writes = touched[callee, j]
                    missing = sorted(w + o for w in reads - writes if 0 <= w + o < sizes[r] and not written[r] & set(range(w + o, w + o + 4)))
                    if missing and written[r]:
                        notes.add(f'part {r}[{sizes[r]:#x}] at {o:#x}, never set: {" ".join(map(hex, missing[:8]))} {callee}.{j}')
        for what, r, o, size in accesses:
            if what == 'R' and r in sizes and o is not None and r not in everywhere and 0 <= o < sizes[r] and not written[r] & set(range(o, o + size)):
                notes.add(f'unset {r}[{sizes[r]:#x}] at {o:#x}')
        if notes:
            found.append((where[n], n, sorted(notes)))
    found.sort()
    out = open(a.out, 'w', encoding='utf-8', newline='\n') if a.out else sys.stdout
    for w, n, notes in found:
        print(w, n, *notes, sep='\t', file=out)
    kinds = collections.Counter(x for _, _, notes in found for x in {' '.join(t.split()[:2]) if t.startswith('past') else t.split()[0] for t in notes})
    print(f'{len(found)} functions of {len(every)}: {dict(kinds)}')


if __name__ == '__main__':
    main()
