"""Arguments that the game hands to a call through a pointer or a table, and that the sources' call does not have.

  decomp_dropped.py <folder with code.bin and layout.json: recomp/ctr.py> [--decomp DIR] [--jobs N] [--maybe] [--only TEXT]

A virtual function declared with too few parameters compiles, and its caller passes the check: decomp/tools/check.py answers
calls through pointers itself and compares only what our side passes there. The function called then reads whatever is left in
the registers (3DNewLand #82: a thrown ball took its place out of the program's code, and the game never came back).

In the game's code, a register set before such a call that nothing else reads is an argument: a compiler doesn't compute what
nobody uses. So is a parameter that the function only leaves where it came in. In ours, the compiler's own first form of each
source says which arguments every call has. Calls are matched by function and place in the table; what can't be matched is
counted, not listed (--maybe lists it, and parameters that the function also reads itself).
"""
import argparse
import collections
import concurrent.futures as cf
import json
import os
import pathlib
import pickle
import re

import decomp
from decomp import BIT
from decomp_callers import load, names

HERE = pathlib.Path(__file__).resolve().parent
WORDS = [BIT['r%d' % i] for i in range(4)]
FLOATS = [BIT['s%d' % i] for i in range(16)]
ARGS = sum(WORDS) | sum(FLOATS)


# ---- ours: the calls through pointers in each source, from clang's text before it does anything to it ------------------

def split(text):
    out, depth, quoted, at = [], 0, False, 0
    for i, ch in enumerate(text):
        if ch == '"':
            quoted = not quoted
        elif not quoted:
            depth += (ch in '([{<') - (ch in ')]}>')
            if ch == ',' and not depth:
                out.append(text[at:i].strip())
                at = i + 1
    return out + [text[at:].strip()] if text.strip() else []


def closing(text, at):
    """Where the bracket opened at `at` closes."""
    depth, quoted = 0, False
    for i in range(at, len(text)):
        ch = text[i]
        if ch == '"':
            quoted = not quoted
        elif not quoted:
            depth += (ch == '(') - (ch == ')')
            if not depth:
                return i
    return len(text)


def calls_of(ir):
    """{function: ([(place in the table or None, registers)], [functions it calls])}, {functions that may be inside others}"""
    types = '\n'.join(re.findall(r'^%(?:"[^"]+"|[\w.$]+) = type .+$', ir, flags=re.M))
    masks, out, inline = {}, {}, set()

    def mask(kinds):
        if kinds not in masks:
            masks[kinds] = decomp.signatures(types + '\ndefine void @x(%s) {\n' % ', '.join(kinds))['x'][0]
        return masks[kinds]
    for m in re.finditer(r'^define ([^@\n]*)@"?([\w$.]+)"?\(.*?\{\n(.*?)^\}', ir, flags=re.M | re.S):
        if 'linkonce' in m[1] or 'internal' in m[1]:
            inline.add(m[2])
        made, through, direct = {}, [], []
        for line in m[3].split('\n'):
            line = line.strip()
            if d := re.match(r'(%[\w.$"]+) = (.*)', line):
                made[d[1]] = d[2]
            c = re.match(r'(?:%[\w.$"]+ = )?(?:tail |musttail |notail )?call ([^@%(]*(?:%"[^"]+"|%[\w.$]+(?= ))?[^@%(]*(?:\([^)]*\) )?)([@%])"?([\w.$]+)"?\(', line)
            if not c:
                continue
            if c[2] == '@':
                direct.append(c[3])
                continue
            a = line.index('(', c.end() - 1)
            args = split(line[a + 1:closing(line, a)])
            regs = mask(tuple(re.match(r'%"[^"]+"|[\[{<].*[\]}>]|[^\s,]+', x)[0] for x in args))
            place, x = None, made.get('%' + c[3], '')
            if l := re.match(r'load ptr, ptr (%[\w.$]+)', x):
                y = made.get(l[1], '')
                if g := re.match(r'getelementptr (?:inbounds |nuw |nusw )*(ptr|i8), ptr (%[\w.$]+), i\d+ (\d+)', y):
                    if made.get(g[2], '').startswith('load ptr'):
                        place = int(g[3]) * (4 if g[1] == 'ptr' else 1)
                elif y.startswith('load ptr'):
                    place = 0
            through.append((place, regs))
        out[m[2]] = (through, direct)
    return out, inline


