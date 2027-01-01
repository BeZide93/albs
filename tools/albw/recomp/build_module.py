"""Builds the recompiled code from the player's own dump into a library the game loads.

The launcher runs this (Game tab, "Recompiled code"): any build of the port, the public one
included, can then run A Link Between Worlds' code natively instead of on the JIT, while the package
itself holds no code from the game. The steps, like Woohoo! Flight School's pipeline:

  1. check    the dump: a decrypted A Link Between Worlds (USA, Europe or Japan) whose game code has
              the SHA-256 the recompiler's tables were made for (patchable.txt, extra_entries.txt,
              the port's patches; the European and Japanese games' through release_map_europe.inc
              and release_map_japan.inc); anything else is refused
  2. extract  the decompressed ExeFS .code and the ExHeader (ctr.py)
  3. analyze  find the code and recompile it to C++ (analyze.py, generate.py), with the timing
              table built from the emulator's own ARM11 cycle model (ticks.cpp); the USA release's
              functions come from the decompiled source where it has them (decomp.bin, decomp_code.py)
  4. compile  the generated C++ in parallel, then link albw_aot.dll / libalbw_aot.so /
              libalbw_aot.dylib (macOS)
  5. install  into <user>/albw/recomp/ with module.json; the game loads it at the next boot
              (src/core/arm/albw_aot/arm_aot.cpp) and checks it against its own aot_runtime.h
              and the program it runs

Usage:
  python build_module.py --dump <dump.3ds|.cci|.cxi> --user <user folder> [options]
  python build_module.py --setup-kit <kit folder> --zig-archive <zig .zip/.tar.xz>
                         --wheel <capstone .whl>

Options:
  --kit DIR        the build tools the launcher downloaded: zig/ (compiler), site/ (capstone)
  --cxx CMD        another C++ compiler instead of the kit's Zig, e.g. g++ (MSYS2) or clang++
  --jobs N         parallel compiles (default: logical processors)
  --extra FILE     more entry points (the game writes user/albw/recomp-jit-entries-core*.txt;
                   the launcher passes them on a rebuild)
  --port-version   recorded in module.json, so the launcher knows when to offer a rebuild
  --no-decomp      recompile everything: none of the decompiled functions (decomp.bin, decomp_code.py)
  --keep-work      keep the generated code and objects (<user>/albw/recomp-build/) for faster
                   rebuilds; by default only the library stays
  --target T       host (default: this PC's alinkbetweenscreens), or android-arm64: libalbw_aot.so for the
                   Android app, cross-compiled with the kit's Zig into <user>/albw/recomp-android/
                   (the generated code is the same; aot_runtime.h's SSE intrinsics come from
                   src/core/arm/albw_aot/a64/ there, on AArch64's FPCR). On a Mac (Apple Silicon)
                   host is AArch64 too: libalbw_aot.dylib, with the same a64/ intrinsics
  --work DIR       where the generated code and the objects go, in place of <user>/albw/recomp-build*/
  --ticks FILE     the timing helper (ticks.cpp) already compiled (both: the Android app, which
                   builds its own code: tools/package/android/start.py)

Output protocol for the launcher (stdout, one per line): "@step <n> <count> <text>",
"@progress <done> <total>", "@done <json>", "@error <text>". Everything else is log.

Everything made from the dump is game code and stays in the player's user folder.
"""
import argparse
import concurrent.futures
import contextlib
import ctypes
import errno
import filecmp
import hashlib
import json
import lzma
import os
import pathlib
import platform
import queue
import shutil
import struct
import subprocess
import sys
import tarfile
import threading
import time
import zipfile
import zlib

HERE = pathlib.Path(__file__).resolve().parent
REPO = HERE.parents[2]  # the source tree, or the package's recomp/ folder (same layout)
RUNTIME = REPO / 'src' / 'core' / 'arm' / 'albw_aot'
A64 = RUNTIME / 'a64'  # <emmintrin.h>/<xmmintrin.h> for AArch64 (albw_sse_a64.h)
sys.path.insert(0, str(HERE))

# The releases the recompiler's tables fit (patchable.txt, extra_entries.txt, the port's patches): by program id, the
# release's name and the SHA-256 of its decompressed ExeFS .code. The tables name the North American game's addresses
# (The Legend of Zelda: A Link Between Worlds, 2013); the European and Japanese games are other builds of the same code,
# their addresses translated (release_map_europe.inc, release_map_japan.inc; release_map.py).
RELEASES = {
    '00040000000EC300': ('USA', 'f1fb7b5a601c89b8f7bd35b05c0ec5399e67af59ddd67ae0d36d91575ff7778f'),
    '00040000000EC400': ('Europe', '3c9c605be4d0788702b11e4da2a17a7fa8552147d0800f2e3da5916fa2e98b5e'),
    '00040000000EC200': ('Japan', 'ba7e08facfbff52e9f02ab2c2e7cb5948f5d5304d7edaedd3b38b2b603351cdd'),
}
MAPS = {'00040000000EC400': 'release_map_europe.inc', '00040000000EC200': 'release_map_japan.inc'}


