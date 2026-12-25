#!/usr/bin/env python3
"""Compare our source with the PS2 version of the game (tools/ps2/README.md).

Usage: tools/ps2/ps2cmp.py FILE.ii FUNCTION START END            one function, with a diff
       tools/ps2/ps2cmp.py FILE.ii --variants VARIANTS START END [--top N] [--show NAME] [-j N]

FILE.ii comes from tools/ps2/pp.sh. START and END are the function's addresses in
SLUS_212.84 (hex; END is after its last instruction). VARIANTS has the format of
tools/manyvar.py (`=== NAME` lines, free functions called FN with `self`), and
FILE.ii is then its prelude, preprocessed: thousands of versions in seconds.

Addresses of globals, constants and calls aren't compared: check those by eye.
Columns: differing in place / after lining both sides up / the same without register names.
"""
import argparse
import difflib
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
BASE = Path(os.environ.get("NICK_PS2", "/root/tools/nicktoons_ps2"))
OBJDUMP = os.environ.get("EE_OBJDUMP", "/root/tools/ps2dev/ps2dev/ee/bin/mips64r5900el-ps2-elf-objdump")
COMPILER = BASE / "cc/2.95.3-136/lib/gcc-lib/ee/2.95.3"
WIBO = str(ROOT / "build/tools/wibo")
FLAGS = "-O2 -G8 -ffast-math -fvtable-thunks".split()
REGISTER = re.compile(r"\b(?:s[0-8]|v[01]|a[0-3]|t\d|ra)\b(?!p)")
LINE = re.compile(r"\s*([0-9a-f]+):\s+(\S+)\s*(.*)")
RELOC = re.compile(r"\s*[0-9a-f]+:\s+(R_\S+)\s+\S+")


def compile_ii(source, out):
    """Compiles OUT.o; returns the compiler's messages when it fails."""
    run = subprocess.run([WIBO, str(COMPILER / "cc1plus.exe"), "-quiet", *FLAGS, source, "-o", out + ".s"],
                         capture_output=True, text=True)
    if run.returncode or not os.path.exists(out + ".s"):
        return run.stderr[:1500] or "cc1plus failed"
    # The assembler reads the file once: it only uses gp for a small variable it has already heard of.
    lines = Path(out + ".s").read_text(errors="replace").split("\n")
    externs = [line for line in lines if line.startswith("\t.extern")]
    for line in lines:
        if line.startswith("\t.comm") and int(line.split(",")[1]) <= 8:
            externs.append("\t.extern\t" + ",".join(line.split("\t")[-1].split(",")[:2]))
    Path(out + ".s").write_text("\n".join(externs + [x for x in lines if not x.startswith("\t.extern")]) + "\n")
    run = subprocess.run([WIBO, str(COMPILER / "Ps2EeAs.exe"), "-G8", "-o", out + ".o", out + ".s"],
                         capture_output=True, text=True)
    return "" if os.path.exists(out + ".o") else "assembler: " + (run.stdout + run.stderr)[:1500]


def normalise(lines):
    """[(opcode, operands)] with relative branches and without addresses; no nops at the end."""
    result = []
    for pc, op, operands in lines:
        operands = operands.split("<")[0].strip()
        if op == "jal":
            operands = "FUNCTION"
        elif op[0] == "b" and op != "break":
            target = re.search(r"(?:0x)?([0-9a-f]+)$", operands)
            operands = operands[:target.start()] + "%+d" % (int(target.group(1), 16) - pc)
        result.append((op, re.sub(r"-?\d+\(gp\)", "VAR(gp)", operands)))
    while result and result[-1][0] == "nop":
        result.pop()
    return result


def object_functions(obj):
    text = subprocess.run([OBJDUMP, "-dr", "--no-show-raw-insn", "-M", "gpr-names=eabi", obj],
                          capture_output=True, text=True).stdout
    functions, current = {}, None
    for line in text.splitlines():
        name = re.match(r"[0-9a-f]+ <(.*)>:", line)
        if name:
            current = functions.setdefault(name.group(1), [])
            continue
        if current is None:
            continue
        reloc = RELOC.match(line)
        if reloc:
            if current and "GPREL" in reloc.group(1):
                pc, op, operands = current[-1]
                current[-1] = (pc, op, re.sub(r"-?\d+\(\w+\)$", "0(gp)", operands))
            continue
        insn = LINE.match(line)
        if insn:
            current.append((int(insn.group(1), 16), insn.group(2), insn.group(3)))
    return functions


