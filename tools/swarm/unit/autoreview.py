#!/usr/bin/env python3
"""autoreview.py [--rounds N]: send the checker's findings back to each finished agent, automatically.

Runs as a service next to swarm.py. Every minute it looks at the jobs
whose status is `done` and whose worktree still exists: if
autofeedback.py has something to say about the latest check and the job
had fewer than N automatic rounds (default 2), it starts revise.py for
it as its own systemd unit (so an interrupt of the chat doesn't stop
it). The text goes to feedback/ID.auto.K.md; jobs/ID/auto_rounds counts
the rounds and jobs/ID/auto_clean marks a check with nothing to fix.
Revisions count as live jobs, so the swarm's slot limit covers them.
`touch STOP_REVIEW` ends the loop.
"""
import os
import subprocess
import sys
import time
from pathlib import Path

S = Path("/root/projects/nu-swarm")
ROUNDS = int(sys.argv[sys.argv.index("--rounds") + 1]) if "--rounds" in sys.argv else 2


# Revisions live at once (all of them: this loop's, tmp/revq.py's and by
# hand) before this loop starts another one. Without a cap one pass started
# 16 rounds together after the rate limit cleared (2026-11-29).
MAX = int(os.environ.get("AUTOREVIEW_MAX", "8"))


def revising():
    return sum((d / "status").exists() and (d / "status").read_text().strip() == "revising"
               for d in (S / "jobs").iterdir())


def main():
    while not (S / "STOP_REVIEW").exists():
        for d in sorted((S / "jobs").iterdir()):
            if revising() >= MAX:
                break
            jid = d.name
            st = d / "status"
            if not st.exists() or st.read_text().strip() != "done" or not (S / "wt" / jid).is_dir():
                continue
            # A person is working on it (jobs/ID/hold): their rechecks are not
            # the agent's results.
            if (d / "hold").exists():
                continue
            check = d / "check.txt"
            if not check.exists():
                continue
            stamp = str(check.stat().st_mtime)
            if (d / "auto_seen").exists() and (d / "auto_seen").read_text() == stamp:
                continue
            (d / "auto_seen").write_text(stamp)
            rounds = int((d / "auto_rounds").read_text()) if (d / "auto_rounds").exists() else 0
            r = subprocess.run(["python3", str(S / "autofeedback.py"), jid], capture_output=True,
                               text=True)
            if r.returncode:
                (d / "auto_seen").unlink()
                print(f"{jid}: FAILED: autofeedback.py crashed: "
                      + (r.stderr.strip().splitlines() or ["?"])[-1], flush=True)
                continue
            fb = r.stdout.strip()
            if not fb:
                (d / "auto_clean").write_text(stamp)
                print(f"{jid}: nothing for the agent to fix", flush=True)
                continue
            if rounds >= ROUNDS:
                print(f"{jid}: still has findings after {rounds} automatic rounds (left for review)", flush=True)
                continue
            rounds += 1
            (d / "auto_rounds").write_text(str(rounds))
            f = S / "feedback" / f"{jid}.auto.{rounds}.md"
            f.write_text(fb + "\n")
            unit = f"nu-revise-{jid}"
            subprocess.run(["systemctl", "reset-failed", unit], capture_output=True)
            r = subprocess.run(["systemd-run", f"--unit={unit}", f"--working-directory={S}",
                                f"--setenv=PATH={os.environ['PATH']}", "--setenv=HOME=/root",
                                f"--property=StandardOutput=append:{d / 'revise.log'}",
                                f"--property=StandardError=append:{d / 'revise.log'}",
                                "/usr/bin/python3", "revise.py", jid, str(f)], capture_output=True, text=True)
            print(f"{jid}: automatic round {rounds} started ({fb.count(chr(10) + chr(10))} points)"
                  + ("" if r.returncode == 0 else f" FAILED: {r.stderr.strip()}"), flush=True)
        time.sleep(60)


if __name__ == "__main__":
    main()
