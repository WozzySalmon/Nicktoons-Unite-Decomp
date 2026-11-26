#!/usr/bin/env python3
"""Print the text strings each function in a unit's assembly refers to.
Usage: tools/strrefs.py build/GNOE78/asm/game/UnkXXXXXXXX.s"""
import re, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
dol = (ROOT / "orig/GNOE78/sys/main.dol").read_bytes()
offs = struct.unpack(">18I", dol[0:72]); addrs = struct.unpack(">18I", dol[72:144]); sizes = struct.unpack(">18I", dol[144:216])
def read(addr, n=4096):
    for o, a, s in zip(offs, addrs, sizes):
        if s and a <= addr < a + s:
            return dol[o + addr - a : o + addr - a + n]
    return None
def string_at(addr):
    b = read(addr)
    if not b: return None
    end = b.find(b"\0")
    if end < 2: return None
    s = b[:end]
    return s.decode("latin-1") if all(32 <= c < 127 or c in (9, 10) for c in s) else None
fn = None
for line in open(sys.argv[1]):
    if line.startswith(".fn "):
        fn = line.split()[1].rstrip(",")
    for lbl, off in re.findall(r"lbl_(8[0-9A-F]{7})(\+0x[0-9A-Fa-f]+)?@(?:l|sda21)\b", line):
        s = string_at(int(lbl, 16) + (int(off[1:], 16) if off else 0))
        if s: print(f"{fn}: {s!r}")
