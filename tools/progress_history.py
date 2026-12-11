#!/usr/bin/env python3
"""Progress over time, for the dashboard's trend charts.

Usage:
  tools/progress_history.py record            add the current build (HEAD)
  tools/progress_history.py backfill [-j N]   build each day's last commit
                                              that has no entry yet

History: $NU_DASHBOARD_DIR/history.jsonl (default /root/projects/nu-dashboard),
one JSON line per commit: date (Pacific), commit, and the in-scope measures
(game + toshi, without OPCODE/Ice) from build/GNOE78/report.json. Not in git:
backfill can rebuild it from git history at any time.

backfill checks each commit out in its own worktree ($NU_DASHBOARD_DIR/wt),
copies main's build tools and links orig/, builds with ninja (one commit at a
time, nice 19) and records it. A commit whose build fails is recorded with
"error" so it isn't tried again.
"""
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import ROOT  # noqa: E402

DIR = Path(os.environ.get("NU_DASHBOARD_DIR", "/root/projects/nu-dashboard"))
HIST = DIR / "history.jsonl"
OUT_OF_SCOPE = {"game/Unk7F2465C0", "game/Unk7F25E5D8"}
TZ = "America/Los_Angeles"


def measures(report_path):
    r = json.load(open(report_path))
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
    date = subprocess.run(["date", "-d", f"@{t}", "+%Y-%m-%d"], capture_output=True, text=True,
                          env=dict(os.environ, TZ=TZ)).stdout.strip()
    return h, int(t), date, subject


def add(entries, rev, report_path, error=None, cwd=ROOT):
    h, t, date, subject = commit_info(rev, cwd)
    entries[:] = [e for e in entries if e["commit"] != h]
    e = {"commit": h, "time": t, "date": date, "subject": subject[:100]}
    if error:
        e["error"] = error
    else:
        e["total"], e["categories"] = measures(report_path)
    entries.append(e)


def cmd_record():
    entries = load()
    add(entries, "HEAD", ROOT / "build/GNOE78/report.json")
    save(entries)


def setup_worktree(wt):
    if wt.exists():
        return
    subprocess.run(["git", "worktree", "add", "-q", "--detach", str(wt), "HEAD"], cwd=ROOT, check=True)
    for f in ("main_vm.dol", "disc", "files", "sys"):
        if (ROOT / "orig/GNOE78" / f).exists():
            os.symlink(ROOT / "orig/GNOE78" / f, wt / "orig/GNOE78" / f)
    (wt / "build").mkdir(exist_ok=True)
    for d in ("binutils", "tools", "compilers"):
        subprocess.run(["cp", "-a", str(ROOT / "build" / d), str(wt / "build" / d)], check=True)


def cmd_backfill():
    entries = load()
    done = {e["commit"] for e in entries}
    log = subprocess.run(["git", "log", "--first-parent", "--format=%H %ct", "main"], cwd=ROOT,
                         capture_output=True, text=True).stdout.split("\n")
    last_of_day = {}
    for line in log:
        if not line:
            continue
        h, t = line.split()
        day = subprocess.run(["date", "-d", f"@{t}", "+%Y-%m-%d"], capture_output=True, text=True,
                             env=dict(os.environ, TZ=TZ)).stdout.strip()
        last_of_day.setdefault(day, h)  # git log is newest first
    todo = [(d, h) for d, h in sorted(last_of_day.items()) if h not in done]
    print(f"backfill: {len(todo)} days to build", flush=True)
    wt = DIR / "wt"
    DIR.mkdir(parents=True, exist_ok=True)
    setup_worktree(wt)
    tmpd = DIR / "tmp"
    tmpd.mkdir(exist_ok=True)
    env = dict(os.environ, TMP=str(tmpd), TEMP=str(tmpd), TMPDIR=str(tmpd))
    for day, h in todo:
        subprocess.run(["git", "checkout", "-q", "-f", h], cwd=wt, check=True)
        subprocess.run(["git", "clean", "-fdq", "--", "src", "include", "config", "tools"], cwd=wt)
        shutil.rmtree(wt / "build/GNOE78", ignore_errors=True)
        for f in ("build.ninja", ".ninja_log", ".ninja_deps"):
            (wt / f).unlink(missing_ok=True)
        r = subprocess.run("nice -n 19 python3 configure.py >/dev/null 2>&1 && nice -n 19 ninja >build/backfill.log 2>&1",
                           shell=True, cwd=wt, env=env)
        rep = wt / "build/GNOE78/report.json"
        if rep.exists():
            add(entries, h, rep, cwd=wt)
            print(f"{day} {h[:9]}: {entries[-1]['total']['matched_code']} matched bytes", flush=True)
        else:
            add(entries, h, None, error=f"build failed (exit {r.returncode})", cwd=wt)
            print(f"{day} {h[:9]}: build failed", flush=True)
        save(entries)


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ("record", "backfill"):
        sys.exit(__doc__)
    {"record": cmd_record, "backfill": cmd_backfill}[sys.argv[1]]()


if __name__ == "__main__":
    main()
