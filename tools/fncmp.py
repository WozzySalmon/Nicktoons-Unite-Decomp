#!/usr/bin/env python3
"""Compile a test file with ProDG and compare one function with the original.

Usage:
  tools/fncmp.py SRC SYMBOL TARGET [-v VERSION|all] [-q] [-- extra ngccc flags]

  SRC     C or C++ file
  SYMBOL  the function's name in the compiled object (mangled for C++)
  TARGET  the original function's name in build/GNOE78/asm (e.g. fn_7F004110)
  -v      ProDG version folder under build/compilers/ProDG (default 3.7), or
          "all" to try every version
  -q      print only the summary line

Instructions are compared as raw 32-bit words. Fields that the linker fills in
(relocations: call targets, symbol addresses, small-data offsets) are masked on
both sides, so `bl foo` matches `bl fn_7F001234`. Branches inside the function
are compared exactly.

Default flags: -O2. Exit code 0 when the function matches with every version tried.
"""
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BIN = ROOT / "build/binutils"
PRODG = ROOT / "build/compilers/ProDG"
WIBO = ROOT / "build/tools/wibo"

# Masks for relocated fields, by relocation type.
RELOC_MASKS = {
    "R_PPC_ADDR16_HA": 0xFFFF,
    "R_PPC_ADDR16_HI": 0xFFFF,
    "R_PPC_ADDR16_LO": 0xFFFF,
    "R_PPC_EMB_SDA21": 0x1FFFFF,
    "R_PPC_REL24": 0x03FFFFFC,
    "R_PPC_REL14": 0xFFFC,
}


def target_words(name):
    """(word, mask, text) for each instruction of an original function."""
    pattern = re.compile(rf"^\.fn {re.escape(name)},")
    for path in sorted((ROOT / "build/GNOE78/asm").rglob("*.s")):
        lines = path.read_text().splitlines()
        for i, line in enumerate(lines):
            if pattern.match(line):
                out = []
                for line2 in lines[i + 1 :]:
                    if line2.startswith(".endfn"):
                        return out
                    m = re.match(r"/\* [0-9A-F]+ [0-9A-F]+  ((?:[0-9A-F]{2} ){4})\*/\t(.*)", line2)
                    if not m:
                        continue
                    word = int(m.group(1).replace(" ", ""), 16)
                    text = m.group(2)
                    mask = 0
                    if "@sda21" in text:
                        mask = RELOC_MASKS["R_PPC_EMB_SDA21"]
                    elif "@ha" in text or "@l" in text or "@h" in text:
                        mask = 0xFFFF
                    elif re.match(r"b\w*l?\s+(fn_|lbl_|gap_)", text) and not text.startswith("b."):
                        mask = RELOC_MASKS["R_PPC_REL24"] if (word >> 26) == 18 else RELOC_MASKS["R_PPC_REL14"]
                    out.append((word, mask, text))
    sys.exit(f"{name} not found in build/GNOE78/asm")


def object_words(obj, symbol):
    """(word, mask, text) for each instruction of a function in a compiled object."""
    dump = subprocess.run(
        [BIN / "powerpc-eabi-objdump", "-dr", "-M", "gekko", "--disassemble=" + symbol, obj],
        capture_output=True, text=True, check=True,
    ).stdout
    out, relocs = [], {}
    for line in dump.splitlines():
        m = re.match(r"\s+([0-9a-f]+):\s+((?:[0-9a-f]{2} ){4})\s*(.*)", line)
        if m:
            out.append([int(m.group(1), 16), int(m.group(2).replace(" ", ""), 16), 0, m.group(3)])
            continue
        m = re.match(r"\s+([0-9a-f]+):\s+(R_PPC_\w+)\s+(.*)", line)
        if m and out:
            off = int(m.group(1), 16) & ~3
            for ins in out:
                if ins[0] == off:
                    ins[2] |= RELOC_MASKS.get(m.group(2), 0xFFFFFFFF)
                    ins[3] += f"  <{m.group(3)}>"
    if not out:
        sys.exit(f"{symbol} not found in {obj}")
    return [(w, mask, text) for _, w, mask, text in out]


def compile_src(src, version, flags, out):
    cc = PRODG / version
    env = dict(os.environ, SN_NGC_PATH=str(cc))
    r = subprocess.run(
        [WIBO, cc / "ngccc.exe", "-O2", *flags, "-c", src, "-o", out],
        env=env, capture_output=True, text=True,
    )
    if r.returncode:
        sys.exit(f"ProDG {version} failed:\n{r.stdout}{r.stderr}")


def compare(ours, theirs, verbose):
    ok = len(ours) == len(theirs)
    diffs = 0
    rows = []
    for i in range(max(len(ours), len(theirs))):
        a = ours[i] if i < len(ours) else None
        b = theirs[i] if i < len(theirs) else None
        same = a and b and (a[0] & ~(a[1] | b[1])) == (b[0] & ~(a[1] | b[1]))
        if not same:
            diffs += 1
            ok = False
        rows.append(("  " if same else "!!") + f" {a[2] if a else '':<44} {b[2] if b else ''}")
    if verbose:
        print(f"   {'compiled':<44} original")
        print("\n".join(rows))
    return ok, diffs


def main():
    args = sys.argv[1:]
    flags = []
    if "--" in args:
        flags = args[args.index("--") + 1 :]
        args = args[: args.index("--")]
    version, quiet = "3.7", False
    if "-v" in args:
        version = args[args.index("-v") + 1]
        del args[args.index("-v") : args.index("-v") + 2]
    if "-q" in args:
        quiet = True
        args.remove("-q")
    src, symbol, target = args
    versions = sorted(p.name for p in PRODG.iterdir()) if version == "all" else [version]
    theirs = target_words(target)
    all_ok = True
    with tempfile.TemporaryDirectory() as tmp:
        for v in versions:
            obj = Path(tmp) / f"out_{v}.o"
            compile_src(src, v, flags, obj)
            ours = object_words(obj, symbol)
            ok, diffs = compare(ours, theirs, verbose=not quiet and len(versions) == 1)
            all_ok &= ok
            print(f"ProDG {v:8} {'MATCH' if ok else 'differs'}: {len(ours)} vs {len(theirs)} instructions, {diffs} differ")
    sys.exit(0 if all_ok else 1)


if __name__ == "__main__":
    main()