def translator(program_id):
    """The North American game's address -> this release's (None: none), for the tables; None: the same addresses."""
    if program_id not in MAPS:
        return None
    import bisect
    import re
    rows = [(int(a, 16), int(b, 16), int(c)) for a, b, c in re.findall(
        r'\{0x([0-9A-F]+)u, 0x([0-9A-F]+)u, (-?\d+)\}', (HERE / MAPS[program_id]).read_text())]
    starts = [r[0] for r in rows]

    def translate(address):
        i = bisect.bisect_right(starts, address) - 1
        return address + rows[i][2] if i >= 0 and address < rows[i][1] else None
    return translate


STEPS = 5
WINDOWS = os.name == 'nt'
MACOS = sys.platform == 'darwin'
# A Mac with Apple Silicon or an AArch64 Linux system: the host library is AArch64 code, its SSE intrinsics a64/'s
# (as the Android app's), and alinkbetweenscreens's runtime hash covers a64/albw_sse_a64.h as native/CMakeLists.txt adds it on
# AArch64
HOST_A64 = platform.machine().lower() in ('arm64', 'aarch64')
LINUX_A64 = HOST_A64 and not WINDOWS and not MACOS
LIBRARY = 'albw_aot.dll' if WINDOWS else 'libalbw_aot.dylib' if MACOS else 'libalbw_aot.so'
NO_WINDOW = 0x08000000 if WINDOWS else 0  # CREATE_NO_WINDOW
ANDROID = 'android-arm64'
# The C library functions the Android library may call, for the stand-in libc.so it links against
# (Android's own libc.so provides them when the app loads it).
ANDROID_LIBC = ['memcpy', 'memmove', 'memset', 'memcmp', 'strlen', 'strncmp', 'strcmp', 'malloc', 'calloc',
                'realloc', 'free', 'abort', '__cxa_atexit', '__cxa_finalize', '__stack_chk_fail', '__stack_chk_guard']


class BuildError(Exception):
    pass


def emit(*parts):
    print('@' + ' '.join(str(p) for p in parts), flush=True)


def log(text):
    print(text, flush=True)


def uses_a64(target='host'):
    """The library is AArch64 code with a64/'s intrinsics: the Android app's, or a Mac's own."""
    return target == ANDROID or (target == 'host' and HOST_A64)


def runtime_sha256(target='host'):
    """aot_runtime.h without carriage returns, as src/core/CMakeLists.txt hashes it; on AArch64
    (Android, a Mac) followed by a64/albw_sse_a64.h, as native/CMakeLists.txt hashes them there."""
    text = (RUNTIME / 'aot_runtime.h').read_bytes().replace(b'\r', b'')
    if uses_a64(target):
        text += (A64 / 'albw_sse_a64.h').read_bytes().replace(b'\r', b'')
    return hashlib.sha256(text).hexdigest()


def recipe_sha256(target='host'):
    """Everything besides the dump that decides the library's contents."""
    digest = hashlib.sha256()
    files = sorted(HERE.glob('*.py')) + sorted(HERE.glob('*.txt')) + [HERE / 'ticks.cpp'] + \
        sorted(HERE.glob('*.inc')) + sorted(HERE.glob('*.bin')) + sorted(RUNTIME.glob('aot_*')) + (sorted(A64.glob('*.h')) if uses_a64(target) else [])
    for path in files:
        digest.update(path.name.encode() + b'\0' + path.read_bytes().replace(b'\r', b''))
    return digest.hexdigest()


# -- files other programs may hold --------------------------------------------------------------

# Windows does not rename or remove what another program has open (a virus scanner reading the files just written, the
# search's indexer): tried again after these waits (seconds, 6 in all).
WAITS = (0.1, 0.2, 0.4, 0.8, 1.5, 3) if WINDOWS else ()


def patiently(do, *args):
    for wait in WAITS:
        try:
            return do(*args)
        except PermissionError as error:
            log('%s: trying again' % error)
            time.sleep(wait)
    return do(*args)


def remove_folder(folder):
    """Removes a folder, or as much of it as Windows lets go of."""
    for wait in WAITS:
        shutil.rmtree(folder, ignore_errors=True)
        if not os.path.lexists(folder):
            return
        log('%s cannot be removed yet: trying again' % folder)
        time.sleep(wait)
    shutil.rmtree(folder, ignore_errors=True)


def copy_file(source, target):
    try:
        shutil.copyfile(source, target)
    except PermissionError:   # in use there: fine when it is the same file
        if not (os.path.isfile(target) and filecmp.cmp(source, target, shallow=False)):
            raise


def copy_folder(source, target):
    os.makedirs(target, exist_ok=True)
    for entry in os.scandir(source):
        to = os.path.join(target, entry.name)
        if entry.is_dir():
            copy_folder(entry.path, to)
        else:
            patiently(copy_file, entry.path, to)


def move_folder(source, target):
    """Renames a folder; when Windows doesn't let go of it, or some of the old target could not be removed, its files
    are copied instead and the source stays."""
    try:
        patiently(os.rename, source, target)
    except OSError as error:
        if not WINDOWS:
            raise
        log('%s: copying it instead' % error)
        copy_folder(source, target)


