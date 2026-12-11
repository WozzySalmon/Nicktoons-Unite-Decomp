#!/usr/bin/env python3
"""Compare one section of a unit's compiled object with the original bytes.

Usage:
  tools/secdiff.py UNIT [SECTION]              first difference, with context
  tools/secdiff.py UNIT [SECTION] --align      word-level alignment diff
  tools/secdiff.py UNIT SECTION --find LO HI   where the compiled bytes fit
                                               best between addresses LO and HI

UNIT is like game/AFoo (no .cpp); SECTION defaults to .rodata. The original
range is the unit's range for SECTION in splits.txt (not needed for --find).
Words the object relocates (pointers) are masked: they show as RELOC and
never count as a difference. Run `ninja` first: this reads
build/GNOE78/src/UNIT.o.

Use it when a fully matched unit won't link because its data differs: the
first difference is usually a missing or extra string, a constant from a
stripped inline, or a different order (see docs/prodg_notes.md, "Fixing
.rodata when a fully matched unit won't link").
"""
import argparse
import difflib
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import BIN, ROOT, original_bytes, unit_ranges  # noqa: E402


def compiled(unit, sec):
    obj = ROOT / "build/GNOE78/src" / f"{unit}.o"
    if not obj.exists():
        sys.exit(f"{obj} not found (run ninja)")
    heads = subprocess.run([str(BIN / "powerpc-eabi-objdump"), "-h", str(obj)], capture_output=True, text=True).stdout
    m = re.search(r"\s" + re.escape(sec) + r"\s+([0-9a-f]{8})", heads)
    if not m:
        sys.exit(f"{obj.name} has no {sec} section")
    if sec in (".bss", ".sbss", ".sbss2"):
        return bytes(int(m.group(1), 16)), {}  # no contents: zeros of the section's size
    fd, tmp = tempfile.mkstemp(dir="/dev/shm")
    os.close(fd)
    try:
        subprocess.run([str(BIN / "powerpc-eabi-objcopy"), "-O", "binary", "-j", sec, str(obj), tmp], check=True)
        data = Path(tmp).read_bytes()
    finally:
        os.unlink(tmp)
    rel = subprocess.run([str(BIN / "powerpc-eabi-objdump"), "-r", "-j", sec, str(obj)],
                         capture_output=True, text=True).stdout
    relocs = {}
    for line in rel.splitlines():
        m = re.match(r"([0-9a-f]{8}) (R_PPC\S*)\s+(\S+)", line)
        if m:
            relocs[int(m.group(1), 16)] = m.group(3)
    return data, relocs


def first_diff(start, orig, comp, relocs):
    n = max(len(orig), len(comp))
    # a word past either end is a difference even when it is relocated (e.g. extra vtable slots)
    first = next((i for i in range(0, n, 4) if orig[i:i + 4] != comp[i:i + 4]
                  and (i not in relocs or i >= len(orig) or i >= len(comp))), None)
    if first is None:
        print("identical (relocated words masked)")
        return
    for i in range(max(0, first - 16), min(n, first + 64), 4):
        a, b = orig[i:i + 4], comp[i:i + 4]
        r = relocs.get(i, "")
        mark = "!!" if a != b and not r else "  "
        print(f"{start + i:#010x} +{i:#06x} orig {a.hex():8} comp {b.hex():8} {mark} {r[:40] or repr(a)}")


def align(start, orig, comp, relocs):
    A = [orig[i:i + 4].hex() for i in range(0, len(orig), 4)]
    B = ["RELOC" if i in relocs else comp[i:i + 4].hex() for i in range(0, len(comp), 4)]

    def show(ws):
        return " ".join(ws[:12]) + (" ..." if len(ws) > 12 else "")
    same = True
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, A, B, autojunk=False).get_opcodes():
        if tag == "equal":
            continue
        if tag == "replace" and i2 - i1 == j2 - j1 and all(B[j] == "RELOC" for j in range(j1, j2)):
            continue
        same = False
        print(f"{tag:7} orig {start + i1 * 4:#x}+{(i2 - i1) * 4:#x}: {show(A[i1:i2])} | comp +{j1 * 4:#x}: {show(B[j1:j2])}")
    if same:
        print("identical (relocated words masked)")


def find(lo, hi, comp, relocs):
    mem = original_bytes(lo, hi - lo)
    if mem is None:
        sys.exit("range not inside one original section")
    n = len(comp)
    best = []
    for s in range(0, hi - lo - n + 1, 4):
        bad = sum(1 for i in range(0, n, 4) if i not in relocs and mem[s + i:s + i + 4] != comp[i:i + 4])
        best.append((bad, lo + s))
    best.sort()
    print(", ".join(f"{a:#x} ({b} words differ)" for b, a in best[:3]))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit")
    ap.add_argument("section", nargs="?", default=".rodata")
    ap.add_argument("--align", action="store_true")
    ap.add_argument("--find", nargs=2, metavar=("LO", "HI"))
    a = ap.parse_args()
    unit = a.unit[:-4] if a.unit.endswith(".cpp") else a.unit
    comp, relocs = compiled(unit, a.section)
    if a.find:
        print(f"{unit} {a.section}: compiled {len(comp):#x} bytes")
        find(int(a.find[0], 16), int(a.find[1], 16), comp, relocs)
        return
    rng = unit_ranges(unit).get(a.section)
    if not rng:
        sys.exit(f"{unit} has no {a.section} range in splits.txt (use --find LO HI)")
    orig = original_bytes(rng[0], rng[1] - rng[0])
    if orig is None:  # .bss/.sbss: no bytes in the game's files, only a size
        size = rng[1] - rng[0]
        print(f"{unit} {a.section}: original {size:#x} bytes at {rng[0]:#x} (no stored bytes), "
              f"compiled {len(comp):#x}: {'same size' if size == len(comp) else 'SIZE DIFFERS'}")
        return
    print(f"{unit} {a.section}: original {len(orig):#x} bytes at {rng[0]:#x}, compiled {len(comp):#x}")
    (align if a.align else first_diff)(rng[0], orig, comp, relocs)


if __name__ == "__main__":
    main()
