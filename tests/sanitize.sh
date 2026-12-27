#!/bin/bash
# Instrument the native editor and tests, with the normal release DSP library.
set -euo pipefail
cd "$(dirname "$0")/.."
build=${1:-build-mac}
mkdir -p "$build/sanitize"
flags=(-std=c++23 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -Ieditor -Iengine/include)
objects=()
for source in editor/*.cpp;do
  obj="$build/sanitize/${source##*/}.o"
  clang++ "${flags[@]}" -c "$source" -o "$obj"
  objects+=("$obj")
done
for test in text_test editor_test;do
  clang++ "${flags[@]}" "tests/$test.cpp" "${objects[@]}" "$build/engine/liblexodrom.a" -o "$build/sanitize/$test"
  "$build/sanitize/$test"
done
