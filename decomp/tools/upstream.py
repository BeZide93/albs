"""Takes over the matched sources of albw-decomp-ai (MIT, https://github.com/7akeem0/albw-decomp-ai) as they are.

  upstream.py <clone>      replaces upstream/ with what the clone's functions.json lists, and the headers those files include

Nothing in there is edited by hand: what clang can't read is changed in copies when they are compiled (units.py).
"""
import json
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
KEEP = ('LICENSE', 'README.md', 'functions.json', 'funcs.json', 'docs/LESSONS.md', 'tools/fn.py', 'tools/audit.py')


def folders(entry):
    """The folders that a function's own flags name with -I."""
    words = (entry.get('flags') or '').split()
    return [words[i + 1] if w == '-I' else w[2:] for i, w in enumerate(words) if w.startswith('-I') and (w != '-I' or i + 1 < len(words))]


def needed(clone):
    index = json.load(open(os.path.join(clone, 'functions.json'), encoding='utf-8'))
    out, todo, missing = set(), [(e['path'], tuple(folders(e))) for e in index.values() if e.get('path')], set()
    seen = set()
    while todo:
        path, inc = todo.pop()
        if (path, inc) in seen:
            continue
        seen.add((path, inc))
        out.add(path)
        with open(os.path.join(clone, path), encoding='utf-8', errors='replace') as f:
            names = re.findall(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', f.read(), re.M)
        for name in names:
            for d in (os.path.dirname(path), *inc, 'shared/include'):
                p = os.path.normpath(os.path.join(d, name)).replace('\\', '/')
                if os.path.isfile(os.path.join(clone, p)):
                    todo.append((p, inc))
                    break
            else:
                missing.add((path, name))
    return out, missing


def main():
    clone, to = sys.argv[1], os.path.join(ROOT, 'upstream')
    files, missing = needed(clone)
    for d in ('shared',):
        for base, _, names in os.walk(os.path.join(clone, d)):
            files |= {os.path.relpath(os.path.join(base, n), clone).replace('\\', '/') for n in names}
    if os.path.isdir(to):
        shutil.rmtree(to)
    for p in sorted(files | set(KEEP)):
        os.makedirs(os.path.dirname(os.path.join(to, p)), exist_ok=True)
        shutil.copyfile(os.path.join(clone, p), os.path.join(to, p))
    commit = subprocess.run(['git', '-C', clone, 'log', '-1', '--format=%H %cs'], capture_output=True, text=True).stdout.strip()
    with open(os.path.join(to, 'SOURCE.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write(f'https://github.com/7akeem0/albw-decomp-ai\n{commit}\nCopied by tools/upstream.py; not edited here.\n')
    print(f'{len(files)} files from {commit}')
    for path, name in sorted(missing)[:12]:
        print(f'  {path} includes {name}, which is not there')
    print(len(missing), 'includes without a file')


if __name__ == '__main__':
    main()
