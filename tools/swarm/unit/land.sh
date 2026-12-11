#!/bin/sh
# land.sh ID TITLE [BODY]: merge a reviewed job into main and commit it.
#
# Rebase on main, fix the unit's own labels (fix_labels.py), require every
# function VERIFIED (except the _GLOBAL_ pair) and a clean autofeedback,
# merge, build main (both OKs, check_link with 0 missing), commit with
# TITLE/BODY, remove the worktree. Stops at the first failure.
# NONMATCHING=1 sh land.sh ...: land a unit that stays NonMatching (real
# source, not linked): the differing functions are listed, not required.
# NAME=toshi/X.cpp: merge the unit under another file name.
set -e
cd /root/projects/nu-swarm
id=$1; title=$2; body=$3
# Its own temp folder: ProDG's temp file names are the same in every process,
# so a build here could clash with a worker's (a hung ngcas, 2026-11-28).
mkdir -p tmp/land_$id; export TMP=$PWD/tmp/land_$id TEMP=$PWD/tmp/land_$id TMPDIR=$PWD/tmp/land_$id
if systemctl is-active -q nu-revise-$id; then echo "$id: a revision is running"; exit 1; fi
exec 9>jobs/$id/quick.lock
flock -n 9 || { echo "$id: another quick.sh is working on it"; exit 1; }
# Not piped into tail: a conflict must stop here, not end in a build error.
timeout 900 python3 rebase_wt.py $id > tmp/rebase_$id.log 2>&1 || { tail -3 tmp/rebase_$id.log; echo "$id: the rebase stopped (above)"; exit 1; }
tail -1 tmp/rebase_$id.log
python3 fix_labels.py $id || { echo "$id: fix_labels.py failed (above)"; exit 1; }
wt=wt/$id
name=$(python3 -c "import json;print(json.load(open('$wt/link.json'))['name'])")
(cd $wt && python3 configure.py >/dev/null 2>&1 && rm -f build/GNOE78/ok && ninja >/dev/null 2>&1) || { echo "$id: the worktree build fails"; exit 1; }
# A data section whose compiled size differs from its range breaks the OK
# check after the merge; say which one before merging.
python3 - $wt $name <<'PY'
import json, subprocess, sys
wt, name = sys.argv[1], sys.argv[2]
j = json.load(open(wt + "/link.json"))
if j.get("matching"):
    out = subprocess.run([wt + "/build/binutils/powerpc-eabi-objdump", "-h", wt + "/build/GNOE78/src/" + name[:-4] + ".o"], capture_output=True, text=True).stdout
    sizes = {l.split()[1]: int(l.split()[2], 16) for l in out.splitlines() if l[:4].strip().isdigit()}
    for sec, (a, b) in j.get("ranges", {}).items():
        n = int(b, 16) - int(a, 16)
        if sec in sizes and sizes[sec] != n and not (n - sizes[sec] < 8 and n > sizes[sec] and sec != ".rodata"):
            print(f"land: WARNING {sec} is 0x{sizes[sec]:X} bytes compiled, its range is 0x{n:X}")
PY
bad=0
for f in $(cd $wt && build/binutils/powerpc-eabi-objdump -t build/GNOE78/src/${name%.cpp}.o | awk '$3=="F" {print $NF}' | grep -v "^__static\|^_GLOBAL_"); do
  r=$(cd $wt && python3 tools/fncmp.py src/$name $f $f -q 2>&1 | tail -1)
  case "$r" in *VERIFIED:*) case "$r" in *UNVERIFIED*) echo "  $f: $r"; bad=1;; esac;; *) echo "  $f: $r"; bad=1;; esac
done
if [ "$NONMATCHING" = 1 ]; then
  python3 - $wt <<'PY'
import json, sys
p = sys.argv[1] + "/link.json"
j = json.load(open(p)); j["matching"] = False
open(p, "w").write(json.dumps(j, indent=1) + "\n")
PY
  sed -i "s|Object(Matching, \"$name\")|Object(NonMatching, \"$name\")|" $wt/configure.py
else
  [ $bad = 0 ] || { echo "$id: not every function verifies"; exit 1; }
fi
python3 check_data.py $wt || { echo "$id: its data differs from the original (above)"; exit 1; }
python3 check_layout_wt.py $wt || { echo "$id: a shared header's member is away from its comment (above)"; exit 1; }
# A shared header or another unit's source can un-match a NonMatching unit's
# functions, which the OK check never sees (TGUIColour, 318d2f31).
python3 check_nm_regress.py $id > tmp/nmreg_$id.log 2>&1 || { tail -8 tmp/nmreg_$id.log; echo "$id: another NonMatching unit loses matched functions (above)"; exit 1; }
python3 check_slots.py wt/$id > tmp/slots_$id.log 2>&1 || { grep -A3 "^NEW" tmp/slots_$id.log | head -12; echo "$id: a virtual slot has different argument lists in different classes (above)"; exit 1; }
fb=$(python3 autofeedback.py $id) || { echo "$id: autofeedback.py crashed"; exit 1; }
# AF_OK=1: a reviewer checked the findings by hand (they are the review's own edits).
[ -z "$fb" ] || [ "$AF_OK" = 1 ] || { echo "$id: autofeedback has findings:"; echo "$fb" | head -20; exit 1; }
python3 merge.py $id ${NAME:+--name $NAME} > tmp/merge_$id.log 2>&1 || { tail -5 tmp/merge_$id.log; exit 1; }
cd /root/projects/Nicktoons_Unite_Decomp
# ninja's own exit status too: the OK lines only cover linked units, and a
# NonMatching unit that stops compiling still lets them print (b4b61e1b).
out=$(flock /root/projects/nu-swarm/main.lock sh -c 'rm -f build/GNOE78/ok; ninja > /root/projects/nu-swarm/tmp/ninja_main.log 2>&1; echo "ninja exit $?"; grep -E ": OK$" /root/projects/nu-swarm/tmp/ninja_main.log; python3 tools/check_link.py 2>&1 | tail -1; python3 /root/projects/nu-swarm/check_report.py 2>&1; python3 /root/projects/nu-swarm/check_dupes.py 2>&1 | tail -3; python3 /root/projects/nu-swarm/check_labels.py 2>&1 | tail -3')
echo "$out"
echo "$out" | grep -q "^ninja exit 0$" && echo "$out" | grep -q "main.dol: OK" && echo "$out" | grep -q "vmtext.bin: OK" && echo "$out" | grep -q " 0 missing names" \
  && echo "$out" | grep -q "linked units at 100%" \
  && echo "$out" | grep -q "^dupes: 0 " \
  && echo "$out" | grep -q "^labels: 0 " \
  || { echo "$id: main's build check failed after the merge (python3 merge.py $id --abort)"; exit 1; }
cd /root/projects/nu-swarm
msg=tmp/msg_$id.txt
{ echo "$title"; [ -n "$body" ] && { echo; echo "$body" | fold -s -w 72 | sed 's/ *$//'; }; echo; echo "Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>"; } > $msg
python3 merge.py $id --commit $msg > tmp/merge_$id.log 2>&1 || { tail -5 tmp/merge_$id.log; exit 1; }
tail -1 tmp/merge_$id.log
python3 merge.py $id --cleanup | tail -1
