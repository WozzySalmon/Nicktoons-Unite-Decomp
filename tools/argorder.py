#!/usr/bin/env python3
"""Flag functions whose prologue copies float and integer arguments to saved
registers in a different order from the original's.

The prologue copies parameters in declaration order across both register
files (docs/prodg_notes.md), so `fmr f31, f1` before `mr r31, r5` in the
original but after it in ours means the float parameter is declared too late.

Usage: tools/argorder.py game/UNIT.cpp [game/UNIT2.cpp ...]
       (needs build/GNOE78/asm from a ninja run; compiles each unit once)
Prints `UNIT FUNCTION: ours iif original ifi` (i: integer or pointer,
f: float; `this` counts as i) for each function whose order differs.
"""
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def check(unit):
    src = os.path.join(ROOT, "src", unit)
    asm = os.path.join(ROOT, "build/GNOE78/asm", unit.replace(".cpp", ".s"))
    if not os.path.exists(src) or not os.path.exists(asm):
        return

    ARG = re.compile(r"^(mr|fmr) ([rf]\d+), ([rf](?:[3-9]|10)|f[1-8])$")


    def copies(lines):
        """Kinds ('i'/'f') of argument copies to saved registers, in order, from
        the first 24 instructions."""
        out = []
        for ins in lines[:24]:
            ins = re.sub(r"\s+", " ", ins.strip().replace(", ", ","))
            ins = ins.replace(",", ", ")
            m = ARG.match(ins)
            if not m:
                continue
            dst = m.group(2)
            num = int(dst[1:])
            if (dst[0] == "r" and num >= 14) or (dst[0] == "f" and num >= 14):
                out.append("f" if m.group(1) == "fmr" else "i")
        return "".join(out)


    # Original functions.
    orig = {}
    name = None
    for line in open(asm):
        if line.startswith(".fn "):
            name = line.split()[1].rstrip(",")
            orig[name] = []
        elif line.startswith(".endfn"):
            name = None
        elif name and "*/\t" in line:
            orig[name].append(line.split("*/\t", 1)[1].strip())

    with tempfile.TemporaryDirectory(dir="/dev/shm") as tmp:
        obj = os.path.join(tmp, "x.o")
        env = dict(os.environ, SN_NGC_PATH=os.path.join(ROOT, "build/compilers/ProDG/3.9.3"), TMP=tmp, TEMP=tmp)
        subprocess.run([os.path.join(ROOT, "build/tools/wibo"), os.path.join(ROOT, "build/compilers/ProDG/3.9.3/ngccc.exe"),
                        "-O2", "-ffast-math", "-I" + os.path.join(ROOT, "include"), "-c", src, "-o", obj],
                       cwd=ROOT, env=env, capture_output=True)
        if not os.path.exists(obj):
            return
        dis = subprocess.run([os.path.join(ROOT, "build/binutils/powerpc-eabi-objdump"), "-d", obj],
                             capture_output=True, text=True).stdout
    ours = {}
    name = None
    for line in dis.splitlines():
        m = re.match(r"^[0-9a-f]+ <(.+)>:$", line)
        if m:
            name = m.group(1)
            ours[name] = []
        elif name and "\t" in line:
            parts = line.split("\t")
            if len(parts) >= 3:
                ours[name].append((parts[2] + " " + (parts[3] if len(parts) > 3 else "")).strip())

    for fn, ins in ours.items():
        if fn not in orig:
            continue
        a, b = copies(ins), copies(orig[fn])
        if a != b and sorted(a) == sorted(b) and "f" in a and "i" in a:
            print(f"{unit} {fn}: ours {a} original {b}")


if __name__ == "__main__":
    for u in sys.argv[1:]:
        check(u)
