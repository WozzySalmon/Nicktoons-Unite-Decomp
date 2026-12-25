#!/usr/bin/env python3
"""Compare thousands of versions of one function in seconds.

Usage: tools/manyvar.py UNIT PRELUDE TARGET VARIANTS [--top N] [--per N] [-j N] [--align] [--flags "..."]
       (UNIT as in splits.txt: game/ACameraController.cpp; TARGET the name in
       symbols.txt)

fncmp's --sweep compiles the whole unit once per version. This puts many
versions as free functions in one file (30,000 in about 10 seconds), so a
script can write every combination of a few statements, inline helpers and
locals and let the compiler decide.

PRELUDE is a C++ file with what the function needs (usually the unit's
includes and declarations, up to its first function). VARIANTS is text: shared
helpers, then for each version a line `=== NAME` and a function called FN:

    === base
    TBOOL FN(ACameraController *self, TINT a_iType, void *a_pCommand) { ... }

A member function becomes a free function with `self` as its first parameter
(`this` and `self` arrive in the same register and compile alike); write
`self->` for members and base calls. Prints the closest versions. Check a match
in the unit itself with fncmp: this is a search, not proof, and a match by a
line that does nothing is a hint, not source (CLAUDE.md, "Rules").
"""
import argparse
import difflib
import os
import re
import shutil
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
os.chdir(ROOT)
import fncmp  # noqa: E402


def aligned(ours, theirs):
    """Instructions left over when both lists are lined up (an extra one doesn't shift the rest)."""
    def key(item):
        word, kind = item[0], item[1]
        if kind:
            word &= ~fncmp.KIND_MASKS.get(kind, 0)
        elif word >> 26 in (16, 18):  # a branch inside the function: its distance shifts too
            word &= 0xFFFF0000 if word >> 26 == 16 else 0xFC000003
        return word, kind
    blocks = difflib.SequenceMatcher(None, [key(a) for a in ours], [key(b) for b in theirs], False).get_matching_blocks()
    return max(len(ours), len(theirs)) - sum(b.size for b in blocks)


def compile_chunk(job):
    """[(differing, instructions, result, name)] for one file of versions; halves the file when it doesn't compile."""
    key, versions, prelude, unit, target, flags, outdir, align = job
    cpp, obj = f"{outdir}/m{key}.cpp", f"{outdir}/m{key}.o"
    with open(cpp, "w") as f:
        f.write(prelude)
        for i, (_, body) in versions:
            f.write("\n" + re.sub(r"\bFN\b", f"VV{i}", body))
    try:
        ok, log = fncmp.compile_src(cpp, "3.9.3", flags, obj, unit_override=unit, allow_fail=True)
        ok = ok and os.path.exists(obj) and os.path.getsize(obj) > 0
    except SystemExit as error:
        ok, log = False, str(error)
    if not ok:
        if len(versions) == 1:
            return [(9999, 0, "ERROR " + fncmp.short_error(str(log)), versions[0][1][0])]
        half = len(versions) // 2
        return (compile_chunk((f"{key}a", versions[:half], prelude, unit, target, flags, outdir, align))
                + compile_chunk((f"{key}b", versions[half:], prelude, unit, target, flags, outdir, align)))
    elf, texts = fncmp.Elf(obj), fncmp.disassemble_all(obj)
    theirs = fncmp.target_words(target)
    names = {}
    with open(obj, "rb") as f:
        for name in re.findall(r"\bVV\d+__[\w.]+", f.read().decode("latin1")):
            names[int(re.match(r"VV(\d+)__", name).group(1))] = name
    results = []
    for i, (label, _) in versions:
        ours = fncmp.object_words(elf, obj, names[i], texts)
        code, differing, _ = fncmp.compare(elf, ours, theirs, False, target)
        if align and code != fncmp.VERIFIED:
            differing = aligned(ours, theirs)
        results.append((differing, len(ours), {fncmp.VERIFIED: "VERIFIED", fncmp.UNVERIFIED: "UNVERIFIED"}.get(code, "differs"), label))
    os.unlink(cpp)
    os.unlink(obj)
    return results


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit")
    ap.add_argument("prelude")
    ap.add_argument("target")
    ap.add_argument("variants")
    ap.add_argument("--top", type=int, default=25)
    ap.add_argument("--per", type=int, default=60, help="versions in one file")
    ap.add_argument("-j", type=int, default=20)
    ap.add_argument("--flags", default="")
    ap.add_argument("--align", action="store_true",
                    help="line both sides up first, for versions with another number of instructions")
    a = ap.parse_args()
    parts = re.split(r"^=== (.*)$", Path(a.variants).read_text(), flags=re.M)
    prelude = Path(a.prelude).read_text() + "\n" + parts[0]
    versions = list(enumerate(zip([n.strip() for n in parts[1::2]], parts[2::2])))
    outdir = tempfile.mkdtemp(prefix="manyvar_", dir="/dev/shm")
    jobs = [(k, versions[i:i + a.per], prelude, a.unit, a.target, a.flags.split(), outdir, a.align)
            for k, i in enumerate(range(0, len(versions), a.per))]
    try:
        # An error in the shared part would fail every version, one by one.
        shared = Path(outdir) / "shared.cpp"
        shared.write_text(prelude + "\nint SharedPart(int a) { return a + 1; }\n")
        ok, log = fncmp.compile_src(str(shared), "3.9.3", a.flags.split(), f"{outdir}/shared.o",
                                    unit_override=a.unit, allow_fail=True)
        if not ok:
            sys.exit(f"the prelude or the shared helpers don't compile:\n{log[-1500:]}")
        # The first versions alone, so that a mistake in all of them shows at once.
        first = [compile_chunk((f"first{k}", [v], prelude, a.unit, a.target, a.flags.split(), outdir, a.align))[0]
                 for k, v in enumerate(versions[:3])]
        if all(r[0] == 9999 for r in first):
            sys.exit(f"the first {len(first)} versions don't compile: {first[0][2]}")
        with ProcessPoolExecutor(a.j) as pool:
            results = [r for part in pool.map(compile_chunk, jobs) for r in part]
    finally:
        shutil.rmtree(outdir, ignore_errors=True)
    results.sort(key=lambda r: (r[0], len(r[3]), r[3]))
    errors = [r for r in results if r[0] == 9999]
    print(f"{len(results)} versions, the original has {len(fncmp.target_words(a.target))} instructions, "
          f"{len(errors)} didn't compile")
    for differing, count, verdict, label in results[:a.top]:
        if differing != 9999:
            print(f"  {differing:4} differ  {count:4} instructions  {verdict:10} {label}")
    for _, _, verdict, label in errors[:3]:
        print(f"  {verdict}  {label}")


if __name__ == "__main__":
    main()
