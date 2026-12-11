#!/usr/bin/env python3
"""Progress over time, for the dashboard's trend charts.

Usage:
  tools/progress_history.py record            add the current build (HEAD), if
                                              it is a clean build of main
  tools/progress_history.py backfill [-j N]   build each day's last commit
                                              that has no entry yet (N ninja jobs)

History: $NU_DASHBOARD_DIR/history.jsonl (default /root/projects/nu-dashboard),
one JSON line per commit: date (Pacific), commit, and the in-scope measures
(game + toshi, without OPCODE/Ice) from build/GNOE78/report.json. Not in git:
backfill can rebuild it from git history at any time.

backfill checks each commit out in its own worktree ($NU_DASHBOARD_DIR/wt),
copies main's build tools and links orig/, builds with ninja (one commit at a
time, nice 19) and records it. A commit whose build fails is recorded with
"error" so it isn't tried again.
"""
import contextlib
import datetime
import fcntl
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path
from zoneinfo import ZoneInfo

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import ROOT  # noqa: E402

DIR = Path(os.environ.get("NU_DASHBOARD_DIR", "/root/projects/nu-dashboard"))
HIST = DIR / "history.jsonl"
OUT_OF_SCOPE = {"game/Unk7F2465C0", "game/Unk7F25E5D8"}
TZ = "America/Los_Angeles"


def measures(report):
    """In-scope totals and per-category totals of an objdiff report (a path or the loaded dict)."""
    r = report if isinstance(report, dict) else json.load(open(report))
    tot = {"code": 0, "matched_code": 0, "complete_code": 0, "functions": 0, "matched_functions": 0,
           "units": 0, "complete_units": 0, "data": 0, "matched_data": 0}
    cats = {}
    for u in r["units"]:
        unit = u["name"].split("/", 1)[1]
        top = unit.split("/")[0]
        if top not in ("game", "toshi") or unit in OUT_OF_SCOPE:
            continue
        m = u.get("measures", {})
        complete = bool(u.get("metadata", {}).get("complete"))
        code = int(m.get("total_code", 0) or 0)
        vals = {"code": code, "matched_code": int(m.get("matched_code", 0) or 0),
                "complete_code": code if complete else 0,
                "functions": int(m.get("total_functions", 0) or 0),
                "matched_functions": int(m.get("matched_functions", 0) or 0),
                "units": 1, "complete_units": int(complete),
                "data": int(m.get("total_data", 0) or 0), "matched_data": int(m.get("matched_data", 0) or 0)}
        c = cats.setdefault(top, dict.fromkeys(tot, 0))
        for k, v in vals.items():
            tot[k] += v
            c[k] += v
    return tot, cats


@contextlib.contextmanager
def locked():
    """Hold the history lock (record, backfill and the dashboard all read-modify-write it)."""
    DIR.mkdir(parents=True, exist_ok=True)
    with open(DIR / "history.lock", "w") as f:
        fcntl.flock(f, fcntl.LOCK_EX)
        yield


def clean_build_of_head(cwd=ROOT):
    """None if build/GNOE78/report.json is a build of HEAD on main with no local
    changes, else the reason it isn't. The report must also be newer than every
    tracked file under src/, include/, config/ and configure.py: a tool that
    builds a temporary change and then puts the files back (trylink.py,
    linkdiag.py) leaves a clean tree with the temporary build's report."""
    def git(*a):
        return subprocess.run(["git", *a], cwd=cwd, capture_output=True, text=True).stdout
    if git("rev-parse", "--abbrev-ref", "HEAD").strip() != "main":
        return "not on main"
    if git("status", "--porcelain", "-uall", "--", "src", "include", "config", "configure.py").strip():
        return "local changes"
    rep = Path(cwd) / "build/GNOE78/report.json"
    if not rep.exists():
        return "no report"
    t = rep.stat().st_mtime
    for f in git("ls-files", "src", "include", "config", "configure.py").split("\n"):
        if f and (Path(cwd) / f).exists() and (Path(cwd) / f).stat().st_mtime > t:
            return f"{f} is newer than the build"
    return None


def load():
    if not HIST.exists():
        return []
    return [json.loads(l) for l in open(HIST) if l.strip()]


def save(entries):
    DIR.mkdir(parents=True, exist_ok=True)
    entries.sort(key=lambda e: (e["time"], e["commit"]))
    tmp = HIST.with_suffix(".tmp")
    tmp.write_text("".join(json.dumps(e) + "\n" for e in entries))
    os.replace(tmp, HIST)


def commit_info(rev, cwd=ROOT):
    out = subprocess.run(["git", "show", "-s", "--format=%H %ct %s", rev], cwd=cwd, capture_output=True,
                         text=True, env=dict(os.environ, TZ=TZ)).stdout.strip()
    h, t, subject = out.split(" ", 2)
    return h, int(t), day_of(int(t)), subject


def day_of(t):
    return datetime.datetime.fromtimestamp(t, ZoneInfo(TZ)).date().isoformat()


