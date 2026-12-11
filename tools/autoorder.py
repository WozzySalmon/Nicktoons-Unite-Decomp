#!/usr/bin/env python3
"""Put the functions of units in the original's address order.

Usage: tools/autoorder.py UNIT ...       (UNIT like game/AFoo)

For each unit, runs tools/splitunit.py with a one-piece spec (the unit
itself, its current `.rodata` range), which rewrites the source with the
definitions in address order. The result is kept only when
`tools/fncmp.py --all -q` prints the same lines as before and
tools/fnorder.py reports fewer differences; otherwise the source and config
are restored. The order of a unit's functions decides the order of its
constants in `.rodata`, so this often lets objdiff count matching functions.
Run the usual checks after (both `OK`s, tools/check_link.py,
tools/report_diff.py) and revert the units that got worse.
"""
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FILES = ["config/GNOE78/splits.txt", "config/GNOE78/symbols.txt", "configure.py"]


def run(cmd):
    return subprocess.run(cmd, cwd=ROOT, shell=True, capture_output=True, text=True)


def fncmp_lines(src):
    return [l for l in run(f"python3 tools/fncmp.py {src} --all -q").stdout.splitlines() if "summary" not in l]


def order_diffs(unit):
    return run(f"python3 tools/fnorder.py {unit}").stdout.count("!!")


def main():
    for unit in sys.argv[1:]:
        src = f"src/{unit}.cpp"
        if not (ROOT / src).exists():
            print(f"no source: {unit}")
            continue
        saved = {f: (ROOT / f).read_text() for f in FILES + [src]}
        block = re.search(rf"^{re.escape(unit)}\.cpp:\n((?:\t.*\n)+)", saved[FILES[0]], re.M).group(1)
        vm = re.search(r"\.vmtext\s+start:(\S+)", block).group(1)
        ro = re.search(r"\.rodata\s+start:(\S+) end:(\S+)", block)
        desc = []
        for line in saved[src].splitlines():
            if not line.startswith("//"):
                break
            desc.append(line)
        spec = {"keep": unit, "pieces": [{"name": unit, "vm": vm, "ro": list(ro.groups()) if ro else None,
                                           "desc": "\n".join(desc) or f"// {unit}"}]}
        with tempfile.NamedTemporaryFile("w", suffix=".json", delete=False) as f:
            json.dump(spec, f)
        before, order_before = fncmp_lines(src), order_diffs(unit)
        ok = run(f"python3 tools/splitunit.py {unit} {f.name} --write").returncode == 0
        Path(f.name).unlink()
        ok = ok and run(f"ninja build/GNOE78/src/{unit}.o").returncode == 0
        if ok:
            order_after = order_diffs(unit)
            ok = fncmp_lines(src) == before and order_after < order_before
        if ok:
            print(f"keep {unit}: {order_before} -> {order_after} order differences", flush=True)
            continue
        for name, text in saved.items():
            (ROOT / name).write_text(text)
        run(f"ninja build/GNOE78/src/{unit}.o")
        print(f"restored {unit}", flush=True)


if __name__ == "__main__":
    main()
