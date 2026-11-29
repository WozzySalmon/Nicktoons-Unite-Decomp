#!/usr/bin/env python3
"""tools/vtdiff.py CHILD_VT [PARENT_VT] [--repo DIR] [-v]: compare two original vtables slot by slot.

A GCC 2.95 vtable (no thunks) is an 8-byte header, then 8 bytes per slot:
a word with the this-delta (high half) and the function pointer. The
tables are read from the original's disassembly (build/GNOE78/asm). The
parent defaults to ANTWorldEntity's main vtable (lbl_80054DD8). Prints
each slot: number, delta, child's function, and the parent's when it
differs ("new" past the parent's end; -v prints the same ones too). A
table ends at the first null function.
Slots are numbered as in the headers: slot 1 is the first function (the
destructor). Use it to write a derived class that declares only the
overrides and the new slots.
"""
import re
import sys
from pathlib import Path


def load(repo, name):
    for f in (repo / "build/GNOE78/asm").rglob("*.s"):
        text = f.read_text(errors="replace")
        m = re.search(r"^\.obj " + re.escape(name) + r", \w+\n(.*?)^\.endobj", text, re.M | re.S)
        if m:
            vals = re.findall(r"\.4byte (\S+)", m.group(1))
            return vals
    sys.exit(f"vtdiff: {name} not found")


def slots(vals):
    out = []
    for i in range(2, len(vals) - 1, 2):
        if vals[i + 1] == "0x00000000":
            break  # the end of the table (a slot always has a function)
        d = vals[i]
        delta = int(d, 16) >> 16 if d.startswith("0x") else None
        if delta is not None and delta >= 0x8000:
            delta -= 0x10000
        out.append((delta, vals[i + 1]))
    return out


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("-")]
    repo = Path(sys.argv[sys.argv.index("--repo") + 1]) if "--repo" in sys.argv else Path(__file__).resolve().parents[1]
    if "--repo" in sys.argv:
        args.remove(str(repo))
    child = slots(load(repo, args[0]))
    parent = slots(load(repo, args[1] if len(args) > 1 else "lbl_80054DD8"))
    for i, (delta, fn) in enumerate(child):
        if i >= len(parent):
            print(f"{i + 1:3d}  {delta:+#x}  {fn}  new")
        elif parent[i][1] != fn:
            print(f"{i + 1:3d}  {delta:+#x}  {fn}  (parent {parent[i][1]})")
        elif "-v" in sys.argv:
            print(f"{i + 1:3d}  {delta:+#x}  {fn}  same")


if __name__ == "__main__":
    main()
