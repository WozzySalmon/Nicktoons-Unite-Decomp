#!/usr/bin/env python3
"""The attempts log: who tried which function, and how it went.

config/GNOE78/attempts.tsv, one line per try, appended (never rewritten):
  function  unit  who  date  result  note
- function: the compiled (mangled) name, as in the fncmp snapshots
- who: claude, a swarm model id (muse-ember-1.1-free, deepseek-v4.1-flash,
  ...), permuter, or owner
- result: matched | closer | nochange | rejected | parked
  (parked: given up for now; the note says why and what was tried)

tools/backlog.py reads it to split the remaining work into never tried /
tried and still open / parked, and the swarm's job picker uses it as a
ladder: a function goes to free models first, to a paid model once free
models failed on it, and to Claude once those failed. Parked functions go
to nobody until someone has a new idea (`attempts.py add ... closer`).

Usage:
  tools/attempts.py add FUNCTION WHO RESULT [NOTE] [--unit UNIT]
  tools/attempts.py show FUNCTION|UNIT
  tools/attempts.py import-swarm        backfill from the swarm's job folders
"""
import csv
import datetime
import json
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import CONFIG, ROOT, read_snapshot  # noqa: E402

PATH = CONFIG / "attempts.tsv"
FIELDS = ["function", "unit", "who", "date", "result", "note"]
RESULTS = ("matched", "closer", "nochange", "rejected", "parked")

# Ladder tiers: the swarm picks functions whose highest failed tier is below its own.
FREE, PAID, CLAUDE = 1, 2, 3
PAID_MODELS = {"deepseek-v4.1-flash"}


def tier(who):
    if who in ("claude", "owner"):
        return CLAUDE
    if who == "permuter":
        return 0
    return PAID if who in PAID_MODELS else FREE


def load():
    if not PATH.exists():
        return []
    with open(PATH, newline="") as f:
        rows = list(csv.DictReader((l for l in f if not l.startswith("#")), delimiter="\t"))
    return rows


def append(rows):
    new = not PATH.exists()
    with open(PATH, "a", newline="") as f:
        if new:
            f.write("# The attempts log: see tools/attempts.py. Append only.\n")
            f.write("\t".join(FIELDS) + "\n")
        w = csv.DictWriter(f, FIELDS, delimiter="\t", lineterminator="\n")
        for r in rows:
            w.writerow({k: str(r.get(k, "")).replace("\t", " ").replace("\n", " ") for k in FIELDS})


LOCAL_NAME = re.compile(r"^(__static_initialization_and_destruction_\d+|__tcf_\d+|_GLOBAL_\.)")


def key(unit, function):
    """The summary's key: the function's name, or (unit, name) for the per-unit
    compiler-generated names every unit has (static initializers, _GLOBAL_.I/.D)."""
    return (unit, function) if LOCAL_NAME.match(function) else function


def summary(rows=None):
    """{key(unit, function): {"tried": set of who, "best": best result, "failed_tier": int,
    "parked": note or None, "last": row}} for every function in the log."""
    order = {"matched": 4, "closer": 3, "parked": 2, "nochange": 1, "rejected": 0}
    out = {}
    for r in rows if rows is not None else load():
        s = out.setdefault(key(r["unit"], r["function"]), {"tried": set(), "best": None, "failed_tier": 0,
                                           "parked": None, "last": r, "unit": r["unit"]})
        s["tried"].add(r["who"])
        s["last"] = r
        if s["best"] is None or order.get(r["result"], 0) > order.get(s["best"], 0):
            s["best"] = r["result"]
        if r["result"] == "parked":
            s["parked"] = r["note"] or "parked"
        elif r["result"] == "closer" and r["who"] in ("claude", "owner"):
            s["parked"] = None  # someone picked it up again
        if r["result"] in ("nochange", "rejected", "closer", "parked"):
            s["failed_tier"] = max(s["failed_tier"], tier(r["who"]))
    return out


def unit_of(function):
    for p in (ROOT / "build/GNOE78/fncmp").glob("*.txt"):
        if function in p.read_text():
            unit = p.stem.replace("_", "/", 1)
            if function in read_snapshot(unit):
                return unit
    return ""


def cmd_add(args):
    unit = ""
    if "--unit" in args:
        i = args.index("--unit")
        unit = args[i + 1]
        del args[i:i + 2]
    if len(args) < 3 or args[2] not in RESULTS:
        sys.exit(__doc__)
    fn, who, result = args[:3]
    note = " ".join(args[3:])
    append([{"function": fn, "unit": unit or unit_of(fn), "who": who,
             "date": datetime.date.today().isoformat(), "result": result, "note": note}])


def cmd_show(args):
    key = args[0]
    for r in load():
        if r["function"] == key or r["unit"] == key:
            print("\t".join(r[k] for k in FIELDS))


def cmd_import_swarm():
    data = Path(os.environ.get("NU_SWARM_DATA", "/root/projects/nu-swarm/fn"))
    jobs = {}
    for q in sorted(data.glob("queue*.jsonl")):
        for line in open(q):
            j = json.loads(line)
            jobs[j["id"]] = j
    have = {(r["function"], r["note"].split(" ")[0], r["result"]) for r in load()}
    rows = []
    for jid, job in sorted(jobs.items()):
        d = data / "jobs" / jid
        st = d / "status"
        if not st.exists():
            continue
        status = st.read_text().split()
        if not status or status[0] not in ("accepted", "nochange", "rejected"):
            continue
        acct = d / "account"
        who = acct.read_text().split()[0].split("/")[-1] if acct.exists() else "muse-ember-1.1-free"
        date = datetime.date.fromtimestamp(st.stat().st_mtime).isoformat()
        out = data / "out" / f"{jid}.json"
        gained = set(json.loads(out.read_text())["gained"]) if out.exists() and status[0] == "accepted" else set()
        land = (d / "land.txt").read_text().strip() if (d / "land.txt").exists() else ""
        gate = st.read_text().strip()
        if job.get("calibration"):
            continue  # model tests (tools/swarm/calibrate.py) are not real attempts
        for f in job["functions"]:
            name = f["name"]
            if name in gained and land.startswith("landed"):
                result, note = "matched", land
            elif name in gained:
                result, note = ("rejected", land) if land else ("closer", "accepted, not landed")
            elif status[0] == "rejected":
                result, note = "rejected", gate.split(";")[-1].strip()
            else:
                result, note = "nochange", ""
            if (name, f"job:{jid}", result) in have:
                continue
            rows.append({"function": name, "unit": job["unit"], "who": who, "date": date,
                         "result": result, "note": f"job:{jid} {note}".strip()})
    append(rows)
    print(f"attempts: {len(rows)} rows imported from {data}")


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    cmd, args = sys.argv[1], sys.argv[2:]
    if cmd == "add":
        cmd_add(args)
    elif cmd == "show" and args:
        cmd_show(args)
    elif cmd == "import-swarm":
        cmd_import_swarm()
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
