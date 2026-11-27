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

Instructions are compared as raw 32-bit words. A field that the linker fills in
(a relocation: call target, symbol address, small-data offset) is ignored only
when both sides have the same kind of relocation on that instruction, so
`bl foo` matches `bl fn_7F001234` but `lwz r3, 0x44(r3)` doesn't match a
small-data load. A relocation on one side only is a mismatch (marked "~~"); this
also happens where dtk didn't symbolize an address in the original.

Branches inside the function are compared exactly: ProDG puts a relocation on
them too (to the section plus an offset), which is resolved here.

Where both sides' relocation targets are names in config/GNOE78/symbols.txt
(plus an offset), their addresses must be the same too (marked "@@" if not), so
storing to the wrong one of two globals is caught. A call to another function
in the same file is named from the object's symbols first, so it is checked too.
A compiled name that isn't in symbols.txt yet (a new mangled name) must still
pair with one original name throughout the function, and each original name
with one compiled name (marked "%%" if not); that catches two swapped calls or
stores. A section-relative target (".rodata+0x10", a string) is not checked; the
-q line counts the relocations that weren't checked against addresses.

Default flags are the game's (configure.py cflags_game): -O2 -fno-weak and the
include paths. Exit code 0 when the function matches with every version tried.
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

SYMBOLS = ROOT / "config/GNOE78/symbols.txt"

DEFAULT_FLAGS = ["-O2", "-fno-weak", f"-I{ROOT / 'include'}", f"-I{ROOT / 'build/GNOE78/include'}"]

# Relocation kinds and the field each one fills in.
# The three 16-bit address halves are separate kinds, so `@ha` doesn't match `@h`.
KIND_MASKS = {"addr16_ha": 0xFFFF, "addr16_h": 0xFFFF, "addr16_l": 0xFFFF,
              "sda21": 0x1FFFFF, "rel24": 0x03FFFFFC, "rel14": 0xFFFC}
RELOC_KINDS = {
    "R_PPC_ADDR16_HA": "addr16_ha",
    "R_PPC_ADDR16_HI": "addr16_h",
    "R_PPC_ADDR16_LO": "addr16_l",
    "R_PPC_EMB_SDA21": "sda21",
    "R_PPC_REL24": "rel24",
    "R_PPC_REL14": "rel14",
}


def original_target(text, kind):
    """The symbol (name or name+0xN) a relocated instruction in the original refers to."""
    if kind and (kind == "sda21" or kind.startswith("addr16")):
        m = re.search(r"([^\s,()]+)@(?:sda21|ha|h|l)\b", text)
        return m.group(1) if m else None
    if kind in ("rel24", "rel14"):
        return text.split()[-1].split(",")[-1]
    return None


_symbols = None


def symbol_address(target):
    """Address of `name` or `name+0xN` from symbols.txt, or None if unknown."""
    global _symbols
    if _symbols is None:
        _symbols = {}
        for line in open(SYMBOLS):
            m = re.match(r"(\S+) = \.\w+:0x([0-9A-Fa-f]+);", line)
            if m:
                _symbols[m.group(1)] = int(m.group(2), 16)
    if not target:
        return None
    m = re.fullmatch(r"(.+?)(?:\+(0x[0-9a-fA-F]+))?", target)
    base = _symbols.get(m.group(1))
    return None if base is None else base + int(m.group(2) or "0", 16)


def target_words(name):
    """(word, relocation kind or None, text) for each instruction of an original function."""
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
                    kind = None
                    opcode = word >> 26
                    if "@sda21" in text:
                        kind = "sda21"
                    elif re.search(r"@(ha|h|l)\b", text):
                        kind = "addr16_" + re.search(r"@(ha|h|l)\b", text).group(1)
                    elif opcode in (16, 18) and ".L_" not in text:
                        # A branch to a symbol rather than a local label
                        kind = "rel24" if opcode == 18 else "rel14"
                    out.append((word, kind, text, original_target(text, kind)))
    sys.exit(f"{name} not found in build/GNOE78/asm")


