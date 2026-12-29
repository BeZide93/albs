#!/bin/sh
# Builds the test engine (Windows): run from decomp/.
mkdir -p build && ${CLANGXX:-/c/msys64/ucrt64/bin/clang++} -O2 -march=x86-64-v3 -ffp-contract=off -frounding-math -std=c++20 -Wall -Wno-sign-compare -Wno-parentheses -Wno-bitwise-op-parentheses -shared -static tools/engine/engine.cpp -o build/engine_new.dll &&
{ mv -f build/engine.dll build/engine_old.dll 2>/dev/null; mv build/engine_new.dll build/engine.dll; }      # also while a check runs
