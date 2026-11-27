#!/usr/bin/env python3
"""Name C library functions in main.dol from compiled newlib source.

SN's C library is newlib 1.8.2. This compiles newlib's sources with ProDG
(-O2 -mfast-cast -fno-common, as the Lego Star Wars decomp found for SN's
libc) and compares each function with every function in main.dol's .text of
the same size, using tools/fncmp.py's checks. A name is proposed only when
exactly one original function matches. --apply renames only VERIFIED matches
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

# ProDG ships no C headers, and newlib expects the compiler's own two.
COMPILER_HEADERS = {
    "stddef.h": """#ifndef _STDDEF_H
#define _STDDEF_H
typedef unsigned long size_t;
typedef long ptrdiff_t;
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
#define CHAR_MIN 0
#define CHAR_MAX 255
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
                cc = fncmp.PRODG / "3.7"
                env = dict(fncmp.os.environ, SN_NGC_PATH=str(cc))
                r = subprocess.run([fncmp.WIBO, cc / "ngccc.exe", "-E", "-DNDEBUG=1", f"-I{tmp}", f"-I{include}", src, "-o", pre],
                                   env=env, capture_output=True, text=True)
                if r.returncode or "error" in r.stderr or "No such file" in r.stderr:
                    # -E exits 0 even when a header is missing.
                    print(f"{src.name}: preprocessing failed, skipped: {r.stderr.strip().splitlines()[0]}")
                    continue
                obj = Path(tmp) / (src.stem + ".o")
                r = subprocess.run([fncmp.WIBO, cc / "ngccc.exe", "-O2", *FLAGS, "-c", pre, "-o", obj],
                                   env=env, capture_output=True, text=True)
                if r.returncode:
                    print(f"{src.name}: compile failed, skipped: {r.stderr.strip().splitlines()[0]}")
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
                    if len(hits) == 1:
                        proposals.append((sym["name"], hits[0][0], hits[0][1]))
                    elif hits:
                        print(f"{sym['name']}: {len(hits)} candidates, not named: {', '.join(h for h, _ in hits)}")
    for name, cand, result in proposals:
        state = "VERIFIED" if result == fncmp.VERIFIED else "UNVERIFIED (calls unnamed functions)"
        same = " (already named)" if cand == name else ""
        print(f"{cand} = {name}: {state}{same}")
    if apply:
        for name, cand, result in proposals:
            if cand != name and result == fncmp.VERIFIED:
                rename.rename(cand, name, reason="byte-for-byte match with newlib 1.8.2")


if __name__ == "__main__":
    main()
