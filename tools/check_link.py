#!/usr/bin/env python3
"""Check the names a Matching (linked) unit needs before it is linked.

SN's linker resolves a missing symbol to address 0 without an error (Bustin'
Out's notes), so a typo in an __asm__ name or an unsplit global could link to 0.
The final SHA-1 check would fail then, but not say why. This lists, for every
Object(Matching, ...) in configure.py, each undefined symbol of its compiled
object that symbols.txt or the linker script (config/GNOE78/ldscript.ld)
doesn't define and no other linked object defines.

Usage: tools/check_link.py   (after ninja has built the objects)
Exit code 1 if any name is missing.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
NM = ROOT / "build/binutils/powerpc-eabi-nm"


def main():
    units = re.findall(r'Object\(Matching,\s*"([^"]+)"', (ROOT / "configure.py").read_text())
    known = set()
    for line in open(ROOT / "config/GNOE78/symbols.txt"):
        m = re.match(r"(\S+) = ", line)
        if m:
            known.add(m.group(1))
    # Symbols at fixed addresses outside every section (the SDK's low-memory
    # globals, such as __OSBusClock) are defined in the linker script.
    for line in open(ROOT / "config/GNOE78/ldscript.ld"):
        m = re.match(r"\s*([A-Za-z_][A-Za-z0-9_.]*)\s*=\s*0x[0-9A-Fa-f]+\s*;", line)
        if m:
            known.add(m.group(1))
    objects = {u: ROOT / "build/GNOE78/src" / Path(u).with_suffix(".o") for u in units}
    defined, needed = set(), {}
    for unit, obj in objects.items():
        if not obj.exists():
            sys.exit(f"{obj} not built yet; run ninja first")
        out = subprocess.run([NM, obj], capture_output=True, text=True, check=True).stdout
        for line in out.splitlines():
            parts = line.split()
            if len(parts) == 2 and parts[0] == "U":
                needed.setdefault(unit, set()).add(parts[1])
            elif len(parts) == 3 and parts[1].isupper():
                defined.add(parts[2])
    missing = 0
    for unit, names in sorted(needed.items()):
        for name in sorted(names - known - defined):
            print(f"{unit}: {name} is not defined anywhere (it would link to 0)")
            missing += 1
    print(f"{len(units)} linked units checked, {missing} missing names")
    sys.exit(1 if missing else 0)


if __name__ == "__main__":
    main()
