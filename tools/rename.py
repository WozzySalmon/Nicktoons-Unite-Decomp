#!/usr/bin/env python3
"""Rename one symbol in config/GNOE78/symbols.txt, safely.

Usage: tools/rename.py OLD NEW [--reason TEXT]

Refuses when OLD isn't exactly one symbol, when NEW already exists, or when
config/GNOE78/rejected_renames.tsv lists NEW as wrong for that address (names
that were found wrong once, like strchr at 0x8000B010). Doesn't touch
`scope:local`. Run ninja afterwards: it must still print both OKs.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SYMBOLS = ROOT / "config/GNOE78/symbols.txt"
REJECTED = ROOT / "config/GNOE78/rejected_renames.tsv"


def rejected():
    """address -> {name: reason} of names known to be wrong there."""
    out = {}
    if REJECTED.exists():
        for line in REJECTED.read_text().splitlines():
            if not line.strip() or line.startswith("#"):
                continue
            cols = line.split("\t")
            out.setdefault(int(cols[0], 16), {})[cols[1]] = cols[2] if len(cols) > 2 else ""
    return out


def rename(old, new, reason=""):
    if not re.fullmatch(r"[^\s=;]+", new):
        sys.exit(f"{new!r} is not a valid symbol name (no spaces, '=' or ';')")
    lines = SYMBOLS.read_text().split("\n")
    hits = [i for i, l in enumerate(lines) if l.startswith(old + " = ")]
    if len(hits) != 1:
        sys.exit(f"{old}: {len(hits)} symbols with that name, need exactly 1")
    if any(l.startswith(new + " = ") for l in lines):
        sys.exit(f"{new} already exists in symbols.txt")
    address = int(re.search(r":0x([0-9A-Fa-f]+);", lines[hits[0]]).group(1), 16)
    bad = rejected().get(address, {})
    if new in bad:
        sys.exit(f"{new} is listed as wrong for {address:#x} in rejected_renames.tsv: {bad[new]}")
    lines[hits[0]] = new + lines[hits[0]][len(old):]
    SYMBOLS.write_text("\n".join(lines))
    print(f"{old} -> {new} at {address:#x}" + (f" ({reason})" if reason else ""))


def main():
    args = sys.argv[1:]
    reason = ""
    if "--reason" in args:
        reason = args[args.index("--reason") + 1]
        del args[args.index("--reason") : args.index("--reason") + 2]
    if len(args) != 2:
        sys.exit(__doc__)
    rename(args[0], args[1], reason)


if __name__ == "__main__":
    main()
