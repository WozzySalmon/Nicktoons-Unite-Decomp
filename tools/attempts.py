#!/usr/bin/env python3
"""The attempts log: who tried which function, and how it went.

config/GNOE78/attempts.tsv, one line per try, appended:
  function  unit  address  who  date  result  note
- function: the compiled (mangled) name at the time, as in the fncmp snapshots
- address: the function's original address (hex). Rows are matched to
  functions by address, so a later rename or unit split keeps its history.
- who: claude, owner, permuter, or a swarm model id (muse-ember-1.1-free,
  deepseek-v4.1-flash, ...)
- result: matched | closer | nochange | rejected | parked
  (parked: given up for now; the note says why and what was tried.
  A later `closer` row from claude/owner, or any `matched`, unparks it.)

tools/backlog.py reads it to split the remaining work into never tried /
tried and still open / parked, and the swarm's job picker uses it as a
ladder: a function goes to free models first, to a paid model once free
models failed on it, and to Claude once those failed. Parked functions go
to nobody.

Usage:
  tools/attempts.py add FUNCTION WHO RESULT [NOTE...] [--unit UNIT]
      (--unit is needed for names many units share, like
      __static_initialization_and_destruction_0)
  tools/attempts.py show FUNCTION|UNIT|ADDRESS
  tools/attempts.py import-swarm        log the swarm's finished jobs
"""
import csv
import datetime
import hashlib
import json
import os
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import CONFIG, ROOT, SNAPDIR, function_address, read_snapshot  # noqa: E402

PATH = CONFIG / "attempts.tsv"
FIELDS = ["function", "unit", "address", "who", "date", "result", "note"]
RESULTS = ("matched", "closer", "nochange", "rejected", "parked")
HUMAN = ("claude", "owner")

# Ladder tiers: the swarm picks functions whose highest failed tier is below its own.
FREE, PAID, CLAUDE = 1, 2, 3


def model_name(who):
    """'opencode-go/deepseek-v4.1-flash' -> 'deepseek-v4.1-flash'."""
    return who.split("/")[-1]


def model_kind(who):
    """'claude' | 'free' | 'paid' | 'tool'. Free models carry a -free suffix
    (OpenCode's naming); any other model id is paid."""
    w = model_name(who).lower()
    if w in HUMAN or w.startswith("claude"):
        return "claude"
    if w == "permuter":
        return "tool"
    return "free" if w.endswith("-free") else "paid"


def tier(who):
    return {"claude": CLAUDE, "paid": PAID, "free": FREE, "tool": 0}[model_kind(who)]


_hist = {}


def _history_start(path, head):
    """Reuse a previous miss only along a linear extension of its history."""
    try:
        old = path.read_text().strip()
    except (OSError, UnicodeError):
        return None
    if not re.fullmatch(r"[0-9a-f]{40}|[0-9a-f]{64}", old):
        return None
    if old == head:
        return old
    if subprocess.run(["git", "merge-base", "--is-ancestor", old, head], cwd=ROOT,
                      capture_output=True).returncode:
        return None
    # A merge can change which parent git log follows for symbols.txt.
    merges = subprocess.run(["git", "rev-list", "--merges", "-1", f"{old}..{head}"],
                            cwd=ROOT, capture_output=True)
    return old if not merges.returncode and not merges.stdout else None


def history_address(function):
    """Address a name had in symbols.txt at any point in git history (for names
    renamed since), or None. Cache misses across runs so unit-level notes
    without an address don't each rescan the entire history on every build."""
    head = subprocess.run(["git", "rev-parse", "--is-shallow-repository", "--verify", "HEAD"], cwd=ROOT,
                          capture_output=True, text=True)
    if head.returncode:
        return None
    # Fetching more history in a shallow clone can change the result at the same HEAD.
    shallow, tip = head.stdout.split()
    cacheable = shallow == "false"
    if cacheable and (tip, function) in _hist:
        return _hist[tip, function]
    path = ROOT / "build/GNOE78/attempts-misses" / hashlib.sha256(function.encode()).hexdigest()
    old = _history_start(path, tip) if cacheable else None
    if old == tip:
        return None
    rev = f"{old}..{tip}" if old else tip
    log = subprocess.run(["git", "log", "-p", "-S", f"{function} = ", "--format=", rev, "--",
                          "config/GNOE78/symbols.txt"], cwd=ROOT, capture_output=True, text=True)
    if log.returncode:
        return None
    m = re.search(r"^[-+]" + re.escape(function) + r" = \.\w+:0x([0-9A-Fa-f]+);", log.stdout, re.M)
    address = int(m.group(1), 16) if m else None
    if not cacheable:
        return address
    _hist[tip, function] = address
    if not m:
        try:
            path.parent.mkdir(parents=True, exist_ok=True)
            tmp = path.with_suffix(f".{os.getpid()}.tmp")
            tmp.write_text(tip)
            os.replace(tmp, path)
        except OSError:
            pass  # The cache is optional, including in read-only worktrees.
    return address


