"""Names of C++ functions: from what the compiler calls them to what people write, in config/names/ for one."""
import functools
import os
import re
import subprocess

FILT = os.path.join(os.path.dirname(os.environ.get('CLANG', 'C:/msys64/ucrt64/bin/clang.exe')), 'c++filt.exe')
TYPES = {'char16': 'wchar_t', 's32': 'int', 'u32': 'unsigned int', 'f32': 'float', 'f64': 'double', 'u8': 'unsigned char', 's8': 'signed char', 'u16': 'unsigned short',
         's16': 'short', 's64': 'long long', 'u64': 'unsigned long long'}
KNOWN = {}


def demangle_all(names):
    """Fills the memory that demangle reads, many at a time: each run of c++filt takes a while."""
    todo = sorted({n for n in names if n.startswith('_Z') and n not in KNOWN})
    if todo:
        out = subprocess.run([FILT], input='\n'.join(todo), capture_output=True, text=True).stdout.split('\n')
        KNOWN.update((n, d.strip()) for n, d in zip(todo, out))


def demangle(n):
    if n.startswith('_Z') and n not in KNOWN:
        demangle_all([n])
    return KNOWN.get(n, n)


@functools.lru_cache(None)
def norm(text):
    """One way to write a name with its parameters."""
    text = re.sub(r'\b(struct|class|enum) ', '', text.strip()).replace('std::__va_list', 'va_list')
    text = re.sub(r'\b(' + '|'.join(TYPES) + r')\b', lambda m: TYPES[m[1]], text)
    text = re.sub(r'\bconst ((?:(?:un)?signed |long )*\w[\w:]*(?:<[^<>]*>)?)(?=\s*[*&,)])', r'\1 const', text)
    text = re.sub(r'\(void\)', '()', text)
    return re.sub(r'\s+', '', text)


@functools.lru_cache(None)
def bare(text):
    """The name without its parameters, and without the const that follows them."""
    text = re.sub(r'\)\s*const$', ')', text.strip())
    if not text.endswith(')') or text.endswith('operator()'):
        return re.sub(r'\s+', '', text)
    depth = 0
    for i in range(len(text) - 1, -1, -1):
        depth += (text[i] == ')') - (text[i] == '(')
        if not depth:
            return re.sub(r'\s+', '', text[:i])
    return text


def table(cls):
    """The compiler's name of a class's table of virtual functions."""
    parts = cls.split('::')
    m = ''.join(f'{len(p)}{p}' if '<' not in p else re.sub(r'^(\w+)<(\d+)>$', lambda q: f'{len(q[1])}{q[1]}ILi{q[2]}EE', p) for p in parts)
    return '_ZTV' + (f'N{m}E' if len(parts) > 1 else m)


def special(text):
    """'ctor', 'dtor' or ''."""
    b = bare(demangle(text)).split('::')
    return '' if len(b) < 2 else 'dtor' if b[-1] == '~' + b[-2].split('<')[0] else 'ctor' if b[-1] == b[-2].split('<')[0] else ''
