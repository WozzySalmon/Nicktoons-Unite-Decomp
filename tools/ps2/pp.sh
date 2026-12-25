#!/bin/bash
# pp.sh IN.cpp OUT.ii: preprocesses a source file for the PS2 compiler, with the headers changed for the
# PS2 (headers.patch) and 32-bit integer types (long has 64 bits there).
set -euo pipefail
repo=$(cd "$(dirname "$0")/../.." && pwd)
in=$(realpath "$1"); out=$(realpath -m "$2")
inc=$(mktemp -d); trap 'rm -rf "$inc"' EXIT
cp -r "$repo/include/." "$inc/"
patch -s -d "$inc" -p1 < "$repo/tools/ps2/headers.patch"
cd "$repo"
SN_NGC_PATH=build/compilers/ProDG/3.9.3 build/tools/wibo build/compilers/ProDG/3.9.3/ngccc.exe -E "-I$inc" -O2 "$in" > "$out"
sed -i 's/^typedef unsigned long TUINT32;/typedef unsigned int TUINT32;/; s/^typedef long TINT32;/typedef int TINT32;/' "$out"
