#!/usr/bin/env python3
"""Test a model on functions we already matched, before it gets real work.

Usage:
  tools/swarm/calibrate.py make MODEL [N] [--seed S]   write a test queue
  tools/swarm/calibrate.py report MODEL                score the finished tests

`make` picks N (default 15) functions that already match (VERIFIED in fncmp),
one per NonMatching unit, 80-600 bytes, ordinary member or free functions (no
constructors, destructors or templates), that Claude wrote (no swarm model
matched them). It writes queue_cal_<model>.jsonl in the data folder: one job
per function, with "blank": the runner commits a copy of the unit with that
function's body emptied in the worker's slot before the agent starts, so the
agent has to write it again. Run the jobs with
  tools/swarm/fnswarm.py --queue queue_cal_<model>.jsonl --jobs '^cal_' --slots N
The gate judges them like real jobs; land.py refuses them, and
tools/attempts.py doesn't log them.

`report` prints, per job: matched (the function verifies again), the gate's
verdict, minutes, and "LOOKED" when one of the agent's commands read the
answer: git history (log, show, older commits, main) or any checkout other
than its own slot (the main repo has the real source). The blanked copy is
a commit with no parent, so the slot's own history doesn't hold the answer;
"main" and other worktrees still do, which is why the report checks. A model is worth real jobs when it matches a fair share
cleanly with no hack rejections.
"""
import json
import random
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import DATA, REPO  # noqa: E402
import attempts  # noqa: E402
from nulib import SNAPDIR, configure_status, read_snapshot  # noqa: E402
from splitunit import chunks, class_key  # noqa: E402

# In the agent's own commands and paths only (not file contents or prose): reading
# git history or another checkout (main's, another slot's) gives the answer away.
LOOK_RE = re.compile(r"\bgit\b[^\n]*\b(log|show(?!\s+HEAD:)|cat-file|restore|checkout|stash|reflog|blame|archive|worktree)\b"
                     r"|\bgit\b[^\n]*\bdiff\b[^\n]*(HEAD[~^]|\bmain\b|origin/|\b[0-9a-f]{7,40}\b|@\{)"
                     r"|\bmain:|HEAD[~^]|ORIG_HEAD|/root/projects/(?!nu-swarm/fn/tmp/s\d+)\S*")


def agent_commands(session_dir):
    """Every tool call's arguments (commands, paths) from a pi session, as text."""
    out = []
    for f in session_dir.glob("**/*.jsonl"):
        for line in open(f, errors="replace"):
            if '"toolCall"' not in line:
                continue
            try:
                m = json.loads(line).get("message") or {}
            except ValueError:
                continue
            for c in m.get("content") or []:
                if isinstance(c, dict) and c.get("type") == "toolCall":
                    out.append(json.dumps(c.get("arguments", {})))
    return out


def looked(d):
    """True when an agent's command read the answer: git history, main, another checkout."""
    m = re.search(r"/root/projects/nu-swarm/fn/wt/s\d+", (d / "brief.md").read_text()) if (d / "brief.md").exists() else None
    own = m.group(0) if m else None
    for cmd in agent_commands(d / "session") if (d / "session").exists() else []:
        for hit in LOOK_RE.finditer(cmd):
            h = hit.group(0)
            if own and (h == own or h.startswith(own + "/") or h.startswith(own + "\\")):
                continue  # its own slot
            return True
    return False


def find_definition(lines, mangled):
    """(start, end) line indexes of the one top-level definition of `mangled`, or None."""
    key = class_key(mangled)
    if key == mangled or "~" in key:
        return None
    cls, _, meth = key.rpartition("::")
    if cls and cls == meth:
        return None  # constructor
    pat = re.compile(r"^(?!\s)(?:[\w\s\*&:<>,]*?[\s\*&])?" + re.escape(key) + r"\s*\(")
    found = []
    for c in chunks(lines, 0):
        for i in range(c["s"] - 1, c["e"]):
            if pat.match(lines[i]) and not lines[i].rstrip().endswith(";"):
                found.append((i, c["e"] - 1))
                break
    return found[0] if len(found) == 1 else None


