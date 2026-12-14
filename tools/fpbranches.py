#!/usr/bin/env python3
"""List near-miss functions whose compiled code branches on a float compare
with bge/ble/bns.

The original game and engine code never does that: after `fcmpu` it only uses
blt/bgt/beq/bne or `cror` + `bso`. So each hit is a float compare written in
the wrong form (see docs/prodg/floats_math.md, "Unordered-aware float
comparisons" and "`if (!(a < b))`"): rewrite it as `!(a < b)`, `!(a <= b)`,
`!(a >= b)` or the plain form until the branch matches the original's.

Usage (after ninja): tools/fpbranches.py [UNIT_SUBSTRING]
Prints: match %, size, number of such branches, unit, function.
"""
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OBJDUMP = os.path.join(ROOT, "build/binutils/powerpc-eabi-objdump")
BAD = {"bge", "ble", "bns"}


def main():
    want = sys.argv[1] if len(sys.argv) > 1 else ""
    rep = json.load(open(os.path.join(ROOT, "build/GNOE78/report.json")))
    rows = []
    for unit in rep["units"]:
        name = unit["name"]
        if want not in name:
            continue
        funcs = {f["name"]: f for f in unit.get("functions", []) if f.get("fuzzy_match_percent", 0) < 100}
        if not funcs:
            continue
        obj = os.path.join(ROOT, "build/GNOE78/src", name.split("/", 1)[1] + ".o")
        if not os.path.exists(obj):
            continue
        dump = subprocess.run([OBJDUMP, "-d", "--no-show-raw-insn", obj], capture_output=True, text=True).stdout
        cur, recent, hits = None, [], {}
        for line in dump.splitlines():
            m = re.match(r"^[0-9a-f]+ <(.+)>:$", line)
            if m:
                cur, recent = m.group(1), []
                continue
            if "\t" not in line:
                continue
            ins = line.split("\t")[-1].strip()
            op = ins.split()[0].rstrip("+-") if ins else ""
            if op in BAD and any(p.startswith("fcmpu") for p in recent[-4:]):
                hits[cur] = hits.get(cur, 0) + 1
            recent.append(ins)
        for fn, count in hits.items():
            if fn in funcs:
                f = funcs[fn]
                rows.append((f.get("fuzzy_match_percent", 0), int(f.get("size", 0)), count, name, fn))
    for row in sorted(rows, reverse=True):
        print("%6.2f %5d %d %s %s" % row)


if __name__ == "__main__":
    main()
