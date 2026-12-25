#!/usr/bin/env python3
"""Rename functions everywhere at once: source, headers, symbols, docs and logs.

Usage: tools/rename_method.py [CLASS::]OLD=NEW ... [--from FILE] [--apply]

OLD is a name with an address in it (Unk7F00A198), so it is one function (and
its overrides) wherever it stands: calls, declarations, comments, __asm__
labels, and the mangled names in symbols.txt and attempts.tsv. File names made
from the same address (game/Unk7F00A754, Unk7F00A754.cpp) stay. The class is
only checked. FILE holds one pair a line; # starts a comment.

Refuses an OLD that isn't in the source or has no address, and a NEW that would
make one symbol out of two. Says when the class already has a NEW with other
arguments. Not checked: a derived class that would then hide or override a
base's method (the build shows it).

Only for a function whose own code proves the name (CLAUDE.md, "Evidence-based
naming"). Afterwards: tools/unlabel.py --apply, ninja, tools/check_link.py and
tools/report_diff.py.
"""
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MANGLED = ["config/GNOE78/symbols.txt", "config/GNOE78/attempts.tsv", "config/GNOE78/config.yml"]


def main():
    args = sys.argv[1:]
    apply = "--apply" in args
    if "--from" in args:
        args += re.sub(r"#[^\n]*", "", Path(args[args.index("--from") + 1]).read_text()).split()
    pairs, owner = {}, {}
    for a in args:
        m = re.fullmatch(r"(?:(\w+)::)?(\w+)=(\w+)", a)
        if m:
            if pairs.get(m[2], m[3]) != m[3]:
                sys.exit(f"{m[2]} gets two names")
            pairs[m[2]], owner[m[2]] = m[3], m[1]
    if not pairs:
        sys.exit(__doc__)
    files = subprocess.run(["git", "ls-files", "src", "include", "docs", ":!docs/archive", "CLAUDE.md"], cwd=ROOT,
                           capture_output=True, text=True, check=True).stdout.split() + MANGLED
    texts = {f: (ROOT / f).read_text(errors="surrogateescape") for f in files}
    code = "\n".join(t for f, t in texts.items() if f.endswith((".h", ".cpp")))
    symbols = texts[MANGLED[0]]
    for old, cls in owner.items():
        if not re.search(r"[78][0F][0-9A-F]{6}", old):
            sys.exit(f"{old} has no address in it: it may be more than one function")
        if not re.search(rf"\b{old}\b", code):
            sys.exit(f"{old} isn't in the source")
        if cls and not re.search(rf"\b{cls}::{old}\b|^{old}__C?{len(cls)}{cls}", code + "\n" + symbols, re.M):
            sys.exit(f"{old} isn't a method of {cls}")

    word = re.compile(r"(?<![A-Za-z0-9_/])(" + "|".join(map(re.escape, pairs)) + r")(?=__|(?![A-Za-z0-9_]))(?!\.(?:cpp|h|md|o)\b)")
    changed, count = {}, Counter()
    for f, t in texts.items():
        new, n = word.subn(lambda m: pairs[m[1]], t)
        if n:
            changed[f] = new
            count["symbols" if f == MANGLED[0] else "files"] += n if f == MANGLED[0] else 1
    was = defaultdict(set)
    for x, y in zip(symbols.split("\n"), changed.get(MANGLED[0], symbols).split("\n")):
        if " = " in x and "scope:local" not in x:
            was[y.split(" = ")[0]].add(x.split(" = ")[0])
    twice = [n for n, olds in was.items() if len(olds) > 1]
    if twice:
        sys.exit(f"would exist twice in symbols.txt: {twice[:5]}")
    for old, new in pairs.items():
        cls = owner[old] or "?"
        there = sorted(set(re.findall(rf"^{new}__(C?{len(cls)}{cls}\w*)", symbols, re.M)))
        if there:
            print(f"  {cls} already has a {new}: " + ", ".join(there[:6]))
    print(f"{len(pairs)} functions: " + ", ".join(f"{c} {k}" for k, c in count.items()))
    if apply:
        for f, t in changed.items():
            (ROOT / f).write_text(t, errors="surrogateescape")


if __name__ == "__main__":
    main()
