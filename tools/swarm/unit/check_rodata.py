#!/usr/bin/env python3
"""check_rodata.py [REPO]: check every unit's .rodata range in splits.txt against the bad_alloc blocks.

A source file's .rodata starts with "bad_alloc" and ends where the next
file's "bad_alloc" (4-aligned) starts. Prints the units whose range doesn't
start at one, doesn't end at one (or at the next unit's range), or has one
inside (a unit with several source files has several: listed, not wrong).
"""
import re
import sys
from pathlib import Path

repo = Path(sys.argv[1] if len(sys.argv) > 1 else "/root/projects/Nicktoons_Unite_Decomp")
sys.path.insert(0, str(repo / "tools"))
import fncmp  # noqa: E402

BAD = b"bad_alloc\x00"
text = (repo / "config/GNOE78/splits.txt").read_text()
ranges = []
for m in re.finditer(r"^(\S+\.(?:cpp|c)):\n((?:\t.*\n)*)", text, re.M):
    r = re.search(r"\t\.rodata\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", m.group(2))
    if r:
        ranges.append((int(r.group(1), 16), int(r.group(2), 16), m.group(1)))
ranges.sort()
starts = {s for s, _, _ in ranges}
for s, e, u in ranges:
    if not u.startswith(("game/", "toshi/")):
        continue
    b = fncmp.original_bytes(s, e - s + len(BAD))
    notes = []
    if not b.startswith(BAD):
        notes.append("start is not a bad_alloc")
    if b[e - s:] != BAD and e not in starts:
        notes.append("end is not a bad_alloc or the next range")
    inside = [s + i for i in range(4, e - s, 4) if b[i:i + len(BAD)] == BAD]
    if inside:
        notes.append("bad_alloc inside at " + ", ".join(f"0x{a:08X}" for a in inside))
    if notes:
        print(f"{u:45} 0x{s:08X}-0x{e:08X}: " + "; ".join(notes))
