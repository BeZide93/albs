"""Small things the compiler refuses in a draft, put right from what it says about them: casts for const and enums, callbacks with other
parameters, names declared twice. What was changed is kept in build/repairs.jsonl, and draft.py does it again each time it writes the function."""
import functools
import json
import os
import re

HERE = os.environ.get('DECOMP_ROOT') or os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PATH = HERE + '/build/repairs.jsonl'


@functools.lru_cache(None)
def kept():
    """{function: [(line, what it becomes or None)]}"""
    out = {}
    if os.path.exists(PATH):
        for s in open(PATH, encoding='utf-8'):
            if s.strip():
                a, old, new = json.loads(s)
                rows = out.setdefault(int(a, 16), [])
                rows[:] = [r for r in rows if r[0] != old] + [(old, new)]
    return out


def keep(a, rows):
    with open(PATH, 'a', encoding='utf-8', newline='\n') as f:
        f.write(''.join(json.dumps([f'{a:08X}', old, new], ensure_ascii=False) + '\n' for old, new in rows))
    kept().setdefault(a, []).extend(rows)


def again(a, lines):
    """The lines of a draft with what was put right before."""
    rows = kept().get(a)
    if not rows:
        return lines
    lines = '\n'.join(lines).split('\n')
    for old, new in rows:
        at = [i for i, s in enumerate(lines) if s == old]
        if new is None:
            if len(at) > 1:                                                 # the second declaration of the same
                del lines[at[-1]]
        else:
            for i in at:
                lines[i] = new
    return lines


def closing(s, i):
    """Where what begins at i ends: at a comma, a bracket or a semicolon that isn't inside."""
    depth, j = 0, i
    while j < len(s):
        ch = s[j]
        if ch in '"\'':
            q, j = ch, j + 1
            while j < len(s) and s[j] != q:
                j += 1 + (s[j] == '\\')
        elif ch in '([{':
            depth += 1
        elif ch in ')]}':
            if not depth:
                return j
            depth -= 1
        elif ch in ',;' and not depth:
            return j
        j += 1
    return j


def arguments(s, i):
    """[(from, to)] of the arguments of the call whose bracket opens at i."""
    out, j = [], i + 1
    while j < len(s):
        e = closing(s, j)
        while j < e and s[j] == ' ':
            j += 1
        out.append((j, e))
        if e >= len(s) or s[e] != ',':
            break
        j = e + 1
    return out


def cast(s, i, j, t):
    """s with the part from i to j as a type."""
    e = s[i:j]
    simple = re.fullmatch(r'[&*]?[\w.:]+(?:(?:->|\.|::)\w+|\[[^\[\]]*\]|\([^()]*\))*', e) and not re.match(r'[&*]?\w+::\w+$', e) or re.fullmatch(r'&[\w:<>]+::\w+', e)
    m = re.match(r'\((?:const )?[\w:]+[ *&]+\)', e)
    if m and not re.search(r' (?:[-+*/|&?]|<<|>>) ', e[m.end():]):          # another one instead
        return f'{s[:i]}({t}){e[m.end():]}{s[j:]}'
    return f'{s[:i]}({t}){e if simple else "(" + e + ")"}{s[j:]}'


def named(t):
    """A type as the compiler writes it: 'Exit' (aka 'void (X::*)(s32)') is said by what it is."""
    m = re.match(r"'([^']*)'(?: \(aka '([^']*)'\))?", t)
    s = m[2] if m[2] and ('::*' in m[2] or m[1] in ('Enter', 'Execute', 'Exit')) else m[1]
    return re.sub(r' ([*&]+)$', r'\1', s)


