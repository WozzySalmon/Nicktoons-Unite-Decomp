#!/usr/bin/env python3
"""Build the progress dashboard (one HTML page) from the current build.

Usage: tools/dashboard.py [--no-snapshot] [--out DIR]

Writes DIR/index.html (default $NU_DASHBOARD_DIR/site, NU_DASHBOARD_DIR
defaulting to /root/projects/nu-dashboard). The page is laid out like
f4decomp.com's report: Stats, Trend, Squad (who matched what), Map (what's
left by function size), Tokens, Log, plus the Work list (tools/backlog.py).

Data: build/GNOE78/report.json, the fncmp snapshots (refreshed with
--stale first unless --no-snapshot), the attempts log, the progress history
(tools/progress_history.py; the current commit is recorded when the work
tree is clean), docs/milestones.md, and token counts from Claude Code's
transcripts of this project and the swarm agents' session logs (cached in
$NU_DASHBOARD_DIR/tokens_cache.json).

Who matched what: a function counts for the swarm model whose landed patch
matched it (attempts log); every other matched function counts for Claude,
which also covers the November unit swarm (its commits don't say which
model wrote what).
"""
import argparse
import datetime
import fcntl
import json
import os
import re
import subprocess
import sys
from pathlib import Path
from zoneinfo import ZoneInfo

sys.path.insert(0, str(Path(__file__).resolve().parent))
import attempts as attempts_mod  # noqa: E402
import backlog  # noqa: E402
import progress_history as ph  # noqa: E402
from nulib import ROOT, load_report  # noqa: E402

TEMPLATE = ROOT / "tools/dashboard_template.html"
# Claude Code keeps a project's transcripts under its path with every other character as "-"
CLAUDE_TRANSCRIPTS = Path.home() / ".claude/projects" / re.sub(r"[^A-Za-z0-9]", "-", str(ROOT))
SWARM_DIR = Path(os.environ.get("NU_SWARM_ROOT", "/root/projects/nu-swarm"))
# Token counts of the swarm sessions that are packed away in SWARM_DIR's archive (same form as scan_pi's result)
SWARM_TOKENS = SWARM_DIR / "tokens.json"
PACIFIC = "America/Los_Angeles"
CLAUDE_LABEL = "Claude + Nov. unit swarm"
BANDS = [(0, 64), (65, 128), (129, 256), (257, 512), (513, 1024), (1025, 2048), (2049, 4096), (4097, 10 ** 9)]


def pacific_date(ts):
    """ISO date in Pacific time for a UNIX time (seconds)."""
    return datetime.datetime.fromtimestamp(ts, ZoneInfo(PACIFIC)).date().isoformat()


FAMILY = {"claude": "Claude", "free": "Free models", "paid": "Paid models", "tool": "Tools"}


def family(model):
    """Chart group of a model id (one classification for everything: attempts.model_kind)."""
    return FAMILY[attempts_mod.model_kind(model)]


def contributor(who):
    if not who or attempts_mod.model_kind(who) == "claude":
        return CLAUDE_LABEL
    kind = attempts_mod.model_kind(who)
    name = attempts_mod.model_name(who)
    return {"free": f"{name.removesuffix('-free')} (free)", "paid": f"{name} (paid)", "tool": name}[kind]


# --- tokens ------------------------------------------------------------------------

def scan_claude(path):
    """{(date, model): [input, output, cache_read, cache_write, messages]} of one transcript."""
    msgs = {}
    for line in open(path, errors="replace"):
        if '"usage"' not in line or '"assistant"' not in line:
            continue
        try:
            d = json.loads(line)
        except ValueError:
            continue
        m = d.get("message") or {}
        u = m.get("usage")
        model = m.get("model") or ""
        if not u or not model or model.startswith("<"):
            continue
        ts = d.get("timestamp", "")
        msgs[m.get("id") or d.get("uuid")] = (ts[:19], model, u)
    out = {}
    for ts, model, u in msgs.values():
        try:
            t = datetime.datetime.fromisoformat(ts.replace("Z", "")).replace(tzinfo=datetime.timezone.utc).timestamp()
        except ValueError:
            continue
        k = f"{pacific_date(t)}|{model}"
        v = out.setdefault(k, [0, 0, 0, 0, 0])
        v[0] += u.get("input_tokens", 0) or 0
        v[1] += u.get("output_tokens", 0) or 0
        v[2] += u.get("cache_read_input_tokens", 0) or 0
        v[3] += u.get("cache_creation_input_tokens", 0) or 0
        v[4] += 1
    return out


