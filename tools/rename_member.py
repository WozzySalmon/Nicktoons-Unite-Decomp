#!/usr/bin/env python3
"""Rename members of classes, with the compiler finding their uses.

Usage: tools/rename_member.py CLASS::OLD=NEW [...] [--from FILE] [-n]

The same name (m_iUnk04) is in many classes, so text search can't rename it.
This renames the declaration, compiles the units, and at each error for the old
name puts the new one in, by the class that the compiler names there (or a base
of it), until everything compiles. All pairs are done together. CLASS may be
nested (A::B). FILE holds pairs, # starts a comment. Comments follow when the
file's old name belongs to one class only.

A line that uses the old name of two classes is done by the declarations of its
variables, or one use at a time. What can't be decided is listed, and nothing is written if anything is left. -n only
says what it would do. Then run ninja: names aren't in the game, so every unit
must still match.
"""
import os
import re
import subprocess
import sys
import time
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT)
sys.path.insert(0, str(ROOT / "tools"))
import fncmp  # noqa: E402

VERSION = fncmp.prodg_cc.game_version()
OUT = Path("/dev/shm/rename_member")
CLASS = re.compile(r"\b(?:class|struct|union)\s+(\w+)\s*(?::\s*([^{;]*))?\{")


def blank(text):
    """The text with comments and strings blanked, the same length."""
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.S)


def bodies(code):
    """[(open brace, close brace, full name, bases)] of the classes in blanked code."""
    out, stack, depth = [], [], 0
    heads = {m.end() - 1: m for m in CLASS.finditer(code)}
    for m in re.finditer(r"[{}]", code):
        if m[0] == "{":
            depth += 1
            h = heads.get(m.start())
            if h:
                stack.append((depth, m.start(), h[1], h[2] or ""))
        else:
            if stack and stack[-1][0] == depth:
                _, start, name, bases = stack.pop()
                full = "::".join([s[2] for s in stack] + [name])
                out.append((start, m.start(), full, [re.sub(r"<.*", "", b).split()[-1] for b in
                                                     re.sub(r"<[^<>]*>", "", bases).split(",") if b.split()]))
            depth -= 1
    return out


def compile_units(units):
    def one(unit):
        ok, log = fncmp.compile_src(unit, VERSION, [], str(OUT / (re.sub(r"\W", "_", unit) + ".o")), allow_fail=True)
        return unit, ok, str(log)
    with ThreadPoolExecutor(max(1, (os.cpu_count() or 4) - 4)) as pool:
        return list(pool.map(one, units))


