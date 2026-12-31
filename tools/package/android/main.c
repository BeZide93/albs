/* The Android app's own build tools (../android_tools.sh): the program the launcher starts to build the native code from
   the player's game file on the phone. A Python of its own around build_module.py. Android runs programs only from the
   folder an app's libraries are installed in, and puts only files named lib*.so there: this is libalbw_build.so, Python's
   files and what the build needs are libalbw_build_files.so (a zip), and Python's modules in C libalbw_py.<name>.so
   (start.py finds them). */
#include <Python.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static void check(PyStatus s) {
    if (PyStatus_Exception(s)) Py_ExitStatusException(s);
}

int main(int argc, char **argv) {
    char own[4096], files[4200];
    const ssize_t n = readlink("/proc/self/exe", own, sizeof own - 1);
    if (n <= 0) return 1;
    own[n] = 0;
    snprintf(files, sizeof files, "%.*s/libalbw_build_files.so", (int)(strrchr(own, '/') - own), own);

    PyPreConfig before;
    PyPreConfig_InitIsolatedConfig(&before);
    before.utf8_mode = 1;
    check(Py_PreInitialize(&before));
    PyConfig c;
    PyConfig_InitIsolatedConfig(&c);
    c.site_import = 0;
    c.write_bytecode = 0;
    c.parse_argv = 0;
    c.module_search_paths_set = 1;
    check(PyConfig_SetBytesArgv(&c, argc, argv));
    check(PyConfig_SetBytesString(&c, &c.executable, own));
    check(PyConfig_SetBytesString(&c, &c.home, files));
    wchar_t *zip = Py_DecodeLocale(files, NULL);
    if (!zip) return 1;
    check(PyWideStringList_Append(&c.module_search_paths, zip));
    check(Py_InitializeFromConfig(&c));
    PyConfig_Clear(&c);
    const int failed = PyRun_SimpleString("import start\nstart.start()\n");   /* (sys.exit ends it here) */
    return Py_FinalizeEx() < 0 || failed ? 1 : 0;
}