def long_path(path):
    """The path as Windows takes it whatever its length. A plain one ends at 259 characters, unless long paths are
    turned on in Windows."""
    if not WINDOWS:
        return pathlib.Path(path)
    path = os.path.abspath(path)
    if path.startswith('\\\\?\\'):
        return pathlib.Path(path)
    return pathlib.Path('\\\\?\\UNC' + path[1:] if path.startswith('\\\\') else '\\\\?\\' + path)


# -- memory -------------------------------------------------------------------------------------

COMPILE_MEMORY = 2750 << 20      # what one zig compile reserves on Windows: 2.0 to 2.6 GB, whatever the file's size
SPARE_MEMORY = 2 << 30           # left for everything else on the PC
OUT_OF_MEMORY = (0xC000012D, 0xC0000017, 0xC00000A1, 1455)   # Windows' codes for it (a program that couldn't start, too)


def free_memory():
    """How much more memory Windows would hand out (RAM and page file), in bytes; None where it isn't counted ahead."""
    if not WINDOWS:
        return None

    class Status(ctypes.Structure):
        _fields_ = [('length', ctypes.c_uint32), ('load', ctypes.c_uint32)] + \
            [(name, ctypes.c_uint64) for name in ('ram', 'free_ram', 'most', 'free', 'space', 'free_space', 'extended')]
    status = Status()
    status.length = ctypes.sizeof(status)
    return status.free if ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(status)) else None


class Room:
    """Lets a compile start when there is memory for it. One per processor was too many for a PC with many of them: 32
    compiles ask for 64 GB, and past what it has Windows starts no more programs (#53: zig.exe, error 0xc000012d)."""
    NEW = 2.0       # a compile this young may not have asked for its memory yet (seconds)

    def __init__(self, limit_file=None):
        self.limit_file = limit_file
        self.lock = threading.Lock()
        self.started = {}
        self.most = 0
        self.waited = False

    def has_room(self):
        if not self.started:
            return True
        if self.limit_file:
            # Updated by the Android launcher. Let running compiles finish when the phone warms up.
            try:
                return len(self.started) < int(self.limit_file.read_text())
            except (OSError, ValueError):
                return False
        free = free_memory()
        if free is None:
            return True
        young = sum(1 for t in self.started.values() if time.time() - t < self.NEW)
        return free - young * COMPILE_MEMORY >= COMPILE_MEMORY + SPARE_MEMORY

    def __enter__(self):
        me = threading.get_ident()
        while True:
            with self.lock:
                if self.has_room():
                    self.started[me] = time.time()
                    self.most = max(self.most, len(self.started))
                    return self
                self.waited = True
            time.sleep(0.2)

    def __exit__(self, *problem):
        with self.lock:
            del self.started[threading.get_ident()]


def no_error_windows():
    """No window from Windows for a compiler that couldn't start: the build waited behind it, one for each file."""
    if WINDOWS:
        ctypes.windll.kernel32.SetErrorMode(0x0001 | 0x0002 | 0x8000)   # (the programs started from here inherit it)


# -- the compiler -------------------------------------------------------------------------------

