#!/usr/bin/env python3
"""Evolve one function toward a match: a pool of versions, many rounds.

Usage: tools/evolve.py UNIT FUNC [SECONDS] [SEED] [--from FILE] [--out DIR] [-j JOBS]
       (UNIT like game/ACrocker, FUNC the name in symbols.txt)

tools/mutate.py goes on from its single best result; this keeps up to 60
versions and applies one or two random rewrites to any of them, so it gets
past rewrites that only help together (Unk7F21C73C 0x7F21E01C went from 377
to 5 differing instructions). The rewrites are all of mutate.py's, a plain
statement moved past its neighbour, a product built up in steps (`x = a; x *=
b;`), the first two terms of a sum exchanged, and a temporary written straight
to its place. The score counts missing instructions, register-blind
differences, what each instruction computes and in which order (whatever its
registers), and how many registers are swapped.

--from starts from an earlier result (a whole source file). The best version
is written to --out (default /dev/shm/evolve) as a whole source file; nothing
in the repo changes. What mutate.py says about reading a match before using
it holds here too. 40 to 60 seconds is usually enough; other seeds find other
things.
"""
import argparse
import bisect
import difflib
import os
import random
import re
import shutil
import sys
import tempfile
import time
import zlib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

os.environ.setdefault("PRODG_CC_TIMEOUT", "8")  # wibo hangs now and then

import fncmp as N  # noqa: E402
import mutate as M  # noqa: E402

REG = re.compile(r"\b([rf]\d+|cr\d)\b")
NAME = r"[A-Za-z_][\w.\->\[\]]*"
ASSIGN = re.compile(r"(\s+)((?:TFLOAT |TINT |TUINT |float )?)(" + NAME + r") = ([^;=]+);\s*$")


def plain(text):
    """One spelling for our disassembly and the original's."""
    text = re.sub(r"\s+", " ", text.strip())
    text = re.sub(r"(-?)0x([0-9a-f]+)", lambda m: m[1] + str(int(m[2], 16)), text)
    return text.replace(", ", ",").replace("- ", "-")


def meaning(items):
    """Each instruction by what it computes, two steps deep, not by its registers."""
    crc = lambda x: zlib.crc32(repr(x).encode())
    near, far, seen, out, calls = {}, {}, {}, [], 0
    for item in items:
        op, _, args = plain(item[2]).partition(" ")
        op = "addi" if op == "subi" else op
        regs = REG.findall(args)
        reads_all = op.startswith(("st", "cmp", "fcmp", "mt", "b", "psq_st")) or not regs
        dest, sources = (None, regs) if reads_all else (regs[0], regs[1:])
        sources = [r for r in sources if r not in ("r1", "r13")]
        rest = str(item[1] or "")
        if not op.startswith("b") and not rest:
            rest = re.sub(r"<[^>]*>|\.L_\w+|\b(?:lbl|fn)_\w+|@\w+", "", REG.sub("R", args))
        move = op in ("mr", "fmr")
        key = (op, "" if move else rest)
        whole = crc((key, tuple(far.get(r, r) for r in sources)))
        if move and sources and dest:
            near[dest], far[dest] = near.get(sources[0], sources[0]), far.get(sources[0], sources[0])
        elif dest:
            far[dest] = crc((key, tuple(near.get(r, r) for r in sources)))
            near[dest] = crc(key)
        if op in ("bl", "blrl", "bctrl"):
            calls += 1
            for r in ("r3", "r4", "f1"):
                near[r] = far[r] = ("call", calls)
        out.append((whole, seen.setdefault(whole, 0)))
        seen[whole] += 1
    return out


def order_diff(theirs, ours):
    """(instructions without a partner, pairs out of order)"""
    place = {x: i for i, x in enumerate(theirs)}
    found = [place[x] for x in ours if x in place]
    done, swaps = [], 0
    for x in found:
        i = bisect.bisect(done, x)
        swaps += min(len(done) - i, 12)
        done.insert(i, x)
    return max(len(theirs), len(ours)) - len(found), swaps


def moves(body):
    """A plain one-line statement past the next one."""
    lines = body.split("\n")
    simple = [bool(re.fullmatch(r"\s+[^\s{}/#].*;", s)) and not re.match(
        r"\s+(return|break|continue|case|default|goto|else|if|for|while)\b", s) for s in lines]
    indent = [len(s) - len(s.lstrip()) for s in lines]
    return [(f"swap {i}", "\n".join(lines[:i] + [lines[i + 1], lines[i]] + lines[i + 2:]))
            for i in range(len(lines) - 1) if simple[i] and simple[i + 1] and indent[i] == indent[i + 1]]


