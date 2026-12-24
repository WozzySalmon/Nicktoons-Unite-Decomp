#!/usr/bin/env python3
"""Give functions the names the source already has: fn_7F0124D8 -> Stop__12TUnk801350BC.

Usage: tools/unlabel.py [--apply] [--only TEXT] [--guessed] [-j N] [-v]

A function is often written and named in the source while its declaration still
carries the address, `void Stop() __asm__("fn_7F0124D8");`, and symbols.txt only
knows the address. This finds those, takes the labels off in a copy in RAM,
compiles the units that define the functions and reads the mangled name the
compiler gives each one (the function at the same place in the object). With
--apply it renames them in symbols.txt, removes the labels from the declarations
that make that name, and changes the label to the new name where another file
declares the function differently. Then run `python3 configure.py && ninja`,
tools/check_link.py and tools/report_diff.py. If the link stops without a
message, another file declares a function of the same class and name with other
parameters: give that declaration the new name as its label.

Left alone, with the reason listed by -v:
  - names that are an address (Unk7F0124D8, fn_...), except constructors: they
    are called like their class, whatever that is;
  - names whose comment says that they are guessed, made up or unknown (--guessed
    takes them too: for a name that says what the code does);
  - functions that don't match yet (their code isn't proven);
  - names another symbol has, or that rejected_renames.tsv lists.
"""
import argparse
import collections
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import rename

LABEL = re.compile(r'\s*__asm__\("(fn_[0-9A-F]{8})"\)')
ADDRESS = re.compile(r"^~?(T?Unk\w*|fn_\w+|v\d+|slot\w*|\w*[0-9A-F]{8}\w*)$")
GUESS = re.compile(r"\b(guess\w*|made[- ]up|unknown|not known|isn't known|invented)\b", re.I)


class Decl:
    def __init__(self, path, start, end, func, name, classes, comment):
        self.path, self.start, self.end, self.func = path, start, end, func
        self.name, self.classes, self.comment = name, classes, comment


def blank(text):
    """The text with comments and strings blanked, the same length."""
    def sub(m):
        return re.sub(r"[^\n]", " ", m[0])
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', sub, text, flags=re.S)


def scopes(code):
    """[(open, close, name)] of every class, struct and namespace body."""
    out, stack, last = [], [], 0
    for m in re.finditer(r"[{};]", code):
        if m[0] == "{":
            head = code[last:m.start()]
            k = re.search(r"\b(?:class|struct|union|namespace)\s+(?:__attribute__\s*\(\(.*?\)\)\s*)?(\w+)[^()]*$", head)
            k = k or re.search(r"\b(extern)\s*$", head)  # extern "C": its functions keep their labels
            stack.append((m.start(), k[1] if k else None))
        elif m[0] == "}" and stack:
            a, n = stack.pop()
            if n:
                out.append((a, m.start(), n))
        last = m.end()
    return out


def declarations(path):
    text = path.read_text(errors="replace")
    if '__asm__("fn_' not in text:
        return []
    code, out = blank(text), []
    bodies = scopes(code)
    for m in LABEL.finditer(text):
        i = m.start()
        head = re.sub(r"(\s|\bconst\b|\bTSTRIPPED\b)+$", "", code[:i])
        if not head.endswith(")"):
            continue
        depth, j = 0, len(head) - 1
        while j >= 0:
            depth += {")": 1, "(": -1}.get(head[j], 0)
            if depth == 0:
                break
            j -= 1
        n = re.search(r"(~?\w+|operator\s*\S+?)\s*$", head[:j])
        if not n:
            continue
        begin = max(code.rfind(c, 0, n.start()) for c in ";{}") + 1
        lines = text[:n.start()].split("\n")[:-1]
        comment = [text[i:].split("\n", 1)[0]]
        first = text[:begin + len(code[begin:n.start()]) - len(code[begin:n.start()].lstrip())].count("\n")
        for l in reversed(lines[:first]):
            if not l.strip().startswith("//"):
                break
            comment.append(l)
        classes = [b[2] for b in sorted(bodies) if b[0] < i < b[1]]
        out.append(Decl(path, m.start(), m.end(), m[1], n[1], classes, " ".join(comment)))
    return out


def functions(obj):
    """[(name, size)] of an object's functions in order."""
    table = subprocess.run([str(ROOT / "build/binutils/powerpc-eabi-objdump"), "-t", str(obj)], capture_output=True,
                        text=True).stdout
    out = []
    for line in table.splitlines():
        m = re.match(r"^([0-9a-f]{8}) .{6}(.) (\S+)\s+([0-9a-f]{8})\s+(\S+)$", line)
        if m and m[2] == "F" and m[3] != ".stripped":  # the build removes those
            out.append((m[3], int(m[1], 16), int(m[4], 16), m[5]))
    return [(n, s) for _, _, s, n in sorted(out)]


def build(tree, unit, also):
    obj = Path(tree) / (re.sub(r"\W", "_", unit) + ".o")
    code = ("import sys; sys.path.insert(0, 'tools'); import fncmp; "
            f"ok, log = fncmp.compile_src('src/{unit}.cpp', fncmp.prodg_cc.game_version(), [], {str(obj)!r}, "
            f"symbol={sorted(also)!r}, unit_override={unit + '.cpp'!r}, allow_fail=True); print(log if not ok else '')")
    r = subprocess.run([sys.executable, "-c", code], cwd=tree, capture_output=True, text=True)
    return (functions(obj), "") if obj.exists() and not r.stdout.strip() else ([], (r.stdout + r.stderr).strip()[:300])


