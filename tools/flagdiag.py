#!/usr/bin/env python3
"""Which compiler pass keeps each unmatched function from matching?

Runs tools/fncmp.py on every function the objdiff report still lists as
unmatched (in NonMatching units), once as the build compiles it and once per
diagnostic flag, all in parallel, and prints the functions a flag makes match
or brings closer. A function that matches with `-fno-cse-follow-jumps` has
its difference in what CSE carries across a jump, one that matches with
`-fno-sched-interblock` in the scheduler's regions, and so on: a map of
mechanisms to look at in the source. The flags are diagnosis only (the
build never uses them: see CLAUDE.md, "No codegen hacks"); each of them
breaks many matched units.

Usage:
  tools/flagdiag.py [-j N] [--flags=F1,F2,...] [--unit UNIT] [--all]
  tools/flagdiag.py --versions [-j N] [--unit UNIT]

  --flags=    comma-separated flags, written with = (they start with -;
              default: the list in DEFAULT_FLAGS)
  --unit      only this unit (e.g. game/TUnk7F05ABDC)
  --all       also list flags that make a function worse
  --versions  compile with each ProDG version (fncmp -v) instead of flags

Run after `ninja` (it reads build/GNOE78/report.json). About a minute for the
whole list with 22 jobs.
"""

import argparse
import collections
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import prodg_cc  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
REPORT = ROOT / "build/GNOE78/report.json"
FNCMP = ROOT / "tools/fncmp.py"
PRODG = ROOT / "build/compilers/ProDG"

DEFAULT_FLAGS = [
    "-fno-schedule-insns",
    "-fno-schedule-insns2",
    "-fno-sched-interblock",
    "-fno-gcse",
    "-fno-cse-follow-jumps",
    "-fno-cse-skip-blocks",
    "-fno-rerun-cse-after-loop",
    "-fno-strength-reduce",
    "-fno-rerun-loop-opt",
    "-fno-regmove",
    "-fno-expensive-optimizations",
    "-fno-caller-saves",
    "-fno-thread-jumps",
    "-g",
]

RESULT_RE = re.compile(r"(\d+) vs (\d+) instructions, (\d+) differ")


def nonmatching_units():
    text = (ROOT / "configure.py").read_text()
    return set(re.findall(r'Object\(NonMatching, "([^"]+)\.cpp"', text))


def unmatched_functions(only_unit=None):
    report = json.loads(REPORT.read_text())
    units = nonmatching_units()
    out = []
    for unit in report["units"]:
        name = unit["name"].split("/", 1)[1]
        if name not in units or (only_unit and name != only_unit):
            continue
        for fn in unit.get("functions", []):
            if fn.get("fuzzy_match_percent", 0) < 100:
                out.append((name, fn["name"]))
    return out


def run_fncmp(unit, func, extra):
    """Returns the differing-instruction count (0 = VERIFIED), or None."""
    cmd = [sys.executable, str(FNCMP), f"src/{unit}.cpp", func, func, "-q"] + extra
    res = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    last = (res.stdout.strip().splitlines() or [""])[-1]
    m = RESULT_RE.search(last)
    if m:
        return int(m.group(3))
    if "VERIFIED" in last and "UNVERIFIED" not in last:
        return 0
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-j", type=int, default=max(1, (os.cpu_count() or 2) - 2))
    ap.add_argument("--flags", help="comma-separated flags")
    ap.add_argument("--unit")
    ap.add_argument("--all", action="store_true", help="also show flags that make a function worse")
    ap.add_argument("--versions", action="store_true", help="try each ProDG version instead of flags")
    args = ap.parse_args()

    if not REPORT.exists():
        sys.exit("flagdiag: build/GNOE78/report.json is missing; run ninja first")
    funcs = unmatched_functions(args.unit)
    if not funcs:
        sys.exit("flagdiag: no unmatched functions" + (f" in {args.unit}" if args.unit else ""))

    if args.versions:
        variants = [(v, ["-v", v]) for v in sorted(p.name for p in PRODG.iterdir()) if v != prodg_cc.game_version()]
    else:
        flags = args.flags.split(",") if args.flags else DEFAULT_FLAGS
        variants = [(f, ["--", f]) for f in flags]

    jobs = [(u, f, "base", []) for u, f in funcs]
    jobs += [(u, f, label, extra) for u, f in funcs for label, extra in variants]
    print(f"flagdiag: {len(funcs)} functions x {len(variants) + 1} compiles ({args.j} jobs)", file=sys.stderr)

    results = collections.defaultdict(dict)
    with ThreadPoolExecutor(max_workers=args.j) as pool:
        futs = {pool.submit(run_fncmp, u, f, extra): (u, f, label) for u, f, label, extra in jobs}
        for fut in futs:
            u, f, label = futs[fut]
            results[(u, f)][label] = fut.result()

    by_label = collections.defaultdict(list)
    for (u, f), res in results.items():
        base = res.get("base")
        if base is None:
            continue
        for label, _ in variants:
            val = res.get(label)
            if val is None or val == base:
                continue
            if val < base or args.all:
                by_label[label].append((val, base, u, f))

    for label, _ in variants:
        rows = sorted(by_label.get(label, []))
        matched = sum(1 for v, *_ in rows if v == 0)
        better = sum(1 for v, b, *_ in rows if 0 < v < b)
        print(f"== {label}: {matched} match, {better} closer" + (", worse shown" if args.all else ""))
        for val, base, unit, func in rows:
            tag = "MATCH" if val == 0 else ("closer" if val < base else "worse")
            print(f"   {tag:6s} {base:5d} -> {val:<5d} {unit} {func}")


if __name__ == "__main__":
    main()
