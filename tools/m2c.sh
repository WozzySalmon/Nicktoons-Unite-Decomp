#!/bin/sh
# First C draft of one function with m2c.
# Usage: tools/m2c.sh FUNCTION_NAME [extra m2c args, e.g. --context ctx.h]
# m2c fails on the whole multi-megabyte .s files, so this cuts out the one function.
set -eu
cd "$(dirname "$0")/.."
FN="$1"; shift
FILE=$(grep -rl --include=*.s "^\.fn $FN," build/GNOE78/asm | head -1)
[ -n "$FILE" ] || { echo "$FN not found in build/GNOE78/asm" >&2; exit 1; }
TMP=$(mktemp --suffix=.s)
trap 'rm -f "$TMP"' EXIT
awk -v fn="$FN" '$0 ~ "^\\.fn "fn"," {p=1} p {print} $0 ~ "^\\.endfn "fn"$" {p=0}' "$FILE" > "$TMP"
.venv/bin/m2c -t ppc-gcc-c++ "$@" "$TMP"
