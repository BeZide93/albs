"""Puts the Android app's build tools where the app's build takes them from (../android_tools.sh):
    pack.py PYTHON ZIG CAPSTONE VERSION OUT
PYTHON, ZIG and CAPSTONE: their unpacked packages (Python's and Zig's for 64-bit ARM, Capstone's source). OUT gets
lib/arm64-v8a (its libraries that are compiled are there already), licenses/ and decomp.txt, which version of the
decompiled code the recompiler has (native/CMakeLists.txt tells the launcher)."""
import hashlib
import pathlib
import shutil
import sys
import zipfile

HERE = pathlib.Path(__file__).resolve().parent
REPO = HERE.parents[2]
RECOMP = REPO / 'tools' / 'albw' / 'recomp'
sys.path.insert(0, str(RECOMP))
# Of Python's library, what the build has no use for
WITHOUT = {'test', 'idlelib', 'tkinter', 'turtledemo', 'turtle.py', 'ensurepip', 'pydoc_data', 'pydoc.py', 'doctest.py', 'pdb.py', 'sqlite3',
           'asyncio', 'curses', 'dbm', 'venv', 'wsgiref', 'xmlrpc', 'xml', 'unittest', '_pyrepl', 'site-packages', 'lib-dynload', '__pycache__',
           'http', 'html', 'email', 'urllib', 'multiprocessing', 'mailbox.py', 'smtplib.py', 'imaplib.py', 'ftplib.py', 'poplib.py', 'ssl.py',
           'webbrowser.py', '__phello__'}
IN_C = ('_bisect', '_blake2', '_bz2', '_csv', '_ctypes', '_heapq', '_json', '_lzma', '_md5', '_pickle', '_posixsubprocess', '_queue', '_random',
        '_sha1', '_sha2', '_sha3', '_struct', '_zstd', 'array', 'binascii', 'fcntl', 'math', 'resource', 'select', 'unicodedata', 'zlib')


def zig_files(zig):
    """Zig's library as build_module.py --setup-kit leaves it, with only the C headers the Android library is compiled with."""
    import build_module
    out = {'lib/' + p.split('lib/', 1)[1] for p in build_module.ZIG_TRIM_COMMON if p.startswith('lib/')} | \
        {'lib/libc/darwin', 'lib/libc/glibc', 'lib/libc/mingw'}
    headers = zig / 'lib' / 'libc' / 'include'
    out |= {'lib/libc/include/' + p.name for p in headers.iterdir() if p.is_dir() and p.name not in build_module.ZIG_HEADERS_ANDROID}
    for path in sorted((zig / 'lib').rglob('*')):
        name = path.relative_to(zig).as_posix()
        if path.is_file() and not any(name.startswith(o + '/') for o in out):
            yield path, name


def main():
    import decomp_code
    python, zig, capstone = (pathlib.Path(p) for p in sys.argv[1:4])
    version, out = sys.argv[4], pathlib.Path(sys.argv[5])
    lib, licenses = out / 'lib' / 'arm64-v8a', out / 'licenses'
    licenses.mkdir(parents=True)
    standard = next((python / 'lib').glob('python3.*'))
    digest = hashlib.sha256(version.encode())
    with zipfile.ZipFile(lib / 'libalbw_build_files.so', 'w') as z:
        def put(name, data, packed=False):
            info = zipfile.ZipInfo(name)   # (without times: the same bytes each time)
            info.compress_type = zipfile.ZIP_DEFLATED if packed else zipfile.ZIP_STORED
            z.writestr(info, data, compresslevel=9 if packed else None)

        for path in sorted(standard.rglob('*.py')):
            name = path.relative_to(standard)
            if not WITHOUT & set(name.parts) and not name.parts[0].startswith('config-'):
                put(name.as_posix(), path.read_bytes())
        for path in sorted((capstone / 'capstone').glob('*.py')):
            put('capstone/' + path.name, path.read_bytes())
        put('start.py', (HERE / 'start.py').read_bytes())
        # the files (start.py unpacks them): packed, as they stay on the phone in here
        kit = [('zig/' + name, path) for path, name in zig_files(zig)]
        kit += [('recomp/' + line, REPO / line) for line in
                (row.strip() for row in (RECOMP / 'bundle_files.txt').read_text().splitlines()) if line and not line.startswith('#')]
        # Analyze only the source-built US decomp here. Android still verifies and analyzes the player's own dump.
        flow = out / 'decomp.flow'
        flow.write_bytes(decomp_code.encode_flow(decomp_code.Code(*decomp_code.header())))
        kit.append(('recomp/tools/albw/recomp/decomp.flow', flow))
        for name, path in kit:
            data = path.read_bytes()
            if name.startswith('recomp/') and path.suffix not in ('.bin', '.flow'):
                data = data.replace(b'\r\n', b'\n')
            digest.update(name.encode() + b'\0' + data)
            put('kit/' + name, data, True)
        put('kit/version.txt', '%s %s\n' % (version, digest.hexdigest()))
    shutil.copy(python / 'lib' / 'libpython3.14.so', lib)
    for name in IN_C:
        shutil.copy(next((standard / 'lib-dynload').glob(name + '.*.so')), lib / ('libalbw_py.%s.so' % name))
    shutil.copy(zig / 'zig', lib / 'libalbw_zig.so')
    for name, path in (('Python', standard / 'LICENSE.txt'), ('Zig', zig / 'LICENSE'), ('LLVM', zig / 'lib' / 'libcxx' / 'LICENSE.TXT'),
                       ('Capstone', capstone / 'LICENSE.TXT')):
        shutil.copy(path, licenses / ('LICENSE-%s.txt' % name))
    (out / 'decomp.txt').write_text(decomp_code.identity() + '\n')
    (out / 'version.txt').write_text(version + '\n')


main()