def ours_in(job):
    root, clang, path = job
    s = decomp.Sources(root, clang, '')
    with open(path, encoding='utf-8') as f:
        text = s.by_table(f.read())
    ir = s.run([*decomp.FLAGS, *s.include, '-I', os.path.dirname(path), '-x', 'c++', '-', '-S', '-emit-llvm', '-Xclang', '-disable-llvm-passes', '-o', '-'], text)
    out, inline = calls_of(ir)
    takes = {n: t[0] for n, t in decomp.signatures(ir).items()}
    found = {}
    for n in out:
        if n not in s.symbols:
            continue
        through, seen, work = [], {n}, [n]
        while work:
            t, d = out[work.pop()]
            through += t
            for x in d:
                if x in out and x not in seen and (x in inline or x not in s.symbols):
                    seen.add(x)
                    work.append(x)
        found[n] = (through, takes.get(n, 0))
    return found


# ---- the game's -------------------------------------------------------------------------------------------------------

def text_of(an_md, code, base, x, thumb):
    i = next(an_md[thumb].disasm(code[x - base:x - base + 4], x, 1), None)
    return (i.mnemonic, i.op_str) if i else ('', '')


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('folder', type=pathlib.Path)
    p.add_argument('--decomp', default=str(HERE.parents[1] / 'decomp'))
    p.add_argument('--jobs', type=int, default=min(8, max(1, (os.cpu_count() or 4) // 2)))
    p.add_argument('--maybe', action='store_true')
    p.add_argument('--only', default='', help='only sources whose path has this text')
    a = p.parse_args()
    clang = decomp.find_clang()
    root = a.decomp.replace('\\', '/').rstrip('/')
    paths = sorted(os.path.join(d, f).replace('\\', '/') for d, _, fs in os.walk(root + '/src') for f in fs if f.endswith('.cpp'))
    paths = [x for x in paths if a.only in x]
    ours = {}
    with cf.ProcessPoolExecutor(a.jobs) as pool:
        for path, found in zip(paths, pool.map(ours_in, [(root, clang, x) for x in paths], chunksize=4)):
            for n, v in found.items():
                ours[n] = (*v, os.path.relpath(path, root).replace('\\', '/'))
    print(len(paths), 'sources,', len(ours), 'functions with an address,', sum(len(v[0]) for v in ours.values()), 'calls through pointers in them')
    kept = a.folder / 'functions.pickle'             # (two minutes for the whole game)
    if kept.exists():
        functions = pickle.loads(kept.read_bytes())
    else:
        functions = load(a.folder, a.jobs)
        kept.write_bytes(pickle.dumps(functions))
    import capstone
    code, layout = (a.folder / 'code.bin').read_bytes(), json.loads((a.folder / 'layout.json').read_text())
    base = layout['text']['address']
    md = {t: capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if t else capstone.CS_MODE_ARM) for t in (False, True)}
    at = {}
    takes = {}
    for n, x in decomp.table(root + '/config/symbols.tsv'):
        k = (int(x, 16) & ~1, bool(int(x, 16) & 1))
        at.setdefault(k, []).append(n)
        if n in ours:
            takes[k] = ours[n][1] | takes.get(k, 0)
    count = collections.Counter()
    lines = []
    for k, f in sorted(functions.items()):
        mine = [ours[n] for n in at.get(k, ()) if n in ours]
        if not mine:
            continue
        words = {x: text_of(md, code, base, x, f.thumb) for x in f.order}
        sites = {x for x in f.order if x in f.indirect or x in f.ends and x not in f.call and words[x][0].startswith('bx') and words[x][1] != 'lr'}
        if not sites:
            continue
        # which registers something reads later, calls through pointers taken as reading none but the object and the target
        live = {}
        changed = True
        while changed:
            changed = False
            for x in reversed(f.order):
                out = 0
                for n in f.next[x]:
                    out |= live.get(n, 0)
                if x in sites:
                    v = f.read[x] | BIT['r0']
                elif x in f.call:
                    v = out | f.read[x]
                    for t in f.call[x]:
                        v |= takes.get(t, ARGS)
                elif x in f.ends:
                    v = ARGS
                else:
                    v = f.read[x] | out & ~f.write[x]
                if v != live.get(x, 0):
                    live[x] = v
                    changed = True
        # what was set for nothing else, and what nobody has touched since the start, at each place
        dead, kept = {f.entry: 0}, {f.entry: ARGS}
        work = [f.entry]
        reads = 0
        while work:
            x = work.pop()
            out = 0
            for n in f.next[x]:
                out |= live.get(n, 0)
            if x in f.call or x in sites:
                d = c = 0
            else:
                set_ = f.may[x] & ARGS
                name, how = words[x]
                if name.startswith(('smull', 'umull', 'smlal', 'umlal', 'pop', 'ldm')) and (not name.startswith('ldm') or how.startswith('sp')):
                    set_ = 0                        # (half of a product, a register that only evens the stack)
                d = dead[x] & ~f.write[x] | set_ & ~out
                c = kept[x] & ~f.write[x]
            for n in f.next[x]:
                if n not in dead or d & ~dead[n] or c & ~kept[n]:
                    dead[n], kept[n] = dead.get(n, 0) | d, kept.get(n, 0) | c
                    work.append(n)
        for x in kept:
            reads |= kept[x] & f.read[x]
            for t in f.call.get(x, ()):
                reads |= kept[x] & takes.get(t, ARGS)
        have = takes.get(k, 0)
        theirs = collections.Counter(c for v in mine for c in map(tuple, v[0]))
        done = set()
        for x in sorted(sites):
            if x not in dead:
                continue
            count['calls'] += 1
            # the place in the table: the target's own load, straight above
            target, place, y = words[x][1], None, x
            while True:
                y -= 2 if f.thumb else 4
                if y not in words or y in f.call or y in f.indirect:
                    break
                name, how = words[y]
                if how.split(',')[0] == target and not name.startswith(('str', 'cmp', 'tst')):
                    if q := re.fullmatch(r'\w+, \[(\w+)(?:, #(0x[0-9a-f]+|\d+))?\]', how):
                        place = int(q[2] or '0', 0)
                    break
            target_reg = BIT.get(target, 0)
            sure = dead[x] & ~target_reg & ~WORDS[0]
            sure |= kept[x] & have & ~reads & ~target_reg & ~WORDS[0]
            maybe = kept[x] & have & reads & ~target_reg & ~WORDS[0]
            same = [m for (q, m), _ in theirs.items() if q == place]
            other = [m for (q, m), _ in theirs.items() if q is None]
            if same and len(set(same)) == 1:         # (how much of what ours passes the game's code shows, too)
                want = same[0] & ~WORDS[0]
                count['our arguments'] += bin(want).count('1')
                count['of them seen in the game'] += bin(want & (dead[x] | kept[x] & have)).count('1')
            if not sure and not (a.maybe and maybe):
                count['no argument for sure'] += 1
                continue
            if any(not sure & ~m for m in same or other):
                count['the same'] += 1
                if not (a.maybe and maybe and not any(not (sure | maybe) & ~m for m in same or other)):
                    continue
                kind = 'maybe'
            elif same or other:
                kind = 'DROPPED'
            else:
                count['no such call in ours'] += 1
                kind = 'unmatched'
            if kind == 'DROPPED':
                count['dropped'] += 1
            elif not a.maybe:
                continue
            best = max(same or other or [0], key=lambda m: bin(m & sure).count('1'))
            line = '%-9s %06X %-60s table %-5s the game passes %-14s ours %-14s at %x  %s' % (
                kind, k[0], at[k][0][:60], '?' if place is None else '%X' % place, names(sure if kind != 'maybe' else sure | maybe), names(best & ~WORDS[0]) if same or other else 'none', x, mine[0][2])
            if (kind, place, sure, maybe) not in done:
                done.add((kind, place, sure, maybe))
                lines.append(line)
    print('\n'.join(lines))
    print(dict(count))


if __name__ == '__main__':
    main()