def terms(expr):
    """The places of + and - between whole terms; none in a comparison or ?:"""
    depth, out = 0, []
    for i, c in enumerate(expr):
        depth += (c in "([{") - (c in ")]}")
        if depth == 0 and c in "?<>=&|,":
            return []
        if depth == 0 and 0 < i < len(expr) - 1 and c in "+-" and expr[i - 1] == expr[i + 1] == " ":
            out.append(i)
    return out


def sums(body):
    lines, out = body.split("\n"), []
    for i, line in enumerate(lines):
        m = ASSIGN.match(line)
        if not m:
            continue
        pad, kind, name, expr = m.groups()
        put = lambda label, new: out.append((f"{label} {name}", "\n".join(lines[:i] + new + lines[i + 1:])))
        t = terms(expr)
        if t and expr[t[0]] == "+":
            end = t[1] if len(t) > 1 else len(expr)
            rest = " " + expr[end:].strip() if len(t) > 1 else ""
            put("terms", [f"{pad}{kind}{name} = {expr[t[0] + 1:end].strip()} + {expr[:t[0]].strip()}{rest};"])
        q = re.fullmatch(r"([^*/()+-]+|[\w.>\-]+\([^()]*\)) \* ([^*/()+-]+)", expr)
        if q:
            put("scale", [f"{pad}{kind}{name} = {q[1]};", f"{pad}{name} *= {q[2]};"])
        if kind:  # a temporary that ends in `place = name;`
            word = re.compile(r"\b" + re.escape(name) + r"\b")
            uses = [j for j in range(i + 1, len(lines)) if word.search(lines[j])]
            w = re.match(r"\s+(" + NAME + r") = " + re.escape(name) + r";\s*$", lines[uses[-1]]) if uses else None
            if w:
                new = [word.sub(lambda _: w[1], s) if j in uses else s for j, s in enumerate(lines)]
                new[i] = f"{pad}{w[1]} = {expr};"
                del new[uses[-1]]
                out.append((f"direct {name}", "\n".join(new)))
    return out


class Function:
    def __init__(self, unit, func, start_from):
        text = (M.ROOT / f"src/{unit}.cpp").read_text()
        start = M.find_start(unit, func)
        if start is None:
            sys.exit(f"{func}: can't find its definition in src/{unit}.cpp")
        if start_from:
            head = text[start:start + 60]
            text = Path(start_from).read_text()
            start = text.index(head)
        self.func, self.text = func, text
        self.begin = M.blank(text).index("{", start) + 1
        self.end = text.index("\n}\n", self.begin)
        self.body = text[self.begin:self.end]
        self.small = M.trim(text, self.begin, self.end)
        self.at = self.small.find(text[self.begin - 1:self.end])
        self.unit = N.source_unit(Path(f"src/{unit}.cpp"))
        self.theirs = N.target_words(func, hint_unit=self.unit)
        self.their_shape = [N._norm_insn(x, "noreg") for x in self.theirs]
        self.their_meaning = meaning(self.theirs)
        N.symbols()  # fill the caches before the threads start
        N.original_bytes(0x80003100, 4)
        self.tmp = Path(tempfile.mkdtemp(prefix="evolve_", dir="/dev/shm"))
        self.count = 0

    def source(self, body, whole=False):
        if whole or self.at < 0:
            src, at = self.text[:self.begin] + body + self.text[self.end:], self.begin
        else:
            at = self.at + 1
            src = self.small[:at] + body + self.small[at + self.end - self.begin:]
        return M.with_helpers(src, at) if re.search(r"\bMut(?:Items|Get|Ref|At|SetAt)\(", body) else src

    def score(self, body, whole=False):
        """(verified, count gap, noreg, differ, unmatched, out of order, registers swapped) or None"""
        self.count += 1
        cpp, obj = self.tmp / f"m{self.count}.cpp", self.tmp / f"m{self.count}.o"
        try:
            cpp.write_text(self.source(body, whole))
            try:
                ok, _ = N.compile_src(cpp, N.prodg_cc.game_version(), [], obj, symbol=self.func, unit_override=self.unit, allow_fail=True)
            except SystemExit:
                return None
            elf = N.Elf(obj) if ok else None
            if elf is None or elf.function(self.func) is None:
                return None
            ours = N.object_words(elf, obj, self.func, need_text=True)
            result, differ, _ = N.compare(elf, ours, self.theirs, verbose=False, target=self.func)
            shape = [N._norm_insn(x, "noreg") for x in ours]
            noreg, swapped = 0, set()
            for tag, a, b, c, d in difflib.SequenceMatcher(None, self.their_shape, shape, autojunk=False).get_opcodes():
                if tag != "equal":
                    noreg += max(b - a, d - c)
                    continue
                for x, y in zip(self.theirs[a:b], ours[c:d]):
                    pairs = zip(REG.findall(plain(x[2])), REG.findall(plain(y[2])))
                    swapped |= {p for p in pairs if p[0] != p[1]}
            return (result == N.VERIFIED, abs(len(ours) - len(self.theirs)), noreg, differ,
                    *order_diff(self.their_meaning, meaning(ours)), len(swapped))
        finally:
            cpp.unlink(missing_ok=True)
            obj.unlink(missing_ok=True)