def object_words(obj, symbol):
    """(word, relocation kind or None, text) for each instruction of a compiled function."""
    dump = subprocess.run(
        [BIN / "powerpc-eabi-objdump", "-dr", "-M", "gekko", "--disassemble=" + symbol, obj],
        capture_output=True, text=True, check=True,
    ).stdout
    out, pending = [], []
    for line in dump.splitlines():
        m = re.match(r"\s+([0-9a-f]+):\s+((?:[0-9a-f]{2} ){4})\s*(.*)", line)
        if m:
            out.append([int(m.group(1), 16), int(m.group(2).replace(" ", ""), 16), None, m.group(3), None])
            continue
        m = re.match(r"\s+([0-9a-f]+):\s+(R_PPC_\w+)\s+(\S+)", line)
        if m and out:
            off = int(m.group(1), 16) & ~3
            ins = next((i for i in out if i[0] == off), None)
            if ins is None:
                continue
            rtype, target = m.group(2), m.group(3)
            ins[2] = RELOC_KINDS.get(rtype, rtype)
            ins[3] += f"  <{target}>"
            ins[4] = target
            pending.append((ins, target))
    if not out:
        sys.exit(f"{symbol} not found in {obj}")
    # A branch to this section plus an offset that lands inside the function is a
    # branch inside it: put the real distance in and compare it exactly. (One that
    # lands outside is a call to another function in the file, and stays a relocation.)
    # A call to another function in the same file is section+offset too: name it
    # from the object's symbols, so its address can be checked like any other call.
    start, end = out[0][0], out[-1][0] + 4
    funcs = {}
    for line in subprocess.run([BIN / "powerpc-eabi-nm", obj], capture_output=True, text=True, check=True).stdout.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in "Tt":
            funcs[int(parts[0], 16)] = parts[2]
    for ins, target in pending:
        local = re.fullmatch(r"\.(?:text|vmtext)(?:\+0x([0-9a-f]+))?", target)
        if ins[2] in ("rel14", "rel24") and local:
            dest = int(local.group(1) or "0", 16)
            if start <= dest < end:
                field = KIND_MASKS[ins[2]]
                ins[1] = (ins[1] & ~field) | ((dest - ins[0]) & field)
                ins[2] = None
            elif dest in funcs:
                ins[4] = funcs[dest]
                ins[3] += f" = {funcs[dest]}"
    return [(w, kind, text, target if kind else None) for _, w, kind, text, target in out]


def compile_src(src, version, flags, out):
    cc = PRODG / version
    env = dict(os.environ, SN_NGC_PATH=str(cc))
    r = subprocess.run(
        [WIBO, cc / "ngccc.exe", *DEFAULT_FLAGS, *flags, "-c", src, "-o", out],
        env=env, capture_output=True, text=True,
    )
    if r.returncode:
        sys.exit(f"ProDG {version} failed:\n{r.stdout}{r.stderr}")


def compare(ours, theirs, verbose):
    ok = len(ours) == len(theirs)
    diffs = 0
    unchecked = 0
    # A compiled name with no address yet must still point at one original
    # address everywhere in the function, and two names at two addresses.
    pairing, back = {}, {}
    rows = []
    for i in range(max(len(ours), len(theirs))):
        a = ours[i] if i < len(ours) else None
        b = theirs[i] if i < len(theirs) else None
        mark = "!!"
        same = False
        if a and b and a[1] != b[1]:
            mark = "~~"  # relocation on one side only, or of different kinds
        elif a and b:
            mask = KIND_MASKS.get(a[1], 0xFFFFFFFF) if a[1] else 0
            same = (a[0] & ~mask) == (b[0] & ~mask)
            ours_addr, theirs_addr = symbol_address(a[3]), symbol_address(b[3])
            if same and ours_addr is not None and theirs_addr is not None and ours_addr != theirs_addr:
                same, mark = False, "@@"  # same instruction, different symbol
            elif same and a[1] and (ours_addr is None or theirs_addr is None):
                strip = lambda t: re.sub(r"\+0x[0-9a-fA-F]+$", "", t or "")
                ours_key, theirs_key = strip(a[3]), strip(b[3])
                # Section-relative names (".rodata+0x10") stand for many objects.
                if ours_key and theirs_key and not ours_key.startswith(".") and (
                    pairing.setdefault(ours_key, theirs_key) != theirs_key
                    or back.setdefault(theirs_key, ours_key) != ours_key
                ):
                    same, mark = False, "%%"  # one name, two targets (or two names, one target)
                else:
                    unchecked += 1
        if not same:
            diffs += 1
            ok = False
        rows.append(("  " if same else mark) + f" {a[2] if a else '':<44} {b[2] if b else ''}")
    if verbose:
        print(f"   {'compiled':<44} original")
        print("\n".join(rows))
    return ok, diffs, unchecked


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
            ok, diffs, unchecked = compare(ours, theirs, verbose=not quiet and len(versions) == 1)
            all_ok &= ok
            print(f"ProDG {v:8} {'MATCH' if ok else 'differs'}: {len(ours)} vs {len(theirs)} instructions, {diffs} differ"
                  + (f" ({unchecked} targets checked for consistency only, not address)" if unchecked else ""))
    sys.exit(0 if all_ok else 1)


if __name__ == "__main__":
    main()
