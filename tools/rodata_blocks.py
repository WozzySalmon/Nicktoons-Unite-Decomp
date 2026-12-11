#!/usr/bin/env python3
"""Find the original source files inside a unit through their "bad_alloc" blocks.

Every ProDG source file that includes <new> starts its .rodata with
"bad_alloc", so each "bad_alloc" in the original .rodata starts one source
file's data. A unit whose functions read data from more than one block was
several source files in the original, and can be split
(tools/splitunit.py) so that its fully matched pieces link on their own.

Usage:
  tools/rodata_blocks.py list I [J ...] | I-J   address, size and strings of blocks
  tools/rodata_blocks.py unit UNIT ...           each function of UNIT (address
                                                 order): fncmp status, blocks it reads
  tools/rodata_blocks.py multi                   NonMatching units that read more
                                                 than one block, with how many
                                                 differing functions each block has

Statuses come from the fncmp snapshots (tools/fncmp_snapshot.py): V
VERIFIED, U UNVERIFIED, d differs, M MISSING, ? no snapshot.
"""
import bisect
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import ROOT, RODATA_START, bad_alloc_blocks, configure_status, original_section, \
    read_snapshot, symbols  # noqa: E402

LABEL_RE = re.compile(r"([A-Za-z_][\w.$]*)@(?:ha|l|sda21)")


def cmd_list(args):
    start, rodata = original_section(RODATA_START)
    bads = bad_alloc_blocks()
    idx = []
    for a in args:
        if "-" in a:
            x, y = map(int, a.split("-"))
            idx += range(x, y + 1)
        else:
            idx.append(int(a))
    for i in idx:
        a = bads[i]
        b = bads[i + 1] if i + 1 < len(bads) else start + len(rodata)
        ss = [s.decode() for s in re.findall(rb"[\x20-\x7e]{4,}", rodata[a - start:b - start])][1:]
        ss = [s for s in ss if not s.startswith("[ERROR]") and not s.startswith("TTexture")]
        head = rodata[a - start + 12:a - start + 16].hex()
        print(f"{i} {a:#010x} {b:#010x} size {b - a:#x} after:{head} {ss[:8]}")


def unit_functions(unit, addr, bads):
    """[(address, name, set of block indexes)] in the unit's asm order."""
    path = ROOT / "build/GNOE78/asm" / f"{unit}.s"
    if not path.exists():
        return []
    seq, fn = [], None
    for line in open(path):
        m = re.match(r"\.fn (\S+),", line)
        if m:
            fn = m.group(1)
            seq.append([addr.get(fn, ("", 0))[1], fn, set()])
            continue
        if fn:
            for lab in LABEL_RE.findall(line):
                s = addr.get(lab)
                if s and s[0] == "rodata":
                    i = bisect.bisect_right(bads, s[1]) - 1
                    if i >= 0:  # data before the first "bad_alloc" belongs to no block
                        seq[-1][2].add(i)
    return seq


def load():
    addr = {n: (sec, a) for n, sec, a, _, _ in symbols()}
    return addr, bad_alloc_blocks()


def cmd_unit(units):
    addr, bads = load()
    for u in units:
        st = {k: v[0][0] for k, v in read_snapshot(u).items()}
        print("=====", u)
        for a, n, bs in unit_functions(u, addr, bads):
            print(f"  {a:08X} {st.get(n, '?')} {','.join(str(b) for b in sorted(bs)):12s} {n[:70]}")


def cmd_multi():
    addr, bads = load()
    for u, s in configure_status().items():
        if s != "NonMatching" or not (ROOT / "src" / f"{u}.cpp").exists():
            continue
        seq = unit_functions(u, addr, bads)
        st = {k: v[0] for k, v in read_snapshot(u).items()}
        per = {}
        for _, n, bs in seq:
            for b in bs:
                per.setdefault(b, set()).add(n)
        if len(per) < 2:
            continue
        summ = []
        for b in sorted(per):
            fs = per[b]
            bad = sum(1 for x in fs if st.get(x) in ("differs", "MISSING", None))
            summ.append(f"blk{b}@{bads[b]:#x}:{len(fs)}fn/{bad}bad")
        print(u, len(per), " ".join(summ))


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ("list", "unit", "multi"):
        sys.exit(__doc__)
    cmd, rest = sys.argv[1], sys.argv[2:]
    if cmd == "list":
        cmd_list(rest)
    elif cmd == "unit":
        cmd_unit([u[:-4] if u.endswith(".cpp") else u for u in rest])
    else:
        cmd_multi()


if __name__ == "__main__":
    main()
