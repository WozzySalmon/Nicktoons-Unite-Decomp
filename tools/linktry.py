#!/usr/bin/env python3
"""Try linking many units at once, each in its own copy of the repo.

Usage: tools/linktry.py UNIT [UNIT ...] [-j JOBS] [-n COUNT]     (UNIT like game/AFoo)

For each NonMatching UNIT, runs tools/linkdiag.py in a copy under
/dev/shm/nu_linktry (RAM; the working tree isn't touched, uncommitted edits
are included). Prints `LINKS` when main.dol and vmtext.bin come out identical
with that unit linked from source, else the first COUNT differences. A build
that stops before linking also gets the names the unit's object needs that
symbols.txt doesn't have, and GNU ld's undefined references (ngcld gives no
message). The copies stay for the next run (only changes are copied);
--clean removes them.

A LINKS unit still has to be switched in the real tree: set it to
Object(Matching) and run ninja, tools/check_link.py and tools/report_diff.py.
"""
import argparse
import os
import queue
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import check_link  # noqa: E402

WORK = Path("/dev/shm/nu_linktry")
# The disc image and the extracted files are big and the build doesn't read them.
SKIP = ["/.git", "/.venv", "/build/dtk-src", "/NU_Extracted_Files", "/*.iso", "/IPL.bin",
        "/.ninja_deps.recompact"]


def prepare(slot):
    copy = WORK / f"copy{slot}"
    copy.mkdir(parents=True, exist_ok=True)
    code = subprocess.run(["rsync", "-a", "--delete", "--delete-excluded", *(f"--exclude={s}" for s in SKIP), f"{ROOT}/", f"{copy}/"],
                       capture_output=True).returncode
    if code not in (0, 24):  # 24: a temporary file went away during the copy
        sys.exit(f"linktry: rsync failed with code {code}")
    disc = copy / "NU_Extracted_Files"
    if not disc.is_symlink():
        disc.symlink_to(ROOT / "NU_Extracted_Files")
    return copy


def run(copy, *cmd):
    r = subprocess.run(cmd, cwd=copy, capture_output=True, text=True, errors="replace", timeout=300)
    return r.stdout + r.stderr


def why_no_link(copy, unit):
    """linkdiag switched the unit back; switch it on again to ask GNU ld."""
    names = set(re.findall(r"^(\S+) = ", (copy / "config/GNOE78/symbols.txt").read_text(), re.M))
    obj = copy / f"build/GNOE78/src/{unit}.o"
    out = []
    if not obj.exists():
        return ["it doesn't compile"]
    needs = sorted(check_link.read_elf_syms(obj)[0])  # not nm: names only -g mentioned stay in the object
    missing = [n for n in needs if n not in names]
    if missing:
        out.append("not in symbols.txt: " + ", ".join(missing))
    conf = copy / "configure.py"
    text = conf.read_text()
    conf.write_text(text.replace(f'Object(NonMatching, "{unit}.cpp"', f'Object(Matching, "{unit}.cpp"'))
    run(copy, "sh", "-c", "python3 configure.py && ninja")
    ld = run(copy, "build/binutils/powerpc-eabi-ld", "-T", "build/GNOE78/main_vm.elf.ld", "-o", "build/GNOE78/gnu_ld.elf")
    out += sorted({l.split("powerpc-eabi-ld: ")[-1] for l in ld.splitlines() if "undefined reference" in l})[:6]
    conf.write_text(text)
    (copy / "config/GNOE78/splits.txt").touch()
    return out


def attempt(unit, slots, count):
    copy = slots.get()
    try:
        out = run(copy, "python3", "tools/linkdiag.py", unit, "-n", str(count))
        if out.count(" 0 bytes differ") == 2:
            return unit, ["LINKS"]
        lines = [l for l in out.splitlines() if not re.match(r"build/|FAILED|\(configure", l)]
        if "stopped before linking" in out:
            lines = lines[:count] + why_no_link(copy, unit)
        return unit, lines
    except subprocess.TimeoutExpired:
        return unit, ["timed out"]
    finally:
        slots.put(copy)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="*")
    ap.add_argument("-j", type=int, default=8)
    ap.add_argument("-n", type=int, default=4)
    ap.add_argument("--clean", action="store_true")
    a = ap.parse_args()
    if a.clean:
        shutil.rmtree(WORK, ignore_errors=True)
        return
    if not a.units:
        ap.error("no units given")
    units = [u.removesuffix(".cpp") for u in a.units]
    jobs = max(1, min(a.j, len(units), os.cpu_count() or 1))
    slots, failed = queue.Queue(), 0
    with ThreadPoolExecutor(jobs) as pool:
        for copy in pool.map(prepare, range(jobs)):
            slots.put(copy)
        for unit, lines in pool.map(lambda u: attempt(u, slots, a.n), units):
            failed += lines != ["LINKS"]
            print(f"{unit}: {lines[0] if lines else 'no output'}")
            for line in lines[1:]:
                print(f"    {line.strip()[:200]}")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
