#!/usr/bin/env python3
"""swarm.py --slots N [--model M] [--total T]: run pi workers on jobs/queue.jsonl, N at a time.

For each job: a worktree from main's current commit (branch swarm/ID) in
wt/ID, sharing main's tools and copying its build/GNOE78; a baseline build
that must pass; the brief; pi; then check_worker.py. State is in
jobs/ID/ (status, brief.md, report.txt, check.txt, session/). Jobs whose
status is done/failed are skipped, so the script can be restarted.
Create the file STOP to finish the running jobs and start no more.
"""
import fcntl
import json
import os
import shutil
import subprocess
import sys
import threading
import time
from pathlib import Path

REPO = Path("/root/projects/Nicktoons_Unite_Decomp")
S = Path("/root/projects/nu-swarm")
JOBS = S / "jobs"
LOCK = S / "main.lock"
MODEL = "opencode-go/iceman-contributor-free"
# Free models the provider has retired (HTTP 410 ModelDeprecated, 2026-11-30):
# a job that started on one continues on MODEL.
DEPRECATED = {"opencode-go/hy4-flash-free", "opencode-go/hungerg-free"}
# Used while MODEL is rate limited (iceman runs out of quota for hours;
# beam is weaker, so it only fills in).
FALLBACK = "opencode-go/beam-free"


def job_model(d):
    """The model a job resumes with: its own (jobs/ID/model), or MODEL."""
    m = (d / "model").read_text().strip() if (d / "model").exists() else MODEL
    return MODEL if m in DEPRECATED else m


class MainLock:
    """Held while main's build folder is copied or rebuilt (merge.py takes it too)."""

    def __enter__(self):
        self.f = open(LOCK, "w")
        fcntl.flock(self.f, fcntl.LOCK_EX)

    def __exit__(self, *a):
        fcntl.flock(self.f, fcntl.LOCK_UN)
        self.f.close()


def job_env(jid):
    """Each job gets its own temp folder: ProDG names its temp files after the
    source file with a number that is the same in every process (Z:/tmp/X116172.i),
    so two worktrees compiling the same file at once would clash."""
    t = S / "tmp" / jid
    t.mkdir(parents=True, exist_ok=True)
    return dict(os.environ, TMP=str(t), TEMP=str(t), TMPDIR=str(t))


def sh(cmd, cwd, timeout=3600, log=None, env=None):
    r = subprocess.run(cmd, cwd=cwd, shell=isinstance(cmd, str), capture_output=True, text=True, timeout=timeout, env=env)
    if log:
        log.write(f"$ {cmd}\n{r.stdout}{r.stderr}\n")
    return r.returncode, r.stdout + r.stderr


def sync_mtimes(src_root, dst_root):
    """Copy mtimes from main onto the freshly checked-out worktree files.

    `git worktree add` gives every tracked file the current timestamp, which is
    newer than the copied build/GNOE78/src/*.o objects and forces ninja to
    recompile every unit in the repo (~180+ ProDG compiles) during setup().
    Syncing mtimes to main (same HEAD) makes .ninja_log and .ninja_deps match
    so baseline ninja does zero recompiles, and tools/download_tool.py stays
    older than the hardlinked tool binaries.
    """
    for rel in ("configure.py",):
        s, d = src_root / rel, dst_root / rel
        if s.is_file() and d.is_file():
            st = s.stat()
            os.utime(d, ns=(st.st_atime_ns, st.st_mtime_ns))
    for sub in ("src", "include", "config", "tools"):
        s_dir, d_dir = src_root / sub, dst_root / sub
        if not d_dir.is_dir():
            continue
        for root, _, files in os.walk(d_dir):
            rpath = Path(root)
            rel_dir = rpath.relative_to(dst_root)
            for fn in files:
                s = src_root / rel_dir / fn
                d = rpath / fn
                if s.is_file() and not d.is_symlink():
                    st = s.stat()
                    os.utime(d, ns=(st.st_atime_ns, st.st_mtime_ns))