def key(unit, function, address=None):
    """The key rows are matched on: the original address, or unit:name when it is unknown."""
    if address is None:
        address = function_address(unit, function)
    if address is None and not re.match(r"^(__static_initialization|__tcf_|_GLOBAL_\.)", function):
        address = history_address(function)
    return f"{address:08X}" if address is not None else f"{unit}:{function}"


def row_key(r):
    if r.get("address"):
        return r["address"].upper()
    return key(r["unit"], r["function"])


def load():
    if not PATH.exists():
        return []
    with open(PATH, newline="") as f:
        return list(csv.DictReader((l for l in f if not l.startswith("#")), delimiter="\t"))


def write_all(rows):
    """Rewrite the whole log (used only to migrate its format)."""
    tmp = PATH.with_suffix(".tmp")
    with open(tmp, "w", newline="") as f:
        f.write("# The attempts log: see tools/attempts.py. Append only.\n")
        w = csv.DictWriter(f, FIELDS, delimiter="\t", lineterminator="\n", extrasaction="ignore")
        w.writeheader()
        for r in rows:
            w.writerow({k: clean(r.get(k, "")) for k in FIELDS})
    os.replace(tmp, PATH)


def clean(v):
    return str(v).replace("\t", " ").replace("\n", " ")


def append(rows):
    if not PATH.exists():
        write_all([])
    with open(PATH, "a", newline="") as f:
        w = csv.DictWriter(f, FIELDS, delimiter="\t", lineterminator="\n", extrasaction="ignore")
        for r in rows:
            r = dict(r)
            if not r.get("address"):
                k = key(r.get("unit", ""), r["function"])
                r["address"] = k if re.fullmatch(r"[0-9A-F]{8}", k) else ""
            w.writerow({k: clean(r.get(k, "")) for k in FIELDS})


def summary(rows=None):
    """{key: {"tried": set of who, "best": best result, "failed_tier": int,
    "parked": note or None, "matched_by": who of the first match, "matched_date",
    "last": row, "failures": consecutive nochange/rejected rows}} for every function in the log."""
    order = {"matched": 4, "closer": 3, "parked": 2, "nochange": 1, "rejected": 0}
    out = {}
    for r in rows if rows is not None else load():
        s = out.setdefault(row_key(r), {"tried": set(), "best": None, "failed_tier": 0, "parked": None,
                                         "matched_by": None, "matched_date": None, "last": r, "unit": r["unit"]})
        s["tried"].add(model_name(r["who"]))
        s["failures"] = s.get("failures", 0) + 1 if r["result"] in ("nochange", "rejected") else 0
        s["last"] = r
        if s["best"] is None or order.get(r["result"], 0) > order.get(s["best"], 0):
            s["best"] = r["result"]
        if r["result"] == "parked":
            s["parked"] = r["note"] or "parked"
        elif r["result"] == "matched" or (r["result"] == "closer" and model_kind(r["who"]) == "claude"):
            s["parked"] = None  # matched, or someone picked it up again
        if r["result"] == "matched" and s["matched_by"] is None:
            s["matched_by"], s["matched_date"] = model_name(r["who"]), r["date"]
        if r["result"] in ("nochange", "rejected", "closer", "parked"):
            s["failed_tier"] = max(s["failed_tier"], tier(r["who"]))
    return out


