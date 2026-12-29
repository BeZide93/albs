"""The game's code: its functions, their names, and what is where.

  game.py update    find the functions again (from upstream/ and the code) and write config/functions.tsv
"""
import bisect
import functools
import glob
import json
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cxx  # noqa: E402

ROOT = os.environ.get('DECOMP_ROOT') or os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/')
CONFIG = json.load(open(ROOT + '/config/game.json', encoding='utf-8'))
BASE, TEXT_END, RODATA, RODATA_END, DATA_END, BSS_END = (int(CONFIG[k], 16) for k in 'base text_end rodata data data_end bss_end'.split())
FUNCTIONS = ROOT + '/config/functions.tsv'


class Function:
    __slots__ = ('addr', 'size', 'thumb', 'names')

    def __init__(self, addr, size, thumb):
        self.addr, self.size, self.thumb, self.names = addr, size, thumb, []

    @property
    def name(self):
        return self.names[0] if self.names else f'func_{self.addr:08X}'


class Game:
    def __init__(self, functions=True):
        with open(ROOT + '/orig/code.bin', 'rb') as f:
            self.image = f.read()
        self.symbols = []                                       # (address, name): config/names, a file for each area
        for path in sorted(glob.glob(ROOT + '/config/names/*.txt')):
            for line in open(path, encoding='utf-8'):
                p = line.split('#')[0].strip().split(None, 1)
                if len(p) == 2:                                 # the way people write it, or the compiler's name
                    a, n = int(p[0], 16), p[1].strip()
                    v = re.match(r'(?:vtable|table) (?:for |of )?([\w:]+(?:<\d+>)?)$', n)
                    self.symbols.append((a - 8, cxx.table(v[1])) if v else (a, n))
        import names
        self.symbols += names.variables()
        self.by_name, self.label = {}, {}                       # by the name as it is written, with parameters and without
        for a, n in self.symbols:
            self.by_name.setdefault(n, a)
            self.by_name.setdefault(cxx.norm(n), a)
            self.label.setdefault(a, n)
        if os.path.exists(ROOT + '/config/symbols.tsv'):           # what the sources call everything now: some signatures were corrected in them only
            for line in open(ROOT + '/config/symbols.tsv', encoding='utf-8'):
                p = line.rstrip('\n').split('\t')
                if len(p) == 2 and not line.startswith('#'):
                    a = int(p[1], 16)
                    self.by_name.setdefault(p[0], a & ~1 if a < TEXT_END else a)     # (odd: Thumb code, but data may be anywhere)
        self.helpers = {}                                       # what the game's compiler brought along: config/helpers.txt
        for line in open(ROOT + '/config/helpers.txt', encoding='utf-8') if os.path.exists(ROOT + '/config/helpers.txt') else ():
            p = line.split('#')[0].split()
            if len(p) >= 2:
                self.helpers[int(p[0], 16)] = p[1]
        self.rodata = RODATA
        self.functions = []
        if functions:
            for line in open(FUNCTIONS, encoding='utf-8'):
                a, size, mode = line.split()
                self.functions.append(Function(int(a, 16), int(size), mode == 'T'))
        self.at = {f.addr: f for f in self.functions}
        for a, n in self.symbols:
            if a & ~1 in self.at and not n.startswith('_ZTV'):
                self.at[a & ~1].names.append(n)
        self.starts = [f.addr for f in self.functions]

    def contains(self, a, n=1):
        return BASE <= a and a + n <= DATA_END

    def u32(self, a):
        return struct.unpack_from('<I', self.image, a - BASE)[0]

    def bytes(self, a, n):
        return self.image[a - BASE:a - BASE + n]

    def words(self, f):
        return struct.unpack_from(f'<{f.size // 4}I', self.image, f.addr - BASE)

    def function_at(self, a):
        i = bisect.bisect_right(self.starts, a) - 1
        f = self.functions[i] if i >= 0 else None
        return f if f and a < f.addr + f.size else None

    def name_of(self, a):
        if a in self.label:
            return self.label[a]
        f = self.at.get(a & ~1)
        return f.name if f else f'data_{a:08X}' if TEXT_END <= a < BSS_END else ''

    def text(self, a):
        """The string at an address, or None."""
        if not self.contains(a) or a < BASE:
            return None
        end = self.image.find(b'\0', a - BASE, a - BASE + 200)
        s = self.image[a - BASE:end] if end >= 0 else b''
        return s.decode('ascii') if len(s) > 1 and all(32 <= c < 127 or c in (9, 10) for c in s) else None

    def japanese(self, a):
        """The string in Shift-JIS at an address, or None."""
        if not self.contains(a) or a < BASE:
            return None
        end = self.image.find(b'\0', a - BASE, a - BASE + 200)
        s = self.image[a - BASE:end] if end >= 0 else b''
        try:
            t = s.decode('cp932')
        except UnicodeDecodeError:
            return None
        wide = sum('\u3040' <= c <= '\u30ff' or '\u4e00' <= c <= '\u9fff' for c in t)
        return t if wide > 1 and wide * 2 > len(t) and all(c.isprintable() or c in '\n\t\u3000' for c in t) and '*/' not in t and not any('\uff61' <= c <= '\uff9f' for c in t) else None

    def placeholders(self, a):
        """What a format text at an address asks for: 'w' a word, 'l' 64 bits, 'd' a double; None: there is no text."""
        import re
        if not self.contains(a) or a < BASE:
            return None
        s = self.image[a - BASE:a - BASE + 800]
        if len(s) > 3 and s[0] and not s[1] and not a & 1:
            n = next((i for i in range(0, len(s) - 1, 2) if s[i:i + 2] == b'\0\0'), -1)
            t = s[:n].decode('utf-16-le', 'replace') if n >= 0 else None
        else:
            n = s.find(b'\0')
            t = s[:n].decode('latin-1') if n >= 0 else None
        if not t or any(ord(c) < 32 and c not in '\t\n\r' for c in t):
            return None
        out = ''
        for m in re.finditer(r'%(?:%|[-+ #0]*(\*|\d+)?(?:\.(\*|\d+)?)?(hh|h|ll|l|z|t|j|L)?([a-zA-Z]))', t):
            if m[4]:
                out += 'w' * ((m[1] == '*') + (m[2] == '*')) + ('d' if m[4] in 'fFeEgGaA' else 'l' if m[3] in ('ll', 'j') and m[4] in 'diuxXo' else 'w')
        return out

    def wide_text(self, a):
        """The string of 16-bit characters at an address, or None."""
        if not self.contains(a) or a < BASE or a & 1:
            return None
        s = self.image[a - BASE:a - BASE + 400]
        n = next((i for i in range(0, len(s) - 1, 2) if s[i:i + 2] == b'\0\0'), -1)
        t = s[:n].decode('utf-16-le', 'replace') if n >= 0 else ''
        return t if n >= 0 and all(32 <= ord(x) < 127 or x in '\t\n' for x in t) else None

    @functools.cached_property
    def changed(self):
        """The words of the initialized data that code stores to by their address: variables, not constants."""
        found = set()
        for f in self.functions:
            if f.thumb:
                continue
            held, code = {}, self.words(f)
            for i, w in enumerate(code):
                k, rn, rd = w >> 25 & 7, w >> 16 & 15, w >> 12 & 15
                if w >> 28 == 15:
                    continue
                if w & 0x0F7F0000 == 0x051F0000:                # ldr rd, [pc, #n]
                    j = i + 2 + (w & 0xFFF if w >> 23 & 1 else -(w & 0xFFF)) // 4
                    held[rd] = code[j] if 0 <= j < len(code) and not w >> 22 & 1 else None
                elif (k == 2 or k == 6 and w & 0xE00 == 0xA00) and not w >> 20 & 1 and w >> 24 & 1 and held.get(rn):
                    n = w & 0xFFF if k == 2 else (w & 0xFF) * 4
                    found.add(held[rn] + (n if w >> 23 & 1 else -n) & ~3)
                elif w & 0x0F000000 == 0x0B000000:
                    for r in (0, 1, 2, 3, 12):
                        held.pop(r, None)
                elif k <= 3 and (w >> 20 & 1 or k <= 1):
                    held.pop(rd, None)
        return sorted(a for a in found if RODATA_END <= a < DATA_END)


