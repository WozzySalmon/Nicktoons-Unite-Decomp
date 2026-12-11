#!/usr/bin/env python3
"""check_consts.py WT UNIT: float constants and strings a unit's code loads
with another value than the original's.

fncmp marks a load whose target's bytes differ with `$$`. For an
`lfs`/`lfd` from .rodata that is a constant with the wrong value (a shield
passed 0.35f where the original has 1.4f); for an `addi` of a string it is
a wrong string literal (APickupLife passed the "[ERROR] ..." message where
the original passes ""). This runs `tools/fncmp.py src/UNIT --all` in the
worktree, reads the compiled object's .rodata (build/GNOE78/src/UNIT.o, so
run ninja first) and prints one line per differing value:

    lbl_800A0140 is 1.4f in the original, 0.35f here

A constant that only moved (the code loads a neighbour because the
constant pool's order differs) shows up too; the instruction around it
usually differs as well then. Exit 1 when there are any.
"""
import re
import struct
import subprocess
import sys
from pathlib import Path


def rodata(obj):
    d = subprocess.run([str(obj.parents[3] / "binutils/powerpc-eabi-objdump"), "-s", "-j", ".rodata", str(obj)],
                       capture_output=True, text=True).stdout
    ro = {}
    for l in d.splitlines():
        m = re.match(r"\s([0-9a-f]{4,8}) ((?:[0-9a-f]{2,8} ?){1,4})", l)
        if m:
            base, off = int(m.group(1), 16), 0
            for w in m.group(2).split():
                for k in range(0, len(w), 2):
                    ro[base + off] = int(w[k:k + 2], 16)
                    off += 1
    return ro


def cstr(get, n=200):
    out = bytearray()
    for i in range(n):
        b = get(i)
        if not b:
            break
        out.append(b)
    return bytes(out)


def main():
    wt, unit = Path(sys.argv[1]).resolve(), sys.argv[2].removeprefix("src/")
    sys.path.insert(0, str(wt / "tools"))
    import fncmp
    out = subprocess.run(["timeout", "900", "python3", "tools/fncmp.py", "src/" + unit, "--all"],
                         cwd=wt, capture_output=True, text=True).stdout
    obj = wt / "build/GNOE78/src" / (unit.rsplit(".", 1)[0] + ".o")
    if not obj.exists():
        print(f"check_consts: no {obj}; run ninja")
        return 2
    ro = rodata(obj)
    seen, bad = set(), 0
    for l in out.splitlines():
        m = re.match(r"^\$\$ (lfs|lfd)\s+\S+,\d+\(r\d+\)\s+<\.rodata\+0x([0-9a-f]+)>.*?(lbl_([0-9A-F]{8}))", l)
        if m:
            kind, off, lbl, addr = m.group(1), int(m.group(2), 16), m.group(3), int(m.group(4), 16)
            n = 4 if kind == "lfs" else 8
            ours = bytes(ro.get(off + i, 0) for i in range(n))
            orig = fncmp.original_bytes(addr, n)
            if ours != orig and (lbl, ours) not in seen:
                seen.add((lbl, ours))
                fmt, suf = (">f", "f") if n == 4 else (">d", "")
                a, b = struct.unpack(fmt, orig)[0], struct.unpack(fmt, ours)[0]
                print(f"{lbl} is {a:.9g}{suf} in the original, {b:.9g}{suf} here")
                bad += 1
            continue
        m = re.match(r"^\$\$ addi\s+\S+,\S+,\d+\s+<\.rodata\+0x([0-9a-f]+)>.*?(lbl_([0-9A-F]{8}))@l", l)
        if m:
            off, lbl, addr = int(m.group(1), 16), m.group(2), int(m.group(3), 16)
            ours = cstr(lambda i: ro.get(off + i))
            ob = fncmp.original_bytes(addr, 200)
            orig = cstr(lambda i: ob[i] if i < len(ob) else None)
            printable = all(32 <= c < 127 or c in (9, 10) for c in ours + orig)
            if ours != orig and printable and lbl not in seen:
                seen.add(lbl)
                print(f"{lbl} is the string {orig.decode()!r} in the original, {ours.decode()!r} here")
                bad += 1
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
