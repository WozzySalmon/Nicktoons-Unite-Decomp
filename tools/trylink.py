#!/usr/bin/env python3
"""Try linking units from source, keeping each one only when nothing breaks.

Usage: tools/trylink.py UNIT [UNIT ...]     (UNIT like game/AFoo, no .cpp)

For each UNIT that is Object(NonMatching) in configure.py: switch it to
Matching, build, and keep it when both `: OK` lines print,
tools/check_link.py passes, and tools/report_diff.py says nothing got worse
than before the switch. Otherwise switch it back. Prints LINKED or the reason
per unit, and leaves the build current. Commit the kept ones yourself (and
use tools/linkdiag.py on the ones that failed the OK check).
"""
import shutil
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import ROOT, REPORT, build, check_link, set_matching, sh  # noqa: E402


def main():
    units = [u[:-4] if u.endswith(".cpp") else u for u in sys.argv[1:]]
    if not units:
        sys.exit(__doc__)
    ok, out = build()
    if not ok:
        sys.exit("the build isn't OK before any change:\n" + "\n".join(out[-10:]))
    base = Path(tempfile.mkdtemp(dir="/dev/shm")) / "report.json"
    shutil.copy2(REPORT, base)
    current = None  # the unit switched to Matching right now, if any
    try:
        for u in units:
            if not set_matching(u, True):
                print(f"{u}: not NonMatching in configure.py")
                continue
            current = u
            ok, out = build()
            why = None
            if not ok:
                why = "build not OK: " + " | ".join(out[-3:])
            else:
                lok, last = check_link()
                if not lok:
                    why = "check_link: " + last
                else:
                    rc, rd = sh(["python3", "tools/report_diff.py", str(base), str(REPORT)])
                    if rc:
                        why = "report got worse: " + " | ".join(rd.strip().splitlines()[-3:])
            if why is None:
                print(f"{u}: LINKED", flush=True)
                shutil.copy2(REPORT, base)
            else:
                print(f"{u}: no ({why})", flush=True)
                set_matching(u, False)
                # The split step doesn't notice the switch back on its own:
                # without this the restore build can stay FAILED.
                (ROOT / "config/GNOE78/splits.txt").touch()
            current = None
    finally:
        if current:  # interrupted mid-try: put the unit back
            set_matching(current, False)
            (ROOT / "config/GNOE78/splits.txt").touch()
        build()
        shutil.rmtree(base.parent, ignore_errors=True)


if __name__ == "__main__":
    main()
