#!/usr/bin/env python3
"""Reorder function definitions in a source file.

Usage: tools/reorder_defs.py SRC NAME1 NAME2 ... [--apply]

Each NAME is the text before '(' on a definition line (for example
"APickupUnlimitedPower::Unk7F1428AC"): the first unindented line that
contains "NAME(" and doesn't end with ';'. The definition runs to the next
line that is just "}", and takes the comment lines right above it along.
The named definitions are written back, in the given order, into the
places the same definitions held (the first place gets the first name, and
so on), so everything else in the file stays where it is. Without --apply
the result is printed.

Use it when a unit can't link because its functions come out in a
different order from the original's (ProDG emits non-inline functions in
source order).
"""
import sys


def find_block(lines, name):
    for i, l in enumerate(lines):
        if l[:1] not in (" ", "\t", "/", "#", "") and name + "(" in l and not l.rstrip().endswith(";"):
            start = i
            while start > 0 and lines[start - 1].lstrip().startswith("//"):
                start -= 1
            for j in range(i, len(lines)):
                if lines[j].rstrip() == "}":
                    return start, j + 1
    sys.exit(f"reorder_defs: no definition of {name}")


def main():
    args = [a for a in sys.argv[1:] if a != "--apply"]
    apply = "--apply" in sys.argv
    src, names = args[0], args[1:]
    lines = open(src).read().split("\n")
    blocks = [find_block(lines, n) for n in names]
    spans = sorted(blocks)
    for (a, b), (c, d) in zip(spans, spans[1:]):
        if c < b:
            sys.exit("reorder_defs: definitions overlap")
    texts = [lines[a:b] for a, b in blocks]
    out = []
    pos = 0
    for k, (a, b) in enumerate(spans):
        out += lines[pos:a]
        out += texts[k]
        pos = b
    out += lines[pos:]
    text = "\n".join(out)
    if apply:
        open(src, "w").write(text)
    else:
        print(text)


if __name__ == "__main__":
    main()
