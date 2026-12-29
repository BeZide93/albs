"""Finds functions of the decompiled source that store something on the other side of a call than the game does.

  decomp_order.py [--jobs N] [--all] [--only <text in the path>] [--out <file>]     (from decomp/, where orig/ and build/ are)

decomp/tools/check.py compares what a function leaves behind and what it passes to the functions it calls. For a function graded
"mocked", whose calls only ever ran as stand-ins, it can't tell whether memory held the same when each call was made: a member
cleared after its constructor instead of before looks right, and wipes what the constructor did. This runs both versions the same
way, logs their stores, and compares the memory outside the stack at every call. What the called function does behind its arguments
(decomp_extents.py) then says whether it matters:
  touches  it reads (R) or writes (W) the word that is not the same
  maybe    it passes the object on to something unknown
  virtual  a call through a table or pointer that gets the object
  global   a variable of the program
The rest (a word the call can't reach) is only counted.
"""
import argparse
import bisect
import collections
import concurrent.futures as cf
import ctypes
import os
import re
import struct
import subprocess
import sys
import time

ROOT = os.path.abspath('.')
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ENGINE = ROOT + '/build/engine_order.dll'
os.environ['ENGINE'] = ENGINE
os.environ.setdefault('OBJ', ROOT + '/build/obj_order')
sys.path[:0] = [ROOT + '/tools', os.path.dirname(os.path.abspath(__file__))]

LOG = '''
struct Logged { u32 calls, address, before, after; };
static std::vector<Logged> gLogged;
extern "C" __declspec(dllexport) const Logged* stored() { return gLogged.data(); }
extern "C" __declspec(dllexport) u32 storedCount() { return gLogged.size(); }
'''


def make_engine():
    """The checker's engine with a log of the stores."""
    t = open(ROOT + '/tools/engine/engine.cpp', encoding='utf-8').read()
    for old, new in (('static void write(u32 a, u32 size, u32 v, int rn = -1', LOG + 'static void write(u32 a, u32 size, u32 v, int rn = -1'),
                     ('    memcpy(p.data + (a & 0xFFF), &v, size);\n}\n', '''    u32 was, now;
    memcpy(&was, p.data + (a & 0xFFC), 4);
    memcpy(p.data + (a & 0xFFF), &v, size);
    memcpy(&now, p.data + (a & 0xFFC), 4);
    if (gMock && !isStack(a) && gLogged.size() < 20000) gLogged.push_back({ (u32)gCalls.size(), a & ~3u, was, now });
}
'''), ('    gHeld.clear();\n    gTouched.clear();', '    gHeld.clear(); gLogged.clear();\n    gTouched.clear();')):
        assert t.count(old) == 1, old
        t = t.replace(old, new)
    os.makedirs(ROOT + '/build', exist_ok=True)
    source = ROOT + '/build/engine_order.cpp'
    open(source, 'w', encoding='utf-8').write(t)
    subprocess.run([os.environ.get('CLANGXX', 'C:/msys64/ucrt64/bin/clang++.exe'), '-O2', '-march=x86-64-v3', '-ffp-contract=off', '-frounding-math', '-std=c++20', '-w',
                    '-shared', '-static', source, '-o', ENGINE], check=True)


FOUND = collections.defaultdict(dict)


def patch(check):
    e = check.engine()
    e.stored.restype = ctypes.c_void_p
    first, compare, target = check.Did.__init__, check.compare, check.target_of

    def did(self, e_, r):
        first(self, e_, r)
        n = e.storedCount()
        v = struct.unpack(f'<{4 * n}I', ctypes.string_at(e.stored(), 16 * n)) if n else ()
        self.stored = [v[k:k + 4] for k in range(0, len(v), 4)]

    def history(did):
        at = {}
        for calls, address, before, after in did.stored:
            h = at.setdefault(address, ([-1], [before]))
            if h[0][-1] == calls:
                h[1][-1] = after
            else:
                h[0].append(calls)
                h[1].append(after)
        return at

    def compared(ret, a, b, name='', takes={}, lo=0, hi=0, obj=None, *more, **named):
        diff = compare(ret, a, b, name, takes, lo, hi, obj, *more, **named)
        if (diff is None or isinstance(diff, check.Near)) and a.calls and not b.status and not a.status and len(a.calls) == len(b.calls):
            x, y = history(a), history(b)
            for address in x.keys() | y.keys():
                p, q = x.get(address), y.get(address)
                if check.OURS <= address < check.OURS + 2 * check.OURS_SIZE:
                    continue
                p, q = p or ([-1], [q[1][0]]), q or ([-1], [p[1][0]])
                for k in range(len(a.calls)):
                    v, w = p[1][bisect.bisect_right(p[0], k) - 1], q[1][bisect.bisect_right(q[0], k) - 1]
                    if v == w or check.word(v) == check.word(w) or check.unset(v) or check.unset(w) or check.partly(v, w) or check.same_text(v, w, obj) or check.same_float(v, w):
                        continue
                    c = a.calls[k]
                    args = tuple((j, address - c[1 + j]) for j in range(4) if c[1 + j] >= 0x1000 and 0 <= address - c[1 + j] < 0x2000)
                    if args or address < check.HEAP:
                        FOUND[name].setdefault((k, c[0], args or address), (v, w))
        return diff
    check.Did.__init__, check.compare = did, compared
    return target


