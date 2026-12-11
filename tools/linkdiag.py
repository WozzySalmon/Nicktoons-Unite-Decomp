#!/usr/bin/env python3
"""Show where the output stops matching when one unit is linked from source.

Usage: tools/linkdiag.py UNIT [-n COUNT]     (UNIT like game/AFoo, no .cpp)

Switches UNIT to Object(Matching), builds, prints the first COUNT (default 8)
places where build/GNOE78/main.dol and vmtext.bin differ from the originals
(address, built bytes, original bytes), then switches it back and rebuilds.
The first address usually names the problem: inside the unit's code = function
order or size; in .rodata = string or constant order (tools/secdiff.py UNIT);
elsewhere = a section range or a label in splits.txt.
"""
import argparse
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import ROOT, build, set_matching  # noqa: E402

VMTEXT = 0x7F004000


def dol_addr(data):
    offs = struct.unpack(">18I", data[0:72])
    addrs = struct.unpack(">18I", data[72:144])
    sizes = struct.unpack(">18I", data[144:216])

    def ad(i):
        for o, x, s in zip(offs, addrs, sizes):
            if s and o <= i < o + s:
                return f"{x + i - o:#010x}"
        return f"header+{i:#x}"
    return ad


def report(name, built, orig, count):
    a, b = built.read_bytes(), orig.read_bytes()
    diffs = [i for i in range(min(len(a), len(b))) if a[i] != b[i]]
    print(f"{name}: built {len(a):#x} bytes, original {len(b):#x}, {len(diffs)} bytes differ")
    ad = dol_addr(a) if name == "main.dol" else (lambda i: f"{VMTEXT + i:#010x}")
    prev, n = -100, 0
    for i in diffs:
        if i - prev > 16:
            w = i & ~3
            print(f"  {ad(i)}  built {a[w:w + 8].hex()}  original {b[w:w + 8].hex()}")
            n += 1
            if n >= count:
                break
        prev = i


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit")
    ap.add_argument("-n", type=int, default=8)
    a = ap.parse_args()
    unit = a.unit[:-4] if a.unit.endswith(".cpp") else a.unit
    if not set_matching(unit, True):
        sys.exit(f"{unit}: not NonMatching in configure.py")
    try:
        built = [ROOT / "build/GNOE78/main.dol", ROOT / "build/GNOE78/vmtext.bin"]
        for f in built:
            f.unlink(missing_ok=True)  # so a failed link can't leave the old files to compare
        ok, out = build()
        if not all(f.exists() for f in built):
            print("the build stopped before linking:\n" + "\n".join(out[-12:]))
            return
        if not ok:
            print("\n".join(out[-6:]))
        report("main.dol", ROOT / "build/GNOE78/main.dol", ROOT / "orig/GNOE78/sys/main.dol", a.n)
        report("vmtext.bin", ROOT / "build/GNOE78/vmtext.bin", ROOT / "orig/GNOE78/files/vmtext.bin", a.n)
    finally:
        set_matching(unit, False)
        build()


if __name__ == "__main__":
    main()