def copy_tree(tree):
    os.makedirs(tree)
    for d in ("src", "include", "config", "tools"):
        shutil.copytree(ROOT / d, f"{tree}/{d}", ignore=shutil.ignore_patterns("__pycache__"))
    for f in ("configure.py", "orig", "build"):
        os.symlink(ROOT / f, f"{tree}/{f}")


def edit(root, changes):
    """changes: {path relative to the root: [(start, end, new text)]}"""
    for path, es in changes.items():
        p = Path(root) / path
        text = p.read_text(errors="replace")
        for a, b, new in sorted(es, reverse=True):
            text = text[:a] + new + text[b:]
        p.write_text(text)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--only", help="only functions whose address, name or class contains this")
    ap.add_argument("--guessed", action="store_true", help="also names whose comment says that they are guesses")
    ap.add_argument("-j", type=int, default=16)
    ap.add_argument("-v", action="store_true", help="list what is left alone and why")
    a = ap.parse_args()

    owner, matched = {}, set()
    for u in json.loads((ROOT / "build/GNOE78/report.json").read_text())["units"]:
        unit = u["name"].split("/", 1)[1]
        for f in u.get("functions", []):
            owner[f["name"]] = unit
            if f.get("fuzzy_match_percent", 0) == 100:
                matched.add(f["name"])
    decls = collections.defaultdict(list)
    for d in ("include", "src"):
        for p in sorted((ROOT / d).rglob("*")):
            if p.suffix in (".h", ".cpp"):
                for x in declarations(p):
                    decls[x.func].append(x)

    left = collections.defaultdict(list)
    wanted = {}  # function -> declarations that may name it
    for func, ds in decls.items():
        unit = owner.get(func)
        if unit is None or not (ROOT / f"src/{unit}.cpp").exists():
            continue
        own = [d for d in ds if d.path.is_relative_to(ROOT / "include") or d.path == ROOT / f"src/{unit}.cpp"]
        named = [d for d in own if not ADDRESS.match(d.name) or d.classes[-1:] == [d.name]]
        if a.only and not any(a.only in s for d in ds for s in [func, d.name, *d.classes]):
            continue
        if not named:
            continue
        if not a.guessed and any(GUESS.search(d.comment) for d in named):
            left["the comment says the name is a guess"].append(f"{func} {named[0].name}")
        elif func not in matched:
            left["doesn't match yet"].append(f"{func} {named[0].name}")
        else:
            wanted[func] = named

    taken = {l.split(" = ")[0] for l in rename.SYMBOLS.read_text().split("\n") if " = " in l}
    refused = {n for names in rename.rejected().values() for n in names}
    units = collections.defaultdict(list)
    for func in wanted:
        units[owner[func]].append(func)
    new = {}
    with tempfile.TemporaryDirectory(dir="/dev/shm", prefix="unlabel.") as tmp:
        tree = f"{tmp}/t"
        copy_tree(tree)
        changes = collections.defaultdict(list)
        for ds in wanted.values():
            for d in ds:
                changes[d.path.relative_to(ROOT)].append((d.start, d.end, ""))
        edit(tree, changes)

        def one(unit):
            before = functions(ROOT / f"build/GNOE78/src/{unit}.o")
            after, log = build(tree, unit, ())
            return unit, before, after, log

        with ThreadPoolExecutor(a.j) as ex:
            for unit, before, after, log in ex.map(one, sorted(units)):
                # Copies of a template's or inline's function that another unit owns.
                known = {n for n, _ in before}
                after = [x for x in after if x[0] in known or x[0] not in taken]
                if [s for _, s in before] != [s for _, s in after]:
                    why = "the unit doesn't compile without the labels" if log else \
                        f"the unit has other functions without the labels ({len(before)} -> {len(after)})"
                    left[why].append(f"{unit}: {' '.join(units[unit])} {log}")
                    continue
                for (old, _), (name, _) in zip(before, after):
                    if old in wanted and name != old:
                        new[old] = name

    used = collections.Counter(new.values())
    for func, name in sorted(new.items()):
        if name in taken or name in refused or used[name] > 1:
            left["another symbol has the name, or it was rejected"].append(f"{func} {name}")
            del new[func]

    def makes(d, name):
        """Whether this declaration without its label gives the mangled name."""
        if not d.classes:
            return re.match(rf"{re.escape(d.name)}__F|{re.escape(d.name)}$", name) is not None
        owner = f"{len(d.classes[-1])}{d.classes[-1]}"  # not the class of a parameter
        return re.match(rf"(?:{re.escape(d.name)}__|__|_\._)C?(?:Q\d\w*?)?{re.escape(owner)}", name) is not None

    changes, strip, relabel = collections.defaultdict(list), 0, 0
    for func, name in new.items():
        for d in decls[func]:
            if d in wanted[func] and makes(d, name):
                changes[d.path.relative_to(ROOT)].append((d.start, d.end, ""))
                strip += 1
            else:
                changes[d.path.relative_to(ROOT)].append((d.start, d.end, f' __asm__("{name}")'))
                relabel += 1
    print(f"{len(new)} functions get a name ({strip} labels go, {relabel} change)")
    for why, xs in left.items():
        print(f"left alone, {why}: {len(xs)}")
        if a.v:
            print("\n".join("  " + x for x in xs))
    if not a.apply:
        for func, name in sorted(new.items())[:None if a.v else 15]:
            print(f"  {func} -> {name}")
        return
    edit(ROOT, changes)
    lines = rename.SYMBOLS.read_text().split("\n")
    lines = [re.sub(r"^(fn_[0-9A-F]{8})(?= = )", lambda m: new.get(m[1], m[1]), l) for l in lines]
    rename.SYMBOLS.write_text("\n".join(lines))
    print("symbols.txt and the declarations are changed; run: python3 configure.py && ninja")


if __name__ == "__main__":
    main()
