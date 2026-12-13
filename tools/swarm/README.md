# tools/swarm

The function swarm: cheap models on small unmatched functions, each in its
own worktree, judged by `gate.py`, landed by `land.py` after review. How to
run it, what the gate checks, the review checklist and the lessons learned:
[`docs/swarm.md`](../../docs/swarm.md).

- `fnswarm.py`: the runner (worker slots, rate limits, job claims).
- `gate.py`: judges one finished job.
- `land.py`: applies an accepted patch to main, checks it, commits it.
- `select_jobs.py`: writes a job queue from the objdiff report and the fncmp snapshots.
- `next.sh`, `show.sh`: wait for and show accepted jobs.
- `brief.md`: the task text each agent gets.
- `system.md`: slim worker-only system prompt (replaces the full lead `CLAUDE.md`).
- `worker_guard.ts`: lightweight Pi extension (caps >12 KB bash output, blocks forbidden paths/commands, enforces turn budget, and catches leftover `#if VARIANT` / hack patterns before exit).
- `common.py`: paths (`NU_SWARM_DATA`) and `sync_mtimes`.
- `calibrate.py`: test a model on already-matched functions before real jobs.
- `cleanup_todo.md`: smells found in landed patches, to fix later.
- `unit/`: the earlier unit swarm (2026-11-28 to 12-01), stopped; kept as a
  record. Its scripts still expect to run from `/root/projects/nu-swarm`.
