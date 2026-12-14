#!/usr/bin/env python3
"""unitcmp.py SRC [REPO]: fncmp every function of SRC's unit (same name in both), one line each.

The unit's .vmtext range comes from splits.txt (the unit named after SRC's
path under src/). Functions whose compiled name differs from symbols.txt's
print "not found". Use it before and after a shared-header change.
"""
import re
import subprocess
import sys
from pathlib import Path

src = sys.argv[1]
repo = Path(sys.argv[2]) if len(sys.argv) > 2 else Path("/root/projects/Nicktoons_Unite_Decomp")
unit = src.split("src/", 1)[-1]
lines = (repo / "config/GNOE78/splits.txt").read_text().splitlines()
rng = None
for i, l in enumerate(lines):
    if l.strip() == f"{unit}:":
        for l2 in lines[i + 1:]:
            m = re.match(r"\s+\.vmtext\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", l2)
            if m:
                rng = (int(m.group(1), 16), int(m.group(2), 16))
            if not l2.startswith(("\t", " ")):
                break
if not rng:
    sys.exit(f"no .vmtext range for {unit}")
for l in (repo / "config/GNOE78/symbols.txt").read_text().splitlines():
    m = re.match(r"(\S+) = \.vmtext:0x([0-9A-F]{8}); // type:function", l)
    if m and "scope:local" not in l and rng[0] <= int(m.group(2), 16) < rng[1]:
        r = subprocess.run(["python3", "tools/fncmp.py", "-q", src, m.group(1), m.group(1)], cwd=repo,
                           capture_output=True, text=True)
        out = (r.stdout + r.stderr).strip().splitlines()
        print(f"{m.group(1):60s} {(out[-1] if out else '')[:90]}")
