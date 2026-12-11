#!/bin/sh
# review_round.sh ID [EXTRA.md]: one more revision round with autofeedback's text (plus EXTRA), started by a person.
set -e
cd /root/projects/nu-swarm
id=$1
n=$(ls feedback/ | grep -c "^$id\.round") || true
f=feedback/$id.round$n.md
[ "$2" = "$f" ] && { echo "pass a feedback file with another name"; exit 1; }
python3 autofeedback.py "$id" > "$f"
[ -n "$2" ] && { echo; cat "$2"; } >> "$f"
[ -s "$f" ] || { echo "nothing to send"; exit 1; }
systemctl reset-failed "nu-revise-$id" 2>/dev/null || true
systemd-run --unit="nu-revise-$id" --working-directory=/root/projects/nu-swarm --setenv=PATH="$PATH" --setenv=HOME=/root \
  --property=StandardOutput=append:/root/projects/nu-swarm/jobs/$id/revise.log \
  --property=StandardError=append:/root/projects/nu-swarm/jobs/$id/revise.log /usr/bin/python3 revise.py "$id" "$f"