def cost(q):
    verified, gap, noreg, differ, unmatched, order, swapped = q
    if verified:
        return -1
    return (gap * 3 + noreg * 1.5 + min(differ, noreg * 3 + 40) * 0.2 + unmatched * (2 if noreg > 1 else 0.3)
            + min(order, 80) * 0.3 + swapped * 1.5)


def evolve(fn, seconds, rng, jobs):
    """(score of the start, best (cost, score, body, labels), tries)"""
    base = fn.score(fn.body, whole=True)
    if fn.score(fn.body) != base:
        fn.at = -1  # the trimmed source compiles differently: use the whole one
    if base is None:
        sys.exit(f"{fn.func}: the source doesn't compile")
    rewrites = {}

    def children(body):
        if body not in rewrites:
            try:
                found = [(label, M.apply(body, edits)) for label, edits in M.Mutator(body).run()]
            except (IndexError, AttributeError, ValueError):
                found = []
            rewrites[body] = [x for x in found if x[1]] + moves(body) + sums(body) * 3
        return rewrites[body]

    start, tries = time.time(), 0
    pool, seen = [(cost(base), base, fn.body, ())], {fn.body}
    todo = [(b, (label,)) for label, b in children(fn.body)]
    rng.shuffle(todo)
    todo = [x for x in todo[:600] if not (x[0] in seen or seen.add(x[0]))]
    with ThreadPoolExecutor(jobs) as pool_of_threads:
        while todo and time.time() - start < seconds:
            run = lambda x: fn.score(x[0]) if time.time() - start < seconds + 5 else None
            for (body, labels), q in zip(todo, pool_of_threads.map(run, todo)):
                tries += 1
                if q:
                    pool.append((cost(q) + len(labels) * 0.05, q, body, labels))
            pool.sort(key=lambda x: x[0])
            kept, same = [], {}
            for x in pool:  # at most 4 of each score, so that the pool stays varied
                same[x[1]] = same.get(x[1], 0) + 1
                if same[x[1]] <= 4:
                    kept.append(x)
            pool = kept[:60]
            if pool[0][1][0]:
                whole = fn.score(pool[0][2], whole=True)
                if whole and whole[0]:
                    break
                pool.pop(0)
            todo = []
            for _ in range(jobs * 60):
                if len(todo) >= jobs * 12:
                    break
                _, _, body, labels = pool[min(int(rng.expovariate(1 / 6)), len(pool) - 1)]
                for _ in range(rng.choice((1, 1, 2))):
                    if children(body):
                        label, body = rng.choice(children(body))
                        labels += (label,)
                if body not in seen:
                    seen.add(body)
                    todo.append((body, labels))
    return base, pool[0], tries


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit")
    ap.add_argument("func")
    ap.add_argument("seconds", nargs="?", type=float, default=50)
    ap.add_argument("seed", nargs="?", type=int, default=0)
    ap.add_argument("--from", dest="start_from")
    ap.add_argument("--out", default="/dev/shm/evolve")
    ap.add_argument("-j", type=int, default=6)
    a = ap.parse_args()
    if a.start_from:
        a.start_from = os.path.abspath(a.start_from)
    os.chdir(M.ROOT)
    fn = Function(a.unit, a.func, a.start_from)
    try:
        base, (_, q, body, labels), tries = evolve(fn, a.seconds, random.Random(a.seed), a.j)
    finally:
        shutil.rmtree(fn.tmp, ignore_errors=True)
    word = "MATCH " if q[0] else "better" if cost(q) < cost(base) else "same  "
    show = lambda s: "gap %d noreg %d differ %d" % s[1:4]
    print(f"{word} {a.unit} {a.func}: {show(base)} -> {show(q)} ({tries} tries) {'; '.join(labels)}")
    if word != "same  ":
        out = Path(a.out)
        out.mkdir(parents=True, exist_ok=True)
        path = out / (re.sub(r"[^A-Za-z0-9_]", "_", a.func)[:60] + ".cpp")
        path.write_text(fn.source(body, whole=True))
        print(f"       {path}")


if __name__ == "__main__":
    main()
