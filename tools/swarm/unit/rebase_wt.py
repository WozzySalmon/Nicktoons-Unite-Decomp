#!/usr/bin/env python3
"""rebase_wt.py ID: bring a worker's worktree up to main's current commit, keeping its changes uncommitted.

Commits the worker's changes on its branch, merges main into it, then resets
the branch to main (mixed), so the work shows as uncommitted changes on top
of main again (merge.py takes HEAD as the base). A configure.py conflict
from two units added at the same place keeps both lines; any other conflict
stops the script with the worktree left mid-merge for a hand fix.
"""
import difflib, json
import re
import subprocess
import sys
from pathlib import Path

S = Path("/root/projects/nu-swarm")


def git(wt, *args, check=True):
    r = subprocess.run(["git", *args], cwd=wt, capture_output=True, text=True)
    if check and r.returncode:
        sys.exit(f"rebase_wt: git {' '.join(args)} failed\n{r.stdout}{r.stderr}")
    return r


def merge_symbols(ours, theirs):
    """One conflict block of symbols.txt, merged line by line on the address.

    For an address both sides have: a real name beats an fn_/lbl_ one (a
    rename on one side), and with the same name the smaller size wins (a
    label split on one side).
    """
    def parse(block):
        out = {}
        for l in block.splitlines(True):
            m = re.match(r"(\S+) = \.\w+:0x([0-9A-Fa-f]{8});.*?(?:size:0x([0-9A-Fa-f]+))?", l)
            if m:
                out[int(m.group(2), 16)] = (m.group(1), int(m.group(3) or "0", 16), l)
        return out
    a, b = parse(ours), parse(theirs)
    lines = []
    for addr in sorted(set(a) | set(b)):
        if addr not in a or addr not in b:
            lines.append((a.get(addr) or b.get(addr))[2])
            continue
        (na, sa, la), (nb, sb, lb) = a[addr], b[addr]
        generic = lambda n: n.startswith(("fn_", "lbl_"))
        if na != nb:
            lines.append(lb if generic(na) and not generic(nb) else la)
        else:
            lines.append(la if sa <= sb else lb)
    return "".join(lines)


def slot_key(line):
    """A declaration line without its argument list, comment and spacing."""
    code = re.sub(r"//.*", "", line)
    return re.sub(r"\s+", "", re.sub(r"\([^()]*\)", "()", code, count=1))


def decl_norm(l):
    """A declaration without comment, spacing, argument names and const:
    two lines with the same one make the same claim about the function."""
    l = re.sub(r"//.*", "", l)
    l = re.sub(r"\bconst\b", "", re.sub(r"\b[am]_\w+", "", l))
    return re.sub(r"\s+", "", l)


def merge_labelled(a, b, outside=None):
    """Both sides added declarations of different original functions at the
    same place (each line labelled __asm__("fn_..."), with comment lines
    before it): main's lines, then the worker's whose label main lacks, each
    with its comments. A worker declaration of a function main declares
    (here or elsewhere in the file, `outside`: label -> lines) is dropped
    when it makes the same claim (decl_norm). None when any other line is in
    the block, or when the two disagree about a function."""
    outside = outside or {}
    def groups(lines):
        out, pending = [], []
        for l in lines:
            if l.strip().startswith("//") or not l.strip():
                pending.append(l)
                continue
            m = re.search(r'__asm__\("(\w+)"\)', l)
            if not m:
                return None
            out.append((m.group(1), pending + [l]))
            pending = []
        # Comment lines at the end belong to the line after the block.
        return out + ([(None, pending)] if pending else [])
    ga, gb = groups(a), groups(b)
    if ga is None or gb is None:
        return None
    mains = {}
    for k, g in gb:
        if k:
            mains.setdefault(k, []).append(g[-1])
    for k, ls in outside.items():
        mains.setdefault(k, []).extend(ls)
    keep = []
    for k, g in ga:
        if k is None:
            continue  # the worker's comment for a line outside the block
        if k in mains:
            if all(decl_norm(g[-1]) != decl_norm(m) for m in mains[k]):
                return None
            continue
        keep.append(g)
    tail = [g for k, g in gb if k is None]
    head = [g for k, g in gb if k is not None]
    return "".join("".join(g) for g in head) + "".join("".join(g) for g in keep) + "".join("".join(g) for g in tail)