def scan_pi(path):
    out = {}
    for line in open(path, errors="replace"):
        if '"usage"' not in line:
            continue
        try:
            d = json.loads(line)
        except ValueError:
            continue
        m = d.get("message") or {}
        u = m.get("usage")
        if m.get("role") != "assistant" or not u:
            continue
        if not m.get("timestamp"):
            continue  # no time: can't place it on a day
        t = m["timestamp"] / 1000
        k = f"{pacific_date(t)}|{m.get('model', '?')}"
        v = out.setdefault(k, [0, 0, 0, 0, 0])
        v[0] += u.get("input", 0) or 0
        v[1] += u.get("output", 0) or 0
        v[2] += u.get("cacheRead", 0) or 0
        v[3] += u.get("cacheWrite", 0) or 0
        v[4] += 1
    return out


def tokens(cache_path):
    cache = json.loads(cache_path.read_text()) if cache_path.exists() else {}
    files = [(p, scan_claude) for p in CLAUDE_TRANSCRIPTS.glob("**/*.jsonl")]
    files += [(p, scan_pi) for p in SWARM_DIR.glob("**/session*/**/*.jsonl")]
    seen = set()
    total = json.loads(SWARM_TOKENS.read_text()) if SWARM_TOKENS.exists() else {}
    for p, fn in files:
        key = str(p)
        seen.add(key)
        st = p.stat()
        sig = [st.st_mtime, st.st_size]
        if key not in cache or cache[key]["sig"] != sig:
            cache[key] = {"sig": sig, "data": fn(p)}
        for k, v in cache[key]["data"].items():
            t = total.setdefault(k, [0, 0, 0, 0, 0])
            for i in range(5):
                t[i] += v[i]
    cache = {k: v for k, v in cache.items() if k in seen}
    tmp = cache_path.with_suffix(f".{os.getpid()}.tmp")
    tmp.write_text(json.dumps(cache))
    os.replace(tmp, cache_path)
    rows = []
    for k, v in total.items():
        date, model = k.split("|", 1)
        rows.append({"date": date, "model": model, "family": family(model), "input": v[0], "output": v[1],
                     "cache_read": v[2], "cache_write": v[3], "messages": v[4]})
    return sorted(rows, key=lambda r: (r["date"], r["model"]))


# --- the rest ------------------------------------------------------------------------

def trend(history):
    by_day = {}
    for e in history:
        if "error" in e:
            continue
        by_day[e["date"]] = e  # history is sorted by time: the day's last commit wins
    return [{"date": d, **e["total"], "commit": e["commit"][:9]} for d, e in sorted(by_day.items())]