def setup(job, log):
    wt = S / "wt" / job["id"]
    if wt.exists():
        return wt
    with MainLock():
        rc, out = sh(["git", "worktree", "add", "-q", "-b", f"swarm/{job['id']}", str(wt), "main"], REPO, log=log)
        if rc:
            raise RuntimeError("worktree add failed: " + out)
        for f in ("main_vm.dol", "disc", "files", "sys"):
            os.symlink(REPO / "orig/GNOE78" / f, wt / "orig/GNOE78" / f)
        os.symlink(REPO / ".venv", wt / ".venv")
        (wt / "build").mkdir()
        # Hardlinks for read-only tool directories (instant, 0 MB copied, and
        # safe under `ninja -t clean` since unlinking a hardlink leaves main
        # untouched). sync_mtimes() keeps tools/download_tool.py older than the
        # tool binaries so ninja never re-downloads them.
        for d in ("binutils", "tools", "compilers"):
            subprocess.run(["cp", "-al", str(REPO / "build" / d), str(wt / "build" / d)], check=True)
        shutil.copytree(REPO / "build/GNOE78", wt / "build/GNOE78", symlinks=True)
        for f in (".ninja_log", ".ninja_deps", "build.ninja"):
            if (REPO / f).exists():
                shutil.copy2(REPO / f, wt / f)
        sync_mtimes(REPO, wt)
    rc, out = sh("python3 configure.py >/dev/null && rm -f build/GNOE78/ok && ninja 2>&1 | grep -E ': OK|FAILED|rror' | head -20",
                 wt, log=log, env=job_env(job["id"]))
    if out.count(": OK") != 2:
        raise RuntimeError("baseline build failed: " + out[-500:])
    # Pre-pack Step 1 discovery (strrefs, vtdiff/vtdecl, include/ hits, m2c drafts).
    try:
        import gen_context
        gen_context.generate(wt, job["unit"], job)
    except Exception as e:
        log.write(f"gen_context warning: {e}\n")
    return wt


def rate_limited(d, start=None):
    """True when the agent's run ended on the provider's rate limit with no
    output (report.txt empty). With start (pi.err's size before the run), only
    this run's lines count: pi.err keeps every run's errors."""
    err, rep = d / "pi.err", d / "report.txt"
    text = err.read_text(errors="replace") if err.exists() else ""
    tail = text[start:] if start is not None else text[-2000:]
    # A retired model (410 ModelDeprecated) also refuses before any work: treat it
    # the same way, so the note is queued again instead of being used up.
    return ("rate_limit" in tail or "429" in tail or "ModelDeprecated" in tail) and \
        (not rep.exists() or rep.stat().st_size < 50)


def limit_file(model):
    """The file a rate limit touches: RATELIMITED for the default model
    (restart_swarm.sh and revq.py watch it), RATELIMITED.NAME for others."""
    return S / ("RATELIMITED" if model == MODEL else "RATELIMITED." + model.split("/")[-1])


def paused(model=MODEL):
    """A rate limit was hit on this model in the last 10 minutes."""
    f = limit_file(model)
    return f.exists() and time.time() - f.stat().st_mtime < 600


def brief(job, wt):
    t = (S / "brief_template.md").read_text()
    unit = job["unit"]
    fields = dict(WT=str(wt), UNIT=unit, UNIT_S=unit.replace(".cpp", ".s"), UNIT_NOEXT=unit[:-4],
                  SIZE=job["size"], CLASSES=job["classes"], FUNCS=job["funcs"], EXAMPLES=job["examples"],
                  MANGLED=job["mangled"], RODATA_HINT=job["rodata_hint"], BSS_HINT=job["bss_hint"])
    for k, v in fields.items():
        t = t.replace("{" + k + "}", v)
    return t


def run_job(job, model):
    d = JOBS / job["id"]
    d.mkdir(parents=True, exist_ok=True)
    status = d / "status"
    log = open(d / "setup.log", "a")
    try:
        wt = S / "wt" / job["id"]
        sessions = sorted((d / "session").glob("*.jsonl"))
        resume = status.exists() and status.read_text().strip() in ("interrupted", "resuming") and wt.is_dir() and sessions
        if resume:
            # The agent was killed mid-task: carry on in its own session.
            status.write_text("running")
            log.write("resuming the interrupted session\n")
            msg = ("Your previous run was interrupted (the process was killed, not by you). "
                   "Continue the same task from where you stopped: first look at what you have "
                   "already written in the worktree, then finish the steps of the brief and end "
                   "with the final report in the same format.")
            args = ["--session", str(sessions[-1]), msg]
            mode = "a"
        else:
            status.write_text("setup")
            wt = setup(job, log)
            b = brief(job, wt)
            (d / "brief.md").write_text(b)
            status.write_text("running")
            (d / "started").write_text(time.strftime("%Y-%m-%dT%H:%M:%S%z"))
            (d / "model").write_text(model)
            args = ["--session-dir", str(d / "session"), b]
            mode = "w"
        with open(d / "report.txt", mode) as out, open(d / "pi.err", mode) as err:
            p = subprocess.run(["timeout", "5400", "pi", "-p", "-nc", "-ne", "-ns", "--no-mcp",
                                "--model", model, "--thinking", "max",
                                "--append-system-prompt", str(wt / "CLAUDE.md"), *args],
                               cwd=wt, stdout=out, stderr=err, env=job_env(job["id"]))
        (d / "pi_exit").write_text(str(p.returncode))
        if rate_limited(d):
            # The model refused the run (HTTP 429) before any work: free the
            # job so a runner starts it again, and pause new launches.
            limit_file(model).touch()
            log.write("rate limited: job freed for a later run\n")
            status.unlink()
            return
        status.write_text("checking")
        rc, out = sh(["python3", str(S / "check_worker.py"), str(wt), job["unit"]], S, timeout=3600, env=job_env(job["id"]))
        (d / "check.txt").write_text(out)
        (d / "finished").write_text(time.strftime("%Y-%m-%dT%H:%M:%S%z"))
        status.write_text("done")
    except Exception as e:
        log.write(f"ERROR {e}\n")
        status.write_text("failed")
    finally:
        log.close()


