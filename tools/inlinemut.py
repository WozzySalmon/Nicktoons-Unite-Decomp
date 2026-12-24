#!/usr/bin/env python3
"""Try small rewrites of the inline functions in the headers a function uses.

Usage: tools/inlinemut.py UNIT FUNC [--depth N] [--from FILE] [-j JOBS] [--only TEXT] [--save DIR]
       tools/inlinemut.py --all [--seconds N]   every unfinished function

A function can differ because an inline it calls is written differently in the
original (an iterator's comparison, a setter's order, a parameter by value).
tools/mutate.py rewrites the function itself; this makes the same rewrites in
the bodies of the inline functions of the headers it includes, one at a time,
and these besides:

  stmts   two neighbouring statements exchanged
  byval   a `const T &` parameter by value, `byref` the reverse
  bool    a TBOOL result as a real bool, and the reverse
  tests   `if (p)` as `if (p != TNULL)`, `a != b` turned round

Which inlines: those whose name is in the function's text, then those named in
their bodies (--depth steps, default 2), and the operators, constructors and
destructors of the classes these belong to. Nothing in the repo changes. A
"MATCH" is only right when the header's other users stay matched: make the
change and run ninja and tools/report_diff.py. tools/headermut.py adds and
removes whole members (an empty destructor, a copy constructor).
"""
import argparse
import json
import re
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mutate as M  # noqa: E402

ROOT = M.ROOT
NAME = r"(?:~?[A-Za-z_]\w*|operator\s*(?:\(\)|\[\]|[^\s\w(]+|[\w:]+(?: ?[*&])*))"
DEF = re.compile(r"(?<![\w.>])(" + NAME + r")\(([^(){};]*(?:\([^(){};]*\)[^(){};]*)*)\)(\s*const)?(\s*:\s*[^;{}]*?)?\s*\{")
NOT = {"if", "for", "while", "switch", "return", "sizeof", "defined", "delete", "new", "catch", "else"}
WORDS = re.compile(r"[A-Za-z_]\w*")


def headers_of(text):
    """The project's headers a source includes, in the order they are read."""
    found, out = set(), []

    def follow(t):
        for h in re.findall(r'^#include "([^"]+)"', t, re.M):
            p = ROOT / "include" / h
            if h in found or not p.exists():
                continue
            found.add(h)
            x = p.read_text()
            follow(x)
            out.append((h, x))

    follow(text)
    return out


class Def:
    def __init__(self, header, text, m, cls, end):
        self.header, self.text, self.name, self.cls = header, text, m[1], cls
        self.sig, self.args, self.body = (m.start(), m.end() - 1), m.span(2), (m.end(), end)


def defs_of(header, text):
    t = M.blank(text)
    p, out = M.Parser(t), []
    classes = []
    for m in re.finditer(r"\b(?:class|struct)\s+(\w+)[^;{}()]*\{", t):
        try:
            classes.append((m.end() - 1, p.close(m.end() - 1), m[1]))
        except IndexError:
            pass
    at = 0
    for m in DEF.finditer(t):
        if m[1] in NOT or m.start() < at or t[: m.start()].rstrip()[-1:] in ("=", ",", "(", "#"):
            continue
        try:
            end = p.close(m.end() - 1)
        except IndexError:
            continue
        inside = [c for c in classes if c[0] < m.start() < c[1]]
        cls = max(inside)[2] if inside else ""
        if not cls and (q := re.search(r"(\w+)(?:<[^<>]*>)?::(?:\w+::)*$", t[: m.start()])):
            cls = q[1]
        out.append(Def(header, text, m, cls, end))
        at = end
    return out


def reach(body, defs, depth):
    """The definitions a function's text can call, by name."""
    names, used, classes = set(WORDS.findall(M.blank(body))), [], set()
    for _ in range(depth):
        new = [d for d in defs if d not in used
               and (d.name in names or (d.cls and (d.name.startswith("operator") or d.name.strip("~") == d.cls)
                                        and (d.cls in names or (d.header, d.cls) in classes)))]
        if not new:
            break
        used += new
        for d in new:
            names |= set(WORDS.findall(M.blank(d.text[d.body[0]:d.body[1]])))
            classes |= {(d.header, x.cls) for x in defs if x.header == d.header and x.cls and x.cls in ("Iterator", d.cls)}
    return used


