#!/bin/sh
# review.sh ID: what a person reads before land.sh: result, files, new headers' classes, the source, shared-header diffs.
cd /root/projects/nu-swarm/wt/$1 || exit 1
grep '^RESULT' ../../jobs/$1/check.txt | cut -c8- | python3 -c 'import json,sys; r=json.load(sys.stdin); print("RESULT", r.get("verified"), "/", r.get("functions"), "LINKED" if r.get("linked") else "-", r.get("problems"))'
git status --short | grep -v "config/\|configure.py\|.venv\|link.json\|notes.md"
for h in $(git status --short | grep "^?? include" | awk '{print $2}'); do echo "=== $h"; sed -n '/^class\|^struct/,$p' $h | grep -v "^#endif"; done
s=$(python3 -c "import json;print('src/'+json.load(open('link.json'))['name'])")
echo "=== $s"; sed -n '/TDEFINE\|^static /,$p' $s
git diff -- include src | grep "^[-+]" | grep -v "^+++\|^---" | head -${2:-40}
