#!/usr/bin/env python3
"""self_check.py UNIT: run check_worker + autofeedback in the current worktree.

Workers run this before ending their turn so checker/autoreview findings get
fixed in-session instead of triggering a full revise.py round. Does not write
to jobs/ID/check.txt or touch autoreview state.
"""
import subprocess
import sys
import tempfile
from pathlib import Path

S = Path("/root/projects/nu-swarm")


def main():
    if len(sys.argv) != 2:
        sys.exit("Usage: python3 /root/projects/nu-swarm/self_check.py UNIT")
    wt = Path.cwd().resolve()
    unit = sys.argv[1]
    r1 = subprocess.run(
        ["python3", str(S / "check_worker.py"), str(wt), unit],
        cwd=S, capture_output=True, text=True, timeout=1800,
    )
    out1 = r1.stdout + r1.stderr
    print(out1.rstrip())
    with tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False) as tf:
        tf.write(out1)
        tmp_path = Path(tf.name)
    try:
        r2 = subprocess.run(
            ["python3", str(S / "autofeedback.py"), wt.name, "--wt", str(wt), "--check-file", str(tmp_path)],
            cwd=S, capture_output=True, text=True, timeout=120,
        )
        fb = (r2.stdout + r2.stderr).strip()
        if fb:
            print("\n=== AUTOFEEDBACK FINDINGS (fix these before finishing) ===")
            print(fb)
            sys.exit(1)
        print("\n=== SELF-CHECK CLEAN: no autofeedback findings ===")
    finally:
        tmp_path.unlink(missing_ok=True)


if __name__ == "__main__":
    main()