def rewrites(d):
    """(label, whole new header text) of each rewrite of one inline function."""
    a, b = d.body
    src, out = d.text[a:b], []
    tag = f"{d.header.split('/')[-1]} {d.cls + '::' if d.cls else ''}{d.name}"
    put = lambda label, body: out.append((f"{tag}: {label}", d.text[:a] + body + d.text[b:]))
    if src.strip():
        try:
            mut = M.Mutator(src)
            for label, edits in mut.run():
                if re.search(r"\bMut", "".join(x for _, _, x in edits)):
                    continue
                if (n := M.apply(src, edits)) and n != src:
                    put(label, n)
            for block in mut.lists():
                for x, y in zip(block, block[1:]):
                    if "label" in (x.kind, y.kind) or mut.t[x.start:].startswith("return"):
                        continue
                    put(f"stmts {src[x.start:x.end][:24]!r}", src[:x.start] + src[y.start:y.end] + src[x.end:y.start] + src[x.start:x.end] + src[y.end:])
        except (IndexError, ValueError):
            pass
        for m in re.finditer(r"if \((!?)([\w.>-]+(?:\(\))?)\)", src):
            put(f"tests {m[2]}", src[: m.start()] + f"if ({m[2]} {'==' if m[1] else '!='} TNULL)" + src[m.end():])
        for m in re.finditer(r"([\w.>-]+(?:\(\))?) (==|!=) ([\w.>-]+(?:\(\))?)", src):
            put(f"tests turn {m[0]}", src[: m.start()] + f"{m[3]} {m[2]} {m[1]}" + src[m.end():])
    s, e = d.args
    sig = lambda label, x, y, new: out.append((f"{tag}: {label}", d.text[:x] + new + d.text[y:]))
    for m in re.finditer(r"const ([\w:]+(?:<[^<>]*>)?) &(\w+)", d.text[s:e]):
        sig(f"byval {m[2]}", s + m.start(), s + m.end(), f"{m[1]} {m[2]}")
    for m in re.finditer(r"(?:(?<=^)|(?<=, ))([A-Z][\w:]*) (\w+)(?=,|$)", d.text[s:e]):
        sig(f"byref {m[2]}", s + m.start(), s + m.end(), f"const {m[1]} &{m[2]}")
    ls = max(d.text.rfind("\n", 0, d.sig[0]), d.text.rfind(";", 0, d.sig[0])) + 1
    for x, y in (("TBOOL ", "bool "), ("bool ", "TBOOL ")):
        if (k := d.text.find(x, ls, d.sig[0])) >= 0:
            sig("bool", k, k + len(x), y)
    return out


def score(r):
    return 0 if r[3] else 1 + r[2] + 20 * (r[0] + r[1])


def run(unit, func, a, seconds=None):
    path = Path(a.start) if a.start else ROOT / f"src/{unit}.cpp"
    text = path.read_text()
    start = M.find_start(unit, func)
    if start is None:
        return print(f"skip   {unit} {func}: definition not found")
    if a.start:
        line = (ROOT / f"src/{unit}.cpp").read_text()[start:].split("\n", 1)[0]
        start = text.index(line)
    begin = M.blank(text).index("{", start) + 1
    end = text.index("\n}\n", begin)
    small = M.trim(text, begin, end)
    heads = [(h, x) for h, x in headers_of(text) if "#pragma interface" not in x and "#ifndef" in x]
    defs = [d for h, x in heads for d in defs_of(h, x)]
    used = reach(text[begin:end], defs, a.depth)
    plain = {h: x + "\n" + small for h, x in heads if any(d.header == h for d in used)}
    base, short, *each = M.sweep(unit, func, [text, small, *plain.values()], a.j)
    if base is None:
        return print(f"skip   {unit} {func}: doesn't compile")
    if short != base:
        plain = {h: x + "\n" + text for h, x in heads if h in plain}
        each = M.sweep(unit, func, list(plain.values()), a.j)
    own = dict(zip(plain, each))
    tail = small if short == base else text
    seen, todo = set(), []
    for d in used:
        if not own.get(d.header) or own[d.header][3]:
            continue
        for label, new in rewrites(d):
            if new not in seen and a.only in label:
                seen.add(new)
                todo.append((label, d.header, new))
    t0, hits, n = time.time(), [], 0
    for k in range(0, len(todo), 120):
        if seconds and time.time() - t0 > seconds:
            break
        part = todo[k:k + 120]
        for (label, h, new), r in zip(part, M.sweep(unit, func, [x + "\n" + tail for _, _, x in part], a.j)):
            n += 1
            if r and score(r) < score(own[h]):
                hits.append((score(r), r, own[h], label, h, new))
    hits.sort(key=lambda x: x[0])
    print(f"{'MATCH ' if hits and hits[0][0] == 0 else 'better' if hits else 'same  '} {unit} {func}: {base[:3]}, {n} of {len(todo)} tries, {len(used)} inlines")
    shown = set()
    for sc, r, o, label, h, new in hits:
        if r in shown and sc:
            continue
        shown.add(r)
        print(f"       {o[:3]} -> {r[:3]}{' VERIFIED' if r[3] else ''}  {label}")
        if len(shown) >= 6:
            break
    if a.save and hits:
        Path(a.save).mkdir(parents=True, exist_ok=True)
        (Path(a.save) / f"{func[:60]}.h").write_text(hits[0][5])
    sys.stdout.flush()


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit", nargs="?")
    ap.add_argument("func", nargs="?")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--depth", type=int, default=2)
    ap.add_argument("--from", dest="start")
    ap.add_argument("--only", default="")
    ap.add_argument("--save")
    ap.add_argument("--seconds", type=float, default=60, help="with --all: most time for one function")
    ap.add_argument("-j", type=int, default=16)
    a = ap.parse_args()
    if not a.all:
        return run(a.unit, a.func, a)
    for u in json.loads((ROOT / "build/GNOE78/report.json").read_text())["units"]:
        unit = u["name"].replace("main_vm/", "")
        if (ROOT / f"src/{unit}.cpp").exists():
            for f in u.get("functions", []):
                if f.get("fuzzy_match_percent", 0) < 100:
                    run(unit, f["name"], a, a.seconds)


if __name__ == "__main__":
    main()
