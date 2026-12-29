"""Checks that the fields in the decompiled headers are where their comments say.

  decomp_offsets.py [--jobs N]

Each field's line ends with its place in the object ("s32 mCourse; // C") and each class's comment says how large it is: clang
is asked for both. A field that grew moves everything behind it, which nothing else notices.
"""
import argparse
import concurrent.futures as cf
import os
import pathlib
import re
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decomp  # noqa: E402

INCLUDE = HERE.parents[1] / 'decomp/include'


def check(job):
    clang, path = job
    lines = path.read_text(encoding='utf-8').split('\n')
    text = [f'#include "{path.relative_to(INCLUDE).as_posix()}"', '#define AT(C, F, X) _Static_assert(__builtin_offsetof(C, F) == X, #C "::" #F " at " #X)']
    name = size = None
    space = []
    for k, line in enumerate(lines):
        m = re.match(r'// 0x([0-9a-f]+) bytes', line)
        if m:
            size = (int(m[1], 16), 'as far as is known' in line)
        m = re.match(r'namespace ([\w:]+) \{$', line)
        if m:
            space.append(m[1])
        if line.startswith('} // namespace') and space:
            space.pop()
        m = re.match(r'(?:class|struct) ([\w:]+)(?: : .*)?$', line)
        if m:
            name = '::'.join(space + [m[1]])
            if size and not size[1]:
                text.append(f'_Static_assert(sizeof({name}) == 0x{size[0]:x}, "sizeof {name} == 0x{size[0]:x}");')
            size = None
        if line.startswith('};'):
            name = None
        m = re.match(r'    [\w:<>*&, ]+?[ *&](\w+)(?:\[[^;]*\])?; // ([0-9A-F]+)$', line)
        if m and name and '(' not in line and not line.startswith('    static'):
            text.append(f'AT({name}, {m[1]}, 0x{m[2]});')
    r = subprocess.run([clang, *decomp.FLAGS, '-ferror-limit=0', '-I', str(INCLUDE), '-I', str(INCLUDE.parent), '-x', 'c++', '-fsyntax-only', '-'], input='\n'.join(text) + '\n',
                       capture_output=True, text=True, encoding='utf-8', errors='replace', creationflags=decomp.NO_WINDOW)
    bad = re.findall(r'(?:static assertion failed[^:]*: )(.*)', r.stderr)
    was = re.findall(r"note: expression evaluates to '([^']*)'", r.stderr)
    other = [x for x in r.stderr.split('\n') if 'error:' in x and 'static assertion' not in x]
    return path.relative_to(INCLUDE).as_posix(), len(text) - 2, [f'{a} ({b})' for a, b in zip(bad, was)], other


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--jobs', type=int, default=os.cpu_count() // 2)
    args = parser.parse_args()
    count = wrong = 0
    with cf.ThreadPoolExecutor(args.jobs) as pool:
        for name, n, bad, other in pool.map(check, [(decomp.find_clang(), p) for p in sorted(INCLUDE.rglob('*.hpp'))]):
            count += n
            wrong += len(bad)
            for b in bad:
                print(name, b, sep='\t')
            for o in other[:3]:
                print(name, 'not checked: ' + o[:160], sep='\t')
    print(count, 'fields and sizes,', wrong, 'elsewhere', file=sys.stderr)


if __name__ == '__main__':
    main()
