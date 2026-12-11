#!/usr/bin/env python3
"""check_dupes.py [REPO]: global symbols defined by more than one linked (Matching) object.

SN's linker binds every reference to one of them without an error (two
units' global `s_aMissileTasks` sent one unit's reference to the other's
array). Exit 1 when there are any.
"""
import re, subprocess, sys
from pathlib import Path
repo = Path(sys.argv[1] if len(sys.argv) > 1 else "/root/projects/Nicktoons_Unite_Decomp")
units = re.findall(r'Object\(Matching, "([^"]+)"\)', (repo / "configure.py").read_text())
defs = {}
for u in units:
    o = repo / "build/GNOE78/src" / (u.rsplit(".", 1)[0] + ".o")
    if not o.exists():
        continue
    out = subprocess.run([str(repo / "build/binutils/powerpc-eabi-nm"), "-g", "--defined-only", str(o)],
                         capture_output=True, text=True).stdout
    for l in out.splitlines():
        parts = l.split()
        # C: a common symbol, merged with the other definition by the linker.
        if len(parts) == 3 and parts[1] not in "UuwC":
            defs.setdefault(parts[2], []).append(u)
dupes = {s: us for s, us in defs.items() if len(us) > 1}
for s, us in sorted(dupes.items()):
    print(f"duplicate global {s}: {', '.join(us)}")
# A name a linked object defines that symbols.txt gives to an address
# outside that unit: the original bytes of the other unit carry the same
# name (APlanktonSchedule's s_aStunnedTasks against ACalamitousSchedule's).
ranges = {}
cur = None
for l in (repo / "config/GNOE78/splits.txt").read_text().splitlines():
    m = re.match(r"^(\S+\.(?:cpp|c)):", l)
    if m:
        cur = m.group(1)
        continue
    m = re.match(r"\s+\.\w+\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", l)
    if m and cur:
        ranges.setdefault(cur, []).append((int(m.group(1), 16), int(m.group(2), 16)))
addr = {m.group(1): int(m.group(2), 16) for m in
        re.finditer(r"^(\S+) = \.\w+:0x([0-9A-Fa-f]+);", (repo / "config/GNOE78/symbols.txt").read_text(), re.M)}
for s, us in sorted(defs.items()):
    if s in addr and len(us) == 1 and not any(a <= addr[s] < b for a, b in ranges.get(us[0], [])):
        print(f"duplicate global {s}: {us[0]} defines it, symbols.txt puts it at 0x{addr[s]:08X} outside that unit")
        dupes[s] = us
print(f"dupes: {len(dupes)} global names defined twice in {len(units)} linked units")
sys.exit(1 if dupes else 0)