class Renamer:
    def __init__(self, pairs):
        self.files = {str(p): p.read_text(errors="surrogateescape")
                      for d in ("src", "include") for p in sorted(Path(d).rglob("*")) if p.suffix in (".cpp", ".h")}
        self.before = dict(self.files)
        self.new = pairs  # (class, old) -> new
        self.bases = defaultdict(set)
        for f, t in self.files.items():
            for _, _, name, bases in bodies(blank(t)):
                self.bases[name] |= set(bases)
        self.problems, self.tried = [], defaultdict(set)

    def declare(self):
        where = defaultdict(list)
        for f, t in self.files.items():
            for start, end, name, _ in bodies(blank(t)):
                where[name].append((f, start, end))
        edits = defaultdict(list)
        for (cls, old), new in self.new.items():
            hits = []
            for f, a, b in where.get(cls, []):
                if f.startswith("src") and any(g.startswith("include") for g, _, _ in where[cls]):
                    continue  # a partial copy of a class that has a header
                code = blank(self.files[f])
                if re.search(rf"\b{new}\b", code[a:b]):
                    self.problems.append(f"{cls} already uses {new}")
                hits += [(f, m.start()) for m in re.finditer(rf"\b{old}\b(?=\s*(?:\[[^;\]]*\]\s*)*(?:__attribute__\s*\(\([^;]*\)\)\s*)?(?::\s*\d+\s*)?[;,])", code[a:b])
                         for m in [re.compile(rf"\b{old}\b").search(code, a + m.start())]
                         if re.fullmatch(r"\s*(?:\w+:(?!:)\s*)?(?!return\b)\w[\w:<>, *&]*",
                                         re.split(r"[;{}]", code[a:m.start()])[-1])]
            hits = sorted(set(hits))
            if len(hits) != 1:
                self.problems.append(f"{cls}::{old}: {len(hits)} declarations")
            else:
                edits[hits[0][0]].append((hits[0][1], old, new))
        for f, es in edits.items():
            t = self.files[f]
            for at, old, new in sorted(es, reverse=True):
                t = t[:at] + new + t[at + len(old):]
            self.files[f] = t

    def lookup(self, cls, old, seen=()):
        """The new name of `old` in a class (with or without its outer class) or its bases."""
        for c in [cls] + [k[0] for k in self.new if k[1] == old and k[0].endswith("::" + cls)]:
            if (c, old) in self.new:
                return self.new[c, old]
        if cls in seen:
            return None
        names = [cls] + [n for n in self.bases if n.endswith("::" + cls)]
        for b in {b for n in names for b in self.bases.get(n, ())}:
            found = self.lookup(b, old, (*seen, cls))
            if found:
                return found
        return None

    def errors(self, log):
        """(file, line, class, name, bare) from GCC 2.95's messages."""
        method = {}
        for line in log.replace(f"{ROOT}/", "").splitlines():
            m = re.match(r"(\S+?): (?:In|At) (?:method|function|static|copy|top)?.*?`(.*)'", line)
            if m:
                n = re.search(r"((?:\w+(?:<[^()]*>)?::)+)~?(?:operator\W+|\w+)\s*\(", m[2])
                method[m[1]] = re.sub(r"<.*?>", "", n[1][:-2]) if n else None
                continue
            m = re.match(r"(\S+?):(\d+): (.*)", line)
            if not m:
                continue
            f, n, text = str(Path(m[1])), int(m[2]), m[3]
            e = re.search(r"`(?:const )?(?:class |struct |union )?([\w:]+)(?:<.*>)?' has no (?:non-static )?member named `(\w+)'", text)
            if e:
                yield f, n, e[1], e[2], False
                continue
            e = re.search(r"class `([\w:]+)(?:<.*>)?' does not have any field named `(\w+)'", text)
            if e:
                yield f, n, e[1], e[2], True
                continue
            e = re.search(r"`(\w+)' undeclared", text)
            if e:
                yield f, n, method.get(m[1]), e[1], True

    def fix(self, f, line, cls, old, bare):
        new = self.lookup(cls, old) if cls else None
        swap = False
        if cls and not new:
            # A use that got another class's new name: give it this class's.
            for o in sorted({k[1] for k, v in self.new.items() if v == old}):
                new = self.lookup(cls, o) or o
                swap = new != old
                if swap:
                    break
        if not new or (cls and new == old):
            return False
        text = self.files.get(f)
        if text is None:
            return False
        code = blank(text)
        starts = [0] + [m.end() for m in re.finditer("\n", code)]
        if bare:
            # Every bare use in the function (or, inside a class, in the class).
            at = starts[min(line, len(starts)) - 1]
            inside = [(a, b) for a, b, name, _ in bodies(code) if a < at < b and name.split("::")[-1] == cls.split("::")[-1]]
            if inside:
                a, b = max(inside)
            else:
                a = max([m.start() for m in re.finditer(r"(?m)^[^\s#}/{:].*\(", code[:starts[min(line, len(starts) - 1)]])] or [0])
                e = re.compile(r"(?m)^\}").search(code, max(a, at))
                b = e.end() if e else len(code)
            use = re.compile(rf"(?<![\w.])(?<!->){old}\b|(?<=this->){old}\b")
            hits = {m.start() for m in use.finditer(code, a, b)}
            if not inside:  # GCC reports a name once: do the class's other methods too
                for m in re.finditer(rf"(?m)^[^\s#}}/{{][^\n;]*\b{cls.split('::')[-1]}::~?\w+\s*\(", code):
                    e = re.compile(r"(?m)^\}").search(code, m.start())
                    hits |= {h.start() for h in use.finditer(code, m.start(), e.end() if e else len(code))}
            hits = sorted(hits)
        else:
            use = re.compile(rf"(?:\.|->)\s*(?:\w+::)?({old})\b")
            hits, key = [], (f, line, cls, old)
            for n in [line, *range(line - 1, line - 15, -1), line + 1, line + 2]:  # a statement's error is at one of its lines
                if 1 <= n <= len(starts):
                    hits = [m.start(1) for m in use.finditer(code, starts[n - 1], starts[n] if n < len(starts) else len(code))]
                    if n != line and (key, n) in self.tried:
                        hits = []  # it was changed there before, and the error is still there
                if hits:
                    if n != line:
                        self.tried[key, n].add(0)
                    break
            if len(hits) > 1:
                owners = {self.lookup(k[0], old) for k in self.new if k[1] == old}
                declared = [h for h in hits if self.declared(code, h, cls)]
                if declared:
                    hits = declared
                elif swap or len(owners) > 1 or self.tried[key]:
                    who = {h: re.search(r"[\w.>\-\[\]():]*$", code[max(0, h - 80):h])[0] for h in hits}
                    hits = [h for h in hits if who[h] not in self.tried[key]][:1]
                    self.tried[key] |= {who[h] for h in hits}
            # The same object elsewhere in the function has the same class.
            for h in list(hits):
                who = re.search(r"[\w.>\-\[\]():]*$", code[max(0, h - 80):h])[0]
                if re.match(r"\w", who):
                    a = max([m.start() for m in re.finditer(r"(?m)^[^\s#}/{:].*\(", code[:h])] or [0])
                    e = re.compile(r"(?m)^\}").search(code, h)
                    same = re.compile(rf"(?<![\w.>\]):]){re.escape(who)}(?={old}\b)")
                    hits += [m.end() for m in same.finditer(code, a, e.end() if e else len(code))]
            hits = sorted(set(hits))
        for at in reversed(hits):
            text = text[:at] + new + text[at + len(old):]
        self.files[f] = text
        return bool(hits)

    def declared(self, code, at, cls):
        """Whether the object before a use is a local or parameter declared with the class."""
        who = re.search(r"(\w+)\s*(?:\.|->)\s*$", code[max(0, at - 80):at])
        if not who:
            return False
        start = max([m.start() for m in re.finditer(r"(?m)^[^\s#}/{:].*\(", code[:at])] or [0])
        return bool(re.search(rf"\b{cls.split('::')[-1]}\s*[*&]?\s*(?:const\s*)?{who[1]}\b", code[start:at]))

    def write(self):
        for f, t in self.files.items():
            p = Path(f)
            if p.read_text(errors="surrogateescape") != t:
                p.write_text(t, errors="surrogateescape")

    def comments(self):
        owners = defaultdict(set)
        for (cls, old), new in self.new.items():
            for f, t in self.before.items():
                if f.startswith("include") and re.search(rf"\b(class|struct)\s+{cls.split('::')[-1]}\b[^;]*\{{", t):
                    owners[f, old].add(new)
        for (f, old), news in owners.items():
            if len(news) == 1 and not re.search(rf"\b{old}\b", blank(self.files[f])):
                self.files[f] = re.sub(rf"\b{old}\b", next(iter(news)), self.files[f])

    def restore(self):
        self.files = self.before
        self.write()


