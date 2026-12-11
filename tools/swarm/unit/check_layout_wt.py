#!/usr/bin/env python3
"""check_layout_wt.py WT: run check_layout.py on the shared headers a worktree
changed, and fail (exit 1) on member offsets that disagree with their
comments in the worktree but not in main (main's own old mismatches don't
count). Used by land.sh before merging."""
import re
import subprocess
import sys
from pathlib import Path

S = Path("/root/projects/nu-swarm")
MAIN = Path("/root/projects/Nicktoons_Unite_Decomp")
wt = Path(sys.argv[1]).resolve()
st = subprocess.run(["git", "status", "--porcelain"], cwd=wt, capture_output=True, text=True).stdout
hs = [l[3:].split(" -> ")[-1] for l in st.splitlines()]
hs = [h for h in hs if h.startswith("include/") and h.endswith(".h") and (wt / h).exists()]
if not hs:
    sys.exit(0)
def run(repo, files):
    files = [f for f in files if (repo / f).exists()]
    if not files:
        return set()
    out = subprocess.run(["python3", str(S / "check_layout.py"), str(repo), *files], capture_output=True, text=True).stdout
    return {re.sub(r":\d+ ", " ", l) for l in out.splitlines() if " is at " in l}
new = run(wt, hs) - run(MAIN, hs)
for l in sorted(new):
    print("layout:", l)
sys.exit(1 if new else 0)
