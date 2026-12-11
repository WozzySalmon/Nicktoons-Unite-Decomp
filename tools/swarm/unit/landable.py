#!/usr/bin/env python3
"""landable.py: the finished jobs that are ready for a person's review and land.sh.

A job qualifies when its status is done, no revision runs, its latest check
says LINKED with no problems, every function but the _GLOBAL_ pair verifies,
and autofeedback.py has nothing to say. Prints one line per job, then the
other idle finished jobs with what holds them back.
"""
import json
import re
import subprocess
from pathlib import Path

S = Path("/root/projects/nu-swarm")


def main():
    ready, held = [], []
    for d in sorted((S / "jobs").iterdir()):
        st = d / "status"
        if not st.exists() or st.read_text().strip() != "done" or not (S / "wt" / d.name).is_dir():
            continue
        if subprocess.run(["systemctl", "is-active", "-q", "nu-revise-" + d.name]).returncode == 0:
            continue
        check = (d / "check.txt").read_text() if (d / "check.txt").exists() else ""
        res = {}
        for l in check.splitlines():
            if l.startswith("RESULT "):
                res = json.loads(l[7:])
        bad = [l.split()[0] for l in check.splitlines()
               if re.match(r"\s+\S+\s+(differs|UNVERIFIED|missing)", l) and "_GLOBAL_" not in l]
        why = []
        if not res.get("linked"):
            why.append("not linked")
        if res.get("problems"):
            why.append(f"{len(res['problems'])} problems")
        if bad:
            why.append("differs: " + " ".join(bad[:4]))
        if not why:
            r = subprocess.run(["python3", str(S / "autofeedback.py"), d.name], capture_output=True,
                               text=True)
            if r.returncode:
                why.append("autofeedback crashed: " + (r.stderr.strip().splitlines() or ["?"])[-1])
            elif r.stdout.strip():
                why.append("autofeedback")
        line = f"{d.name} {res.get('verified')}/{res.get('functions')}"
        (held if why else ready).append(line + ("  " + "; ".join(why) if why else ""))
    print("READY:")
    for l in ready:
        print("  " + l)
    print("HELD:")
    for l in held:
        print("  " + l[:200])


if __name__ == "__main__":
    main()
