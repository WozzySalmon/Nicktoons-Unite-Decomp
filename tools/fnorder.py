#!/usr/bin/env python3
"""Compiled function order of a unit next to the original's.

Usage: tools/fnorder.py UNIT     (UNIT like game/AFoo; run ninja first)

Left: the original's functions in the unit's .vmtext range (offset, name,
size). Right: the compiled object's functions in address order. "!!" marks a
row where a named original function and the compiled one differ: ProDG emits
non-inline functions in source order, so move definitions with
tools/reorder_defs.py until no row is marked.
"""
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import BIN, ROOT, symbols, unit_ranges  # noqa: E402


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    unit = sys.argv[1][:-4] if sys.argv[1].endswith(".cpp") else sys.argv[1]
    rng = unit_ranges(unit).get(".vmtext") or unit_ranges(unit).get(".text")
    if not rng:
        sys.exit(f"{unit} has no code range")
    a, b = rng
    orig = sorted((ad, n, sz) for n, sec, ad, t, sz in symbols()
                  if sec in ("vmtext", "text") and t == "function" and a <= ad < b)
    obj = ROOT / "build/GNOE78/src" / f"{unit}.o"
    if not obj.exists():
        sys.exit(f"{obj} not found (run ninja)")
    out = subprocess.run([str(BIN / "powerpc-eabi-nm"), "-n", "-S", str(obj)], capture_output=True, text=True).stdout
    comp = []
    for line in out.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in "Tt":
            comp.append((int(p[0], 16), p[3], int(p[1], 16)))
    base = comp[0][0] if comp else 0
    for i in range(max(len(orig), len(comp))):
        o = orig[i] if i < len(orig) else (a, "-", 0)
        c = comp[i] if i < len(comp) else (base, "-", 0)
        # an unnamed original (fn_) can't be compared by name: then only the sizes must agree
        same = o[1] == c[1] or (o[1].startswith("fn_") and c[1] != "-" and o[2] == c[2])
        flag = "" if same else " !!"
        print(f"{o[0] - a:#06x} {o[1][:50]:50} {o[2]:#6x} | {c[0] - base:#06x} {c[1][:50]:50} {c[2]:#6x}{flag}")


if __name__ == "__main__":
    main()
