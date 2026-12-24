#!/usr/bin/env python3
"""Change one small thing in one shared header and see which unfinished functions get closer.

Usage: tools/headermut.py [--kinds K,K] [--only TEXT] [--seconds N] [--trees N] [--out FILE]
       tools/headermut.py --check LABEL      whole game with that one change

A function can differ because a class in a header isn't quite the original's: an
iterator without its empty destructor kept AAINetwork::GetClosestNodes 27
instructions off through thousands of rewrites of the function itself. This
makes one change at a time to the headers the unfinished functions include, in
copies of the repo under /dev/shm, compiles only those functions, and prints
every change that brings one closer. Kinds:

  dtor    an empty destructor added to a class without one, `nodtor` taken away
  copy    a copy constructor (`*this = o`) added, `nocopy` an inline one taken away
  local   `{ return e; }` of an inline through a local (`T r = e; return r;`)
  ref     an inline's `const T &` result by value, and the reverse (`val`)
  test    `{ return a == b; }` as `if (a == b) return TTRUE; return TFALSE;`
          and as `? TTRUE : TFALSE`
  ctor    a constructor's initialisers written as assignments, `init` the reverse

A hit is only right when --check shows nothing broken in the whole game (it
compiles every file, a few seconds): then it is a fact about the class. Read it
and write it properly; this script changes nothing in the repo.
"""
import argparse
import json
import os
import queue
import re
import shutil
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
WORK = Path("/dev/shm/headermut")
LINE = re.compile(r"\s+(\S+)\s+(VERIFIED|UNVERIFIED|differs|MISSING)\s+(?:(\d+) vs (\d+) insns, (\d+) differ)?(?:.*\[as (\S+)\])?")


def tree(n):
    """Copy N of the repo: sources and headers copied, the build linked."""
    t = WORK / str(n)
    shutil.rmtree(t, ignore_errors=True)
    (t / "build/GNOE78").mkdir(parents=True)
    for d in ("src", "include", "config", "tools"):
        shutil.copytree(ROOT / d, t / d, ignore=shutil.ignore_patterns("__pycache__"))
    shutil.copy(ROOT / "configure.py", t)
    for d in ("orig", "build/compilers", "build/tools", "build/binutils", "build/GNOE78/asm", "build/GNOE78/include"):
        if d == "build/GNOE78/asm":
            shutil.copytree(ROOT / d, t / d)  # the tools search it, and don't follow links
        else:
            (t / d).symlink_to(ROOT / d)
    return t


def scores(t, unit, extra=()):
    """{function: 0 for a match, else how far off} of one file."""
    out = subprocess.run([sys.executable, "tools/fncmp.py", f"src/{unit}.cpp", *(extra or ["--all"]), "-q"], cwd=t,
                         capture_output=True, text=True).stdout
    r = {}
    for line in out.splitlines():
        if m := LINE.match(line):
            r[m[1]] = 0 if m[2] in ("VERIFIED", "UNVERIFIED") else 999 if m[2] == "MISSING" else 1 + int(m[5]) + 20 * abs(int(m[3]) - int(m[4]))
    return r


def unfinished():
    """{unit: [functions]} that the report doesn't count as matched."""
    todo = {}
    for u in json.loads((ROOT / "build/GNOE78/report.json").read_text())["units"]:
        name = u["name"].replace("main_vm/", "")
        if (ROOT / f"src/{name}.cpp").exists():
            f = [x["name"] for x in u.get("functions", []) if x.get("fuzzy_match_percent", 0) < 100]
            if f:
                todo[name] = f
    return todo


def headers_of(unit):
    dep = ROOT / f"build/GNOE78/src/{unit}.d"
    text = dep.read_text() if dep.exists() else ""
    found = set(re.findall(r"(include/(?:toshi|game|opcode)/[\w.]+\.h)", text))
    if not found:  # follow the includes by hand
        todo = [ROOT / f"src/{unit}.cpp"]
        while todo:
            for h in re.findall(r'#include "([^"]+)"', todo.pop().read_text()):
                p = f"include/{h}"
                if p not in found and (ROOT / p).exists():
                    found.add(p)
                    todo.append(ROOT / p)
    return found