class Compiler:
    """Zig from the kit (Clang), or a C++ compiler the player has."""

    def __init__(self, args):
        self.zig = None
        self.cache = None
        self.android = getattr(args, 'target', 'host') == ANDROID
        self.a64 = uses_a64(getattr(args, 'target', 'host'))
        # Each parallel compile gets its own Zig cache: many at once in one cache sometimes
        # failed with exit code 5 (access denied) and no message on Windows.
        self.slots = queue.Queue()
        self.device_kit = pathlib.Path(args.kit) if sys.platform == 'android' and args.kit and args.work else None
        self.room = Room(self.device_kit.parent / 'jobs' if self.device_kit else None)
        if args.cxx:
            self.command = args.cxx.split()
        elif os.environ.get('ALBW_CXX'):
            self.command = os.environ['ALBW_CXX'].split()
        else:
            zig = kit_zig(args.kit)
            if zig:
                self.zig = zig
                self.command = [str(zig), 'c++']
            else:
                found = shutil.which('g++') or shutil.which('clang++')
                if not found:
                    raise BuildError('No C++ compiler: download the build tools in the launcher.')
                self.command = [found]
        self.name = 'zig' if self.zig else pathlib.Path(self.command[0]).stem
        if self.zig:
            # Kept with the kit, so nothing lands in the player's profile folder.
            self.cache = pathlib.Path(args.kit) / 'cache'
            os.environ['ZIG_GLOBAL_CACHE_DIR'] = str(self.cache / 'global')
            os.environ['ZIG_LOCAL_CACHE_DIR'] = str(self.cache / 'local')
            # A fixed target, not the build machine's CPU: the library also runs where the
            # user folder is copied (the exe itself needs SSE4.2).
            self.target = ['-target', 'x86_64-windows-gnu' if WINDOWS else 'x86_64-linux-gnu.2.28',
                           '-mcpu=x86_64_v2']
        else:
            self.target = ['-march=x86-64-v2']
        if LINUX_A64 and not self.android:
            # Any 64-bit ARM Linux system (ARMv8.0) with glibc 2.28 or newer, as alinkbetweenscreens itself
            self.target = ['-target', 'aarch64-linux-gnu.2.28', '-mcpu=generic'] if self.zig else ['-march=armv8-a']
        if MACOS and not self.android:
            # Any Apple Silicon Mac (M1 or newer) on macOS 13 or newer, as alinkbetweenscreens itself
            self.target = (['-target', 'aarch64-macos.13.0', '-mcpu=apple_m1'] if self.zig else
                           ['-arch', 'arm64', '-mmacosx-version-min=13.0', '-mcpu=apple-m1'])
        if self.android:
            # Any 64-bit ARM phone (ARMv8.0). musl's headers stand in for Android's C library: the
            # library calls only memcpy-like functions, linked against a stand-in libc.so (link).
            if not self.zig:
                raise BuildError('The Android build needs the kit\'s Zig: download the build tools in the launcher.')
            self.target = ['-target', 'aarch64-linux-musl', '-mcpu=generic']

    def version(self):
        try:
            out = subprocess.run(self.command + ['--version'], capture_output=True, text=True,
                                 creationflags=NO_WINDOW, timeout=120)
            return (out.stdout or out.stderr).strip().splitlines()[0]
        except (OSError, IndexError, subprocess.TimeoutExpired):
            return self.name

    def flags(self):
        flags = self.target + (['-I', str(A64)] if self.a64 else []) + \
            ['-std=c++20', '-O1', '-g0', '-w', '-ffp-contract=off', '-fno-strict-aliasing',
             '-fno-exceptions', '-fno-rtti', '-fvisibility=hidden',
             '-DALBW_AOT_SHARED', '-I', str(RUNTIME)]
        if self.android:
            flags += ['-fno-threadsafe-statics', '-fno-stack-protector']   # no C++ runtime there
        if not WINDOWS or self.android:
            flags.append('-fPIC')
        return flags

    def compile(self, source, obj, extra=()):
        """None when it compiled, else what went wrong."""
        new = obj.with_name(obj.stem + '.new.o')   # in place only when whole: a build that is ended goes on from its objects
        cmd = self.command + self.flags() + list(extra) + ['-c', str(source), '-o', str(new)]
        env = None
        slot = None
        if self.cache:
            try:
                slot = self.slots.get_nowait()
            except queue.Empty:
                slot = 'x%d' % threading.get_ident()
            env = dict(os.environ, ZIG_LOCAL_CACHE_DIR=str(self.cache / 'local' / str(slot)))
        try:
            with self.room if self.zig else contextlib.nullcontext():
                result = subprocess.run(cmd, capture_output=True, text=True, creationflags=NO_WINDOW, env=env)
        finally:
            if slot is not None:
                self.slots.put(slot)
        if result.returncode == 0:
            patiently(os.replace, new, obj)
            return None
        new.unlink(missing_ok=True)
        obj.unlink(missing_ok=True)
        said = (result.stderr or result.stdout).strip()[-4000:]
        if result.returncode & 0xFFFFFFFF in OUT_OF_MEMORY or 'OutOfMemory' in said or 'out of memory' in said.lower():
            said = 'the computer ran out of memory. Close other programs and build again. ' + said
        return 'exit code %s: %s' % (hex(result.returncode & 0xFFFFFFFF) if WINDOWS else result.returncode, said)

    def link(self, objects, out, cwd):
        rsp = cwd / 'link.rsp'
        rsp.write_text('\n'.join('"%s"' % o.replace('\\', '/') for o in objects) + '\n')
        cmd = self.command + self.target + ['-shared', '-s', '-o', str(out), '@link.rsp']
        if self.android:
            # No C or C++ library linked in: the functions it calls come from Android's libc.so
            # (DT_NEEDED on a stand-in made here). 16 KB pages (Android 15), and nothing undefined.
            stub = cwd / 'android-libc'
            stub.mkdir(exist_ok=True)
            (stub / 'libc.c').write_text(''.join('void %s(void) {}\n' % name for name in ANDROID_LIBC
                                                 if name != '__stack_chk_guard') + 'long __stack_chk_guard;\n')
            result = subprocess.run(self.command[:-1] + ['cc'] + self.target +
                                    ['-shared', '-nostdlib', '-Wl,-soname,libc.so', '-o', str(stub / 'libc.so'),
                                     str(stub / 'libc.c')], capture_output=True, text=True, creationflags=NO_WINDOW)
            if result.returncode != 0:
                raise BuildError('The stand-in libc.so failed:\n%s' % (result.stderr or result.stdout)[-4000:])
            cmd += ['-nostdlib', '-Wl,-z,max-page-size=16384', '-Wl,-z,defs', '-Wl,-soname,libalbw_aot.so',
                    str(stub / 'libc.so')]
        if not self.zig and WINDOWS:
            cmd += ['-static-libgcc', '-static-libstdc++']
        if MACOS and not self.android:
            # Only libSystem: the library calls memcpy-like functions and no C++ library (no exceptions or RTTI)
            cmd += ['-nostdlib++', '-Wl,-install_name,@rpath/' + LIBRARY]
        result = subprocess.run(cmd, capture_output=True, text=True, cwd=str(cwd), creationflags=NO_WINDOW)
        if result.returncode != 0:
            raise BuildError('Linking failed:\n%s' % (result.stderr or result.stdout)[-4000:])
        # Zig also writes an import library and debug symbols beside it: not needed.
        for leftover in list(out.parent.glob('*.lib')) + list(out.parent.glob('*.pdb')):
            patiently(leftover.unlink)

    def ticks_command(self):
        """For generate.instruction_ticks: compiles the timing helper for this machine."""
        if MACOS:
            return self.command + (['-target', 'aarch64-macos.13.0' if HOST_A64 else 'x86_64-macos.13.0']
                                   if self.zig else [])
        if LINUX_A64:
            return self.command + (['-target', 'aarch64-linux-gnu.2.28'] if self.zig else [])
        return self.command + (['-target', 'x86_64-windows-gnu' if WINDOWS else 'x86_64-linux-gnu.2.28']
                               if self.zig else [])