def milestones(days):
    out = []
    for line in (ROOT / "docs/milestones.md").read_text().splitlines():
        m = re.match(r"- (\d{4}-\d{2}-\d{2}): (.+)", line)
        if m:
            out.append({"date": m.group(1), "text": m.group(2)})
    prev = None
    for d in days:
        pct = 100 * d["matched_code"] / d["code"] if d["code"] else 0
        if prev is not None:
            ppct = 100 * prev["matched_code"] / prev["code"] if prev["code"] else 0
            for step in range(10, 101, 10):
                if ppct < step <= pct:
                    out.append({"date": d["date"], "text": f"{step}% of in-scope code matches."})
            for step in range(100, 2001, 100):
                if prev["complete_units"] < step <= d["complete_units"]:
                    out.append({"date": d["date"], "text": f"{step} files linked from source."})
        prev = d
    return sorted(out, key=lambda e: e["date"], reverse=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--no-snapshot", action="store_true")
    ap.add_argument("--out")
    a = ap.parse_args()
    out_dir = Path(a.out) if a.out else ph.DIR / "site"
    out_dir.mkdir(parents=True, exist_ok=True)
    ph.DIR.mkdir(parents=True, exist_ok=True)
    # one run at a time (the systemd path unit can fire again while a run is going)
    lock = open(ph.DIR / "dashboard.lock", "w")
    fcntl.flock(lock, fcntl.LOCK_EX)
    if not a.no_snapshot:
        subprocess.run(["python3", str(ROOT / "tools/fncmp_snapshot.py"), "--stale"], check=True,
                       stdout=subprocess.DEVNULL)

    stamp = ph.report_stamp()
    report = load_report()  # read once: a build may rewrite it while this runs
    total, cats = ph.measures(report)
    not_recorded = ph.record(report, stamp)  # only a clean build of main's HEAD goes into the history
    days = trend(ph.load())

    whole = report["measures"]
    out_of_scope_code = int(whole["total_code"]) - total["code"]

    rows = attempts_mod.load()
    att = attempts_mod.summary(rows)
    units, funcs = backlog.collect(report, att=att)
    items = backlog.classify(units, funcs)

    # who matched what: matched (objdiff strict) functions by contributor
    # (credit: the first match in the attempts log, matched by original address)
    squad = {}
    for f in funcs:
        if f["pct"] >= 100.0:
            c = contributor(f["matched_by"])
            s = squad.setdefault(c, {"name": c, "functions": 0, "bytes": 0})
            s["functions"] += 1
            s["bytes"] += f["size"]
    squad = sorted(squad.values(), key=lambda s: -s["bytes"])

    # new matched bytes per day: swarm landings by date, the rest is Claude's
    # (each function once, on the day of its first match, if it counts in objdiff now)
    swarm_day = {}
    for f in funcs:
        if f["pct"] >= 100.0 and f["matched_by"] and family(f["matched_by"]) != "Claude":
            fam = family(f["matched_by"])
            swarm_day.setdefault(f["matched_date"], {}).setdefault(fam, 0)
            swarm_day[f["matched_date"]][fam] += f["size"]
    per_day = []
    for i, d in enumerate(days):
        net = d["matched_code"] - (days[i - 1]["matched_code"] if i else 0)
        sw = swarm_day.get(d["date"], {})
        per_day.append({"date": d["date"], "net": net, "Free models": sw.get("Free models", 0),
                        "Paid models": sw.get("Paid models", 0),
                        # tool matches (the permuter) are Claude's runs: they stay in Claude's share
                        "Claude": max(0, net - sw.get("Free models", 0) - sw.get("Paid models", 0))})

    # what's left, by function size
    bmap = []
    for lo, hi in BANDS:
        row = {"band": f"{lo}-{hi} B" if hi < 10 ** 9 else f"over {lo - 1} B",
               "lo": lo, "hi": hi, "functions": 0, "bytes": 0,
               "counted_later": 0, "never": 0, "tried": 0, "parked": 0,
               "counted_later_f": 0, "never_f": 0, "tried_f": 0, "parked_f": 0}
        for f in funcs:
            if f["pct"] >= 100.0 or not (lo <= f["size"] <= hi):
                continue
            row["functions"] += 1
            row["bytes"] += f["size"]
            if f["fncmp"] in ("VERIFIED", "UNVERIFIED"):
                k = "counted_later"
            elif f["parked"]:
                k = "parked"
            elif f["tried"]:
                k = "tried"
            else:
                k = "never"
            row[k] += f["size"]
            row[k + "_f"] += 1
        bmap.append(row)

    tok = tokens(ph.DIR / "tokens_cache.json")
    head = subprocess.run(["git", "log", "-1", "--format=%h %s"], cwd=ROOT, capture_output=True, text=True).stdout.strip()
    data = {
        "generated": datetime.datetime.now().astimezone().strftime("%Y-%m-%d %H:%M %Z"),
        "head": head, "clean": not not_recorded, "not_recorded": not_recorded or "",
        "total": total, "categories": cats, "out_of_scope_code": out_of_scope_code,
        "whole": {k: whole[k] for k in ("total_code", "matched_code", "complete_code")},
        "days": days, "per_day": per_day, "squad": squad, "map": bmap, "tokens": tok,
        "log": milestones(days),
        "items": [{k: it.get(k) for k in ("group", "score", "unit", "name", "size", "ndiff", "next", "tried", "note", "why")}
                  for it in items],
        "attempts": {"rows": len(rows), "functions": len(att)},
    }
    html = TEMPLATE.read_text().replace("/*DATA*/null", json.dumps(data, default=str).replace("</", "<\\/"))
    tmp = out_dir / "index.html.tmp"
    tmp.write_text(html)
    os.replace(tmp, out_dir / "index.html")
    print(f"dashboard: {out_dir / 'index.html'} ({len(html) // 1024} KB)")


if __name__ == "__main__":
    main()
