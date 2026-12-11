#!/usr/bin/env python3
"""Save `tools/fncmp.py src/UNIT.cpp --all -q` for every unit with source.

Usage: tools/fncmp_snapshot.py [UNIT ...] [--stale] [-j N]

Writes build/GNOE78/fncmp/<unit with / as _>.txt (read by tools/backlog.py,
tools/rodata_blocks.py and the swarm's job picker through
nulib.read_snapshot). With no UNIT, every game/ and toshi/ unit that has a
source file. --stale only redoes units whose snapshot is older than the
unit's compiled object (build/GNOE78/src/UNIT.o), its source, its asm, or
config/GNOE78/symbols.txt / splits.txt; run it after `ninja` to keep the
snapshots fresh. A unit that doesn't compile keeps its last good snapshot.
"""
import argparse
import os
import subprocess
import sys
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import ROOT, CONFIG, SNAPDIR, snapshot_path  # noqa: E402


def units_with_source():
    out = []
    for top in ("game", "toshi"):
        for p in sorted((ROOT / "src" / top).glob("*.cpp")):
            out.append(f"{top}/{p.stem}")
    return out


def mtime(p):
    try:
        return p.stat().st_mtime
    except OSError:
        return 0


def stale(unit):
    snap = mtime(snapshot_path(unit))
    if not snap:
        return True
    deps = [ROOT / "build/GNOE78/src" / f"{unit}.o", ROOT / "src" / f"{unit}.cpp", CONFIG / "symbols.txt",
            CONFIG / "splits.txt", ROOT / "build/GNOE78/asm" / f"{unit}.s"]
    return any(mtime(d) > snap for d in deps)


def snap(unit):
    r = subprocess.run(["python3", "tools/fncmp.py", f"src/{unit}.cpp", "--all", "-q"], cwd=ROOT,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    if "summary (" not in r.stdout:
        return None  # didn't compile (maybe mid-edit): keep the last good snapshot
    tmp = snapshot_path(unit).with_suffix(f".{os.getpid()}.{threading.get_ident()}.tmp")
    tmp.write_text(r.stdout)
    os.replace(tmp, snapshot_path(unit))
    return unit


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="*")
    ap.add_argument("--stale", action="store_true")
    ap.add_argument("-j", type=int, default=max(1, (os.cpu_count() or 4) - 2))
    a = ap.parse_args()
    SNAPDIR.mkdir(parents=True, exist_ok=True)
    units = a.units or units_with_source()
    units = [u[4:] if u.startswith("src/") else u for u in units]
    units = [u[:-4] if u.endswith(".cpp") else u for u in units]
    if a.stale:
        units = [u for u in units if stale(u)]
    with ThreadPoolExecutor(a.j) as ex:
        results = list(ex.map(snap, units))
    n = sum(1 for x in results if x)
    failed = [u for u, x in zip(units, results) if not x]
    if failed:
        print(f"fncmp_snapshot: {len(failed)} units didn't compile, old snapshots kept: {' '.join(failed[:8])}")
    # drop snapshots of units that no longer have source (renamed or split)
    have = {snapshot_path(u).name for u in units_with_source()}
    for p in SNAPDIR.glob("*.txt"):
        if p.name not in have:
            p.unlink()
    print(f"fncmp_snapshot: {n} units refreshed")


if __name__ == "__main__":
    main()