def kit_zig(kit):
    if not kit:
        return None
    path = pathlib.Path(kit) / 'zig' / ('zig.exe' if WINDOWS else 'zig')
    return path if path.is_file() else None


# -- the steps ----------------------------------------------------------------------------------

def check_dump(dump):
    import ctr
    try:
        code, exheader, layout = ctr.read_game(dump)
    except FileNotFoundError:
        raise BuildError('The dump was not found: %s' % dump)
    except ValueError as error:
        if 'encrypted' in str(error):
            raise BuildError('This dump is encrypted. Decrypt it first (the game itself runs '
                             'from it, but the recompiler reads its code directly).')
        raise BuildError('Not a 3DS game dump (%s).' % error)
    except (OSError, struct.error) as error:
        raise BuildError('The dump could not be read (%s).' % error)
    if layout['program_id'] not in RELEASES:
        raise BuildError('This is not The Legend of Zelda: A Link Between Worlds (USA, Europe or Japan): program %s.' %
                         layout['program_id'])
    name, expected = RELEASES[layout['program_id']]
    digest = hashlib.sha256(code).hexdigest()
    if digest != expected:
        raise BuildError('This dump\'s game code is not the version of the %s release the recompiler supports '
                         '(SHA-256 %s...). A modified or damaged dump?' % (name, digest[:16]))
    log('The Legend of Zelda: A Link Between Worlds, the %s release (program %s)' % (name, layout['program_id']))
    return code, exheader, layout


def write_if_changed(path, data):
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)


def generate_code(work, code, exheader, layout, extras, compiler, args_no_decomp=False, ticks=None):
    import analyze
    import generate
    import decomp_code
    inputs = work / 'input'
    inputs.mkdir(parents=True, exist_ok=True)
    write_if_changed(inputs / 'code.bin', code)
    write_if_changed(inputs / 'exheader.bin', exheader)
    write_if_changed(inputs / 'layout.json', json.dumps(layout, indent=2).encode())
    an = analyze.Analyzer(code, layout)
    an.extra_files = [str(p) for p in extras]
    an.translate = translator(layout['program_id'])
    log('Analyzing the code...')
    text = code[:layout['text']['size']]
    # Only the USA dump matches the bundled decomp. Skip unpacking it for other releases.
    digest = hashlib.sha256(text).digest()
    decomp = None
    if not args_no_decomp and layout['program_id'] not in MAPS:
        decomp = decomp_code.load(digest.hex())
    if decomp:
        an.called = decomp.calls_out()
    an.run()
    log('Building the timing table...')
    generate.TICKS_COMMAND = compiler.ticks_command()
    generate.TICKS_PROGRAM = ticks
    an.ticks = generate.instruction_ticks(an, work / 'ticks')
    an.patchable = generate.patchable_instructions(an)
    regions = generate.all_regions(an)
    if decomp:
        regions = decomp_code.put_in(an, regions, decomp)
        decomp.ticks = generate.instruction_ticks(decomp, work / 'ticks')
        log('%d of the functions from the decompiled source, %d recompiled' % (
            decomp.used, sum(1 for r in regions if not r.an)))
    log('Translating...')
    return generate.generate(an, regions, work / 'generated', 6000, digest, 0x4000)


def translate_android(work, code, exheader, layout, extras, compiler, args):
    """Reuse a completed translation when Android stopped the app during compilation."""
    kit_version = (compiler.device_kit / 'version.txt').read_text()
    inputs = {'kit': kit_version, 'layout': layout, 'code': hashlib.sha256(code).hexdigest(),
              'decomp': not args.no_decomp, 'extras': [hashlib.sha256(p.read_bytes()).hexdigest() for p in extras]}
    checkpoint = work / 'translation.json'
    generated = work / 'generated'

    def sources():
        return {p.name: hashlib.sha256(p.read_bytes()).hexdigest() for p in generated.glob('aot_*.cpp')}

    if checkpoint.is_file():
        try:
            saved = json.loads(checkpoint.read_text())
            if saved['inputs'] == inputs and saved['sources'] == sources():
                log('Resuming from verified Android translation')
                return saved['stats']
        except (OSError, ValueError, KeyError, TypeError):
            pass
        checkpoint.unlink(missing_ok=True)
    stats = generate_code(work, code, exheader, layout, extras, compiler, args.no_decomp, args.ticks)
    pending = checkpoint.with_suffix('.tmp')
    pending.write_text(json.dumps({'inputs': inputs, 'sources': sources(), 'stats': stats}))
    pending.replace(checkpoint)
    return stats


