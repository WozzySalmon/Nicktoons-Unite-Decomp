#!/usr/bin/env python3
"""check_slots.py [ROOT]: list virtual functions declared under one name with
different argument lists in include/ (an override whose arguments differ from
its base's becomes a new slot and shifts the vtable). Prints NAME and each
distinct list with the files; exit 1 if any name is new since the baseline
file tmp/slots_baseline.txt (names listed there are known and ignored)."""
import re
import sys
from collections import defaultdict
from pathlib import Path

root = Path(sys.argv[1] if len(sys.argv) > 1 else "/root/projects/Nicktoons_Unite_Decomp")
decl = re.compile(r"virtual\s+[^;(){}]*?\b(\w+)\s*\(([^)]*)\)", re.S)


def norm(params):
    out = []
    for p in params.split(","):
        p = re.sub(r"=.*", "", p).strip()
        p = re.sub(r"\b(class|struct)\s+", "", p)
        p = re.sub(r"\b(a_\w+|p\w*)\s*$", "", p).strip()  # drop the parameter name
        p = re.sub(r"\s+", " ", p).replace(" *", "*").replace(" &", "&")
        if p and p != "void":
            out.append(p)
    return ",".join(out)


found = defaultdict(lambda: defaultdict(set))
for h in sorted((root / "include").rglob("*.h")):
    text = re.sub(r"//[^\n]*", "", h.read_text(errors="replace"))
    for m in decl.finditer(text):
        name = m.group(1)
        found[name][norm(m.group(2))].add(str(h.relative_to(root)))
# Only address names: a slot named after its base function's address is the
# same slot in every class (UnkNN and real names repeat across hierarchies).
bad = {n: v for n, v in found.items() if len(v) > 1 and re.match(r"Unk[0-9A-F]{8}$", n)}
base = Path(__file__).resolve().parent / "tmp" / "slots_baseline.txt"
known = set(base.read_text().split()) if base.exists() else set()
new = sorted(n for n in bad if n not in known)
for n in sorted(bad):
    tag = "NEW " if n in new else ""
    print(f"{tag}{n}:")
    for params, files in bad[n].items():
        print(f"    ({params}): {', '.join(sorted(files))}")
if "--baseline" in sys.argv:
    base.write_text("\n".join(sorted(bad)) + "\n")
    print(f"baseline: {len(bad)} names")
    sys.exit(0)
print(f"slots: {len(bad)} names with differing argument lists, {len(new)} new")
sys.exit(1 if new else 0)
