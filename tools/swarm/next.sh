#!/bin/bash
# next.sh [N]: wait until N (default 3) accepted jobs that are not landed or
# reviewed yet (no jobs/ID/land.txt) exist (or 25 min), print every new verdict
# since the last call, then show.sh them.
HERE=$(cd "$(dirname "$0")" && pwd)
cd "${NU_SWARM_DATA:-/root/projects/nu-swarm/fn}"
N=${1:-3}; seen=$(cat .seen 2>/dev/null || echo 0)
end=$((SECONDS+1500))
pending() {
  for d in jobs/*/; do
    id=$(basename "$d")
    case "$id" in cal_*) continue ;; esac  # model tests never land
    [ -f "$d/land.txt" ] && continue
    grep -qs "^accepted" "$d/status" && echo "$id"
  done
}
while :; do
  ids=$(pending)
  n=$(echo -n "$ids" | grep -c .)
  [ "$n" -ge "$N" ] || [ $SECONDS -gt $end ] && break
  sleep 15
done
grep -E " (accepted|rejected|nochange|error|ratelimited) " fnswarm*.log 2>/dev/null | tail -n +$((seen+1)) | cut -c1-140
grep -hcE " (accepted|rejected|nochange|error|ratelimited) " fnswarm*.log 2>/dev/null | paste -sd+ | bc > .seen
[ -z "$ids" ] || LINES_MAX=${LINES_MAX:-60} "$HERE"/show.sh $ids
