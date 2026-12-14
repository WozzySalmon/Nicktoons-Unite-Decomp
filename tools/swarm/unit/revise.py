#!/usr/bin/env python3
"""revise.py ID FEEDBACK_FILE: send review feedback back to a job's pi session and recheck.

Resumes the worker's own session (it keeps its context) in its worktree,
with the job's temp folder, then reruns check_worker.py. Status goes
revising -> done; jobs/ID/revisions counts the rounds; report.txt and
check.txt are replaced (the old ones are kept as *.N).
"""
import json
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

S = Path("/root/projects/nu-swarm")
sys.path.insert(0, str(S))
import swarm  # noqa: E402


def main():
    jid, fb = sys.argv[1], Path(sys.argv[2]).read_text()
    d = S / "jobs" / jid
    wt = S / "wt" / jid
    job = next(json.loads(l) for l in open(S / "jobs/queue.jsonl") if json.loads(l)["id"] == jid)

    session = sorted((d / "session").glob("*.jsonl"))[-1]
    msg = ("Review of your result. Fix every point below in the same worktree, keep everything "
           "that already matches, rerun fncmp on every function, relink with tools/link_unit.py "
           "if needed, run the full ninja check, update notes.md, and end with a new final report "
           "in the same format.\n\n" + fb)
    # Work on main's latest commit, so the feedback can point at it.
    r = subprocess.run(["python3", str(S / "rebase_wt.py"), jid], capture_output=True, text=True)
    # A conflict in shared headers only: keep main's version (it has been
    # reviewed), save the worker's, and tell the worker to add its members
    # back to main's version.
    m = re.search(r"rebase_wt: conflict in (.+?): fix it in", r.stdout + r.stderr)
    if r.returncode and m:
        files = [f.strip() for f in m.group(1).split(",")]
        if all(f.startswith("include/") for f in files):
            dropped = d / "dropped"
            for f in files:
                (dropped / f).parent.mkdir(parents=True, exist_ok=True)
                ours = subprocess.run(["git", "show", f"HEAD:{f}"], cwd=wt, capture_output=True, text=True)
                (dropped / f).write_text(ours.stdout)
                subprocess.run(["git", "checkout", "--theirs", "--", f], cwd=wt, check=True)
                subprocess.run(["git", "add", f], cwd=wt, check=True)
            # Reset to the main commit that was merged, not to main: main
            # can move meanwhile, and its new commits would then show as
            # reverted changes in the worktree.
            merged = subprocess.run(["git", "rev-parse", "MERGE_HEAD"], cwd=wt, capture_output=True,
                                    text=True, check=True).stdout.strip()
            subprocess.run(["git", "commit", "-q", "-m", "merge main"], cwd=wt, check=True)
            subprocess.run(["git", "reset", "-q", merged], cwd=wt, check=True)
            msg += ("\n\nAlso: your worktree was rebased onto the newest main, and your changes to "
                    + ", ".join(files) + " conflicted with main's, so main's version was kept (your "
                    f"version is saved under {dropped}/). Use main's declarations; where you still "
                    "need a member that main lacks, add it to main's version at its offset. Change "
                    "a declaration of main's only when the asm proves it, and check that the other "
                    "units using it still build.")
            with open(S / "autoreview.log", "a") as log:
                log.write(f"{jid}: rebase conflict in {', '.join(files)}: kept main's version\n")
            r = subprocess.CompletedProcess(r.args, 0, "", "")
    if r.returncode:
        # Tell the person (the monitor watches autoreview.log).
        with open(S / "autoreview.log", "a") as log:
            last = (r.stdout + r.stderr).strip().splitlines()[-1:] or [""]
            log.write(f"{jid}: rebase conflict, revision not started (left for review): {last[0][:150]}\n")
        sys.exit(f"revise: rebase failed, fix it first:\n{r.stdout}{r.stderr}")
    n = int((d / "revisions").read_text()) + 1 if (d / "revisions").exists() else 1
    (d / "revisions").write_text(str(n))
    for f in ("report.txt", "check.txt"):
        if (d / f).exists():
            shutil.copy2(d / f, d / f"{f}.{n - 1}")
    (d / "status").write_text("revising")
    env = swarm.job_env(jid)
    # Resume with the model that wrote the job (jobs/ID/model, the free-model
    # trial runners), so a revision doesn't wait on another model's limit.
    model = swarm.pick_model(d)
    # A session that has outgrown the model's context (262k tokens; about
    # 5.5 MB of session file was 420k tokens) fails at once with HTTP 400 and
    # an empty report, every time (AProjectileDoomsdayLaser, APropStamper,
    # TGUIManager, 2026-11-30). Start a new session in the same worktree
    # instead, with the job's brief and the worktree's own notes as context.
    overflow = False
    try:
        tail = (d / "pi.err").read_text(errors="replace")[-3000:]
        overflow = "exceeds the model's maximum context length" in tail
    except OSError:
        pass
    # iceman-contributor-free (the default since 2026-11-30) has 262k tokens;
    # sessions of 2.2-2.4 MB were 450-470k tokens there: start fresh above 1 MB.
    if overflow or session.stat().st_size > 1_000_000:
        brief = (d / "brief.md").read_text() if (d / "brief.md").exists() else ""
        fresh = ("You are taking over a decompilation job that another agent started; its "
                 "previous conversation became too long, so this is a new one. Its work so far "
                 "is in this worktree (git diff HEAD, the unit's source and headers, and "
                 "notes.md, which you should read first). The original task was:\n\n"
                 + brief + "\n\n----\n\n" + msg)
        args = ["--session-dir", str(d / "session"), fresh]
        with open(d / "revise.log", "a") as log:
            log.write(f"revision {n}: new session (the old one is too long)\n")
    else:
        args = ["--session", str(session), msg]
    err_start = len((d / "pi.err").read_text(errors="replace")) if (d / "pi.err").exists() else 0
    with open(d / "report.txt", "w") as out, open(d / "pi.err", "a") as err:
        p = subprocess.run(["timeout", "5400", "pi", "-p", "-nc", "-ne", "-ns", "--no-mcp",
                            "--model", model, "--thinking", "max",
                            "--append-system-prompt", str(wt / "CLAUDE.md"), *args],
                           cwd=wt, stdout=out, stderr=err, env=env)
    (d / "pi_exit").write_text(str(p.returncode))
    # The session was too long for the model: nothing was done. Put the note
    # back; the next run sees the error in pi.err and starts a new session.
    try:
        this_run = (d / "pi.err").read_text(errors="replace")[err_start:]
    except OSError:
        this_run = ""
    if "exceeds the model's maximum context length" in this_run and \
            (d / "report.txt").stat().st_size < 50 and not overflow:
        prev = d / f"report.txt.{n - 1}"
        if prev.exists():
            shutil.copy2(prev, d / "report.txt")
        (d / "revisions").write_text(str(n - 1))
        (d / "status").write_text("done")
        with open(S / "tmp/revq.txt", "a") as q:
            q.write(f"{jid} {sys.argv[2]}\n")
        sys.exit("revise: session too long for the model; queued again with a new session")
    if swarm.rate_limited(d, err_start):
        # Refused by the provider before any work: put the revision back on
        # the queue (tmp/revq.txt) and keep the previous report.
        swarm.limit_file(model).touch()
        prev = d / f"report.txt.{n - 1}"
        if prev.exists():
            shutil.copy2(prev, d / "report.txt")
        (d / "revisions").write_text(str(n - 1))
        (d / "status").write_text("done")
        with open(S / "tmp/revq.txt", "a") as q:
            q.write(f"{jid} {sys.argv[2]}\n")
        sys.exit("revise: rate limited; queued again")
    r = subprocess.run(["python3", str(S / "check_worker.py"), str(wt), job["unit"]], cwd=S,
                       capture_output=True, text=True, env=env, timeout=3600)
    (d / "check.txt").write_text(r.stdout + r.stderr)
    (d / "finished").write_text(time.strftime("%Y-%m-%dT%H:%M:%S%z"))
    (d / "status").write_text("done")


if __name__ == "__main__":
    main()
