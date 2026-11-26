#!/bin/sh
# Boots the rebuilt game in Dolphin.
#
# Dolphin can run a game from an extracted disc folder. This script makes one in
# build/GNOE78/disc: a hard-linked copy of orig/GNOE78/disc (your extracted
# disc), with the rebuilt sys/main.dol and files/vmtext.bin in place of the
# retail ones.
#
# Usage: tools/run_dolphin.sh [SECONDS] [extra dolphin-emu-nogui args...]
#   SECONDS (default 30): stop after this long. Frames are dumped to
#   ~/.local/share/dolphin-emu/Dump/Frames as an .avi (pull stills with ffmpeg).
set -eu
cd "$(dirname "$0")/.."
SECONDS_TO_RUN="${1:-30}"
[ $# -gt 0 ] && shift
SRC=orig/GNOE78/disc
OUT=build/GNOE78/disc
if [ ! -d "$SRC/sys" ] || [ ! -d "$SRC/files" ]; then
    echo "Link or copy your extracted disc (with sys/ and files/) to $SRC" >&2
    exit 1
fi
[ -f build/GNOE78/main.dol ] || { echo "Run ninja first" >&2; exit 1; }

# Hard links, not symlinks: Dolphin doesn't follow symlinked folders when it
# reads a disc folder, and the game then crashes on missing files.
# They take no extra space, but need the disc on the same filesystem as build/.
rm -rf "$OUT"
mkdir -p "$(dirname "$OUT")"
cp -al "$(realpath "$SRC")" "$OUT"
rm "$OUT/sys/main.dol" "$OUT/files/vmtext.bin"
cp build/GNOE78/main.dol "$OUT/sys/main.dol"
cp build/GNOE78/vmtext.bin "$OUT/files/vmtext.bin"

exec timeout "$SECONDS_TO_RUN" dolphin-emu-nogui -p headless -v Vulkan \
    -C Dolphin.Movie.DumpFrames=True "$@" -e "$OUT/sys/main.dol"
