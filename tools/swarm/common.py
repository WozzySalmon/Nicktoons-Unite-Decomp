"""Paths and helpers shared by the function swarm's scripts (tools/swarm/).

The scripts live in the repo; everything they make (job folders, worker
worktrees, queues, patches, logs, rate-limit marks) lives in the data folder,
NU_SWARM_DATA (default /root/projects/nu-swarm/fn), outside git.
"""
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent          # tools/swarm
REPO = HERE.parent.parent                       # the main checkout
DATA = Path(os.environ.get("NU_SWARM_DATA", "/root/projects/nu-swarm/fn"))

sys.path.insert(0, str(REPO / "tools"))


def sync_mtimes(src_root, dst_root):
    """Copy mtimes from main onto a freshly checked-out worktree's files.

    `git worktree add` gives every tracked file the current time, newer than
    the copied build/GNOE78/src/*.o objects, which would make ninja recompile
    every unit during setup. With main's mtimes (same HEAD), .ninja_log and
    .ninja_deps match and the baseline build recompiles nothing, and
    tools/download_tool.py stays older than the copied tool binaries.
    """
    src_root, dst_root = Path(src_root), Path(dst_root)
    for rel in ("configure.py",):
        s, d = src_root / rel, dst_root / rel
        if s.is_file() and d.is_file():
            st = s.stat()
            os.utime(d, ns=(st.st_atime_ns, st.st_mtime_ns))
    for sub in ("src", "include", "config", "tools"):
        d_dir = dst_root / sub
        if not d_dir.is_dir():
            continue
        for root, _, files in os.walk(d_dir):
            rel_dir = Path(root).relative_to(dst_root)
            for fn in files:
                s = src_root / rel_dir / fn
                d = Path(root) / fn
                if s.is_file() and not d.is_symlink():
                    st = s.stat()
                    os.utime(d, ns=(st.st_atime_ns, st.st_mtime_ns))
