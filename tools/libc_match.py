#!/usr/bin/env python3
"""Name C library functions in main.dol from compiled newlib source.

SN's C library is newlib 1.8.2. This compiles newlib's sources with ProDG
(-O2 -mfast-cast -fno-common, as the Lego Star Wars decomp found for SN's
libc) and compares each function with every function in main.dol's .text of
the same size, using tools/fncmp.py's checks. A name is proposed only when
exactly one original function matches, that function matches no other newlib
function, it has at least 6 instructions, and it is still unnamed (fn_). --apply renames only VERIFIED matches
(through tools/rename.py, so never to a name rejected_renames.tsv lists for
that address). An UNVERIFIED match calls a function that isn't named yet: run
ninja after --apply and try again.

Usage:
  tools/libc_match.py [--newlib DIR] [--apply] [DIR_UNDER_LIBC ...]

  --newlib  newlib source tree (default /root/tools/newlib/src/newlib-1.8.2,
            from https://sourceware.org/pub/newlib/newlib-1.8.2.tar.gz)
  --apply   rename the matched functions in config/GNOE78/symbols.txt
  DIRS      folders under newlib/libc to try (default: string ctype)
"""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import fncmp  # noqa: E402
import rename  # noqa: E402

ROOT = fncmp.ROOT
FLAGS = ["-mfast-cast", "-fno-common", "-DNDEBUG=1"]
TEXT_ASM = ROOT / "build/GNOE78/asm/auto_04_800034A0_text.s"
# Shorter functions (stubs, `return 0`) look the same as unrelated SDK code.
MIN_INSTRUCTIONS = 6


def failed(stderr):
    """The first error line of a GCC 2.95 run, or None. Its errors are
    `file:line: message` without the word "error", and -E exits 0 even
    when a header is missing."""
    for line in stderr.splitlines():
        if re.search(r":\d+: ", line) and "warning:" not in line:
            return line
    return None

# ProDG ships no C headers, and newlib expects the compiler's own two. The
# types are ProDG's own (`ngccc -E -dM`: __SIZE_TYPE__ unsigned, __PTRDIFF_TYPE__
# int); `unsigned long` for size_t changes the code of memchr, memcmp and memset.
# Plain char is signed in cc1, although cpp defines __CHAR_UNSIGNED__.
COMPILER_HEADERS = {
    "stddef.h": """#ifndef _STDDEF_H
#define _STDDEF_H
typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef int wchar_t;
#define NULL 0
#define offsetof(T, m) ((size_t)&((T *)0)->m)
#endif
""",
    "limits.h": """#ifndef _LIMITS_H
#define _LIMITS_H
#define CHAR_BIT 8
#define SCHAR_MIN (-128)
#define SCHAR_MAX 127
#define UCHAR_MAX 255
#define CHAR_MIN (-128)
#define CHAR_MAX 127
#define SHRT_MIN (-32768)
#define SHRT_MAX 32767
#define USHRT_MAX 65535
#define INT_MIN (-2147483647 - 1)
#define INT_MAX 2147483647
#define UINT_MAX 4294967295U
#define LONG_MIN (-2147483647L - 1)
#define LONG_MAX 2147483647L
#define ULONG_MAX 4294967295UL
#endif
""",
}


def main():
    args = sys.argv[1:]
    newlib = Path("/root/tools/newlib/src/newlib-1.8.2")
    if "--newlib" in args:
        newlib = Path(args[args.index("--newlib") + 1])
        del args[args.index("--newlib") : args.index("--newlib") + 2]
    apply = "--apply" in args
    if apply:
        args.remove("--apply")
    dirs = args or ["string", "ctype"]
    libc = newlib / "newlib/libc"
    include = libc / "include"

    originals = fncmp.functions_in_file(TEXT_ASM)
    sizes = {}
    for name, ins in originals.items():
        sizes.setdefault(len(ins), []).append(name)

    proposals = []
    with tempfile.TemporaryDirectory() as tmp:
        for name, text in COMPILER_HEADERS.items():
            (Path(tmp) / name).write_text(text)
        for d in dirs:
            for src in sorted((libc / d).glob("*.c")):
                pre = Path(tmp) / src.name
                cc = fncmp.PRODG / fncmp.prodg_cc.game_version()
                env = dict(fncmp.os.environ, SN_NGC_PATH=str(cc))
                r = subprocess.run([fncmp.WIBO, cc / "ngccc.exe", "-E", "-DNDEBUG=1", f"-I{tmp}", f"-I{include}", src, "-o", pre],
                                   env=env, capture_output=True, text=True)
                error = failed(r.stderr) or (f"exit code {r.returncode}" if r.returncode else None)
                if error:
                    print(f"{src.name}: preprocessing failed, skipped: {error}")
                    continue
                obj = Path(tmp) / (src.stem + ".o")
                r = subprocess.run([fncmp.WIBO, cc / "ngccc.exe", "-O2", *FLAGS, "-c", pre, "-o", obj],
                                   env=env, capture_output=True, text=True)
                if r.returncode:
                    print(f"{src.name}: compile failed, skipped: {failed(r.stderr) or r.returncode}")
                    continue
                elf = fncmp.Elf(obj)
                for sym in elf.symbols:
                    if sym["type"] != 2 or not sym["size"]:
                        continue
                    ours = fncmp.object_words(elf, obj, sym["name"])
                    hits = []
                    for cand in sizes.get(len(ours), []):
                        result, diffs, unverified = fncmp.compare(elf, ours, originals[cand], verbose=False)
                        if result != fncmp.DIFFERS:
                            hits.append((cand, result))
                    if len(ours) < MIN_INSTRUCTIONS:
                        continue
                    if len(hits) == 1:
                        proposals.append((sym["name"], hits[0][0], hits[0][1]))
                    elif hits:
                        print(f"{sym['name']}: {len(hits)} candidates, not named: {', '.join(h for h, _ in hits)}")
    # One original function can match several newlib functions (div and ldiv
    # compile the same): then none of the names is proven.
    by_original = {}
    for name, cand, result in proposals:
        by_original.setdefault(cand, []).append(name)
    rejected = rename.rejected()
    named, ambiguous = [], set()
    for name, cand, result in proposals:
        address = fncmp.symbol_address(cand)
        if len(by_original[cand]) > 1:
            if cand not in ambiguous:
                print(f"{cand}: matches {', '.join(by_original[cand])}, not named")
            ambiguous.add(cand)
        elif name in rejected.get(address, {}):
            print(f"{cand} = {name}: listed in rejected_renames.tsv, not named")
        elif cand == name:
            print(f"{cand} = {name}: {'VERIFIED' if result == fncmp.VERIFIED else 'UNVERIFIED'} (already named)")
        elif not cand.startswith("fn_"):
            print(f"{cand} = {name}: already has another name, not renamed")
        elif result != fncmp.VERIFIED:
            print(f"{cand} = {name}: UNVERIFIED (calls unnamed functions; name those, rebuild, run again)")
        else:
            print(f"{cand} = {name}: VERIFIED")
            named.append((cand, name))
    if apply:
        for cand, name in named:
            rename.rename(cand, name, reason="byte-for-byte match with newlib 1.8.2")

if __name__ == "__main__":
    main()
