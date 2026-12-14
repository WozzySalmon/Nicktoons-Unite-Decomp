#!/usr/bin/env python3
"""merge.py ID [--abort | --commit MSGFILE | --cleanup]: bring a worker's result into main.

Without options (or with --name NEW, --rename OLD=NEW to correct the
link): main must be clean. Applies the worker's link.json with
tools/link_unit.py, copies its own files (the unit's source, new headers),
applies its changes to existing headers with git apply --3way, appends its
notes.md to docs/prodg_notes.md, builds, and runs check_link.py. Nothing
is committed: review `git diff` in main, then:
  --commit MSGFILE  commit exactly the merged paths with that message
  --abort           undo the merge in main (it was clean before)
  --cleanup         remove the worker's worktree and branch
"""
import fcntl
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path("/root/projects/Nicktoons_Unite_Decomp")
S = Path("/root/projects/nu-swarm")


MERGE_TMP = Path("/root/projects/nu-swarm/tmp/_merge")


def sh(cmd, cwd=REPO, check=False):
    # A private temp directory: ProDG's temp file names clash between builds.
    MERGE_TMP.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ, TMP=str(MERGE_TMP), TEMP=str(MERGE_TMP), TMPDIR=str(MERGE_TMP))
    r = subprocess.run(cmd, cwd=cwd, shell=isinstance(cmd, str), capture_output=True, text=True, env=env)
    if check and r.returncode:
        sys.exit(f"merge: failed: {cmd}\n{r.stdout}{r.stderr}")
    return r.returncode, r.stdout + r.stderr


def job_of(jid):
    for l in open(S / "jobs/queue.jsonl"):
        j = json.loads(l)
        if j["id"] == jid:
            return j
    sys.exit(f"merge: no job {jid}")