def main():
    slots = int(sys.argv[sys.argv.index("--slots") + 1]) if "--slots" in sys.argv else 8
    model = sys.argv[sys.argv.index("--model") + 1] if "--model" in sys.argv else MODEL
    jobs = [json.loads(l) for l in open(JOBS / "queue.jsonl")]
    # Jobs another swarm process (or revise.py) is working on are skipped
    # too, and count against the slots: the limit is on all live jobs.
    busy = ("setup", "resuming", "running", "checking", "revising")
    todo = [j for j in jobs if not (JOBS / j["id"] / "status").exists()
            or (JOBS / j["id"] / "status").read_text().strip() not in ("done", "failed", "merged", "parked") + busy]
    # Interrupted jobs first: their agents have most of the work done.
    todo.sort(key=lambda j: not ((JOBS / j["id"] / "status").exists()
                                 and (JOBS / j["id"] / "status").read_text().strip() == "interrupted"))
    lock = threading.Lock()
    started = time.time()

    def stopped():
        # Only a STOP file made after this process started counts, so a new
        # swarm can run while an older one drains.
        f = S / "STOP"
        return f.exists() and f.stat().st_mtime > started

    # With --total, --slots limits this model's live jobs (its runs and
    # revisions, by jobs/ID/model) and --total all live jobs; without it,
    # --slots limits all live jobs (the old behaviour).
    total = int(sys.argv[sys.argv.index("--total") + 1]) if "--total" in sys.argv else None

    def live(of_model=None):
        n = 0
        for d in JOBS.iterdir():
            st = d / "status"
            if not (st.exists() and st.read_text() in busy):
                continue
            if of_model is not None:
                m = job_model(d)
                if m != of_model:
                    continue
            n += 1
        return n

    def full():
        if total is None:
            return live() >= slots
        return live(model) >= slots or live() >= total

    def worker():
        while not stopped():
            with lock:
                if not todo:
                    # Jobs appended to the queue since the start (append,
                    # never rewrite: rebase_wt.py looks units up in it).
                    todo.extend(j for j in (json.loads(l) for l in open(JOBS / "queue.jsonl"))
                                if not (JOBS / j["id"] / "status").exists())
                if not todo:
                    return
                if full() or paused(model):
                    job = None
                else:
                    # Claim under a lock shared by every swarm.py process, and
                    # re-read the status: another runner reading the same
                    # queue may have started this job since this one read it.
                    with open(JOBS / ".claim.lock", "w") as cl:
                        fcntl.flock(cl, fcntl.LOCK_EX)
                        job = todo.pop(0)
                        (JOBS / job["id"]).mkdir(exist_ok=True)
                        st = JOBS / job["id"] / "status"
                        now = st.read_text().strip() if st.exists() else ""
                        if now and now != "interrupted":
                            job = None  # taken (or finished) by another runner
                        else:
                            st.write_text("resuming" if now == "interrupted" else "setup")
                    if job is None:
                        continue
            if job is None:
                time.sleep(30)
                continue
            run_job(job, model)

    threads = [threading.Thread(target=worker) for _ in range(slots)]
    for i, t in enumerate(threads):
        t.start()
        time.sleep(2)  # light stagger; setup() is now ~2s with hardlinks + synced mtimes
    for t in threads:
        t.join()
    print("swarm: no jobs left" if not todo else "swarm: stopped")


if __name__ == "__main__":
    main()


def pick_model(d):
    """The model for a revision now: the job's own, or FALLBACK while MODEL
    is paused by its rate limit."""
    m = job_model(d)
    if m == MODEL and paused(MODEL) and not paused(FALLBACK):
        return FALLBACK
    return m