def game_function(start, end):
    result = []
    with open(BASE / "unite/text.dis") as f:
        for line in f:
            insn = LINE.match(line)
            if insn:
                pc = int(insn.group(1), 16)
                if pc >= end:
                    break
                if pc >= start:
                    result.append((pc, insn.group(2), insn.group(3)))
    return normalise(result)


def left_over(a, b):
    return max(len(a), len(b)) - sum(m.size for m in difflib.SequenceMatcher(None, a, b, False).get_matching_blocks())


def blind(insns):
    return [(op, REGISTER.sub("r", re.sub(r"\d+\(sp\)", "N(sp)", operands))) for op, operands in insns]


def score(ours, game, limit=60):
    """(in place, lined up, lined up without registers); far-off versions skip the slow part."""
    place = sum(x != y for x, y in zip(ours, game)) + abs(len(ours) - len(game))
    if place == 0:
        return 0, 0, 0
    if place > limit:
        return place, 999, 999
    return place, left_over(ours, game), left_over(blind(ours), blind(game))


def show(ours, game):
    text = [[" ".join(x) for x in side] for side in (game, ours)]
    print("\n".join(difflib.unified_diff(*text, "game", "ours", lineterm="", n=2)))


def compile_chunk(job):
    """[(score, length, name)] for one file of versions; halves the file when it doesn't compile."""
    key, prelude, versions, game, outdir, wanted = job
    out = f"{outdir}/m{key}"
    with open(out + ".ii", "w") as f:
        f.write(prelude)
        for i, (_, body) in enumerate(versions):
            f.write("\n" + re.sub(r"\bFN\b", f"VV{i}x", body))
    error = compile_ii(out + ".ii", out)
    if error:
        if len(versions) == 1:
            return [((9999, 0, 0), 0, f"{versions[0][0]}  ERROR {error[:200]}")]
        half = len(versions) // 2
        return (compile_chunk((key + "a", prelude, versions[:half], game, outdir, wanted))
                + compile_chunk((key + "b", prelude, versions[half:], game, outdir, wanted)))
    results, seen = [], {}
    for name, lines in object_functions(out + ".o").items():
        number = re.match(r"VV(\d+)x__", name)
        if not number:
            continue
        ours, label = normalise(lines), versions[int(number.group(1))][0]
        key_ = tuple(ours)
        if key_ not in seen:
            seen[key_] = score(ours, game)
        results.append((seen[key_], len(ours), label))
        if wanted == label:
            show(ours, game)
    for end in (".ii", ".s", ".o"):
        os.unlink(out + end)
    return results


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("source")
    ap.add_argument("function", nargs="?")
    ap.add_argument("start")
    ap.add_argument("end")
    ap.add_argument("--variants")
    ap.add_argument("--top", type=int, default=20)
    ap.add_argument("--show")
    ap.add_argument("-j", type=int, default=12)
    a = ap.parse_args()
    game = game_function(int(a.start, 16), int(a.end, 16))
    outdir = tempfile.mkdtemp(prefix="ps2cmp_", dir="/dev/shm")
    try:
        if not a.variants:
            error = compile_ii(a.source, outdir + "/x")
            if error:
                sys.exit(error)
            functions = object_functions(outdir + "/x.o")
            if a.function not in functions:
                sys.exit(f"no {a.function} in {a.source}")
            ours = normalise(functions[a.function])
            place, lined_up, no_regs = score(ours, game, 9999)
            if place:
                show(ours, game)
            print(f"{'EXACT' if not place else 'differs'}: {len(ours)} vs {len(game)} instructions, "
                  f"{place} in place, {lined_up} lined up, {no_regs} without registers")
            sys.exit(bool(place))
        parts = re.split(r"^=== (.*)\n", Path(a.variants).read_text(), flags=re.M)
        prelude = Path(a.source).read_text(errors="replace") + "\n" + parts[0]
        versions = [(n, b) for n, b in zip(parts[1::2], parts[2::2]) if not a.show or n == a.show]
        jobs = [(str(i), prelude, versions[i:i + 60], game, outdir, a.show) for i in range(0, len(versions), 60)]
        with ProcessPoolExecutor(a.j) as pool:
            results = sorted((r for part in pool.map(compile_chunk, jobs) for r in part), key=lambda r: (r[0], len(r[2])))
        print(f"{len(results)} versions, the game has {len(game)} instructions, "
              f"{sum(r[0][0] == 0 for r in results)} exact")
        for (place, lined_up, no_regs), length, label in results[:a.top]:
            print(f"  {place:4} {lined_up:4} {no_regs:4}  {length:4} instructions  {label}")
    finally:
        shutil.rmtree(outdir, ignore_errors=True)


if __name__ == "__main__":
    main()
