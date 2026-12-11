#!/usr/bin/env python3
"""Find the header-string includes a unit's `.rodata` starts with.

Usage: tools/headertry.py UNIT ...       (UNIT like game/AFoo)

Every ProDG file's `.rodata` starts with `"bad_alloc"` and then the strings
of the inline functions of the headers it includes: `toshi/TRenderName.h`
(`""`, `[ERROR]...`), `toshi/TSkeleton.h` (`[ERROR]...`),
`toshi/TTextureFactory.h` (the two HAL names), `game/TUnk7F20EFA4.h` (an
`L""`). For each unit this tries every ordered set of up to three of them
right after `#include <new>` and keeps the one with the fewest differing
words in tools/poolmap.py, if it beats the current file and
`tools/fncmp.py --all -q` is unchanged. The unit needs its `.rodata` range.
Run the usual checks after (both `OK`s, tools/check_link.py,
tools/report_diff.py): a better pool can still move a function's constant
out of its slot.
"""
import itertools
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
HEADERS = ["toshi/TRenderName.h", "toshi/TSkeleton.h", "toshi/TTextureFactory.h", "game/TUnk7F20EFA4.h"]


def run(cmd):
    return subprocess.run(cmd, cwd=ROOT, shell=True, capture_output=True, text=True)


def pool_diffs(unit):
    if run(f"ninja build/GNOE78/src/{unit}.o").returncode:
        return 10 ** 6
    return run(f"python3 tools/poolmap.py {unit}").stdout.count("!!")


def fncmp_lines(src):
    return [l for l in run(f"python3 tools/fncmp.py {src} --all -q").stdout.splitlines() if "summary" not in l]


def with_headers(text, headers):
    for h in headers:
        text = text.replace(f'#include "{h}"\n', "", 1)
    return text.replace("#include <new>\n", "#include <new>\n" + "".join(f'#include "{h}"\n' for h in headers), 1)


def main():
    sets = [c for n in (1, 2, 3) for c in itertools.permutations(HEADERS, n)]
    for unit in sys.argv[1:]:
        src = ROOT / f"src/{unit}.cpp"
        orig = src.read_text()
        base = pool_diffs(unit)
        before = fncmp_lines(f"src/{unit}.cpp")
        best = (base, None, None)
        for headers in sets:
            text = with_headers(orig, headers)
            src.write_text(text)
            d = pool_diffs(unit)
            if d < best[0]:
                best = (d, headers, text)
        if best[1]:
            src.write_text(best[2])
            if fncmp_lines(f"src/{unit}.cpp") == before:
                run(f"ninja build/GNOE78/src/{unit}.o")
                print(f"keep {unit}: {base} -> {best[0]} differing words with {', '.join(best[1])}", flush=True)
                continue
        src.write_text(orig)
        run(f"ninja build/GNOE78/src/{unit}.o")
        print(f"none {unit}: {base} differing words", flush=True)


if __name__ == "__main__":
    main()
