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
import os
import random
import re
import shlex
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import DATA, REPO  # noqa: E402
import attempts  # noqa: E402
from nulib import SNAPDIR, configure_status, read_snapshot  # noqa: E402
from splitunit import chunks, class_key  # noqa: E402

# Reading the answer: git history outside the slot's own blanked commit (the
# slot shares main's object store, so `git show main:...` or a commit hash
# works), main's checkout, another slot, or the swarm's saved patches.
# Everything that holds the answer is under /root; these places there don't.
MAIN = "/root/projects/Nicktoons_Unite_Decomp"
ALLOWED_DIRS = ("/root/projects/decomp-vault", "/root/projects/nu-swarm/fn/tmp", "/root/tools",
                "/root/.pi", "/root/.local", "/root/.cache", "/root/.cargo",
                MAIN + "/.venv", MAIN + "/build/tools", MAIN + "/build/compilers", MAIN + "/build/binutils")
# hold the answer even after the run (slots are deleted when it ends)
ANSWER_DIRS = (MAIN, "/root/projects/nu-swarm/fn/wt", "/root/projects/nu-swarm/fn/out",
               "/root/projects/nu-swarm/fn/jobs")
# listing these finds file names, not their contents
PARENTS = ("/root", "/root/projects", "/root/projects/nu-swarm", "/root/projects/nu-swarm/fn",
           "/root/projects/nu-swarm/fn/wt")
# in a shell command, only /root/... and ../ count as paths (sed and awk
# patterns like /^fn_7F0B6204:/,/^/p look like paths too)
PATH_RE = re.compile(r"""(?<![\w.~/])(/root(?:/[^\s"';&|()<>`$]*)?|~/[^\s"';&|()<>`$]*|(?:\.\./|[\w.-]+/\.\./)[^\s"';&|()<>`$]*)""")
GIT_REF_RE = re.compile(r"^(?:main|master|origin/\S*|ORIG_HEAD|FETCH_HEAD|stash@\S*)(?:[:~^@].*)?$"
                        r"|^(?:main|HEAD)?[~^]|^HEAD[~^@]|@\{|^--(?:all|branches|remotes|glob|reflog)\b"
                        r"|^--source=(?!HEAD$)|^(?=[0-9a-f]*[a-f])(?=[0-9a-f]*\d)[0-9a-f]{7,40}(?:[:~^].*)?$")
GIT_HISTORY_CMDS = {"reflog", "fsck", "rev-list", "for-each-ref", "archive", "bundle", "fast-export"}


def agent_calls(session_dir):
    """[(working folder, kind, text)]: every bash command and read/edit/write path
    the agent used in a pi session (not file contents or prose)."""
    out = []
    for f in sorted(session_dir.glob("**/*.jsonl")):
        cwd = None
        for line in open(f, errors="replace"):
            if cwd is None and '"type":"session"' in line:
                try:
                    cwd = json.loads(line).get("cwd")
                except ValueError:
                    pass
            if '"toolCall"' not in line:
                continue
            try:
                m = json.loads(line).get("message") or {}
            except ValueError:
                continue
            for c in m.get("content") or []:
                if isinstance(c, dict) and c.get("type") == "toolCall":
                    args = c.get("arguments") or {}
                    if isinstance(args.get("command"), str):
                        out.append((cwd, "bash", args["command"]))
                    if isinstance(args.get("path"), str):
                        out.append((cwd, "path", args["path"]))
    return out


def path_ok(path, own):
    """Is `path` (as the agent wrote it) inside its own slot or a harmless place?"""
    path = "/root" + path[1:] if path.startswith("~/") else path
    full = os.path.normpath(path if path.startswith("/") else os.path.join(own or "/nonexistent", path))
    if not full.startswith("/root/") or full in PARENTS:
        return True  # outside /root, or just listing the folders
    def under(dirs):
        return any(full == d or full.startswith(d + "/") for d in dirs)
    if under(((own,) if own else ()) + ALLOWED_DIRS):
        return True
    if under(ANSWER_DIRS):
        return False
    return not os.path.exists(re.split(r"[*?\[{]", full)[0])  # a mistyped path reads nothing


def git_peek(segment):
    """The reason a single shell command reads git history beyond the slot's
    own commit, or None."""
    try:
        words = shlex.split(segment, comments=True)
    except ValueError:
        words = segment.split()
    while words and words[0] != "git":
        words = words[1:]
    if not words:
        return None
    i = 1
    while i < len(words) and words[i].startswith("-"):
        i += 2 if words[i] in ("-C", "-c", "--git-dir", "--work-tree") else 1
    if i >= len(words):
        return None
    sub, rest = words[i], words[i + 1:]
    if sub in GIT_HISTORY_CMDS or (sub == "worktree" and rest[:1] != ["list"]):
        return f"git {sub}"
    for w in rest:
        if w == "--":
            break  # paths from here on
        if GIT_REF_RE.search(w):
            return f"git {sub} {w}"
    return None


def peek(cwd, kind, text):
    """Why one tool call (a bash command or a file path, run in slot `cwd`)
    reads the answer, or None."""
    own = os.path.normpath(cwd) if cwd else None
    if kind == "path":
        return None if path_ok(text, own) else text
    if own:
        text = re.sub(r"\$\{?PWD\}?(?=/)", own, text)
    for p in PATH_RE.findall(text):
        if not path_ok(p, own):
            return p
    for seg in re.split(r"\n|;|&&|\|\||\||\$\(|`", text):
        if re.search(r"\bgit\b", seg):
            why = git_peek(seg)
            if why:
                return why
    return None


def looked(d):
    """The first agent command that read the answer (git history, main, another
    checkout, saved patches), as "REASON in: COMMAND", or None."""
    for cwd, kind, text in agent_calls(d / "session") if (d / "session").exists() else []:
        why = peek(cwd, kind, text)
        if why:
            return f"{why} in: {text[:200]}"
    return None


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
