"""What a source's functions take and return, read from clang's own output: the registers they use follow from it."""
import functools
import re
import subprocess


class Sig:
    """params: [(kind, detail)]. Kinds: int (bits, signed or None), ptr (never NULL, bytes known to be there), float, double,
    floats n, doubles n (a small struct of them), words n, longs n, memory n (a big struct), result (where the result goes)."""
    __slots__ = ('ret', 'params', 'this', 'types')

    def __init__(self, ret, params, this=False, types=()):
        self.ret, self.params, self.this, self.types = ret, params, this, types

    def __repr__(self):
        return f'{self.ret} {self.params} {self.types}'


def split(s):
    out, depth, start = [], 0, 0
    for i, c in enumerate(s):
        depth += (c in '([{<') - (c in ')]}>')
        if c == ',' and not depth:
            out.append(s[start:i])
            start = i + 1
    return [x.strip() for x in out + [s[start:]] if x.strip()]


class Types:
    def __init__(self, text):
        self.named = {m[1].strip('"'): m[2] for m in re.finditer(r'^%("[^"]+"|[\w.$:]+) = type (.*)$', text, re.M)}

    @functools.lru_cache(None)
    def flat(self, t):
        """The scalars of a type, in order."""
        t = t.strip()
        if t.startswith('%'):
            return self.flat(self.named.get(t[1:].strip('"'), 'opaque'))
        if t.startswith('<{'):
            return self.flat(t[1:-1])
        if t.startswith('{'):
            return tuple(x for p in split(t[1:-1]) for x in self.flat(p))
        m = re.match(r'\[(\d+) x (.*)\]$', t)
        if m:
            return self.flat(m[2]) * int(m[1]) if int(m[1]) < 4096 else ('i32',) * 4096
        return () if t in ('opaque', 'void') else (t,)

    def size(self, t):
        at, most = 0, 1
        for x in self.flat(t):
            n = {'float': 4, 'double': 8, 'ptr': 4}.get(x) or max(1, int(x[1:]) // 8 if x[0] == 'i' and x[1:].isdigit() else 4)
            at = (at + n - 1) // n * n + n
            most = max(most, n)
        return (at + most - 1) // most * most

    def kind(self, t):
        if t == 'ptr':
            return 'ptr', (False, 0)
        if t in ('float', 'double', 'void'):
            return t, None
        if re.fullmatch(r'i\d+', t):
            return 'int', (int(t[1:]), None)
        f = self.flat(t)
        if f and len(f) <= 4 and set(f) == {'float'}:
            return 'floats', len(f)
        if f and len(f) <= 4 and set(f) == {'double'}:
            return 'doubles', len(f)
        if f and set(f) == {'i64'}:
            return 'longs', len(f)
        return 'words', (self.size(t) + 3) // 4


WORDS = re.compile(r'(?:noundef|nonnull|zeroext|signext|noalias|writable|readonly|readnone|writeonly|returned|nocapture|nofree|inreg|immarg|'
                   r'dead_on_unwind|dead_on_return|nocreateundeforpoison|align \d+|'
                   r'dso_local|internal|weak_odr|linkonce_odr|weak|external|hidden|protected|unnamed_addr|local_unnamed_addr|comdat|'
                   r'arm_aapcs_vfpcc|arm_aapcscc|arm_apcscc|fastcc|ccc|available_externally|extern_weak|mustprogress)\b|'
                   r'\b(?:dereferenceable(?:_or_null)?|captures|nofpclass|range)\([^)]*\)')


def parameter(p, types):
    m = re.search(r'\b(sret|byval)\(((?:[^()]|\([^()]*\))*)\)', p)
    if m and m[1] == 'sret':
        return 'result', types.size(m[2])
    if m:
        return 'memory', (types.size(m[2]) + 3) // 4
    known = re.search(r'dereferenceable\((\d+)\)', p)
    t = WORDS.sub('', re.sub(r'\s+%[\w.$"-]+$', '', p)).split()
    t = ' '.join(t) if t else 'i32'
    k, d = types.kind(t)
    if k == 'int' and d[0] < 32:
        d = (d[0], True if 'signext' in p else False if 'zeroext' in p else None)
    if k == 'ptr':
        d = ('nonnull' in p, int(known[1]) if known else 0)
    return k, d


def signatures(text):
    """{name: Sig} of the functions that intermediate code defines or declares."""
    types, out = Types(text), {}
    for m in re.finditer(r'^(?:define|declare) ([^@\n]*)@("(?:[^"]+)"|[\w$.]+)\(', text, re.M):
        name, i, depth = m[2].strip('"'), m.end(), 1
        if name.startswith('llvm.'):
            continue
        j = i
        while depth:
            depth += {'(': 1, ')': -1}.get(text[j], 0)
            j += 1
        ps = split(text[i:j - 1])
        params = [parameter(p, types) for p in ps if p != '...']
        k = types.kind(' '.join(WORDS.sub('', m[1]).split()) or 'void')
        if k[0] == 'int':
            k = 'int', (k[1][0], True if 'signext' in m[1] else False if 'zeroext' in m[1] else None)
        this = bool(re.match(r'_ZNK?', name)) and bool(params) and params[params[0][0] == 'result' and len(params) > 1][0] == 'ptr'
        out[name] = Sig(k, params, this)
    return out


def demangled(sigs, cxxfilt):
    """Adds the C++ types of the parameters, where a name holds them."""
    names = [n for n in sigs if n.startswith('_Z')]
    r = subprocess.run([cxxfilt], input='\n'.join(names), capture_output=True, text=True).stdout.split('\n') if names else []
    for n, d in zip(names, r):
        d = d.strip()
        end = d.rfind(')')
        depth, i = 0, end
        while i > 0:
            depth += (d[i] == ')') - (d[i] == '(')
            if not depth:
                break
            i -= 1
        ps = split(d[i + 1:end]) if end > 0 else []
        s, skip = sigs[n], 0
        while skip < len(s.params) and len(s.params) - skip > len(ps):
            skip += 1                                           # the hidden ones: the result's place, this
        if len(s.params) - skip == len(ps):
            owner = re.match(r'(.*)::[^:]*$', d[:i])
            s.types = tuple((['', owner[1] if owner else ''][-skip:] if skip else []) + ps)
            s.types = ('',) * (len(s.params) - len(s.types)) + s.types
    return sigs


def layout(sig):
    """[(parameter index, 'r' or 's', number)]: which words and float registers the arguments take, r4 and on being the stack's words."""
    out, core, stack, free, closed = [], 0, 4, set(range(16)), False
    for i, (k, d) in enumerate(sig.params):
        if k in ('float', 'floats', 'double', 'doubles'):
            n, width = (1 if d is None else d), 2 if k.startswith('double') else 1
            at = next((a for a in range(0, 17 - n * width, width) if set(range(a, a + n * width)) <= free), None)
            if at is not None and not closed:
                free -= set(range(at, at + n * width))
                out += [(i, 's', at + j) for j in range(n * width)]
                continue
            closed = True
            stack += (stack & 1) if width == 2 else 0
            out += [(i, 'r', stack + j) for j in range(n * width)]
            stack += n * width
            continue
        n = {'words': d, 'memory': d, 'longs': (d or 0) * 2 if k == 'longs' else 0}.get(k) or (2 if k == 'int' and d[0] == 64 else 1)
        even = k == 'longs' or k == 'int' and d[0] == 64
        if core < 4:
            core += core & 1 if even else 0
        for j in range(n):
            if core < 4 and (stack == 4 or j or n == 1) and (core + n <= 4 or stack == 4):
                out.append((i, 'r', core))
                core += 1
            else:
                core = 4
                if not j and even:
                    stack += stack & 1
                out.append((i, 'r', stack))
                stack += 1
    return out