def main():
    jid = sys.argv[1]
    # Never merge a worktree an agent is still changing.
    if "--cleanup" not in sys.argv and subprocess.run(["systemctl", "is-active", "-q", f"nu-revise-{jid}"]).returncode == 0:
        sys.exit(f"merge: nu-revise-{jid} is still running; wait for it")
    d = S / "jobs" / jid
    wt = S / "wt" / jid
    state = d / "merge_state.json"

    if "--abort" in sys.argv:
        st = json.loads(state.read_text())
        # Only undo this job's own merge: if main has commits after the
        # recorded head (another job landed since), a hard reset would drop
        # them (it dropped APopperBehaviour once).
        cur = subprocess.run(["git", "rev-parse", "HEAD"], cwd=REPO, capture_output=True,
                             text=True).stdout.strip()
        if cur != st["head"] and "--force" not in sys.argv:
            sys.exit(f"merge: main is at {cur[:9]}, not at this merge's base {st['head'][:9]}: "
                     "other commits landed since. Restore the files by hand "
                     "(git checkout HEAD -- PATHS), or pass --force to reset anyway")
        sh(["git", "reset", "-q", "--hard", st["head"]], check=True)
        for p in st["created"]:
            (REPO / p).unlink(missing_ok=True)
        if (d / "status").exists() and (d / "status").read_text().strip() == "merging":
            (d / "status").write_text("done")
        print("merge: aborted, main is back at", st["head"][:9])
        return
    if "--commit" in sys.argv:
        st = json.loads(state.read_text())
        paths = sorted(set(st["paths"]))
        sh(["git", "add", "--", *[p for p in paths if (REPO / p).exists()]], check=True)
        msgfile = str(Path(sys.argv[sys.argv.index("--commit") + 1]).resolve())
        r = subprocess.run(["git", "commit", "-q", "-F", msgfile, "--", *paths], cwd=REPO, capture_output=True, text=True)
        if r.returncode:
            sys.exit("merge: commit failed\n" + r.stdout + r.stderr)
        print(sh(["git", "log", "-1", "--format=%h %s"])[1].strip())
        st["committed"] = True
        state.write_text(json.dumps(st))
        return
    if "--cleanup" in sys.argv:
        sh(["git", "worktree", "remove", "--force", str(wt)])
        sh(["git", "branch", "-q", "-D", f"swarm/{jid}"])
        (d / "status").write_text("merged")
        print("merge: removed", wt)
        return

    job = job_of(jid)
    unit = job["unit"]
    if sh(["git", "status", "--porcelain"])[1].strip():
        sys.exit("merge: main has uncommitted changes")
    lockf = open(S / "main.lock", "w")
    fcntl.flock(lockf, fcntl.LOCK_EX)
    # autoreview.py leaves jobs alone unless their status is `done`.
    (d / "status").write_text("merging")

    head = sh(["git", "rev-parse", "HEAD"])[1].strip()
    base = sh(["git", "rev-parse", "HEAD"], cwd=wt)[1].strip()
    link = json.loads((wt / "link.json").read_text()) if (wt / "link.json").exists() else \
        {"unit": unit, "name": unit, "matching": False}
    link["unit"] = unit  # the stub's name in main
    # Collapse chained renames (A -> B, B -> C becomes A -> C): a worker that
    # renamed twice leaves both steps in link.json.
    rn = link.get("renames", {})
    for o in list(rn):
        n = rn.get(o)
        while n in rn and rn[n] != n:
            n = rn.pop(n)
        if o in rn:
            rn[o] = n
    # A rename main has made already (main named the label first, so the old
    # name is gone and the new one is there): drop it, link_unit would refuse.
    main_names = set(re.findall(r"^(\S+) = ", (REPO / "config/GNOE78/symbols.txt").read_text(), re.M))
    for o in list(rn):
        if o not in main_names and rn[o] in main_names:
            print(f"merge: {o} -> {rn[o]} is in main already")
            del rn[o]
        elif o not in main_names:
            # A step from a name only the worker's symbols.txt had (a rename
            # of a rename): the symbols.txt diff below carries the real one.
            print(f"merge: dropping {o} -> {rn[o]} ({o} is not in main)")
            del rn[o]
    wt_name = link.get("name", unit)
    # Corrections at merge time: --name game|toshi/X.cpp, --rename OLD=NEW (repeatable).
    if "--name" in sys.argv:
        link["name"] = sys.argv[sys.argv.index("--name") + 1]
    for i, a in enumerate(sys.argv):
        if a == "--rename":
            o, n = sys.argv[i + 1].split("=", 1)
            link.setdefault("renames", {})[o] = n
    # Renames the worker made in symbols.txt (link_unit.py or rename.py)
    # that link.json doesn't list: carry them over too.
    diff = sh(["git", "diff", "-U0", base, "--", "config/GNOE78/symbols.txt"], cwd=wt)[1]
    gone, added = {}, {}
    for l in diff.splitlines():
        m = re.match(r"([+-])(\S+) = (\.\w+):0x([0-9A-Fa-f]{8});", l)
        if not m:
            continue
        sec, a = m.group(3), int(m.group(4), 16)
        # Code renames, and data inside the unit's ranges (link_unit.py
        # refuses the rest; those are merged by hand).
        if sec == ".vmtext" or any(int(s, 16) <= a < int(e, 16)
                                   for k, (s, e) in link.get("ranges", {}).items() if k == sec):
            (gone if m.group(1) == "-" else added)[m.group(4).upper()] = m.group(2)
    # The unit's own code range (main's splits.txt): link_unit.py refuses a
    # rename outside it, so those go through tools/rename.py afterwards.
    code = None
    lines = (REPO / "config/GNOE78/splits.txt").read_text().splitlines()
    for i, l in enumerate(lines):
        if l.strip() == f"{unit}:":
            for l2 in lines[i + 1:]:
                m2 = re.match(r"\s+\.vmtext\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", l2)
                if m2:
                    code = (int(m2.group(1), 16), int(m2.group(2), 16))
                if not l2.startswith(("\t", " ")):
                    break
    outside = []
    for addr, new in added.items():
        old_name = gone.get(addr)
        if old_name and old_name != new and not new.startswith(("fn_", "lbl_")) \
                and old_name not in link.get("renames", {}):
            if code and not code[0] <= int(addr, 16) < code[1]:
                outside.append((old_name, new))
                print(f"merge: also renaming {old_name} -> {new} with rename.py (outside the unit)")
                continue
            link.setdefault("renames", {})[old_name] = new
            print(f"merge: also renaming {old_name} -> {new} (done in the worker's symbols.txt)")
    # link.json renames of functions outside the unit (a member's destructor
    # in a unit that is still the original's): link_unit.py refuses them too.
    for o in list(link.get("renames", {})):
        m = re.match(r"fn_([0-9A-Fa-f]{8})$", o)
        if m and code and not code[0] <= int(m.group(1), 16) < code[1]:
            n = link["renames"].pop(o)
            outside.append((o, n))
            print(f"merge: renaming {o} -> {n} with rename.py (outside the unit)")
    name = link.get("name", unit)
    created, paths = [], ["config/GNOE78/splits.txt", "config/GNOE78/symbols.txt",
                          "config/GNOE78/class_stubs.txt", "configure.py", f"src/{unit}", f"src/{name}"]
    st = {"head": head, "created": created, "paths": paths}
    state.write_text(json.dumps(st))

    tmp = d / "link_main.json"
    tmp.write_text(json.dumps(link))
    rc, out = sh(["python3", "tools/link_unit.py", str(tmp)])
    print(out.strip())
    if rc:
        sys.exit("merge: link_unit failed (main unchanged except what it printed; use --abort)")
    for o, n in outside:
        rc, out = sh(["python3", "tools/rename.py", o, n])
        print(out.strip())
        if rc:
            sys.exit(f"merge: rename.py {o} {n} failed (use --abort)")

    # --take PATH: a new file of the worker's replaces main's (a placeholder).
    take = {sys.argv[i + 1] for i, a in enumerate(sys.argv) if a == "--take"}
    status = sh(["git", "status", "--porcelain", "--untracked-files=all"], cwd=wt)[1].splitlines()
    shared = []
    for l in status:
        p = l[3:].split(" -> ")[-1]
        # Another unit's source the worker changed (a shared class moved
        # under it): carried like a shared header.
        if p.startswith("src/") and l[:2].strip() == "M" and p not in (f"src/{unit}", f"src/{name}"):
            shared.append(p)
            continue
        if not p.startswith("include/"):
            continue
        if l[:2].strip() in ("??", "A"):
            if (REPO / p).exists() and p in take:
                shutil.copy2(wt / p, REPO / p)
                paths.append(p)
                continue
            if (REPO / p).exists():
                sys.exit(f"merge: {p} already exists in main (another worker made it too): merge it by hand, then --abort or fix")
            (REPO / p).parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(wt / p, REPO / p)
            created.append(p)
            paths.append(p)
        else:
            shared.append(p)
    src = wt / "src" / wt_name if (wt / "src" / wt_name).exists() else wt / "src" / unit
    shutil.copy2(src, REPO / "src" / name)
    for p in shared:
        diff = sh(["git", "diff", base, "--", p], cwd=wt)[1]
        patch = d / "shared.patch"
        patch.write_text(diff)
        rc, out = sh(["git", "apply", "--3way", str(patch)])
        paths.append(p)
        if rc:
            print(f"merge: CONFLICT in {p}:\n{out}")
    if (wt / "notes.md").exists():
        # Append uncategorized worker findings to docs/prodg/recent_findings.md
        # (leaving docs/prodg_notes.md as a compact topic router and
        # docs/archive/prodg_notes.md untouched).
        notes = "\n".join(l for l in (wt / "notes.md").read_text().splitlines()
                          if not l.startswith("#")).strip()
        if notes:
            doc = REPO / "docs/prodg/recent_findings.md"
            existing = doc.read_text().rstrip("\n") if doc.exists() else "# Recent swarm findings"
            doc.write_text(existing + "\n\n" + notes + "\n")
            paths.append("docs/prodg/recent_findings.md")
    state.write_text(json.dumps(st))

    rc, out = sh("python3 configure.py >/dev/null && rm -f build/GNOE78/ok && timeout 1200 ninja 2>&1 | grep -E ': OK|FAILED|error:' | head -8")
    print("build:", out.strip().replace("\n", " | "))
    rc2, out2 = sh(["python3", "tools/check_link.py"])
    print("check_link:", out2.strip().splitlines()[-1] if out2.strip() else "")
    ok = out.count(": OK") == 2 and "FAILED" not in out and rc2 == 0
    print("merge:", "READY to review and commit" if ok else "NOT OK: fix by hand or --abort")
    print(sh(["git", "status", "--short"])[1])


if __name__ == "__main__":
    main()
