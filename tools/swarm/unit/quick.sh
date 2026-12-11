#!/bin/sh
# quick.sh ID: rebase a finished job on main, recheck it, and print what a reviewer needs.
cd /root/projects/nu-swarm
id=$1
if systemctl is-active -q nu-revise-$id; then echo "$id: a revision is running; not touching it"; exit 1; fi
exec 9>jobs/$id/quick.lock
flock -n 9 || { echo "$id: another quick.sh is working on it"; exit 1; }
timeout 900 python3 rebase_wt.py $id 2>&1 | tail -1
timeout 1800 python3 recheck.py $id >/dev/null 2>&1
grep '^RESULT' jobs/$id/check.txt | cut -c8- | python3 -c 'import json,sys; r=json.load(sys.stdin); print("RESULT", r.get("verified"), "/", r.get("functions"), "LINKED" if r.get("linked") else "-", r.get("problems"))'
grep -E "differs|UNVERIFIED" jobs/$id/check.txt | grep -v "_GLOBAL_" | head -5
python3 autofeedback.py $id | cut -c1-220 | head -8
for h in $(git -C wt/$id status --short | grep "include/" | awk '{print $2}'); do
  echo "  $h: $(grep -c 'virtual' wt/$id/$h) virtuals; $(grep -hE '^class \w+( : [^{]*)?' -o wt/$id/$h | tr '\n' ';')"
done
git -C wt/$id diff --stat -- include | tail -3
