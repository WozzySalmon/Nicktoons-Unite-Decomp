#!/bin/bash
# setup.sh: prepares the PS2 comparison (tools/ps2/README.md) outside the repo, in $NICK_PS2.
# Needs your own PS2 disc image "Nicktoons Unite ps2! (USA).iso" in the repo's root, 7z, and the PS2
# compiler ee-gcc2.95.3-136.tar.gz (from decomp.me's compiler releases; Run Like Hell has a copy).
set -euo pipefail
repo=$(cd "$(dirname "$0")/../.." && pwd)
base=${NICK_PS2:-/root/tools/nicktoons_ps2}
iso=${1:-$repo/Nicktoons Unite ps2! (USA).iso}
compiler=${2:-/root/projects/rlh/rlh-decomp/compilers-dl/ee-gcc2.95.3-136.tar.gz}
objdump=${EE_OBJDUMP:-/root/tools/ps2dev/ps2dev/ee/bin/mips64r5900el-ps2-elf-objdump}
mkdir -p "$base/unite" "$base/cc/2.95.3-136"
[ -f "$base/unite/SLUS_212.84" ] || 7z e -y -o"$base/unite" "$iso" SLUS_212.84 > /dev/null
[ -s "$base/unite/text.dis" ] || "$objdump" -d -j .text --no-show-raw-insn "$base/unite/SLUS_212.84" > "$base/unite/text.dis"
[ -d "$base/cc/2.95.3-136/lib" ] || tar -xzf "$compiler" -C "$base/cc/2.95.3-136"
echo "ready in $base"
