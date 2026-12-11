# The unit swarm (stopped 2026-12-01)

One free-model agent per whole unit, with automatic review rounds
(`autoreview.py`, `autofeedback.py`, `revise.py`) and a merge flow
(`merge.py`, `land.sh`, `rebase_wt.py`). Replaced by the function swarm in
`tools/swarm/` (see `docs/swarm.md`). Kept as a record, unchanged: the
scripts expect to run from `/root/projects/nu-swarm` and read its `jobs/`,
`feedback/` and `wt/` folders.
