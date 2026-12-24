#!/usr/bin/env python3
"""List names that linked objects use and no object defines.

Usage: tools/undefined.py

For when ngcld stops without a message (exit 99), often after a rename: another
file still declares the function by its old name, or with other parameters.
Always listed, and harmless: _ctors, __OSBusClock and TGUIWindow's
SetFocusNeighbour.
"""
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def names(obj):
    out = subprocess.run([ROOT / "build/binutils/powerpc-eabi-nm", ROOT / obj], capture_output=True, text=True).stdout
    return obj, re.findall(r"^[0-9a-f ]{8} (\S) (\S+)$", out, re.M)


def main():
    ninja = (ROOT / "build.ninja").read_text().replace("$\n", " ")
    link = re.search(r"^build build/GNOE78/main_vm\.elf.*$", ninja, re.M)[0]
    objects = sorted(set(re.findall(r"build/GNOE78/\S+?\.o(?= )", link)))
    defined, used = set(), {}
    with ThreadPoolExecutor(16) as pool:
        for obj, found in pool.map(names, objects):
            for kind, name in found:
                if kind == "U":
                    used.setdefault(name, []).append(obj.split("/")[-1])
                elif kind.isupper():
                    defined.add(name)
    for name in sorted(set(used) - defined):
        print(name, " ".join(used[name][:4]))


main()