def unit_of(function):
    """The unit whose snapshot lists `function`, when exactly one does."""
    found = [p.stem.replace("_", "/", 1) for p in SNAPDIR.glob("*.txt")
             if function in p.read_text() and function in read_snapshot(p.stem.replace("_", "/", 1))]
    return found[0] if len(found) == 1 else ""


def cmd_add(args):
    unit = ""
    if "--unit" in args:
        i = args.index("--unit")
        if i + 1 >= len(args):
            sys.exit("--unit needs a unit name")
        unit = args[i + 1]
        del args[i:i + 2]
    if len(args) < 3 or args[2] not in RESULTS:
        sys.exit(__doc__)
    fn, who, result = args[:3]
    unit = unit or unit_of(fn)
    if not unit:
        sys.exit(f"{fn}: no unique unit found; pass --unit UNIT")
    append([{"function": fn, "unit": unit, "who": who, "date": datetime.date.today().isoformat(),
             "result": result, "note": " ".join(args[3:])}])


def cmd_show(args):
    k = args[0]
    for r in load():
        if k in (r["function"], r["unit"], r.get("address", "")):
            print("\t".join(r.get(f, "") for f in FIELDS))


def patch_symbols(patch_text):
    """{name: address} of every symbols.txt line a patch removes or adds (old and new names)."""
    out = {}
    for m in re.finditer(r"^[-+](\S+) = \.\w+:0x([0-9A-Fa-f]+);.*type:function", patch_text, re.M):
        out[m.group(1)] = int(m.group(2), 16)
    return out


def swarm_rows(data, have):
    """Rows for every finished swarm job in `data` not logged yet."""
    jobs = {}
    for q in sorted(data.glob("queue*.jsonl")):
        for line in open(q):
            j = json.loads(line)
            jobs[j["id"]] = j
    rows = []
    for jid, job in sorted(jobs.items()):
        d = data / "jobs" / jid
        st = d / "status"
        if job.get("calibration") or not st.exists():
            continue  # model tests (calibrate.py) are not real attempts
        status_text = st.read_text().strip()
        status = status_text.split()
        if not status or status[0] not in ("accepted", "nochange", "rejected"):
            continue
        acct = d / "account"
        who = model_name(acct.read_text().split()[0]) if acct.exists() else "muse-ember-1.1-free"
        date = datetime.date.fromtimestamp(st.stat().st_mtime).isoformat()
        unit = job["unit"]
        out = data / "out" / f"{jid}.json"
        patch = data / "out" / f"{jid}.patch"
        renamed = patch_symbols(patch.read_text(errors="replace")) if patch.exists() else {}
        gained = json.loads(out.read_text())["gained"] if out.exists() and status[0] == "accepted" else []
        land = (d / "land.txt").read_text().strip() if (d / "land.txt").exists() else ""

        def addr(name):
            a = function_address(unit, name)
            return a if a is not None else renamed.get(name)

        gained_addr = {}
        for g in gained:
            gained_addr[key(unit, g, addr(g))] = g
        new = []
        for k, g in gained_addr.items():
            if land.startswith("landed"):
                result, note = "matched", land
            elif land:
                result, note = "rejected", land
            else:
                result, note = "closer", "accepted, not landed yet"
            new.append((g, k, result, note))
        for f in job["functions"]:
            k = key(unit, f["name"], addr(f["name"]))
            if k in gained_addr:
                continue
            if status[0] == "rejected":
                result, note = "rejected", status_text.split(";")[-1].strip()
            else:
                result, note = "nochange", ""
            new.append((f["name"], k, result, note))
        for name, k, result, note in new:
            if (k, f"job:{jid}", result) in have:
                continue
            have.add((k, f"job:{jid}", result))
            rows.append({"function": name, "unit": unit, "address": k if re.fullmatch(r"[0-9A-F]{8}", k) else "",
                         "who": who, "date": date, "result": result, "note": f"job:{jid} {note}".strip()})
    return rows


def cmd_import_swarm():
    data = Path(os.environ.get("NU_SWARM_DATA", "/root/projects/nu-swarm/fn"))
    have = {(row_key(r), r["note"].split(" ")[0], r["result"]) for r in load()}
    rows = swarm_rows(data, have)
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