@functools.lru_cache(None)
def the_game():
    return Game()


def update():
    up = json.load(open(ROOT + '/upstream/funcs.json'))

    def listed(name):
        with open(f'{ROOT}/upstream/shared/{name}', encoding='utf-8') as f:
            return {int(m.group(1), 16) for m in (re.match(r'\s*(?:0x)?([0-9A-Fa-f]{6,8})\b', line) for line in f) if m}
    st = sorted(a for a in (set(up['starts']) | listed('extra_starts.txt')) - listed('not_starts.txt') if BASE <= a < TEXT_END)
    g = Game(False)
    thumb = set()                                               # what ARM code calls with BLX, and what those call with BL
    for i, w in enumerate(struct.unpack_from(f'<{(TEXT_END - BASE) // 4}I', g.image)):
        if w >> 25 == 0x7D:
            t = BASE + 4 * i + 8 + (((w & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4 + (w >> 23 & 2)
            if BASE <= t < BASE + 0x1000:                       # the only place with Thumb code
                thumb.add(t)
    st = sorted(set(st) | thumb)
    size = {a: b - a for a, b in zip(st, st[1:] + [TEXT_END])}
    # A thunk to Thumb code: ldr pc, [pc, #-4]; address | 1.
    for a in st:
        if size[a] >= 8 and g.u32(a) == 0xE51FF004 and g.u32(a + 4) & 1:
            thumb.add(g.u32(a + 4) & ~1)
    todo = [a for a in thumb if a in size]
    while todo:
        a = todo.pop()
        for o in range(0, size[a] - 2, 2):
            h1, h2 = struct.unpack_from('<HH', g.image, a - BASE + o)
            if h1 >> 11 == 0x1E and h2 >> 11 == 0x1F:
                t = a + o + 4 + ((((h1 & 0x7FF) ^ 0x400) - 0x400) << 12) + ((h2 & 0x7FF) << 1)
                if t in size and t not in thumb:
                    thumb.add(t)
                    todo.append(t)
    with open(FUNCTIONS, 'w', encoding='utf-8', newline='\n') as f:
        f.writelines(f'{a:08X}\t{size[a]}\t{"T" if a in thumb else "A"}\n' for a in st)
    print(len(st), 'functions,', len(thumb & set(st)), 'of them Thumb:', ' '.join(f'{a:08X}' for a in sorted(thumb))[:600])


if __name__ == '__main__':
    if sys.argv[1:] == ['update']:
        update()
    else:
        print(__doc__)
