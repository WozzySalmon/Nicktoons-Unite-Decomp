#!/usr/bin/env python3
"""check_report.py [REPO]: every unit marked Matching in configure.py must be
at 100% code in objdiff's report (build/GNOE78/report.json). Catches a
linked function whose name in symbols.txt no longer matches the compiled
one (a shared slot's argument list changed its mangled name): the bytes
still match, so the OK check passes, but objdiff can't pair it.
Prints the bad units and exits 1; prints "report: N linked units at 100%" otherwise."""
import json
import re
import sys
from pathlib import Path

repo = Path(sys.argv[1] if len(sys.argv) > 1 else "/root/projects/Nicktoons_Unite_Decomp")
matching = set(re.findall(r'Object\(Matching, "([^"]+)"\)', (repo / "configure.py").read_text()))
r = json.loads((repo / "build/GNOE78/report.json").read_text())
seen, bad = 0, []
for u in r["units"]:
    name = u["name"].split("/", 1)[1]
    hit = [m for m in matching if m.rsplit(".", 1)[0] == name]
    if not hit:
        continue
    seen += 1
    pct = u["measures"].get("matched_code_percent", 0)
    if pct < 100:
        bad.append(f"  {hit[0]}: {pct:.1f}% code")
if bad:
    print("report: linked units below 100% code in objdiff:\n" + "\n".join(bad))
    sys.exit(1)
print(f"report: {seen} linked units at 100%")