def one(lines, i, col, msg, notes):
    """The line put right, None for a line to leave out, or False."""
    s = lines[i]
    k = col - 1
    if m := re.match(r"cannot initialize (a parameter|return object|a variable|a member subobject) of type ('[^']*'(?: \(aka '[^']*'\))?) with an? (?:l|r)value of type ('[^']*'(?: \(aka '[^']*'\))?)", msg):
        t, have = named(m[2]), named(m[3])
        if have == 'void' or t.endswith('&') or 'anonymous' in t:
            return False
        if t.endswith(')') and '(*' in t or '[' in t:
            return False
        return cast(s, k, closing(s, k), t)
    if m := re.match(r"assigning to ('[^']*'(?: \(aka '[^']*'\))?) from ('[^']*'(?: \(aka '[^']*'\))?) discards qualifiers", msg) or \
            re.match(r"(?:incompatible (?:pointer|integer) to (?:pointer|integer) conversion )?assigning to ('[^']*'(?: \(aka '[^']*'\))?) from (?:incompatible type )?('[^']*'(?: \(aka '[^']*'\))?)", msg):
        e = re.search(r' = ', s)
        if not e or len(re.findall(r'(?<![=!<>]) = ', s)) != 1 or named(m[2]) == 'void':
            return False
        return cast(s, e.end(), closing(s, e.end()), named(m[1]))
    if 'assigning to a type with' in msg:
        return False
    if 'placement new expression with a const-qualified argument' in msg and s[k] == '&':
        return cast(s, k, closing(s, k), 'void*')
    if m := re.match(r"'this' argument to member function '(\w+)' has type 'const ([^']*)', but function is not marked const", msg):
        r = re.sub(rf'(?<![\w.>)\]])(\w+)\.(?={m[1]}\()', rf'(({m[2]}&)\1).', s)
        if r == s:
            r = re.sub(rf'(?<![\w.>)\]])(\w+)->(?={m[1]}\(|{re.escape(m[2])}::{m[1]}\()', rf'(({m[2]}*)\1)->', s)
        return r if r != s else False
    if m := re.match(r"incompatible operand types \('([^']*)' and '([^']*)'\)", msg):
        r = re.search(r'^( *return )(.*) \? (&?[\w.>-]+) : (&?[\w.>-]+);$', s)
        head = next((x for x in lines if not x.startswith((' ', '//', '/*')) and '(' in x), '')
        t = re.match(r'(?:const )?([\w:<>]+ ?[*&]+)', head)
        if r and t and '*' in t[1]:
            return f'{r[1]}{r[2]} ? ({t[1]}){r[3]} : ({t[1]}){r[4]};'
        return False
    if m := re.match(r"redefinition of '(\w+)'", msg):
        return None if re.fullmatch(r' +[\w:<>]+[ *]+\w+;(?: *//.*)?', s) and s in lines[:i] else False
    if m := re.match(r"no (?:matching|viable) (?:member )?(function|constructor|conversion)", msg):
        tried = []
        for n in notes:
            q = re.search(r"(?:no known conversion from ('[^']*'(?: \(aka '[^']*'\))?) to ('[^']*'(?: \(aka '[^']*'\))?) for (?:(\d+)\w\w|single|object) argument|"
                          r"(?:(\d+)\w\w|single) argument \(('[^']*'(?: \(aka '[^']*'\))?)\) would lose const qualifier)", n)
            if q:
                tried.append((q, n))
        for q, n in tried:
            x = re.search(r'[\w>]\(', s[k:]) if m[1] == 'function' else re.search(r'[\w>]\(', s[k:])
            if s[k:k + 1] == '(':
                at = k
            elif x:
                at = k + x.start() + 1
            else:
                continue
            args = arguments(s, at)
            j = int(q[3] or q[4] or 1) - 1
            if j >= len(args):
                continue
            a, b = args[j]
            if q[2]:
                t = named(q[2])
                if t.startswith('const ') and t.endswith('&') and t[6:-1].strip()[:1].isupper() and named(q[1]) in ('s32', 'int'):
                    continue
                if t.startswith('initializer') or t.endswith('&&') or '(' in t and '::*' not in t or re.fullmatch(r'const [\w:<>]+', t):
                    continue
                if t.endswith('&'):
                    have = named(q[1])
                    if have.endswith('*'):
                        return f'{s[:a]}*({t[:-1].strip()}*){s[a:b]}{s[b:]}'
                    continue
                return cast(s, a, b, t)
            t = re.sub(r'^const ', '', named(q[5]))
            return cast(s, a, b, t if t.endswith('*') else t + '*')
    return False


def repair(lines, errs):
    """The lines with everything put right that can be, and the rows to keep; or None."""
    lines, rows = '\n'.join(lines).split('\n'), []
    drop = set()
    seen = set()
    for i, col, msg, notes in errs:
        if not 0 <= i < len(lines) or i in seen:                            # one thing per line and round
            continue
        new = one(lines, i, col, msg, notes)
        if new is False or new == lines[i]:
            continue
        seen.add(i)
        rows.append((lines[i], new))
        if new is None:
            drop.add(i)
        else:
            lines[i] = new
    return ([s for i, s in enumerate(lines) if i not in drop], rows) if rows else None


def errors(err, tag):
    """[(line, column, message, notes)] of what the compiler says about a file."""
    out = []
    for m in re.finditer(rf'^.*?{re.escape(tag)}(?:\.cpp)?:(\d+):(\d+): (?:fatal )?(error|note): (.*)$|^.*?:(\d+):(\d+): (error|note): (.*)$', err, re.M):
        if m[3] == 'error':
            out.append((int(m[1]), int(m[2]), m[4], []))
        elif (m[3] or m[7]) == 'note' and out:
            out[-1][3].append(m[4] or m[8])
        elif m[7] == 'error':
            out.append((0, 0, m[8], []))
    return [x for x in out if x[0]]
