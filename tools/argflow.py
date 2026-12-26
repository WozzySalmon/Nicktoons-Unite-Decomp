#!/usr/bin/env python3
"""tools/argflow.py [--all] [UNIT|FUNC ...]

Finds arguments our declarations may be missing. The final code hides
this interface mistake, because the value is already in the right register:

  RET->ARG  a call takes the previous call's result as its first argument
            (f(g(x)) written as "g(x); f();"): r3 or f1 is read by the callee,
            and the caller never sets it after the previous call.

Works on the original's disassembly (build/GNOE78/asm). Which registers a
function reads comes from a liveness pass over its own code, following calls.
By default only functions report.json doesn't count as matched are listed;
--all lists every function. Each hit is a question to check in the source, not
an error: most are written correctly already.
"""
import glob, json, re, sys
from collections import defaultdict

ARGS = [f"r{i}" for i in range(3, 11)] + [f"f{i}" for i in range(1, 9)]
VOL = set(ARGS) | {"r0", "r11", "r12", "f0"} | {f"f{i}" for i in range(9, 14)}
STORES = re.compile(r"^(st|dcb|icb|cmp|fcmp|mt|psq_st|tw)")
REG = re.compile(r"\b([rf]\d+)\b")


def parse():
    funcs = {}
    for path in glob.glob("build/GNOE78/asm/**/*.s", recursive=True):
        cur = None
        for line in open(path, errors="replace"):
            if line.startswith(".fn "):
                cur = line[4:].split(",")[0].strip().strip('"')
                funcs[cur] = (path, [])
            elif line.startswith(".endfn"):
                cur = None
            elif cur:
                m = re.match(r"^\.(L_\w+):", line)
                if m:
                    funcs[cur][1].append(("label", "." + m[1], None))
                    continue
                m = re.match(r"^/\* (\w+) .*?\*/\s+(\S+)\s*(.*)$", line)
                if m:
                    funcs[cur][1].append((m[2], m[3].strip(), int(m[1], 16)))
    return funcs


def defuse(op, args):
    regs = REG.findall(args)
    if op in ("lmw", "stmw"):
        return set(), set()
    if op in ("crclr", "creqv", "crxor", "nop"):
        return set(), set()
    if STORES.match(op):
        d = {regs[-1]} if op.endswith("u") and regs else set()
        return d, set(regs)
    if not regs:
        return set(), set()
    d, u = {regs[0]}, set(regs[1:])
    if re.match(r"^l\w+u(x)?$", op) and op not in ("lhau",) or op == "lhau":
        d.add(regs[1])
    if op in ("rlwimi", "rlwimi."):
        u.add(regs[0])
    return d, u


def flow(ins, livein):
    """live-in argument registers of a function, and its call sites."""
    labels = {a: i for i, (o, a, _) in enumerate(ins) if o == "label"}
    n = len(ins)
    live = [set() for _ in range(n + 1)]
    changed = True
    while changed:
        changed = False
        for i in range(n - 1, -1, -1):
            op, a, _ = ins[i]
            nxt = live[i + 1]
            if op == "label":
                new = set(nxt)
            elif op in ("bl", "bctrl", "blrl"):
                use = livein.get(a.strip('"'), set()) if op == "bl" else {"r3"}
                new = (nxt - VOL) | use
            elif op in ("blr", "bctr", "rfi"):
                new = set()
            elif op.startswith("b") and not op.startswith("bctr"):
                t = a.split(",")[-1].strip().strip('"')
                if op == "b":
                    new = set(live[labels[t]]) if t in labels else set(livein.get(t, ()))
                else:
                    new = set(nxt) | (live[labels[t]] if t in labels else set())
            else:
                d, u = defuse(op, a)
                new = (nxt - d) | u
            if new != live[i]:
                live[i] = new
                changed = True
    return {r for r in live[0] if r in ARGS}


def sites(ins, livein):
    """(address, callee, register, previous callee) for each argument that is
    the previous call's result, looking back in a straight line."""
    out = []
    for i, (op, a, addr) in enumerate(ins):
        if op != "bl":
            continue
        need = livein.get(a.strip('"'), set()) & {"r3", "f1"}
        for r in need:
            for j in range(i - 1, -1, -1):
                o, b, _ = ins[j]
                if o == "label" or (o.startswith("b") and o not in ("bl", "bctrl", "blrl")):
                    break
                if o in ("bl", "bctrl", "blrl"):
                    out.append((addr, a, r, b if o == "bl" else "(indirect)"))
                    break
                if r in defuse(o, b)[0]:
                    break
    return out


def main():
    av = sys.argv[1:]
    everything = "--all" in av
    want = [a for a in av if not a.startswith("--")]
    rep = json.load(open("build/GNOE78/report.json"))
    left = {f["name"] for u in rep["units"] for f in u.get("functions", ()) if f.get("fuzzy_match_percent", 0) < 100}
    funcs = parse()
    callers = defaultdict(set)
    for f, (_, ins) in funcs.items():
        for op, a, _ in ins:
            if op.startswith("b"):
                callers[a.split(",")[-1].strip().strip('"')].add(f)
    livein = defaultdict(set)
    todo = set(funcs)
    while todo:
        f = todo.pop()
        new = flow(funcs[f][1], livein)
        if new != livein[f]:
            livein[f] = new
            todo |= callers[f] & funcs.keys()
    for f, (path, ins) in sorted(funcs.items(), key=lambda x: x[1][0]):
        unit = path.split("/asm/")[1][:-2]
        if want and not any(w in (f, unit) or w in f for w in want):
            continue
        if not want and not everything and (f not in left or "auto_" in unit or unit.startswith("lib")):
            continue
        for addr, callee, r, prev in sites(ins, livein):
            print(f"{unit} {f} {addr:08X}: {callee} takes {r} = result of {prev}")


main()