def merge_slots(ours, theirs, outside=None):
    """One conflict block of a header, merged line by line when both sides
    are the same declarations (same order) that differ only in argument
    lists, comments or spacing: a typed argument list beats an empty one
    (the side that found the type), otherwise main's line wins. Returns
    None when the block is anything else."""
    a, b = ours.splitlines(True), theirs.splitlines(True)
    if len(a) != len(b) or [slot_key(x) for x in a] != [slot_key(y) for y in b]:
        return merge_labelled(a, b, outside)
    out = []
    for x, y in zip(a, b):
        ax = re.search(r"\(([^()]*)\)", re.sub(r"//.*", "", x))
        ay = re.search(r"\(([^()]*)\)", re.sub(r"//.*", "", y))
        if ax and ay and ax.group(1).strip() and not ay.group(1).strip():
            out.append(x)
        else:
            out.append(y)
    return "".join(out)


# a063130: AProjectile's constructor takes a TINT.
FIXUPS = [
    (r"AProjectile\(\(void \*\)(\w+)\)", r"AProjectile(\1)"),
]


def main():
    wt = S / "wt" / sys.argv[1]
    # A merge left over from an earlier failed run is against an older main:
    # undo it and the temporary commit, so the merge below uses main's
    # current commit (finishing the old merge by hand reverts what main
    # gained since).
    merge_head = Path(git(wt, "rev-parse", "--git-path", "MERGE_HEAD").stdout.strip())
    if not merge_head.is_absolute():
        merge_head = wt / merge_head
    if merge_head.exists():
        git(wt, "merge", "--abort")
        if git(wt, "log", "-1", "--format=%s").stdout.strip() == "worker changes (temporary)":
            git(wt, "reset", "-q", "HEAD~1")
        print("rebase_wt: undid an unfinished merge from an earlier run")
    git(wt, "add", "-A", "--", ".", ":!link.json", ":!notes.md")
    git(wt, "add", "-f", "--", *[p for p in ("link.json", "notes.md") if (wt / p).exists()])
    git(wt, "commit", "-q", "-m", "worker changes (temporary)")
    # Main's commit, resolved once: main moves while jobs land, and merging
    # one commit then resetting to a newer `main` makes main's new commits
    # look like reverts in the worktree (AProjectileCleft, 2026-11-29).
    mainrev = git(wt, "rev-parse", "main").stdout.strip()
    r = git(wt, "merge", "-q", "--no-edit", mainrev, check=False)
    if r.returncode:
        conflicted = git(wt, "diff", "--name-only", "--diff-filter=U").stdout.split()
        left = []
        for p in conflicted:
            text = (wt / p).read_text()
            if p == "config/GNOE78/class_stubs.txt":
                # Main's list, without this job's unit (the worker removed it).
                unit = next(json.loads(l)["unit"] for l in open(S / "jobs/queue.jsonl")
                            if json.loads(l)["id"] == sys.argv[1])
                text = git(wt, "show", mainrev + ":" + p).stdout
                (wt / p).write_text("".join(l for l in text.splitlines(True) if l.strip() != unit))
                git(wt, "add", "--", p)
            elif p == "config/GNOE78/symbols.txt":
                text = re.sub(r"<<<<<<< [^\n]*\n(.*?)=======\n(.*?)>>>>>>> [^\n]*\n",
                              lambda m: merge_symbols(m.group(1), m.group(2)), text, flags=re.S)
                (wt / p).write_text(text)
                git(wt, "add", "--", p)
            elif p == "configure.py":
                # Keep both sides (each side only added or removed its own unit's line).
                text = re.sub(r"<<<<<<< [^\n]*\n(.*?)=======\n(.*?)>>>>>>> [^\n]*\n", r"\1\2", text, flags=re.S)
                (wt / p).write_text(text)
                git(wt, "add", "--", p)
            elif p.startswith("include/"):
                blocks = []
                outside = {}
                for l in re.sub(r"<<<<<<< [^\n]*\n.*?>>>>>>> [^\n]*\n", "", text, flags=re.S).splitlines():
                    m = re.search(r'__asm__\("(\w+)"\)', l)
                    if m and not l.lstrip().startswith("//"):
                        outside.setdefault(m.group(1), []).append(l)

                def repl(m):
                    r = merge_slots(m.group(1), m.group(2), outside)
                    blocks.append(r is not None)
                    return r if r is not None else m.group(0)
                text = re.sub(r"<<<<<<< [^\n]*\n(.*?)=======\n(.*?)>>>>>>> [^\n]*\n", repl, text, flags=re.S)
                if all(blocks):
                    (wt / p).write_text(text)
                    git(wt, "add", "--", p)
                    print(f"rebase_wt: {p}: merged {len(blocks)} declaration conflicts line by line")
                else:
                    (wt / p).write_text(text)
                    left.append(p)
            else:
                left.append(p)
        if left:
            # Reset to the main commit that was merged, not to `main`: main
            # may move meanwhile, and a reset to a newer main makes its new
            # commits look like reverts in the worktree.
            mh = git(wt, "rev-parse", "--short", "MERGE_HEAD").stdout.strip()
            sys.exit(f"rebase_wt: conflict in {', '.join(left)}: fix it in {wt}, git add, "
                     f"git commit, then git reset {mh} (not main), then rerun rebase_wt.py")
        git(wt, "commit", "-q", "--no-edit")
    git(wt, "reset", "-q", mainrev)
    # Mechanical updates for shared declarations main has changed since the
    # worker started (FIXUPS: regex, replacement), in the worker's own files.
    own = [l[3:].split(" -> ")[-1] for l in git(wt, "status", "--porcelain", "--untracked-files=all").stdout.splitlines()]
    for p in own:
        if p.endswith((".cpp", ".h")) and (p.startswith("src/") or p.startswith("include/")) and (wt / p).exists():
            text = (wt / p).read_text()
            new = text
            for rx, rep in FIXUPS:
                new = re.sub(rx, rep, new)
            if new != text:
                (wt / p).write_text(new)
                print(f"rebase_wt: {p}: updated to main's shared declarations")
    # Main may since have declared an original function the worker declared
    # too, in the same header: git merges both lines without a conflict and
    # the compiler then rejects the second one. Keep main's line.
    for p in own:
        if not (p.startswith("include/") and p.endswith(".h") and (wt / p).exists()):
            continue
        r = git(wt, "show", "main:" + p, check=False)
        if r.returncode:
            continue
        main_list = r.stdout.splitlines()
        lines = (wt / p).read_text().splitlines(True)
        # Lines that are main's own (matched in order); the rest are the worker's.
        sm = difflib.SequenceMatcher(None, main_list, [l.rstrip("\n") for l in lines], autojunk=False)
        mains = {j for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag == "equal" for j in range(j1, j2)}
        def norm(l):
            # The declaration without spacing, comments and argument names.
            l = l.split("//")[0]
            return re.sub(r"\s+", "", re.sub(r"\b[am]_\w+", "", l))
        by_label = {}
        for i, l in enumerate(lines):
            m = re.search(r'__asm__\("((?:fn|lbl)_[0-9A-F]{8})"\)', l)
            if m and not l.lstrip().startswith("//"):
                by_label.setdefault(m.group(1), []).append(i)
        # The class each line is in: the same declaration in another class
        # is a different function (AShieldVlad's TUnk7F233E20Obj lost its
        # only member to TUnk7F22CE88Obj's copy).
        scope, stack, depth, pending = [], [], 0, None
        for l in lines:
            code = l.split("//")[0]
            m = re.match(r"\s*(?:class|struct)\s+(\w+)[^;]*$", code)
            if m:
                pending = m.group(1)
            for ch in code:
                if ch == "{":
                    depth += 1
                    if pending:
                        stack.append((pending, depth)); pending = None
                elif ch == "}":
                    if stack and stack[-1][1] == depth:
                        stack.pop()
                    depth -= 1
            scope.append(stack[-1][0] if stack else None)
        drop = set()
        for label, idx in by_label.items():
            ours = [i for i in idx if i in mains]
            # Only an exact copy of main's declaration (same signature): a
            # different one is the worker's claim about the function, which
            # the review has to see.
            if ours:
                drop |= {i for i in idx if i not in mains and any(norm(lines[i]) == norm(lines[k]) and scope[i] == scope[k] for k in ours)}
        if drop:
            (wt / p).write_text("".join(l for i, l in enumerate(lines) if i not in drop))
            for i in sorted(drop):
                print(f"rebase_wt: {p}: dropped a second declaration main now has: {lines[i].strip()}")
    # Units renamed on main leave their old disassembly behind, and fncmp
    # then finds a function in two files: delete the files of units that
    # splits.txt no longer has.
    units = set(re.findall(r"^(\S+)\.(?:cpp|c):$", (wt / "config/GNOE78/splits.txt").read_text(), re.M))
    asm = wt / "build/GNOE78/asm"
    for f in [*asm.glob("game/*.s"), *asm.glob("toshi/*.s")]:
        if str(f.relative_to(asm))[:-2] not in units:
            f.unlink()
    print("rebase_wt: now on", git(wt, "rev-parse", "--short", "HEAD").stdout.strip(),
          "with", len(git(wt, "status", "--porcelain").stdout.splitlines()), "changed paths")


if __name__ == "__main__":
    main()
