#!/usr/bin/env python3
"""Rename numbered functions (Unk5, Unk145) of a class and every class derived from it.

Usage: tools/rename_slot.py [CLASS.OLD=NEW ...] [--from FILE] [--apply] [--fix NINJA_LOG]

tools/rename_method.py can't do these: Unk5 is a different function in each
class family. For each pair this changes, in CLASS and all classes that
inherit from it: the declarations, the definitions, calls without an object
inside their functions, CLASS::OLD, and the mangled names in symbols.txt,
attempts.tsv and __asm__ labels.

Calls through a pointer (p->Unk5()) don't show the class, so the compiler
finds them: run ninja -k 0 with its output in a file, then --fix FILE with the
same pairs renames the calls it complained about. FILE of --from holds one
pair a line; # starts a comment.

Warns when a class of the family already has a NEW (it would become the same
function, or hide it). Only for a function whose own code proves the name.
"""
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MANGLED = ["config/GNOE78/symbols.txt", "config/GNOE78/attempts.tsv", "config/GNOE78/config.yml"]
CLASS = re.compile(r"^(?:class|struct)\s+(\w+)\s*(?::([^{;]*))?\{", re.M)


def blank(text):
    """The same text with comments and strings blanked, so braces can be counted."""
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',
                  lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.S)


def close(code, start):
    depth = 0
    for m in re.finditer(r"[{}]", code[start:]):
        depth += 1 if m[0] == "{" else -1
        if not depth:
            return start + m.end()
    return len(code)


def regions(text):
    """(class, start, end) of each class body and each member function (its header too)."""
    code = blank(text)
    for m in CLASS.finditer(code):
        yield m[1], m.end(), close(code, m.end() - 1)
    for m in re.finditer(r"^(?![\s#}/])[^;{}]*?\b(\w+)::~?\w+\s*\([^;{}]*\{", code, re.M):
        yield m[1], m.start(), close(code, m.end() - 1)


def main():
    args = sys.argv[1:]
    if "--from" in args:
        args += re.sub(r"#[^\n]*", "", Path(args[args.index("--from") + 1]).read_text()).split()
    pairs = defaultdict(dict)
    for a in args:
        m = re.fullmatch(r"(\w+)\.(\w+)=(\w+)", a)
        if m:
            pairs[m[1]][m[2]] = m[3]
    if not pairs:
        sys.exit(__doc__)
    files = subprocess.run(["git", "ls-files", "-c", "-o", "--exclude-standard", "src", "include"], cwd=ROOT,
                           capture_output=True, text=True, check=True).stdout.split() + MANGLED
    texts = {f: (ROOT / f).read_text(errors="surrogateescape") for f in files}
    code = [f for f in files if f.endswith((".h", ".cpp"))]
    bases, bodies = defaultdict(set), defaultdict(str)
    for f in code:
        clean = blank(texts[f])
        for m in CLASS.finditer(clean):
            bases[m[1]] |= set(re.findall(r"(?:public|protected|private|virtual)\s+(?:virtual\s+)?(\w+)", m[2] or ""))
            bodies[m[1]] += clean[m.end():close(clean, m.end() - 1)]

    def ancestors(c, seen=()):
        for b in bases[c] - set(seen):
            seen = ancestors(b, (*seen, b))
        return seen

    names = {}  # class -> {old: new}
    for c in list(bodies):
        up = (c, *ancestors(c))
        got = {}
        for root in up:
            for old, new in pairs.get(root, {}).items():
                if got.setdefault(old, new) != new:
                    print(f"{c}::{old}: two names, {got[old]} and {new}")
        if got:
            names[c] = got
            for old, new in got.items():
                clash = [u for u in up if re.search(rf"\b{new}\s*\(", bodies[u])]
                if clash:
                    print(f"{c}::{old}: {', '.join(clash)} already has {new}")
    for root in pairs:
        if root not in bodies:
            sys.exit(f"no class {root}")

    if "--fix" in args:
        fixed = set()
        log = Path(args[args.index("--fix") + 1]).read_text(errors="replace")
        for f, line, msg in re.findall(r"^((?:src|include)/\S+?):(\d+): (.*)$", log, re.M):
            m = re.search(r"[`']?(\w+)::(\w+) \(", msg) or re.search(r"has no member named", msg)
            hit = re.search(r"(?:struct|class) (\w+)' has no member named `(\w+)'", msg) or \
                re.search(r"no matching function for call to `(\w+)::(\w+) ", msg)
            new = hit and names.get(hit[1], {}).get(hit[2])
            if not new or (f, line, hit[2]) in fixed:
                continue
            fixed.add((f, line, hit[2]))
            rows = texts[f].split("\n")
            # A call over several lines is reported at its last line.
            for i in range(int(line) - 1, max(int(line) - 6, -1), -1):
                done = re.sub(rf"((?:->|\.)\s*){hit[2]}\b(?=\s*\()", rf"\g<1>{new}", rows[i])
                if done != rows[i]:
                    rows[i] = done
                    break
            else:
                print(f"{f}:{line}: {hit[1]}::{hit[2]} not found")
            texts[f] = "\n".join(rows)
        print(f"{len(fixed)} calls fixed")
    else:
        olds = "|".join(sorted({o for p in pairs.values() for o in p}, key=len, reverse=True))
        mangled = re.compile(rf"(?<![A-Za-z0-9])({olds})__(C?)(\d+)(?=[A-Za-z_])")
        qualified = re.compile(rf"\b(\w+)::({olds})\b")
        plain = re.compile(rf"(?<![\w.:])(?<!->)({olds})\b(?!__)")

        def fix_mangled(m):
            cls = m.string[m.end():m.end() + int(m[3])]
            return f"{names.get(cls, {}).get(m[1], m[1])}__{m[2]}{m[3]}"

        for f in files:
            t = texts[f]
            if f in code:
                edits = {}
                for cls, a, b in regions(t):
                    if cls in names:
                        for m in plain.finditer(t, a, b):
                            if m[1] in names[cls]:
                                edits[m.start()] = (m.end(), names[cls][m[1]])
                for a in sorted(edits, reverse=True):
                    t = t[:a] + edits[a][1] + t[edits[a][0]:]
                t = qualified.sub(lambda m: f"{m[1]}::{names.get(m[1], {}).get(m[2], m[2])}", t)
            texts[f] = mangled.sub(fix_mangled, t)
    changed = [f for f in files if texts[f] != (ROOT / f).read_text(errors="surrogateescape")]
    print(f"{len(names)} classes, {len(changed)} files" + ("" if "--apply" in args or "--fix" in args else " (nothing written: --apply)"))
    if "--apply" in args or "--fix" in args:
        for f in changed:
            (ROOT / f).write_text(texts[f], errors="surrogateescape")


main()
