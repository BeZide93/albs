"""Assemble the APK's offline ARM64 compiler kit from pinned upstream distributions."""
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import tarfile
import tempfile
import urllib.request
import zipfile

ROOT = Path(__file__).resolve().parents[2]
PYTHON = ('https://www.python.org/ftp/python/3.14.4/python-3.14.4-aarch64-linux-android.tar.gz',
          '410fff96f47d818136f91f79c8f83202e1364aeaab2022d00fa70e53007ebde1')
ZIG = ('https://ziglang.org/download/0.15.2/zig-aarch64-linux-0.15.2.tar.xz',
       '958ed7d1e00d0ea76590d27666efbf7a932281b3d7ba0c6b01b0ff26498f667f')
CAPSTONE = ('https://codeload.github.com/capstone-engine/capstone/tar.gz/refs/tags/5.0.9',
            '0619da31af08152600af95c481527ef6d756c0a8404fca7544a4fdf6dfc2c0f9')


def digest(path):
    h = hashlib.sha256()
    with path.open('rb') as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b''):
            h.update(chunk)
    return h.hexdigest()


def unpack(source, directory, cache):
    url, expected = source
    archive = cache / expected
    if not archive.exists() or digest(archive) != expected:
        with tempfile.NamedTemporaryFile(dir=cache, delete=False) as tmp:
            part = Path(tmp.name)
        try:
            urllib.request.urlretrieve(url, part)
            if digest(part) != expected:
                raise ValueError(f'Checksum mismatch for {url}')
            part.replace(archive)
        finally:
            part.unlink(missing_ok=True)
    with tarfile.open(archive) as tar:
        tar.extractall(directory, filter='data')


def prepare(ndk, dest, cache):
    native = dest / 'jniLibs/arm64-v8a'
    assets = dest / 'assets'
    native.mkdir(parents=True, exist_ok=True)
    assets.mkdir(parents=True, exist_ok=True)
    cache.mkdir(parents=True, exist_ok=True)
    tools = next((ndk / 'toolchains/llvm/prebuilt').glob('*/bin'))
    clang = tools / ('clang.exe' if os.name == 'nt' else 'clang')
    cc = [str(clang), '--target=aarch64-linux-android29', '-O2', '-Wl,-z,max-page-size=16384']
    with tempfile.TemporaryDirectory(dir=dest) as tmp:
        work = Path(tmp)
        for source in (PYTHON, ZIG, CAPSTONE):
            unpack(source, work, cache)
        py = work / 'prefix'
        zig = work / 'zig-aarch64-linux-0.15.2'
        cap = work / 'capstone-5.0.9'
        for name in ('libpython3.14.so', 'libcrypto_python.so', 'libssl_python.so', 'libsqlite3_python.so'):
            shutil.copyfile(py / 'lib' / name, native / name)
        shutil.copyfile(zig / 'zig', native / 'libalbs_zig.so')
        entry = work / 'python.c'
        entry.write_text('#include <Python.h>\nint main(int argc, char **argv) { return Py_BytesMain(argc, argv); }\n')
        subprocess.run(cc + ['-I', str(py / 'include/python3.14'), str(entry), '-L', str(native),
                             '-lpython3.14', '-Wl,-rpath,$ORIGIN', '-o', str(native / 'libalbs_python.so')], check=True)
        subprocess.run(cc + ['-shared', '-fPIC', '-DCAPSTONE_USE_SYS_DYN_MEM', '-DCAPSTONE_HAS_ARM',
                             '-Iinclude', *map(str, sorted(cap.glob('*.c'))),
                             *map(str, sorted((cap / 'arch/ARM').glob('*.c'))),
                             '-o', str(native / 'libcapstone.so')], cwd=cap, check=True)
        subprocess.run(cc + ['-std=c++20', '-Isrc', 'tools/albw/recomp/ticks.cpp',
                             'src/core/arm/dynarmic/arm_tick_counts.cpp', '-lc++_static', '-lc++abi',
                             '-o', str(native / 'libalbs_ticks.so')], cwd=ROOT, check=True)

        archive = assets / 'recompiler.zip'
        with zipfile.ZipFile(archive, 'w', zipfile.ZIP_DEFLATED, compresslevel=2) as z:
            def add_tree(source, prefix, skip):
                for base, dirs, files in os.walk(source):
                    dirs[:] = sorted(d for d in dirs if d not in skip)
                    for name in sorted(files):
                        path = Path(base, name)
                        z.write(path, str(Path(prefix) / path.relative_to(source)))

            add_tree(py / 'lib/python3.14', 'python/lib/python3.14',
                     {'test', 'tests', 'idlelib', 'tkinter', 'ensurepip', '__pycache__'})
            add_tree(cap / 'bindings/python/capstone', 'site/capstone', {'__pycache__'})
            add_tree(zig / 'lib', 'zig/lib', {'libc', 'libtsan', 'docs', 'build-web'})
            headers = zig / 'lib/libc/include'
            for folder in ('any-linux-any', 'generic-musl', 'aarch64-linux-any', 'aarch64-linux-musl'):
                add_tree(headers / folder, 'zig/lib/libc/include/' + folder, set())
            z.write(zig / 'LICENSE', 'licenses/zig.txt')
            z.write(cap / 'LICENSE.TXT', 'licenses/capstone.txt')
            z.write(cap / 'LICENSE_LLVM.TXT', 'licenses/capstone-llvm.txt')
            for line in (ROOT / 'tools/albw/recomp/bundle_files.txt').read_text().splitlines():
                if line.strip() and not line.startswith('#'):
                    if line == "tools/albw/recomp/decomp.bin" and not (ROOT / line).is_file():
                        continue
                    z.write(ROOT / line, line)
        (assets / 'recompiler.id').write_text(digest(archive), encoding='ascii')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('ndk', 'output', 'cache'):
        parser.add_argument('--' + name, type=Path, required=True)
    args = parser.parse_args()
    prepare(args.ndk.resolve(), args.output.resolve(), args.cache.resolve())
