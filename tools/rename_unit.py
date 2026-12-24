#!/usr/bin/env python3
"""Rename source files (units): the .cpp, configure.py, splits, logs, docs and comments.

Usage: tools/rename_unit.py OLD=NEW [OLD=NEW ...] [--from FILE] [--apply]

OLD and NEW are file names without folder and ending (Unk7F119B44=ABubbleStreams);
the file (and a header of that name) stays in its folder. FILE holds pairs, # starts a comment. Changed are
`game/OLD`, `OLD.cpp`, `OLD.o` and `OLD.md` wherever they stand in tracked text
files, and the unit column of attempts.tsv. A function that has the file's
address as its name (Unk7F163754__Fi) stays.

Refuses a NEW that is already a source file, whatever its folder or case. Then run
`python3 configure.py && ninja` and tools/check_link.py.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TEXT = {".cpp", ".h", ".py", ".md", ".txt", ".tsv", ".json", ".sh", ".yml", ".html"}


def main():
    args = sys.argv[1:]
    apply = "--apply" in args
    if "--from" in args:
        args += re.sub(r"#[^\n]*", "", Path(args[args.index("--from") + 1]).read_text()).split()
    pairs = dict(a.split("=") for a in args if re.fullmatch(r"\w+=\w+", a))
    if not pairs:
        sys.exit(__doc__)
    tracked = [Path(f) for f in subprocess.run(["git", "ls-files"], cwd=ROOT, capture_output=True, text=True,
                                               check=True).stdout.split("\n") if f]
    sources = {p.stem: p for p in tracked if p.suffix == ".cpp" and p.parts[0] == "src"}
    taken = {s.lower() for s in sources if s not in pairs}
    for old, new in pairs.items():
        if old not in sources:
            sys.exit(f"no source file {old}.cpp")
        if new.lower() in taken:
            sys.exit(f"{new} is taken ({old})")
        taken.add(new.lower())
    words = "|".join(sorted(map(re.escape, pairs), key=len, reverse=True))
    unit = re.compile(rf"(?<![\w])((?:game|toshi)[/_])({words})(?!\w)|(?<!\w)()({words})(?=\.(?:cpp|o|md)\b)")
    column = re.compile(rf"(?m)^([^\t\n]+\t)({words})(?=\t)")
    changed = {}
    for p in tracked:
        if p.suffix not in TEXT or not (ROOT / p).is_file():
            continue
        text = (ROOT / p).read_text(errors="surrogateescape")
        new = unit.sub(lambda m: (m[1] or "") + pairs[m[2] or m[4]], text)
        if p.name == "attempts.tsv":
            new = column.sub(lambda m: m[1] + pairs[m[2]], new)
        if new != text:
            changed[p] = new
    moves = [(p, p.with_name(pairs[p.stem] + p.suffix)) for p in tracked
             if p.stem in pairs and (p.suffix == ".cpp" and p.parts[0] == "src" or p.parts[0] == "include" or
                                      p.parts[:2] == ("docs", "units"))]
    print(f"{len(pairs)} units: {len(moves)} files renamed, {len(changed)} files changed")
    if apply:
        for p, text in changed.items():
            (ROOT / p).write_text(text, errors="surrogateescape")
        for a, b in moves:
            subprocess.run(["git", "mv", str(a), str(b)], cwd=ROOT, check=True)


if __name__ == "__main__":
    main()