def add(entries, rev, report_path, error=None, cwd=ROOT):
    h, t, date, subject = commit_info(rev, cwd)
    entries[:] = [e for e in entries if e["commit"] != h]
    e = {"commit": h, "time": t, "date": date, "subject": subject[:100]}
    if error:
        e["error"] = error
    else:
        e["total"], e["categories"] = measures(report_path)
    entries.append(e)


def report_stamp(path=ROOT / "build/GNOE78/report.json"):
    """(mtime_ns, size) of a report file, or None if it is missing."""
    try:
        st = Path(path).stat()
    except FileNotFoundError:
        return None
    return (st.st_mtime_ns, st.st_size)


def record(report=None, stamp=None):
    """Add HEAD's build to the history if it is a clean build of main. Returns
    the reason if not. `report` is report.json already loaded, and `stamp` its
    report_stamp() from before it was loaded: a build that rewrites the file
    after that makes the clean-tree check below about a different build."""
    if report is None:
        stamp = report_stamp()
        report = json.load(open(ROOT / "build/GNOE78/report.json"))
    why = clean_build_of_head()
    if why:
        return why
    if stamp is None or report_stamp() != stamp:
        return "report.json changed while it was being read"
    with locked():
        entries = load()
        add(entries, "HEAD", report)
        save(entries)
    return None


def cmd_record():
    why = record()
    print("recorded" if not why else f"not recorded: {why}")


def setup_worktree(wt):
    """Make (or repair, after a crash part way through) the backfill worktree:
    a detached checkout with links to the game files and fresh copies of the
    built tools (dtk may have been rebuilt in main since the last run)."""
    if not (wt / ".git").exists():
        shutil.rmtree(wt, ignore_errors=True)
        subprocess.run(["git", "worktree", "prune"], cwd=ROOT, check=True)
        subprocess.run(["git", "worktree", "add", "-q", "--detach", str(wt), "HEAD"], cwd=ROOT, check=True)
    (wt / "orig/GNOE78").mkdir(parents=True, exist_ok=True)
    for f in ("main_vm.dol", "disc", "files", "sys"):
        src, dst = ROOT / "orig/GNOE78" / f, wt / "orig/GNOE78" / f
        if src.exists() and not dst.exists():
            dst.unlink(missing_ok=True)  # a broken link
            os.symlink(src, dst)
    (wt / "build").mkdir(exist_ok=True)
    for d in ("binutils", "tools", "compilers"):
        shutil.rmtree(wt / "build" / d, ignore_errors=True)
        subprocess.run(["cp", "-a", str(ROOT / "build" / d), str(wt / "build" / d)], check=True)


def cmd_backfill(jobs=None):
    done = {e["commit"] for e in load()}
    log = subprocess.run(["git", "log", "--first-parent", "--format=%H %ct", "main"], cwd=ROOT,
                         capture_output=True, text=True).stdout.split("\n")
    last_of_day = {}
    for line in log:
        if line:
            h, t = line.split()
            last_of_day.setdefault(day_of(int(t)), h)  # git log is newest first
    todo = [(d, h) for d, h in sorted(last_of_day.items()) if h not in done]
    print(f"backfill: {len(todo)} days to build", flush=True)
    wt = DIR / "wt"
    DIR.mkdir(parents=True, exist_ok=True)
    setup_worktree(wt)
    tmpd = DIR / "tmp"
    tmpd.mkdir(exist_ok=True)
    env = dict(os.environ, TMP=str(tmpd), TEMP=str(tmpd), TMPDIR=str(tmpd))
    jflag = f" -j {jobs}" if jobs else ""
    for day, h in todo:
        subprocess.run(["git", "checkout", "-q", "-f", h], cwd=wt, check=True)
        subprocess.run(["git", "clean", "-fdq", "--", "src", "include", "config", "tools"], cwd=wt)
        shutil.rmtree(wt / "build/GNOE78", ignore_errors=True)
        for f in ("build.ninja", ".ninja_log", ".ninja_deps"):
            (wt / f).unlink(missing_ok=True)
        r = subprocess.run(f"nice -n 19 python3 configure.py >/dev/null 2>&1 && nice -n 19 ninja{jflag} >build/backfill.log 2>&1",
                           shell=True, cwd=wt, env=env)
        rep = wt / "build/GNOE78/report.json"
        with locked():
            entries = load()
            if r.returncode == 0 and rep.exists():
                add(entries, h, rep, cwd=wt)
                print(f"{day} {h[:9]}: {entries[-1]['total']['matched_code']} matched bytes", flush=True)
            else:
                add(entries, h, None, error=f"build failed (exit {r.returncode})", cwd=wt)
                print(f"{day} {h[:9]}: build failed (see {wt}/build/backfill.log)", flush=True)
            save(entries)


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ("record", "backfill"):
        sys.exit(__doc__)
    if sys.argv[1] == "record":
        cmd_record()
    else:
        jobs = None
        if "-j" in sys.argv:
            k = sys.argv.index("-j") + 1
            if k >= len(sys.argv) or not sys.argv[k].isdigit():
                sys.exit("backfill -j needs a number of build jobs")
            jobs = int(sys.argv[k])
        cmd_backfill(jobs)


if __name__ == "__main__":
    main()