def work(job):
    ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x4000)
    path, names = job
    import check
    global TARGET
    if 'TARGET' not in globals():
        TARGET = patch(check)
    FOUND.clear()
    try:
        text, code, error = check.ir_of(path)
        sigs = check.abi.demangled(check.abi.signatures(text), check.FILT)
        os.makedirs(os.path.dirname(check.object_path(path)), exist_ok=True)
        code, error = check.build(text, check.object_path(path, '.opaque'), True)
        if code:
            return path, {}, error
        left = {n for n in names if n in sigs}
        for hidden in (True, False):                            # calls that stay calls, and then those that go inside
            if not left or not hidden and check.build(text, check.object_path(path), False)[0]:
                break
            o = check.Obj(check.object_path(path, '.opaque' if hidden else ''))
            o.sane = check.sane_version(path, hidden, None)
            check.prepare()
            takes = check.load_world(o, sigs)
            for name, (entry, _) in o.functions().items():
                if name not in left:
                    continue
                check.engine().stubKind(0)
                grade = check.test_with(TARGET(name), entry, sigs[name], o, 60, name, takes, 6)[0]
                if grade in ('WRONG', 'untested', 'partial'):   # one of the two may have another function inside
                    grade = check.judge(TARGET(name), entry, sigs[name], o, 60, name, takes)[0]
                if grade not in ('WRONG', 'untested'):
                    left.discard(name)
        return path, {n: dict(v) for n, v in FOUND.items()}, ''
    except Exception as error:
        return path, {}, repr(error)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--jobs', type=int, default=20)
    p.add_argument('--only', default='')
    p.add_argument('--all', action='store_true')
    p.add_argument('--out', default=ROOT + '/build/order.txt')
    a = p.parse_args()
    make_engine()
    import check
    import decomp_extents
    want = {int(l.split('\t')[0], 16) for l in open(ROOT + '/config/progress.tsv') if a.all or l.split('\t')[2].strip() in ('mocked', 'partial', 'rounding', 'untested')}
    by_unit = collections.defaultdict(set)
    for base, _, files in os.walk(check.SRC):
        for f in files:
            path = os.path.join(base, f).replace('\\', '/')
            if f.endswith('.cpp') and a.only in path:
                by_unit[path] = set()
    objects = ROOT + '/build/obj'
    for path in list(by_unit):
        o = f'{objects}/{os.path.relpath(path, check.SRC)}'.replace('\\', '/')[:-4] + '.o'
        o = o if os.path.exists(o) else check.object_path(path).replace('obj_order', 'obj')
        if not os.path.exists(o):
            continue
        for n in check.Obj(o).functions():
            t = check.target_of(n)
            if t and t.addr in want:
                by_unit[path].add(n)
    jobs = sorted(((q, n) for q, n in by_unit.items() if n), key=lambda j: -len(j[1]))
    names = {}
    with open(ROOT + '/config/symbols.tsv', encoding='utf-8') as f:
        for line in f:
            p_ = line.rstrip('\n').split('\t')
            if len(p_) > 1:
                names.setdefault(int(p_[1], 16), p_[0])
    print(len(jobs), 'units,', sum(len(n) for _, n in jobs), 'names', flush=True)
    began, done, dropped, hits = time.time(), 0, 0, 0
    with cf.ProcessPoolExecutor(a.jobs) as ex, open(a.out, 'w', encoding='utf-8') as out:
        every, _ = decomp_extents.load(ex, REPO + '/build-decomp')
        does, touched = decomp_extents.behind(every)
        print('what each function does behind its arguments:', round(time.time() - began), 's', flush=True)
        for f in cf.as_completed([ex.submit(work, j) for j in jobs]):
            path, found, error = f.result()
            done += 1
            if error:
                print('!!', path, error[:300], file=out, flush=True)
            for name, v in sorted(found.items()):
                lines = {}
                for (k, target, where), (x, y) in sorted(v.items(), key=lambda i: i[0][0]):
                    callee = names.get(target & ~1, hex(target))
                    known = callee if callee in every else re.sub(r'([CD])1(?=E)', r'\g<1>2', callee)
                    if isinstance(where, int):
                        if callee.startswith('_Zn') or callee.startswith('_Zd'):
                            continue
                        kind, text = 'global', names.get(where, hex(where))
                    elif known not in every:
                        if callee.startswith('_Zn') or callee.startswith('_Zd') or target >> 28 == 15:
                            dropped += 1
                            continue
                        kind, text = 'virtual', f'argument {where[0][0]} + {where[0][1]:#x}'
                    else:
                        many = len(every[known][0])
                        kind = text = None
                        for j, o in where:
                            if j >= many:
                                continue
                            read, written = touched.get((known, j), ((), ()))
                            if o & ~3 in read or o & ~3 in written:
                                kind, text = 'touches', f'{"R" * (o & ~3 in read)}{"W" * (o & ~3 in written)} argument {j} + {o:#x}'
                                break
                            if does.get((known, j), (0, 0, 0, False))[3]:
                                kind, text = kind or 'maybe', text or f'argument {j} + {o:#x}'
                        if not kind:
                            dropped += 1
                            continue
                    lines.setdefault((kind, k, callee), []).append(f'{text}: {x:#x} in the game, {y:#x} in ours')
                if lines:
                    hits += 1
                    print(f'{os.path.relpath(path, check.SRC)}  {name}  {check.target_of(name).addr:08X}'.replace('\\', '/'), file=out)
                    for (kind, k, callee), texts in lines.items():
                        print(f'    {kind:<8} call {k} {callee}: {"; ".join(texts[:8])}{" ..." if len(texts) > 8 else ""}', file=out)
            out.flush()
            if done % 50 == 0:
                print(done, 'of', len(jobs), hits, 'found', round(time.time() - began), 's', flush=True)
    print(hits, 'functions,', dropped, 'words that the calls can\'t reach,', round(time.time() - began), 's')


if __name__ == '__main__':
    main()
