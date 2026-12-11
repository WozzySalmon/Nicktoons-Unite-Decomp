#!/usr/bin/env python3
"""Where a unit's data sections could go in splits.txt.

Usage: tools/secgaps.py UNIT [UNIT ...]     (UNIT like game/AFoo; run ninja first)

For each data section the compiled object has (.rodata, .data, .bss, .sdata,
.sbss, .sdata2), prints its compiled size, the range splits.txt gives the
unit now (if any), and the free gap between the previous and next units (in
splits.txt order) that have that section. A unit needs a range for every
data section it compiles before it can link (tools/link_unit.py writes them).
"""
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import BIN, ROOT, all_units_ranges  # noqa: E402

SECTIONS = (".rodata", ".data", ".bss", ".sdata", ".sbss", ".sdata2")


def sizes(unit):
    if not (ROOT / "build/GNOE78/src" / f"{unit}.o").exists():
        sys.exit(f"build/GNOE78/src/{unit}.o not found (run ninja)")
    out = subprocess.run([str(BIN / "powerpc-eabi-objdump"), "-h", str(ROOT / "build/GNOE78/src" / f"{unit}.o")],
                         capture_output=True, text=True).stdout
    d = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) > 3 and p[0].isdigit():
            d[p[1]] = int(p[2], 16)
    return d


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    units = all_units_ranges()
    for arg in sys.argv[1:]:
        name = arg[:-4] if arg.endswith(".cpp") else arg
        idx = next((i for i, (n, _) in enumerate(units) if n.rsplit(".", 1)[0] == name), None)
        if idx is None:
            print(f"{name}: not in splits.txt")
            continue
        sz = sizes(name)
        for sec in SECTIONS:
            if not sz.get(sec):
                continue
            have = units[idx][1].get(sec)
            prev = next((units[j][1][sec][1] for j in range(idx - 1, -1, -1) if sec in units[j][1]), None)
            nxt = next((units[j][1][sec][0] for j in range(idx + 1, len(units)) if sec in units[j][1]), None)
            have_s = f"{have[0]:#x}-{have[1]:#x}" if have else "none"
            gap = f"{prev:#x}-{nxt:#x} ({nxt - prev:#x})" if prev and nxt else f"{prev and hex(prev)}-{nxt and hex(nxt)}"
            print(f"{name} {sec}: compiled {sz[sec]:#x}, has {have_s}, gap {gap}")


if __name__ == "__main__":
    main()
