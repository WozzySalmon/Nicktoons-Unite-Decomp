#!/bin/sh
# Builds decomp-toolkit with tools/dtk-prodg.patch and installs it as
# build/tools/dtk-prodg. Requires `cargo` (Rust).
#
# The patch combines:
# - ProDG (GCC) relocation analysis fixes from the Sims: Bustin' Out decomp
#   (github.com/daftblazer/bustin-out-decomp, CC0): GCC uses lis/ori only for
#   integer constants, so only .init's lis/ori pairs are treated as addresses.
# - SN trap word (0x00000001) handling and an invalid-relocation guard from the
#   Dragon Ball Z: Sagas decomp (github.com/thebabyhippo303/dbzsagas-decomp, CC0).
# - A fix for this game: dtk's section alignment guess looped forever on the
#   gap between .vmtext (0x7F004000) and .init (0x80003100).
# - Another one: the startup files' code isn't in the link order of their data
#   (config/GNOE78/ldscript.ld), so splits with another `rename:` don't set the order.
set -eu
cd "$(dirname "$0")/.."
ROOT="$(pwd)"
DTK_TAG="v1.9.1"
SRC="$ROOT/build/dtk-src"

if [ ! -d "$SRC/.git" ]; then
    rm -rf "$SRC"
    git clone -q --depth 1 --branch "$DTK_TAG" https://github.com/encounter/decomp-toolkit.git "$SRC"
fi
git -C "$SRC" checkout -q -- .
git -C "$SRC" apply "$ROOT/tools/dtk-prodg.patch"
(cd "$SRC" && cargo build --release -j "${JOBS:-$(nproc)}")
mkdir -p "$ROOT/build/tools"
cp "$SRC/target/release/dtk" "$ROOT/build/tools/dtk-prodg"
"$ROOT/build/tools/dtk-prodg" --version
