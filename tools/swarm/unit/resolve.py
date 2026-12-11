#!/usr/bin/env python3
"""resolve.py WT PATH=ours|theirs ...: resolve conflict blocks in a worktree mid-merge.

ours = the worker's side (HEAD), theirs = main. Then git add the file.
"""
import re
import subprocess
import sys
from pathlib import Path

wt = Path(sys.argv[1])
CF = re.compile(r"<<<<<<< [^\n]*\n(.*?)=======\n(.*?)>>>>>>> [^\n]*\n", re.S)
for arg in sys.argv[2:]:
    path, side = arg.split("=")
    t = (wt / path).read_text()
    t, n = CF.subn(lambda m: m.group(1) if side == "ours" else m.group(2), t)
    (wt / path).write_text(t)
    subprocess.run(["git", "add", "--", path], cwd=wt, check=True)
    print(f"{path}: {n} blocks -> {side}")
