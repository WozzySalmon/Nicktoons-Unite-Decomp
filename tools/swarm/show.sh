#!/bin/bash
# show.sh ID...: compact review of accepted patches (json + non-symbols.txt diff lines)
cd "${NU_SWARM_DATA:-/root/projects/nu-swarm/fn}"
for j in "$@"; do
  echo "######## $j"; tr -d '\n ' < out/$j.json; echo
  awk '/^diff --git/{show=($0 !~ /symbols.txt/)} show' out/$j.patch | grep -E "^[-+@ ]" | grep -vE "^(\+\+\+|---) " | head -${LINES_MAX:-150}
  grep -E "^[-+][^-+]" out/$j.patch | grep -c "" | sed 's/^/changed lines: /'
done