def classes(text):
    """(name, end of the opening line, body start, body end, indent) of each class or struct with a body."""
    for m in re.finditer(r"^([ \t]*)(?:class|struct) (\w+)(?: : [^{;]+)?\s*\{\n(?:\1public:\n)?", text, re.M):
        end = text.find(f"\n{m[1]}}};", m.end() - 1)
        if end > 0:
            yield m[2], m.end(), end, m[1]


def mutations(path, kinds):
    text = (ROOT / path).read_text()
    out = []
    def add(kind, what, new):
        if new != text and (not kinds or kind in kinds):
            out.append((f"{kind} {path[8:]} {what}", path, new))
    for name, a, b, ind in classes(text):
        body = text[a:b]
        own = re.sub(r"^" + ind + r"    (?:class|struct) .*?^" + ind + r"    \};", "", body, flags=re.S | re.M)
        i4 = ind + "    "
        if f"~{name}(" not in own:
            add("dtor", name, text[:a] + f"{i4}~{name}() {{}}\n" + text[a:])
        elif m := re.search(rf"^{i4}~{name}\(\) \{{\}}\n", body, re.M):
            add("nodtor", name, text[:a + m.start()] + text[a + m.end():])
        if not re.search(rf"\b{name}\(const {name} ?&", own):
            extra = "" if re.search(rf"(?<![~\w]){name}\(", own) else f"{i4}{name}() {{}}\n"
            add("copy", name, text[:a] + extra + f"{i4}{name}(const {name} &a_rOther) {{ *this = a_rOther; }}\n" + text[a:])
        elif m := re.search(rf"^{i4}{name}\(const {name} ?& ?\w+\)[^\n;]*\{{.*\}}\n", body, re.M):
            add("nocopy", name, text[:a + m.start()] + text[a + m.end():])
        for m in re.finditer(rf"^({i4}(?:explicit )?{name}\([^\n]*\))\s*:\s*([^\n{{]+?)\s*\{{\s*\}}\n", body, re.M):
            parts = re.findall(r"(m_\w+)\(((?:[^()]|\([^()]*\))*)\)", m[2])
            if parts and re.fullmatch(r"(?:m_\w+\((?:[^()]|\([^()]*\))*\)(?:, )?)+", m[2]):
                sets = " ".join(f"{x} = {y or 0};" for x, y in parts)
                add("ctor", f"{name} {m.start()}", text[:a + m.start()] + f"{m[1]} {{ {sets} }}\n" + text[a + m.end():])
        for m in re.finditer(rf"^({i4}{name}\([^\n]*\)) \{{ ((?:m_\w+ = [^;]+; ?)+)\}}\n", body, re.M):
            init = ", ".join(f"{x}({y})" for x, y in re.findall(r"(m_\w+) = ([^;]+);", m[2]))
            add("init", f"{name} {m.start()}", text[:a + m.start()] + f"{m[1]} : {init} {{}}\n" + text[a + m.end():])
    one = r"^([ \t]*(?:static |inline |virtual )*)((?:const )?[\w:]+(?:<[^>\n]*>)?(?: ?[*&])*)\s*((?:\w+::)*(?:operator[^\s(]+|\w+)\([^\n{]*\)(?: const)?)\s*\{\s*return ([^;{}]+);\s*\}"
    for m in re.finditer(one, text, re.M):
        pre, ty, sig, e = m.groups()
        if ty in ("return", "else", "new") or ty.startswith("return"):
            continue
        what = f"{sig.split('(')[0]} {m.start()}"
        put = lambda body, t=ty: text[:m.start()] + f"{pre}{t}{'' if t[-1] in '*&' else ' '}{sig} {{ {body} }}" + text[m.end():]
        if "&" not in ty:
            add("local", what, put(f"{ty} vResult = {e}; return vResult;"))
        if re.match(r"const .*&$", ty.strip()):
            add("ref", what, put(f"return {e};", ty.replace("const ", "", 1).replace("&", "").strip()))
        elif "&" not in ty and "*" not in ty and re.fullmatch(r"m_\w+|\w+(?:\.|->)m_\w+", e) and " const" in sig:
            add("val", what, put(f"return {e};", f"const {ty.strip()} &"))
        if ty.strip() == "TBOOL" and re.search(r"[=!<>]=|<|>|&&|\|\||!", e):
            add("test", what + " if", put(f"if ({e}) return TTRUE; return TFALSE;"))
            add("test", what + " ?", put(f"return ({e}) ? TTRUE : TFALSE;"))
            add("test", what + " var", put(f"TBOOL bResult = TFALSE; if ({e}) bResult = TTRUE; return bResult;"))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--kinds", default="")
    ap.add_argument("--only", default="")
    ap.add_argument("--seconds", type=float, default=50)
    ap.add_argument("--skip", type=int, default=0, help="start at this change (to go on after --seconds)")
    ap.add_argument("--trees", type=int, default=8)
    ap.add_argument("--check")
    a = ap.parse_args()
    todo = unfinished()
    deps = {u: headers_of(u) for u in todo}
    kinds = set(filter(None, a.kinds.split(",")))
    muts = [m for h in sorted(set().union(*deps.values())) for m in mutations(h, kinds)]
    if a.check:
        label, path, new = next(m for m in muts if m[0] == a.check)
        t = tree("check")
        units = [str(p.relative_to(ROOT / "src"))[:-4] for p in sorted((ROOT / "src").rglob("*.cpp"))]
        with ThreadPoolExecutor(20) as ex:
            before = dict(zip(units, ex.map(lambda u: scores(t, u), units)))
            (t / path).write_text(new)
            after = dict(zip(units, ex.map(lambda u: scores(t, u), units)))
        for u in units:
            if before[u] and not after[u]:
                print("BROKEN", u, "doesn't compile")
            for f, x in before[u].items():
                y = after[u].get(f, x if not after[u] else 999)
                if x != y:
                    print("FIXED " if y == 0 else "BROKEN" if x == 0 else "closer" if y < x else "worse ", u, f[:70], x, "->", y)
        shutil.rmtree(t)
        return
    muts = [m for m in muts if a.only in m[0]][a.skip:]
    print(f"{len(muts)} changes, {len(todo)} files")
    free = queue.Queue()
    with ThreadPoolExecutor(a.trees) as ex:
        for t in ex.map(tree, range(a.trees)):
            free.put(t)
    base = {}
    with ThreadPoolExecutor(12) as ex:
        t = WORK / "0"
        for u, r in zip(todo, ex.map(lambda u: scores(t, u), todo)):
            base[u] = r
    start, done = time.time(), 0

    def tryit(m):
        label, path, new = m
        if time.time() - start > a.seconds:
            return None
        t = free.get()
        try:
            old = (t / path).read_text()
            (t / path).write_text(new)
            hits = []
            for u in todo:
                if path in deps[u]:
                    r = scores(t, u)
                    good = [(f, x, r[f]) for f, x in base[u].items() if x and r.get(f, 999) < x]
                    bad = sum(1 for f, x in base[u].items() if x == 0 and r and r.get(f, 999))
                    hits += [(u, *g, bad) for g in good]
            (t / path).write_text(old)
            return label, hits
        finally:
            free.put(t)

    with ThreadPoolExecutor(a.trees) as ex:
        for r in ex.map(tryit, muts):
            if r is None:
                continue
            done += 1
            for u, f, x, y, bad in r[1]:
                print(f"{'MATCH ' if y == 0 else 'closer'} {f[:46]:46} {x} -> {y}  ({bad} others in the file break)  {r[0]}", flush=True)
    print(f"tried {done} (go on with --skip {a.skip + done})" if done < len(muts) else f"tried all {done}")
    shutil.rmtree(WORK, ignore_errors=True)


if __name__ == "__main__":
    main()