def main():
    args = sys.argv[1:]
    if "--from" in args:
        args += re.sub(r"#[^\n]*", "", Path(args[args.index("--from") + 1]).read_text()).split()
    pairs = {}
    for a in args:
        m = re.fullmatch(r"([\w:]+)::(\w+)=(\w+)", a)
        if m:
            pairs[m[1], m[2]] = m[3]
    if not pairs:
        sys.exit(__doc__)
    r = Renamer(pairs)
    r.declare()
    if r.problems:
        sys.exit("\n".join(r.problems))
    print(f"{len(pairs)} members")
    if "-n" in args:
        return
    OUT.mkdir(exist_ok=True)
    # Some of the units first: they find what is wrong in the headers, which
    # would otherwise fail (and compile) every unit in each of those rounds.
    # Then only what can fail: units with an old name in them, and three units
    # for each header with one (ninja compiles the rest afterwards).
    every = sorted(f for f in r.files if f.endswith(".cpp"))
    old = re.compile(r"\b(?:" + "|".join({k[1] for k in pairs}) + r")\b")
    rest = {f for f in every if old.search(r.files[f])}
    for h in (f for f in r.files if f.startswith("include") and old.search(r.files[f])):
        rest |= set([f for f in every if h[len("include/"):] in r.files[f]][:3])
    rest, units = sorted(rest), every[::12]
    left, best, stuck = [], None, 0
    for turn in range(60):
        r.write()
        began = time.time()
        results = compile_units(units)
        bad = [(u, log) for u, ok, log in results if not ok]
        if not bad:
            if not rest:
                break
            units, rest, best = rest, [], None
            continue
        seen, fixed, left = set(), 0, []
        for u, log in bad:
            for e in r.errors(log):
                if e in seen:
                    continue
                seen.add(e)
                if r.fix(*e):
                    fixed += 1
                else:
                    left.append(e)
        print(f"  round {turn + 1}: {len(units)} units, {len(bad)} with errors, {fixed} places changed, "
              f"{time.time() - began:.0f} s", flush=True)
        units = [u for u, _ in bad]
        stuck = 0 if best is None or len(seen) < best else stuck + 1
        best = len(seen) if best is None else min(best, len(seen))
        if not fixed or stuck == 6:
            for u, log in bad[:12]:
                left += [l for l in log.splitlines() if re.match(r"\S+:\d+: ", l) and "warning" not in l][:3]
            break
    else:
        left.append("still errors after 60 rounds")
    if bad:
        r.restore()
        sys.exit("Not renamed. Left:\n" + "\n".join(map(str, left[:40])))
    r.comments()
    r.write()
    print("renamed; now run ninja")


if __name__ == "__main__":
    main()
