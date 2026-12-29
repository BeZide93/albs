"""How the drafts' reads of typed pointer arrays are written: at(i) where the count is checked, unsafeAt(i) where it isn't, pushBack(x)."""
import re

X = r'(?P<x>(?:\w+(?:\[\w+\])?(?:->|\.))*\w+(?:\[\w+\])?)'                    # what the array is
CALL = re.compile(r'\w\((?!\w+\*\))')


def same(a, b):
    return a.replace(' ', '') == b.replace(' ', '')


def balanced(s, i):
    """Where the bracket that opens at i closes."""
    depth, pairs = 0, {'(': 1, '[': 1, ')': -1, ']': -1}
    for j in range(i, len(s)):
        depth += pairs.get(s[j], 0)
        if not depth:
            return j
    return -1


def rewrite(lines):
    if not any('ptrs()' in s for s in lines):
        return lines
    out = [one(s) for s in lines]
    out = counted(out)
    return pushed(out)


def one(s):
    # (u32)X.mPtrNum > (u32)i ? X.ptrs()[i] : NULL
    s = re.sub(rf'\(u32\){X}(?P<d>\.|->)mPtrNum > \(u32\)(?P<i>\w+) \? (?P=x)(?P=d)ptrs\(\)\[(?P=i)\] : NULL', r'\g<x>\g<d>at(\g<i>)', s)
    s = re.sub(rf'\(u32\){X}(?P<d>\.|->)mPtrNum > (?P<i>\d+|0x[0-9A-F]+) \? (?P=x)(?P=d)ptrs\(\)\[(?P=i)\] : NULL', r'\g<x>\g<d>at(\g<i>)', s)
    s = re.sub(rf'{X}(?P<d>\.|->)mPtrNum (?:!= 0|> 0) \? \*(?P=x)(?P=d)ptrs\(\) : NULL', r'\g<x>\g<d>at(0)', s)
    return s


def counted(lines):
    """The same with the count in a variable, set just before."""
    out = list(lines)
    for i, s in enumerate(out):
        m = re.fullmatch(rf'(\s*)(?:[su]32 )?(?P<n>\w+) = {X}(?P<d>\.|->)mPtrNum;', s)
        if not m:
            continue
        for j in range(i + 1, min(i + 4, len(out))):
            t = re.sub(rf'\(u32\){m["n"]} > \(u32\)(\w+) \? {re.escape(m["x"] + m["d"])}ptrs\(\)\[\1\] : NULL', rf'{m["x"]}{m["d"]}at(\1)', out[j])
            t = re.sub(rf'\b{m["n"]} (?:!= 0|> 0) \? \*{re.escape(m["x"] + m["d"])}ptrs\(\) : NULL', f'{m["x"]}{m["d"]}at(0)', t)
            if t != out[j]:
                out[j] = t
                rest = [x for k, x in enumerate(out) if k != i and x is not None and re.search(rf'\b{m["n"]}\b', x)]
                if not rest or all(re.fullmatch(rf'\s*[su]32 {m["n"]};', x) for x in rest):
                    out[i] = None
                    for k, x in enumerate(out):
                        if x is not None and re.fullmatch(rf'\s*[su]32 {m["n"]};', x):
                            out[k] = None
                break
            if CALL.search(out[j]) or not out[j].startswith(m[1]):
                break
        out = [x if x is not None else None for x in out]
    return [x for x in out if x is not None]


def reads(lines):
    """What is read without looking at the count."""
    out = []
    for s in lines:
        at = 0
        while True:
            m = re.compile(rf'{X}(?P<d>\.|->)ptrs\(\)\[').search(s, at)
            if not m:
                break
            end = balanced(s, m.end() - 1)
            if end < 0 or re.match(r'\s*=[^=]', s[end + 1:]) or s[:m.start()].endswith('&'):
                at = m.end()
                continue
            s = f'{s[:m.start()]}{m["x"]}{m["d"]}unsafeAt({s[m.end():end]}){s[end + 1:]}'
            at = m.start() + 1
        out.append(s)
    return out


def pushed(lines):
    """if (X.mPtrNum < X.mPtrNumMax) { X.ptrs()[X.mPtrNum] = o; X.mPtrNum++; }"""
    s = '\n'.join(lines)
    a = rf'{X}(?P<d>\.|->)'
    b = r'(?P=x)(?P=d)'
    s = re.sub(rf'(?m)^(?P<in> *)if \({a}mPtrNum < {b}mPtrNumMax\) \{{\n +{b}ptrs\(\)\[{b}mPtrNum\] = (?P<o>[^;\n]+);\n +{b}mPtrNum(?:\+\+| = {b}mPtrNum \+ 1);\n(?P=in)\}}', r'\g<in>\g<x>\g<d>pushBack(\g<o>);', s)
    s = re.sub(rf'(?m)^(?P<in> *)(?:s32 )?(?P<n>\w+) = {a}mPtrNum;\n(?P=in)if \((?P=n) < {b}mPtrNumMax\) \{{\n +{b}ptrs\(\)\[(?P=n)\] = (?P<o>[^;\n]+);\n +{b}mPtrNum(?:\+\+| = (?P=n) \+ 1| = {b}mPtrNum \+ 1);\n(?P=in)\}}', r'\g<in>\g<x>\g<d>pushBack(\g<o>);', s)
    return reads(s.split('\n'))


if __name__ == '__main__':
    t = '''    s32 n = a->mList.mPtrNum;
    ActorModel* p = (u32)n > (u32)i ? a->mList.ptrs()[i] : NULL;
    x = mModels.mPtrNum != 0 ? *mModels.ptrs() : NULL;
    y = (u32)mModels.mPtrNum > (u32)k ? mModels.ptrs()[k] : NULL;
    if (mA.mPtrNum < mA.mPtrNumMax) {
        mA.ptrs()[mA.mPtrNum] = node;
        mA.mPtrNum++;
    }
    mA.ptrs()[v5] = 0;
    z = mA.ptrs()[mB[2] + 1]->go(mA.ptrs()[0]);'''
    print('\n'.join(rewrite(t.split('\n'))))