def compile_all(work, compiler, jobs):
    generated = work / 'generated'
    objects = work / 'obj'
    objects.mkdir(parents=True, exist_ok=True)
    runtime_hash = runtime_sha256(ANDROID if compiler.android else 'host')
    sources = sorted(generated.glob('aot_*.cpp')) + [RUNTIME / 'aot_module.cpp']
    # Objects are reused when their source and the flags are unchanged.
    stamp = json.dumps({'cmd': compiler.command, 'flags': compiler.flags(), 'runtime': runtime_hash,
                        'module': hashlib.sha256((RUNTIME / 'aot_module.cpp').read_bytes()).hexdigest()})
    if compiler.device_kit:
        # The kit identity also covers generated headers and the compiler's include files.
        stamp += (compiler.device_kit / 'version.txt').read_text()
    stamp_file = objects / 'flags.json'
    if not stamp_file.exists() or stamp_file.read_text() != stamp:
        for old in objects.glob('*.o'):
            old.unlink()
    stamp_file.write_text(stamp)
    keep = {s.stem + '.o' for s in sources}
    for old in objects.glob('*.o'):
        if old.name not in keep:
            old.unlink()
    todo = []
    for source in sources:
        obj = objects / (source.stem + '.o')
        if not obj.exists() or obj.stat().st_mtime < source.stat().st_mtime:
            extra = ['-DALBW_AOT_RUNTIME_SHA256="%s"' % runtime_hash] if source.name == 'aot_module.cpp' else []
            todo.append((source, obj, extra))
    # Largest first: the long ones start early and the last minute is not one big file.
    todo.sort(key=lambda item: -item[0].stat().st_size)
    total = len(todo)
    log('Compiling %d of %d files with %d jobs' % (total, len(sources), jobs))
    emit('progress', 0, total)
    done = 0
    failed = []
    for slot in range(jobs):
        compiler.slots.put(slot)
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        futures = {pool.submit(compiler.compile, *item): item for item in todo}
        try:
            for future in concurrent.futures.as_completed(futures):
                problem = future.result()
                if problem:
                    log('%s: %s (trying again later)' % (futures[future][0].name, problem))
                    failed.append(futures[future])
                    continue
                done += 1
                emit('progress', done, total)
        except BaseException:
            for future in futures:
                future.cancel()
            raise
    if compiler.room.limit_file:
        log('Android peak parallel compiles: %d' % compiler.room.most)
    elif compiler.room.waited:
        log('At most %d files at once: there was memory for no more' % compiler.room.most)
    # Zig sometimes fails under load on Windows with exit code 5 (access denied, likely a
    # virus scanner holding a fresh file) and no message: those get more tries on their own.
    for source, obj, extra in failed:
        for attempt in range(3):
            problem = compiler.compile(source, obj, extra)
            if not problem:
                break
            time.sleep(1 + attempt)
        if problem:
            raise BuildError('%s failed to compile (%s)' % (source.name, problem))
        done += 1
        emit('progress', done, total)
    return [s.stem + '.o' for s in sources]


def install(work, user, compiler, objects, stats, args, started):
    import decomp_code
    out_dir = user / 'albw' / ('recomp-android' if compiler.android else 'recomp')
    library = 'libalbw_aot.so' if compiler.android else LIBRARY
    out_dir.mkdir(parents=True, exist_ok=True)
    temporary = work / ('new-' + library)
    if temporary.exists():
        temporary.unlink()
    compiler.link(objects, temporary, work / 'obj')
    target = out_dir / library
    if args.work:   # (maybe on another storage, from where it can't be renamed into place)
        near = out_dir / (library + '.new')
        shutil.copyfile(temporary, near)
        temporary.unlink()
        temporary = near
    try:
        patiently(os.replace, temporary, target)
    except PermissionError:
        raise BuildError('The game is still using the recompiled code: stop the game and build again.')
    kind = ANDROID if compiler.android else 'host'
    info = {
        'port_version': args.port_version or '',
        'target': kind,
        'runtime_sha256': runtime_sha256(kind),
        'recipe_sha256': recipe_sha256(kind),
        'program_id': args.program_id,
        'release': RELEASES[args.program_id][0],
        'code_sha256': RELEASES[args.program_id][1],
        'compiler': compiler.version(),
        'built': time.strftime('%Y-%m-%d %H:%M:%S'),
        'seconds': round(time.time() - started),
        'library_bytes': target.stat().st_size,
        'functions': stats.get('regions'),
        'instructions': stats.get('unique_instructions'),
        'interpreted_instructions': stats.get('interpreted_instructions'),
        'extra_entry_files': [str(p) for p in args.extra],
        # the decompiled functions in it (decomp_code.py): how many, and which version of them ('' for a release without)
        'decompiled': stats.get('decompiled'),
        'decomp': decomp_code.identity() if stats.get('decompiled') else '',
    }
    (out_dir / 'module.json').write_text(json.dumps(info, indent=1))
    return info


