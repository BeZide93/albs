"""Finds block copies in the decompiled sources from a buffer that nothing fills.

  decomp_copies.py

The decompiler left out stores into a temporary when only a block copy (ldm and stm of several words) reads it afterwards. In
the text it is copy<3>(to, buffer), and some words of the buffer are written nowhere above it. Printed with the words that are.
"""
import collections
import pathlib
import re

SRC = pathlib.Path(__file__).resolve().parents[2] / 'decomp/src'
COPY = re.compile(r'\bcopy<(\d+)>\((.*)\);')


def functions(text):
    """(first line, lines) of each block that starts in the first column."""
    lines = text.split('\n')
    at = 0
    while at < len(lines):
        if lines[at] == '{':
            end = next((k for k in range(at, len(lines)) if lines[k] in ('}', '};')), len(lines) - 1)
            yield at, lines[at - 1], lines[at:end + 1]
            at = end
        at += 1


def split(arguments):
    depth = 0
    for k, c in enumerate(arguments):
        depth += (c in '([<') - (c in ')]>')
        if c == ',' and depth <= 0:
            return arguments[:k].strip(), arguments[k + 1:].strip()
    return arguments, ''


def main():
    found = 0
    for path in sorted(SRC.rglob('*.cpp')):
        for at, name, lines in functions(path.read_text(encoding='utf-8')):
            body = '\n'.join(lines)
            for k, line in enumerate(lines):
                m = COPY.search(line)
                if not m:
                    continue
                to, source = split(m[2])
                base = re.match(r'(?:\([^()]*\)\s*|&|\(|\*)*([A-Za-z_]\w*)', source)
                if not base:
                    continue
                v = base[1]
                declared = re.search(rf'^\s+[\w:<>*, ]+[ *&]{v}(\[[^\]]*\])?;', body, re.M)
                if not declared:
                    continue
                size = 4 * int(m[1])
                words, whole = set(), False             # which words of it are written before the copy, as far as the text shows
                start = re.search(rf'\b{v}\b\s*\)?\s*\+\s*(0x[0-9A-Fa-f]+|\d+)', source) or re.search(rf'\b{v}\[(\d+)\]', source)
                low = int(start[1], 0) if start else 0
                if start and '[' in start[0]:
                    low *= 4
                for other in lines[:k]:
                    if not re.search(rf'\b{v}\b', other) or re.match(rf'\s+[\w:<>*, ]+[ *&]{v}(\[[^\]]*\])?;', other):
                        continue
                    w = re.search(rf'field<([\w:*]+)>\(&?{v}, (0x[0-9A-Fa-f]+|\d+)\) [-+*/|&]?= ', other)
                    n = re.search(rf'\b{v}\[(\d+)\](?:\.\w+)? [-+*/|&]?= ', other)
                    e = re.search(rf'\b{v}\.(?:\w+\.)*([xyzwrgba])(\[\d+\])? [-+*/|&]?= ', other)
                    c = COPY.search(other)
                    if w:
                        words.add(int(w[2], 0) // 4)
                    elif n:
                        words.add(int(n[1]))
                    elif e:
                        words.add('xyzwrgba'.index(e[1]) % 4)
                    elif c and re.search(rf'\b{v}\b', split(c[2])[0]):
                        d = re.search(rf'\b{v}\b\s*\)?\s*\+\s*(0x[0-9A-Fa-f]+|\d+)', split(c[2])[0])
                        words.update(range(int(d[1], 0) // 4 if d else 0, (int(d[1], 0) // 4 if d else 0) + int(c[1])))
                    elif c:
                        continue
                    elif re.search(rf'\b{v}\b[^=]*[^=!<>]= |[(,] ?(\([^()]*\))*&?{v}\b|\b{v}\.\w+\(',
                                   re.sub(rf'field<[\w:*]+>\(&?{v}, \w+\)(?! [-+*/|&]?= )', 'R', other)):
                        whole = True
                others = whole or all(w in words for w in range(low // 4, low // 4 + size // 4))
                if not others:
                    found += 1
                    print(f'{path.relative_to(SRC).as_posix()}:{at + k + 1}\t{name[:90]}\t{line.strip()}\t{sorted(words)}')
    print(found, 'copies')


if __name__ == '__main__':
    main()
