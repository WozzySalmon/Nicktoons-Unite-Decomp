#!/usr/bin/env python3
"""The global allocator's order for one function: who gets which saved register, and by how much.

Usage: tools/regprio.py SRC FUNC_SUBSTR [--all]
       (FUNC_SUBSTR is part of the readable `Class::method`, as for rtlinspect.py)

GCC 2.95 hands registers out by priority, highest first: floor(log2(refs)) *
refs / live length. For the pseudos that got a saved register (r14-r31;
--all: every one) this prints that number, the references, the live length
and the register. When the original has two saved registers the other way
round, compare the two rows: one more or one fewer reference often decides
it, and references can come from code that is merged after the registers are
chosen (the same call in two branches: AAIPathFinder's PathFindLocal_Imp).
A reference inside a loop counts once more per loop level.
"""
import argparse
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def dump(src, func, stage):
    return subprocess.run(["python3", str(ROOT / "tools/rtlinspect.py"), src, func, "--pass", stage, "--raw"],
                          capture_output=True, text=True, cwd=ROOT).stdout


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("func")
    ap.add_argument("--all", action="store_true")
    a = ap.parse_args()
    before, after = dump(a.src, a.func, "lreg"), dump(a.src, a.func, "greg")
    use = {int(m[1]): (int(m[2]), int(m[3]), m[4].strip(" ;."))
           for m in re.finditer(r"Register (\d+) used (\d+) times across (\d+) insns(.*)", before)}
    got = dict(re.findall(r"(\d+) in (\w+)", after[after.find("Register dispositions"):][:20000]))
    order = re.search(r"regs to allocate:([ \d()]+)", after)
    if not order:
        raise SystemExit(f"no global allocation for {a.func!r} (check the name with rtlinspect.py)")
    print("priority  refs  live  pseudo  register")
    for reg in re.findall(r"(?<!\()\b(\d+)\b(?!\))", order[1]):
        refs, live, note = use.get(int(reg), (0, 1, ""))
        hard = got.get(reg, "?")
        if a.all or hard.isdigit() and 14 <= int(hard) <= 31:
            prio = int((refs.bit_length() - 1) * refs / live * 10000) if refs else 0
            print(f"{prio:8d} {refs:5d} {live:5d} {reg:>7s}  r{hard:<3s} {note[:70]}")


if __name__ == "__main__":
    main()
