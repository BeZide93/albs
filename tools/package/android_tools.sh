#!/bin/bash
# The Android app's own build tools, with which it makes the native code from the player's game file on the phone, without a PC:
# the compiler (Zig), a Python, Capstone, the recompiler and its timing helper. Android runs programs only from an app's library
# folder, so they go into the APK as libraries (native/android/app/build.gradle.kts, -Palbw.tools=<out>).
#   ANDROID_NDK=<the NDK> [PYTHON=python3] tools/package/android_tools.sh <out>
# Windows: Git Bash; Linux; macOS. The downloads (Zig's and Capstone's versions as launcher.cpp's Downloads, all pinned by their
# SHA-256) are kept in build/android-tools-src. After a change to tools/albw/recomp or src/core/arm/albw_aot: again, before the app.
set -euo pipefail
cd "$(dirname "$0")/../.."
OUT=${1:?the folder to build into}
: "${ANDROID_NDK:?the NDK}"
PYTHON=${PYTHON:-python3}
SRC=build/android-tools-src W=build/android-tools-work
rm -rf "$OUT" "$W" && mkdir -p "$SRC" "$W"/{python,capstone,obj} "$OUT/lib/arm64-v8a"
[ -f tools/albw/recomp/decomp.bin ] || { echo "tools/albw/recomp/decomp.bin is missing: build the PC version first (ALBW_DECOMP=auto)" >&2; exit 1; }
fetch() {  # url sha256 file
    [ -f "$SRC/$3" ] || { curl -fsSL --proto '=https' -o "$SRC/$3.part" "$1" && mv "$SRC/$3.part" "$SRC/$3"; }
    if command -v sha256sum > /dev/null; then echo "$2 *$SRC/$3" | sha256sum -c --quiet; else echo "$2  $SRC/$3" | shasum -a 256 -c --quiet; fi
}
fetch https://ziglang.org/download/0.15.2/zig-aarch64-linux-0.15.2.tar.xz 958ed7d1e00d0ea76590d27666efbf7a932281b3d7ba0c6b01b0ff26498f667f zig.tar.xz
fetch https://www.python.org/ftp/python/3.14.2/python-3.14.2-aarch64-linux-android.tar.gz d842ed92a662e41f8008ad2ec6b0cb36e5872c64f073f5abfce7f8279a1c761c python.tar.gz
fetch https://files.pythonhosted.org/packages/39/01/6516910f546fbb996068207b9dd0229b14bc8dae223114d5e0e27d3cad11/capstone-5.0.9.tar.gz \
    0429af292ddc604d3c9344696807e281d5e728db029f00e6a4ea9e3bff1aac9e capstone.tar.gz
# (Zig's 20,000 files once: with the downloads)
if [ ! -f "$SRC/zig-0.15.2/LICENSE" ]; then
    rm -rf "$SRC/zig-0.15.2" "$SRC/zig-new" && mkdir "$SRC/zig-new"
    "$PYTHON" -I -c 'import sys, tarfile; tarfile.open(sys.argv[1]).extractall(sys.argv[2], filter="tar")' "$SRC/zig.tar.xz" "$SRC/zig-new"
    mv "$SRC"/zig-new/zig-* "$SRC/zig-0.15.2" && rmdir "$SRC/zig-new"
fi
tar -xzf "$SRC/python.tar.gz" -C "$W/python" --exclude='*/lib/lib[cs]*' --exclude='*/lib/python3.14/test'   # (SSL and SQLite, whose links Windows can't make: not used)
tar -xzf "$SRC/capstone.tar.gz" -C "$W/capstone" --strip-components 1

BIN=$(dirname "$(ls "$ANDROID_NDK"/toolchains/llvm/prebuilt/*/bin/clang{,.exe} 2> /dev/null | tail -1)")
T=(--target=aarch64-linux-android29 -O2 -fPIC -w "-ffile-prefix-map=$W=.")
L=(-Wl,-z,max-page-size=16384 -s)
P=$W/python/prefix C=$W/capstone/src LIB=$OUT/lib/arm64-v8a
"$BIN/clang" "${T[@]}" "-I$P/include/python3.14" tools/package/android/main.c "-L$P/lib" -lpython3.14 '-Wl,-rpath,$ORIGIN' -pie "${L[@]}" -o "$LIB/libalbw_build.so" & a=$!
# Capstone, ARM only
"$BIN/clang" "${T[@]}" -shared -DCAPSTONE_HAS_ARM -DCAPSTONE_USE_SYS_DYN_MEM -DCAPSTONE_SHARED "-I$C/include" "-I$C" "$C"/*.c "$C"/arch/ARM/*.c \
    -Wl,-soname,libcapstone.so "${L[@]}" -o "$LIB/libcapstone.so" & b=$!
# the timing helper, which on a PC the recompiler compiles and runs from its work folder
"$BIN/clang++" "${T[@]}" -std=c++20 -static-libstdc++ -Isrc tools/albw/recomp/ticks.cpp src/core/arm/dynarmic/arm_tick_counts.cpp -pie "${L[@]}" -o "$LIB/libalbw_ticks.so" & c=$!
wait $a; wait $b; wait $c
version=$(sed -n 's/^set(ALBW_NATIVE_VERSION "\([^"]*\)").*/\1/p' native/CMakeLists.txt | tr -d '\r')
"$PYTHON" tools/package/android/pack.py "$P" "$SRC/zig-0.15.2" "$W/capstone" "$version" "$OUT"
rm -rf "$W"
du -sh "$LIB"
