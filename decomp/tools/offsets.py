"""Has the compiler check that every field of every class lies where it should, and that every class has its size."""
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check  # noqa: E402
import draft  # noqa: E402


def main():
    db = draft.database()
    draft.everything(db, draft.DRAFTS + '/all.hpp')
    rows = []
    for n, d in db.classes.items():
        if '<' in n and not re.fullmatch(r'[\w:]+<[\w:<>, *]+>', n) or not d['fields'] and not d['size']:
            continue
        for o, m, t, _ in d['fields']:
            if re.fullmatch(r'\w+', m or ''):
                rows.append((n, m, o, f'__builtin_offsetof({n}, {m})'))
        if d['size']:
            rows.append((n, '', d['size'], f'sizeof({n})'))
    path, left, other = draft.DRAFTS + '/offsets.cpp', rows, {}
    for _ in range(12):
        with open(path, 'w', encoding='utf-8') as f:
            f.write('#include "all.hpp"\nextern "C" const unsigned int offsets[] = {\n' + '\n'.join(r[3] + ',' for r in left) + '\n};\n')
        r = subprocess.run([check.CLANG, *check.FLAGS, *check.INCLUDE, '-w', '-fno-access-control', '-ferror-limit=500', '-fno-caret-diagnostics', '-S', '-o', '-', path], capture_output=True, text=True, encoding='utf-8')
        if not r.returncode:
            break
        wrong = {int(m[1]) - 3: m[2] for m in re.finditer(r'offsets\.cpp:(\d+):\d+: error: (.*)', r.stderr)}
        for k, e in wrong.items():
            other.setdefault(e[:60], []).append(f'{left[k][0]}::{left[k][1]}')
        left = [x for k, x in enumerate(left) if k not in wrong]
        if not wrong:
            return print(r.stderr[:2000])
    values = [int(x, 0) for x in re.findall(r'^\s*\.long\s+(\w+)', r.stdout[r.stdout.index('\noffsets:'):], re.M)][:len(left)]
    bad = {}
    for (n, f, o, _), v in zip(left, values):
        if o != v:
            bad.setdefault(n, []).append((f or 'size', o, v))
    print(len(rows), 'checks,', len(values), 'values,', len(bad), 'classes that are laid out wrong')
    for n, l in sorted(bad.items()):
        print(n, ', '.join(f'{f} {int(o):X} is {int(i):X}' for f, o, i in l[:4]), len(l))
    for k, l in sorted(other.items(), key=lambda x: -len(x[1]))[:15]:
        print(len(l), k, l[:4])


if __name__ == '__main__':
    main()
