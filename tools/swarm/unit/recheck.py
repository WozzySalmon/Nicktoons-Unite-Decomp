#!/usr/bin/env python3
"""recheck.py ID: rerun check_worker.py on a job's worktree (after a hand rebase) and rewrite check.txt."""
import json
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, "/root/projects/nu-swarm")
import swarm  # noqa: E402

S = Path("/root/projects/nu-swarm")
jid = sys.argv[1]
job = next(json.loads(l) for l in open(S / "jobs/queue.jsonl") if json.loads(l)["id"] == jid)
r = subprocess.run(["python3", str(S / "check_worker.py"), str(S / "wt" / jid), job["unit"]], cwd=S,
                   capture_output=True, text=True, env=swarm.job_env(jid), timeout=3600)
(S / "jobs" / jid / "check.txt").write_text(r.stdout + r.stderr)
print(f"{jid}: rechecked")
