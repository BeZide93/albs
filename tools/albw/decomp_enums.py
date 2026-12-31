"""Finds values that don't fit the variable they are kept in, in the decompiled sources: a pointer or a count in a variable of
an enumeration's type, which is one byte here (the game's compiler makes enumerations as small as they can be).

  decomp_enums.py [--all]

Lists the casts to an enumeration of one or two bytes whose operand is wider; --all also those of a computed s32.
"""
import argparse
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parents[2] / 'decomp'


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--all', action='store_true')
    args = parser.parse_args()
    small = {}
    files = sorted((ROOT / 'include').rglob('*.hpp')) + sorted((ROOT / 'src').rglob('*.cpp'))
    for path in files:
        for name, base, body in re.findall(r'^\s*enum (\w+)(?: *: *(\w+))?\s*\{(.*?)\};', path.read_text(encoding='utf-8'), re.M | re.S):
            if base:
                if base[1:] in ('8', '16', 'har', 'hort'):
                    small[name] = 1 if base[1:] in ('8', 'har') else 2
                continue
            values = [int(v, 0) for v in re.findall(r'= (-?(?:0x[0-9A-Fa-f]+|\d+))', body)] or [0]
            low, high = min(values), max(values)
            size = 1 if -128 <= low and high < (128 if low < 0 else 256) else 2 if -32768 <= low and high < (32768 if low < 0 else 65536) else 4
            if size < 4:
                small[name] = size
    count = 0
    for path in sorted((ROOT / 'src').rglob('*.cpp')):
        function = ''
        for k, line in enumerate(path.read_text(encoding='utf-8').split('\n'), 1):
            if line and line[0] not in ' {}#/\t':
                function = line
            for m in re.finditer(r'\((\w+)\)(\((?:s32|u32)\)\s*[&(\w]|\(\([us]8\*\)|\([^()]*[+\-<>|&*][^()]*\))', line):
                if m[1] in small and (args.all or re.match(r'\((?:s32|u32)\)|\(\([us]8\*\)', m[2])):
                    count += 1
                    print(f'{path.relative_to(ROOT).as_posix()}:{k}', function[:70], line.strip()[:150], sep='\t')
    print(len(small), 'small enumerations,', count, 'casts')


if __name__ == '__main__':
    main()
