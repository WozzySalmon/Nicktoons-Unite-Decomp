#!/bin/bash
# tools/loopdump.sh SRC FUNC_REGEX [extra compiler flags...]
#
# Compiles SRC with ProDG 3.9.3 (-O2, the game's flags) and -dL, and prints the
# loop optimiser's log for the functions whose ";; Function" line matches
# FUNC_REGEX: each loop's size in "real insns" and, for each loop-invariant
# instruction, whether it was moved out of the loop ("moved to N") or left in
# it ("not desirable"). GCC 2.95 runs the loop pass twice at -O2; the second
# block of lines is the second pass, which decides the final code.
#
# A constant (for example the high half of a string address) is moved only if
# threshold * savings * lifetime >= the loop's real insns; see
# docs/prodg_notes.md ("Loop-invariant motion").
#
# cc1plus writes the dump next to its temporary input (Z:/tmp, so /tmp here);
# this script deletes it afterwards.
set -e
R="$(cd "$(dirname "$0")/.." && pwd)"
src=$1
fn=$2
shift 2
d=$(mktemp -d /dev/shm/loopdump.XXXX)
trap 'rm -rf "$d"' EXIT
cp "$src" "$d/ld.cpp"
(cd "$d" && SN_NGC_PATH="$R/build/compilers/ProDG/3.9.3" timeout 300 \
    "$R/build/tools/wibo" "$R/build/compilers/ProDG/3.9.3/ngccc.exe" \
    -O2 -ffast-math -g -fno-weak -I"$R/include" -I"$R/build/GNOE78/include" "$@" -dL \
    -c ld.cpp -o ld.o >/dev/null 2>&1) || true
f=$(ls -t /tmp/ld*.loop 2>/dev/null | head -1)
if [ -z "$f" ]; then
    echo "loopdump: no dump written (compile error?)" >&2
    exit 1
fi
awk -v fn="$fn" '/^;; Function/{p=($0 ~ fn); if (p) print} p && /Loop from|Insn .*regno/' "$f"
rm -f /tmp/ld*.loop