def raise_fd_limit():
    """Zig's linker keeps every object open while it links the library (372 of them), and macOS starts an app
    opened from the Finder with a limit of 256 open files: the compiler and linker inherit a higher one from
    here (macOS refuses an unlimited one). Windows has no such limit."""
    if WINDOWS:
        return
    import resource
    soft, hard = resource.getrlimit(resource.RLIMIT_NOFILE)
    want = 10240 if hard == resource.RLIM_INFINITY else min(hard, 10240)
    if soft != resource.RLIM_INFINITY and soft < want:
        try:
            resource.setrlimit(resource.RLIMIT_NOFILE, (want, hard))
        except (ValueError, OSError):
            pass


def build(args):
    started = time.time()
    raise_fd_limit()
    user = pathlib.Path(args.user).resolve()
    work = pathlib.Path(args.work).resolve() if args.work else user / 'albw' / ('recomp-build-android' if args.target == ANDROID else 'recomp-build')
    compiler = Compiler(args)
    log('Compiler: %s' % ' '.join(compiler.command))
    extras = [pathlib.Path(p) for p in args.extra if pathlib.Path(p).is_file()]

    emit('step', 1, STEPS, 'Checking the dump')
    code, exheader, layout = check_dump(args.dump)
    args.program_id = layout['program_id']   # (module.json: the launcher checks the game file is the same release)
    emit('step', 2, STEPS, 'Reading the game code')
    phase = time.monotonic()
    emit('step', 3, STEPS, 'Recompiling the game code')
    if compiler.device_kit:
        stats = translate_android(work, code, exheader, layout, extras, compiler, args)
    else:
        stats = generate_code(work, code, exheader, layout, extras, compiler, args.no_decomp, args.ticks)
    log(json.dumps({k: v for k, v in stats.items() if k != 'interpreted_by_reason'}))
    log('Analysis and translation: %.1f s' % (time.monotonic() - phase))
    phase = time.monotonic()
    emit('step', 4, STEPS, 'Compiling')
    objects = compile_all(work, compiler, args.jobs)
    log('Compiling: %.1f s' % (time.monotonic() - phase))
    phase = time.monotonic()
    emit('step', 5, STEPS, 'Installing')
    info = install(work, user, compiler, objects, stats, args, started)
    log('Linking and installing: %.1f s' % (time.monotonic() - phase))
    if compiler.cache:
        # Zig keeps a copy of every object there: hundreds of MB that a rebuild does not use.
        shutil.rmtree(compiler.cache / 'local', ignore_errors=True)
        shutil.rmtree(long_path(pathlib.Path(args.kit) / 'zig-unpack'), ignore_errors=True)   # (setup_kit's leftovers)
    if not args.keep_work:
        shutil.rmtree(work / 'generated', ignore_errors=True)
        shutil.rmtree(work / 'obj', ignore_errors=True)
        shutil.rmtree(work / 'input', ignore_errors=True)
    emit('done', json.dumps(info))


# -- the kit ------------------------------------------------------------------------------------

# Zig's parts for systems other than this one (C library sources and headers, sanitizers). A Mac
# keeps lib/libc/darwin (libSystem's stubs, which the library links against).
ZIG_TRIM_COMMON = ['doc', 'lib/libtsan', 'lib/libc/musl', 'lib/libc/wasi',
                   'lib/libc/freebsd', 'lib/libc/netbsd', 'lib/libc/openbsd'] + ([] if MACOS else ['lib/libc/darwin'])
ZIG_TRIM = ZIG_TRIM_COMMON + (['lib/libc/glibc'] if WINDOWS else
                              ['lib/libc/mingw', 'lib/libc/glibc'] if MACOS else ['lib/libc/mingw'])
# The C library headers kept (lib/libc/include/<target>): this system's, and the Android library's
# (--target android-arm64 compiles against musl's AArch64 headers; about 7 MB).
ZIG_HEADERS_ANDROID = {'any-linux-any', 'generic-musl', 'aarch64-linux-any', 'aarch64-linux-musl'}
ZIG_HEADERS_KEEP = ({'any-windows-any'} if WINDOWS else
                    {'any-macos-any', 'aarch64-macos-none', 'x86_64-macos-none'} if MACOS else
                    {'any-linux-any', 'generic-glibc', 'aarch64-linux-any', 'aarch64-linux-gnu'} if LINUX_A64 else
                    {'any-linux-any', 'generic-glibc', 'x86-linux-any', 'x86-linux-gnu'}) | ZIG_HEADERS_ANDROID