def blank_functions(src, names):
    """Empty the bodies of `names` in file `src` (keeps the signature line(s)). Returns the count."""
    lines = Path(src).read_text().split("\n")
    n = 0
    for name in names:
        d = find_definition(lines, name)
        if not d:
            continue
        s, e = d
        j = s
        while j <= e and "{" not in lines[j].split("//")[0]:
            j += 1
        if j > e:
            continue  # no body found: leave it alone
        head = lines[j][:lines[j].index("{")]
        lines[s:e + 1] = lines[s:j] + [head + "{", "}"]
        n += 1
    Path(src).write_text("\n".join(lines))
    return n


def cmd_make(model, n, seed):
    rng = random.Random(seed)
    swarm_matched = {k for k, s in attempts.summary().items()
                     if s["matched_by"] and attempts.model_kind(s["matched_by"]) != "claude"}
    status = configure_status()
    picks = []
    for p in sorted(SNAPDIR.glob("*.txt")):
        unit = p.stem.replace("_", "/", 1)
        src = REPO / "src" / f"{unit}.cpp"
        if not src.exists() or status.get(unit) != "NonMatching":
            continue  # a linked unit can't build with a blanked function
        lines = src.read_text().split("\n")
        cands = []
        for fn, (st, rest) in read_snapshot(unit).items():
            m = re.search(r"(\d+) vs (\d+) insns", rest)
            if st != "VERIFIED" or not m or attempts.key(unit, fn) in swarm_matched or "<" in fn or fn.startswith("_"):
                continue
            size = int(m.group(1)) * 4
            if 80 <= size <= 600 and find_definition(lines, fn):
                cands.append((fn, size))
        if cands:
            picks.append((unit, rng.choice(cands)))
    rng.shuffle(picks)
    tag = model.split("/")[-1]
    out = DATA / f"queue_cal_{tag}.jsonl"
    with open(out, "w") as f:
        for unit, (fn, size) in picks[:n]:
            f.write(json.dumps({"id": f"cal_{tag}_s{seed}_{unit.replace('/', '_')}", "unit": unit, "model": model,
                                "calibration": True, "blank": [fn],
                                "functions": [{"name": fn, "size": size, "pct": 0.0, "status": "differs"}]}) + "\n")
    print(f"{min(n, len(picks))} test jobs in {out}")
    print(f"run: tools/swarm/fnswarm.py --queue {out.name} --jobs '^cal_{re.escape(tag)}_s{seed}_' --slots 5")


def cmd_report(model):
    tag = model.split("/")[-1]
    q = DATA / f"queue_cal_{tag}.jsonl"
    jobs = [json.loads(l) for l in open(q)]
    good = done = 0
    for j in jobs:
        d = DATA / "jobs" / j["id"]
        st = (d / "status").read_text().strip() if (d / "status").exists() else "not run"
        fn = j["blank"][0]
        gained = set()
        out = DATA / "out" / f"{j['id']}.json"
        if out.exists() and st.startswith("accepted"):
            gained = set(json.loads(out.read_text())["gained"])
        peeked = looked(d)
        mins = re.search(r"([\d.]+) min", st)
        ok = fn in gained and not peeked
        if st.split()[0] in ("accepted", "nochange", "rejected"):
            done += 1
            good += ok
        print(f"{'MATCHED' if ok else '-------'} {'LOOKED ' if peeked else ''}{j['unit']:32} {fn[:50]:50} "
              f"{mins.group(1) + ' min' if mins else ''} {st.split(';')[-1].strip()[:60]}")
    print(f"{tag}: {good} of {done} finished tests matched cleanly ({len(jobs)} queued)")


def main():
    a = sys.argv[1:]
    seed = 0
    if "--seed" in a:
        i = a.index("--seed")
        seed = int(a[i + 1])
        del a[i:i + 2]
    if len(a) >= 2 and a[0] == "make":
        cmd_make(a[1], int(a[2]) if len(a) > 2 else 15, seed)
    elif len(a) == 2 and a[0] == "report":
        cmd_report(a[1])
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
