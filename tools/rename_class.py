#!/usr/bin/env python3
"""Rename classes everywhere at once: source, headers, symbols, docs and logs.

Usage: tools/rename_class.py OLD=NEW [OLD=NEW ...] [--apply]

For each class: the word in src/, include/, docs/ (not docs/archive), CLAUDE.md and README.md; the
macros made from its name (GAME_OLD_H, OLD_DEFINE_INLINES); the files
include/*/OLD.h and src/*/OLD.cpp, with every #include and the unit's lines in
configure.py and the configuration; and its length-prefixed form in the
mangled names of symbols.txt and attempts.tsv (12TUnk80135134 ->
14ACameraManager), which covers methods, vtables, statics, template arguments
and argument types. Refuses a NEW that is already a class, struct, enum or
typedef in the source, and names that would exist twice in symbols.txt.

Only for a class whose own code proves the name (CLAUDE.md, "Evidence-based
naming"). Afterwards: python3 configure.py && ninja, tools/check_link.py and
tools/report_diff.py. A name is part of what GCC hashes, so a rename can change
the code of a function: the build check matters.
"""
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MANGLED = ["config/GNOE78/symbols.txt", "config/GNOE78/attempts.tsv", "config/GNOE78/config.yml"]
UNITS = ["configure.py", "config/GNOE78/splits.txt", "config/GNOE78/attempts.tsv", "config/GNOE78/class_stubs.txt"]


def main():
    args = sys.argv[1:]
    apply = "--apply" in args
    pairs = dict(a.split("=") for a in args if "=" in a)
    if not pairs:
        sys.exit(__doc__)
    files = subprocess.run(["git", "ls-files", "src", "include", "docs", ":!docs/archive", "CLAUDE.md", "README.md"], cwd=ROOT,
                           capture_output=True, text=True, check=True).stdout.split()
    texts = {f: (ROOT / f).read_text(errors="surrogateescape") for f in files}
    code = "\n".join(re.sub(r"//[^\n]*", "", t) for f, t in texts.items() if f.endswith((".h", ".cpp")))
    classes = set(re.findall(r"\b(?:class|struct|union)\s+(\w+)", code))
    taken = classes | set(re.findall(r"\benum\s+(\w+)", code)) | set(re.findall(r"\btypedef\b[^;]*\b(\w+);", code))
    for old, new in pairs.items():
        if not re.fullmatch(r"[A-Za-z_]\w*", new):
            sys.exit(f"{new!r} isn't a class name")
        if old not in classes:
            sys.exit(f"no class {old}")
        if new in taken:
            sys.exit(f"{new} is already in the source")
    if len(set(pairs.values())) != len(pairs):
        sys.exit("two classes with one new name")

    word = re.compile(r"\b(" + "|".join(sorted(map(re.escape, pairs), key=len, reverse=True)) + r")(?=\b|_[A-Z])")
    upper = {o.upper(): n.upper() for o, n in pairs.items()}
    macro = re.compile(r"(?<![A-Z0-9])(" + "|".join(sorted(map(re.escape, upper), key=len, reverse=True)) +
                       r")(?=_H\b|_DEFINE|_[A-Z])")
    # In a template's name GCC puts a _ between a name that ends in a digit and
    # the next length (12TUnk7F0BE9A4_8Iterator, but 18AGndMotorComponent8Iterator).
    mangled = re.compile("(" + "|".join(f"{len(o)}{re.escape(o)}" for o in sorted(pairs, key=len, reverse=True)) +
                         r")(_(?=\d))?")
    as_mangled = {f"{len(o)}{o}": f"{len(n)}{n}" for o, n in pairs.items()}

    def to_new(m):
        new = as_mangled[m[1]]
        return new + ("_" if m[2] and new[-1].isdigit() else "")

    changed, moved, count = {}, {}, Counter()
    for f, t in texts.items():
        new = macro.sub(lambda m: upper[m[1]], t)
        # Mangled names in __asm__ labels and comments, before the words.
        new = mangled.sub(to_new, new)
        new = word.sub(lambda m: pairs[m[1]], new)
        if new != t:
            changed[f] = new
            count["source files"] += 1
        p = Path(f)
        if p.suffix in (".h", ".cpp") and p.stem in pairs:
            moved[f] = str(p.with_name(pairs[p.stem] + p.suffix))
    for f in MANGLED:
        t = (ROOT / f).read_text(errors="surrogateescape")
        lines = t.split("\n")
        out = [mangled.sub(to_new, l) for l in lines]
        count[f] = sum(a != b for a, b in zip(lines, out))
        if f.endswith("symbols.txt"):
            # Two different names that become one. (A template's vtable can be in
            # the original twice, under one name.)
            was = defaultdict(set)
            for x, y in zip(lines, out):
                if " = " in x and "scope:local" not in x:
                    was[y.split(" = ")[0]].add(x.split(" = ")[0])
            twice = [n for n, olds in was.items() if len(olds) > 1]
            if twice:
                sys.exit(f"would exist twice in symbols.txt: {twice[:5]}")
        changed[f] = "\n".join(out)
    unit = re.compile(r"\b(game|toshi)/(" + "|".join(p.stem for p in map(Path, moved) if p.suffix == ".cpp") + r")(?=\.cpp|\b)")
    if any(f.endswith(".cpp") for f in moved):
        for f in UNITS:
            t = changed.get(f) or (ROOT / f).read_text(errors="surrogateescape")
            changed[f] = unit.sub(lambda m: f"{m[1]}/{pairs[m[2]]}", t)
    for f, to in moved.items():
        if (ROOT / to).exists():
            sys.exit(f"{to} exists")
    print(f"{len(pairs)} classes: " + ", ".join(f"{c} {k}" for k, c in count.items()) + f", {len(moved)} files renamed")
    if not apply:
        return
    for f, t in changed.items():
        (ROOT / f).write_text(t, errors="surrogateescape")
    for f, to in moved.items():
        subprocess.run(["git", "mv", f, to], cwd=ROOT, check=True)


if __name__ == "__main__":
    main()
