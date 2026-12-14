#!/usr/bin/env python3
"""triage.py ID...: a quick look at finished jobs: check summary, shared header changes, suspicious code."""
import json
import re
import subprocess
import sys
from pathlib import Path

S = Path("/root/projects/nu-swarm")
SUSPECT = [
    (r"\bclass\s+TUnk[A-Z][a-z]\w*", "descriptive TUnk class name"),
    (r"\bclass\s+(?!TUnk|T2|TStub)T[A-Z]\w*", None),  # listed below only if new
    (r"__asm__\(\"_[^\"]*\"\)", "asm label with a mangled name"),
    (r"\bm_pVtable\b|\bvtable\b\s*=", "hand-made vtable pointer"),
    (r"Isaac\(\)|m_uiRndCnt", "hand-copied TRandom code"),
    (r"^\s*struct\s*\{", "local anonymous struct"),
    (r"\\x[0-9a-fA-F]{2}|\\[0-7]{3}\\[0-7]{3}", "byte string literal"),
    (r"\bvolatile\b", "volatile"),
    (r"extern\s+\"C\"", "extern C"),
    (r"\bfn_7F\w+\s*\(", "fn_ name used as a C++ name"),
]
for jid in sys.argv[1:]:
    wt, d = S / "wt" / jid, S / "jobs" / jid
    res = {}
    for l in (d / "check.txt").read_text().splitlines():
        if l.startswith("RESULT "):
            res = json.loads(l[7:])
    print(f"===== {jid}: {'LINKED' if res.get('linked') else 'nonmatching'} "
          f"{res.get('verified')}/{res.get('functions')} rev {(d / 'revisions').read_text() if (d / 'revisions').exists() else 0}")
    for l in (d / "check.txt").read_text().splitlines():
        if "differs" in l or "PROBLEM" in l or "REVIEW" in l:
            print("  ", l.strip()[:140])
    st = subprocess.run(["git", "status", "--porcelain"], cwd=wt, capture_output=True, text=True).stdout
    files = [l[3:].split(" -> ")[-1] for l in st.splitlines()]
    own = [f for f in files if f.startswith(("src/", "include/")) and (wt / f).is_file()]
    for f in own:
        text = (wt / f).read_text(errors="replace")
        if f in [l[3:] for l in st.splitlines() if l.startswith(" M")]:
            text = "\n".join(l[1:] for l in subprocess.run(["git", "diff", "-U0", "--", f], cwd=wt,
                             capture_output=True, text=True).stdout.splitlines() if l.startswith("+"))
        code = re.sub(r"//.*", "", text)
        for pat, what in SUSPECT:
            if what is None:
                continue
            for m in re.finditer(pat, code, re.M):
                if what == "fn_ name used as a C++ name" and "__asm__" in code[m.start():m.start() + 200].split("\n")[0]:
                    pass
                print(f"   ? {f}: {what}: {m.group(0)[:60]}")
                break
