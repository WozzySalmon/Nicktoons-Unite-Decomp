#!/bin/bash
# run_agent.sh CLASS: run one pi worker (free hy4 flash model) on its worktree.
C=$1; S=/root/projects/nu-swarm; W=$S/$C
cd "$W" || exit 1
timeout 7000 pi -p -nc -ne -ns --no-mcp \
  --session-dir "$S/sessions/$C" \
  --model opencode-go/hy4-flash-free --thinking max \
  --append-system-prompt "$W/CLAUDE.md" \
  "$(cat "$S/briefs/$C.md")" > "$S/logs/$C.out" 2> "$S/logs/$C.err"
echo "exit $?" >> "$S/logs/$C.out"
