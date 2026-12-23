#!/usr/bin/env python3
"""Find twins of functions in the sister game (Nicktoons: Battle for Volcano
Island), which has the same engine and compiler.

Usage: tools/twins.py [FUNC...] [--min 0.5] [--top N] [--diff] [--reg]

Without FUNC: every function in src/game and src/toshi that objdiff doesn't
count as matching. Prints, for each, the closest sister functions with the
similarity of their instructions (registers, branch targets and stack offsets
ignored), both sizes and stack frames, and how well the sister repo's source
matches. A twin that already matches there is source to copy; one that doesn't
is a second compilation of nearly the same source, which shows what a strange
spot in ours really is. --diff prints the instruction diff against the best
twin (--reg keeps registers and stack offsets in it).

Reads both repos' build/*/asm and report.json, and changes nothing.
The sister repo's path: $SISTER_REPO (default ../Nicktoons_BFVI_Decomp).
"""
import argparse
import difflib
import json
import os
import re
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SISTER = Path(os.environ.get("SISTER_REPO", ROOT.parent / "Nicktoons_BFVI_Decomp"))
MIDDLEWARE = ("game/Unk7F2465C0", "game/Unk7F25E5D8")  # OPCODE and Ice: out of scope
INSN = re.compile(r"^/\* ([0-9A-F]{8}) [0-9A-F]{8}  (?:[0-9A-F]{2} ){4}\*/\t(.*)")


def shape(text):
    """An instruction without registers, targets and stack offsets."""
    op, _, args = text.partition(" ")
    if op.startswith("b"):
        return op
    if "@" in args:
        return op + " SYM"
    if "(r1)" in args or re.match(r"r\d+, r1, ", args):
        return op + " STACK"
    return op + " " + re.sub(r"\b[rf]\d+\b", "R", args)


def functions(build):
    """{name: (unit, [instruction text])} for all code in build/asm."""
    out = {}
    for path in sorted((build / "asm").rglob("*.s")):
        unit = str(path.relative_to(build / "asm"))[:-2]
        name = None
        for line in path.read_text(errors="replace").splitlines():
            if line.startswith(".fn "):
                name = line[4:].split(",")[0].strip().strip('"')
                body = []
            elif line.startswith(".endfn") and name:
                out[name] = (unit, body)
                name = None
            elif name:
                m = INSN.match(line)
                if m:
                    body.append(m.group(2).strip())
    return out


def matches(report):
    """{function: match %} from an objdiff report."""
    out = {}
    for unit in json.loads(report.read_text())["units"]:
        for fn in unit.get("functions", []):
            out[fn["name"]] = (unit["name"].split("/", 1)[-1],
                               float(fn.get("fuzzy_match_percent", 0)))
    return out


def grams(shapes):
    return Counter(zip(shapes, shapes[1:], shapes[2:]))


def frame(body):
    for text in body[:12]:
        m = re.match(r"stwu r1, -(0x[0-9A-F]+)\(r1\)", text)
        if m:
            return int(m.group(1), 16)
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", nargs="*")
    ap.add_argument("--min", type=float, default=0.5, help="lowest similarity to list")
    ap.add_argument("--top", type=int, default=1, help="twins to list per function")
    ap.add_argument("--diff", action="store_true")
    ap.add_argument("--reg", action="store_true")
    args = ap.parse_args()

    ours_build = ROOT / "build/GNOE78"
    ours, theirs = functions(ours_build), functions(SISTER / "build/GU6E78")
    ours_pct = matches(ours_build / "report.json")
    theirs_pct = matches(SISTER / "build/GU6E78/report.json")
    todo = args.func or [n for n, (unit, pct) in ours_pct.items()
                         if pct < 100 and unit.startswith(("game/", "toshi/"))
                         and unit not in MIDDLEWARE]

    index = {}
    where = defaultdict(list)
    for name, (_, body) in theirs.items():
        if len(body) < 8:
            continue
        index[name] = g = grams([shape(t) for t in body])
        for key in g:
            where[key].append(name)

    rows = []
    for name in todo:
        if name not in ours:
            print(f"{name}: not in our asm")
            continue
        unit, body = ours[name]
        shapes = [shape(t) for t in body]
        g = grams(shapes)
        common = Counter()
        for key, n in g.items():
            if len(where[key]) < 400:
                for other in where[key]:
                    common[other] += min(n, index[other][key])
        best = []
        for other, n in common.most_common(12):
            score = difflib.SequenceMatcher(
                None, shapes, [shape(t) for t in theirs[other][1]], autojunk=False).ratio()
            best.append((score, other))
        best.sort(reverse=True)
        for score, other in best[:args.top]:
            if score >= args.min:
                rows.append((score, name, unit, body, other))

    rows.sort(key=lambda r: -r[0])
    for score, name, unit, body, other in rows:
        ounit, obody = theirs[other]
        print(f"{score:.3f} {unit} {name} {ours_pct.get(name, ('', 0))[1]:.1f}% "
              f"{len(body) * 4}B frame {frame(body):#x}  <->  {ounit} {other} "
              f"{theirs_pct.get(other, ('', 0))[1]:.1f}% {len(obody) * 4}B frame {frame(obody):#x}")
        if args.diff:
            norm = (lambda t: re.sub(r"\.L_\w+", "L", t)) if args.reg else shape
            for line in list(difflib.unified_diff([norm(t) for t in body],
                                                  [norm(t) for t in obody],
                                                  "ours", "sister", lineterm="", n=2))[2:]:
                print("   ", line)


if __name__ == "__main__":
    main()
