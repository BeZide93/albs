"""What the Android app's build program begins with (main.c): Python's modules in C, the files the build needs, then
build_module.py.
    libalbw_build.so --tools DIR <build_module.py's options>
DIR: a folder of the app's own on the phone's storage. Everything of the build goes in there except the native code
itself; the launcher deletes it when the code is built."""
import importlib.machinery
import importlib.util
import os
import shutil
import sys

FOLDER = os.path.dirname(sys.executable)   # the app's libraries


class Finder:
    """Python's modules in C: libalbw_py.<name>.so beside the program."""

    @staticmethod
    def find_spec(name, path=None, target=None):
        file = os.path.join(FOLDER, 'libalbw_py.%s.so' % name)
        if os.path.exists(file):
            return importlib.util.spec_from_file_location(name, file, loader=importlib.machinery.ExtensionFileLoader(name, file))
        return None


def unpack(tools):
    """kit/ of libalbw_build_files.so as files: Zig's library, and the recompiler as the packages' recomp/ folder has it.
    Again only for another version of it (kit/version.txt)."""
    import zipfile
    kit = os.path.join(tools, 'kit')
    with zipfile.ZipFile(os.path.join(FOLDER, 'libalbw_build_files.so')) as z:
        version = z.read('kit/version.txt')
        try:
            with open(os.path.join(kit, 'version.txt'), 'rb') as f:
                if f.read() == version:
                    return kit
        except OSError:
            pass
        shutil.rmtree(kit, ignore_errors=True)
        names = [n for n in z.namelist() if n.startswith('kit/') and n != 'kit/version.txt']
        for i, name in enumerate(names):
            if i % 100 == 0:
                print('@unpack %d %d' % (i, len(names)), flush=True)
            z.extract(name, tools)
        with open(os.path.join(kit, 'version.txt'), 'wb') as f:   # (last: it is whole)
            f.write(version)
    return kit


def start():
    sys.meta_path.insert(0, Finder)
    if sys.argv[1:2] != ['--tools'] or len(sys.argv) < 3:
        sys.exit('libalbw_build.so --tools DIR <options>')
    tools = os.path.abspath(sys.argv[2])
    os.makedirs(tools, exist_ok=True)
    try:
        kit = unpack(tools)
        zig = os.path.join(kit, 'zig', 'zig')
        if os.path.lexists(zig):
            os.unlink(zig)   # (another update's: the app's folder has another name then)
        os.symlink(os.path.join(FOLDER, 'libalbw_zig.so'), zig)
        temporary = os.path.join(tools, 'tmp')
        shutil.rmtree(temporary, ignore_errors=True)
        os.makedirs(temporary)
    except OSError as error:
        print('@error The build tools could not be unpacked (%s).' % error, flush=True)
        sys.exit(1)
    os.environ.update(ZIG_LIB_DIR=os.path.join(kit, 'zig', 'lib'), LIBCAPSTONE_PATH=FOLDER, TMPDIR=temporary, HOME=tools)
    scripts = os.path.join(kit, 'recomp', 'tools', 'albw', 'recomp')
    sys.path.insert(0, scripts)
    sys.argv = [os.path.join(scripts, 'build_module.py'), '--kit', kit, '--work', os.path.join(tools, 'work'),
                '--ticks', os.path.join(FOLDER, 'libalbw_ticks.so')] + sys.argv[3:]
    import build_module
    build_module.main()
