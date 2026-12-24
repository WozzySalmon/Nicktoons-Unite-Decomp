#!/bin/bash
# tools/scheddump.sh SRC FUNC_REGEX [extra compiler flags...]
#
# Compiles SRC with ProDG 3.9.3 (-O2, the game's flags) and -dS
# -fsched-verbose-3, and prints, for the functions whose name matches
# FUNC_REGEX, the first scheduling pass's regions: each region's blocks and
# an estimate of its size, then each block's probability and the number of
# instructions moved between blocks.
#
# A region is an inner loop whose blocks the scheduler may move instructions
# between ("interblock" motion; "speculative" when the earlier block doesn't
# always lead to the later one). A loop becomes a region only if it has at
# most 10 blocks and at most 100 insns, counting notes (deleted insns,
# inline-function block notes) as well as real instructions. See
# docs/prodg_notes.md ("Interblock scheduling").
#
# The size is estimated from the dump after scheduling, so it can be off by
# a few. cc1plus writes the dump next to its temporary input (Z:/tmp, so
# /tmp here); this script deletes it afterwards.
set -e
R="$(cd "$(dirname "$0")/.." && pwd)"
src=$1
fn=$2
shift 2
d=$(mktemp -d /dev/shm/scheddump.XXXX)
n=sd$$  # unique, so several runs at once don't read each other's dump
trap 'rm -rf "$d"; rm -f /tmp/$n*.sched' EXIT
cp "$src" "$d/$n.cpp"
(cd "$d" && SN_NGC_PATH="$R/build/compilers/ProDG/3.9.3" timeout 300 \
    "$R/build/tools/wibo" "$R/build/compilers/ProDG/3.9.3/ngccc.exe" \
    -O2 -ffast-math -g -fno-weak -I"$R/include" -I"$R/build/GNOE78/include" "$@" -dS \
    -fsched-verbose-3 -c $n.cpp -o $n.o >/dev/null 2>&1) || true
f=$(ls -t /tmp/$n*.sched 2>/dev/null | head -1)
if [ -z "$f" ]; then
    echo "scheddump: no dump written (compile error?)" >&2
    exit 1
fi
python3 - "$f" "$fn" <<'EOF'
import re
import sys

text = open(sys.argv[1]).read()
for m in re.finditer(r'^;; Function (.*)$', text, re.M):
    if not re.search(sys.argv[2], m.group(1)):
        continue
    end = text.find('\n;; Function', m.end())
    s = text[m.end():end if end > 0 else len(text)]
    print(';; Function', m.group(1))
    blocks = {b: (h, e) for b, h, e in re.findall(
        r'-- basic block (\d+) from (\d+) to (\d+) -- before reload', s)}
    start = s.find('\n(note')
    uids = re.findall(r'\n\((?:insn|jump_insn|call_insn|note|code_label|barrier)'
                      r'(?:/\w+)? (\d+)', s[start:])
    pos = {u: i for i, u in enumerate(uids)}
    for rgn, n, bbs in re.findall(r'rgn (\d+) nr_blocks (\d+):\n;;\tbb/block: ([^\n]*)', s):
        size = 0
        for pair in bbs.split():
            h, e = blocks.get(pair.split('/')[1], ('', ''))
            if h in pos and e in pos:
                size += pos[e] - pos[h]
        print(f'  region {rgn}: {n} blocks, about {size} insns and notes ({bbs.strip()})')
    for line in re.findall(r';;  bb_prob\(.*', s):
        print(' ', line[3:])
    for line in re.findall(r';; Procedure interblock/speculative motions.*', s):
        print(' ', line[3:])
EOF