def setup_kit(args):
    """Unpacks the downloaded Zig and capstone into the kit folder (the launcher downloads them
    and checks their SHA-256 first)."""
    kit = long_path(args.setup_kit)
    kit.mkdir(parents=True, exist_ok=True)
    (kit / 'kit.json').unlink(missing_ok=True)   # the launcher's note that the kit is whole: written again after this
    emit('step', 1, 2, 'Unpacking Zig')
    zig = kit / 'zig'
    staging = kit / 'zig-unpack'
    remove_folder(staging)
    remove_folder(zig)
    archive = args.zig_archive
    if archive.endswith('.zip'):
        with zipfile.ZipFile(archive) as z:
            z.extractall(staging)
    else:
        with tarfile.open(archive) as t:
            t.extractall(staging, **({'filter': 'tar'} if sys.version_info >= (3, 12) else {}))
    top = [p for p in staging.iterdir() if p.is_dir()]
    if len(top) != 1:
        raise BuildError('unexpected Zig archive layout')
    for part in ZIG_TRIM:
        shutil.rmtree(top[0] / part, ignore_errors=True)
    headers = top[0] / 'lib' / 'libc' / 'include'
    if headers.is_dir():
        for folder in headers.iterdir():
            if folder.is_dir() and folder.name not in ZIG_HEADERS_KEEP:
                shutil.rmtree(folder, ignore_errors=True)
    move_folder(top[0], zig)
    shutil.rmtree(staging, ignore_errors=True)   # (what is held now goes after the build, or the next time)
    if not kit_zig(kit):
        raise BuildError('%s was removed right after it was unpacked, probably by an antivirus. Allow it there and try '
                         'again.' % ('zig.exe' if WINDOWS else 'zig'))
    if not WINDOWS:
        (zig / 'zig').chmod(0o755)
    emit('step', 2, 2, 'Unpacking capstone')
    site = kit / 'site'
    remove_folder(site)
    with zipfile.ZipFile(args.wheel) as z:
        z.extractall(site)
    if not WINDOWS:
        for lib in list(site.rglob('libcapstone.so*')) + list(site.rglob('libcapstone*.dylib')):
            lib.chmod(0o755)
    emit('done', json.dumps({'zig': str(zig), 'site': str(site)}))


DAMAGED = (zipfile.BadZipFile, zlib.error, EOFError, tarfile.TarError, lzma.LZMAError)   # what a damaged archive raises


def why_not_unpacked(error, kit):
    """An error of setup_kit in plain words, for the launcher to put after "The build tools could not be unpacked: "."""
    if isinstance(error, DAMAGED):
        return 'the downloaded file is damaged. Try again to download it anew.'
    if error.errno in (errno.ENOSPC, errno.EDQUOT) or getattr(error, 'winerror', None) in (39, 112):
        return 'the disk is full. Free some space and try again.'
    kit = long_path(kit)
    root = str(kit.parent.parent.parent)   # (user/albw/recomp-kit)
    name = str(error.filename or kit)
    name = name[len(root):].lstrip(os.sep) if name.startswith(root) else name
    if isinstance(error, PermissionError):
        try:
            probe = kit / 'write-test'
            probe.write_bytes(b'')
            probe.unlink()
        except OSError:
            return ('the folder %s cannot be written to. Allow it in your antivirus, or move A Link Between Screens to '
                    'another folder.' % os.path.join(*kit.parts[-3:]))
        return 'another program is using %s. Close it, or wait a little, and try again.' % name
    return '%s (%s)' % (error.strerror or type(error).__name__, name)


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('--dump')
    parser.add_argument('--user')
    parser.add_argument('--kit')
    parser.add_argument('--cxx')
    parser.add_argument('--jobs', type=int, default=os.cpu_count() or 4)
    parser.add_argument('--extra', action='append', default=[])
    parser.add_argument('--port-version')
    parser.add_argument('--no-decomp', action='store_true')
    parser.add_argument('--keep-work', action='store_true')
    parser.add_argument('--target', choices=['host', ANDROID], default='host')
    parser.add_argument('--work')
    parser.add_argument('--ticks')
    parser.add_argument('--setup-kit')
    parser.add_argument('--zig-archive')
    parser.add_argument('--wheel')
    parser.add_argument('--info', action='store_true', help='print the runtime and recipe hashes')
    args = parser.parse_args()
    no_error_windows()
    if WINDOWS:   # UTF-8 for the launcher and its log, not the system's code page: a folder's name may not be in it
        sys.stdout.reconfigure(encoding='utf-8', errors='replace')
        sys.stderr.reconfigure(encoding='utf-8', errors='replace')
    if args.kit and (pathlib.Path(args.kit) / 'site').is_dir():
        sys.path.insert(1, str(pathlib.Path(args.kit) / 'site'))
    try:
        if args.info:
            print(json.dumps({'runtime_sha256': runtime_sha256(args.target), 'recipe_sha256': recipe_sha256(args.target)}))
        elif args.setup_kit:
            if not (args.zig_archive and args.wheel):
                parser.error('--setup-kit needs --zig-archive and --wheel')
            try:
                setup_kit(args)
            except (OSError,) + DAMAGED as error:
                log('%s: %s' % (type(error).__name__, error))
                raise BuildError(why_not_unpacked(error, args.setup_kit))
        else:
            if not (args.dump and args.user):
                parser.error('--dump and --user are needed')
            build(args)
    except BuildError as error:
        emit('error', str(error).replace('\n', ' | '))
        sys.exit(1)
    except KeyboardInterrupt:
        emit('error', 'Canceled')
        sys.exit(1)
    except ImportError as error:
        emit('error', 'The build tools are incomplete (%s): download them again.' % error)
        sys.exit(1)
    except Exception as error:  # noqa: BLE001 - reported to the launcher
        import traceback
        traceback.print_exc()
        emit('error', '%s: %s' % (type(error).__name__, error))
        sys.exit(1)


if __name__ == '__main__':
    main()
