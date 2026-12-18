"""Run with python3 -m unittest discover -s tools/tests. No game files needed."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import attempts
import backlog
import fncmp
import fncmp_snapshot as snapshots
import permute
import permute_batch


class SnapshotTests(unittest.TestCase):
    def test_symbol_dependencies(self):
        reads = set()
        symbols = {"data": (100, 16)}
        with patch.object(fncmp, "_symbols", symbols), patch.object(fncmp, "_symbol_reads", reads):
            self.assertEqual(fncmp.symbol_size("data+0x4"), 12)
            self.assertIsNone(fncmp.symbol_address("missing"))
        self.assertEqual(reads, {"data", "missing"})
        inputs = snapshots.Inputs.__new__(snapshots.Inputs)
        inputs.symbols = symbols
        with tempfile.TemporaryDirectory() as tmp, patch.object(snapshots, "snapshot_path") as path:
            p = path.return_value = Path(tmp) / "test.txt"
            p.write_bytes(b"snapshot")
            self.assertTrue(inputs.stale("test", "key"))
            names = sorted(reads)
            sig = inputs.signature("key", names, p.read_bytes())
            p.with_suffix(".json").write_text(json.dumps({"signature": sig, "reads": names}))
            symbols["other"] = (200, 12)
            self.assertFalse(inputs.stale("test", "key"))
            self.assertTrue(inputs.stale("test", "changed"))
            for name, value in [("data", (101, 16)), ("data", (100, 12)), ("missing", (101, 4))]:
                with patch.dict(symbols, {name: value}):
                    self.assertTrue(inputs.stale("test", "key"))
            p.write_bytes(b"external replacement")
            self.assertTrue(inputs.stale("test", "key"))
            p.with_suffix(".json").write_text("{")
            self.assertTrue(inputs.stale("test", "key"))


class BacklogTests(unittest.TestCase):
    def test_clues_follow_renames_until_progress(self):
        def row(fn, result, note):
            return dict(function=fn, unit="game/Test", who="owner", address="7F123456",
                        date="2026-01-01", result=result, note=note)
        rows = [row("old", "closer", "gcseorder hash buckets"), row("new", "nochange", "no try kept")]
        item = {"group": "C", "last": rows[-1]}
        backlog.add_blockers([item], rows, True)
        self.assertEqual(item["blocker"], "gcse")
        self.assertEqual(item["evidence"], rows[0])
        self.assertEqual(attempts.summary(rows)["7F123456"]["failures"], 1)
        rows.append(row("new", "closer", "10 to 4"))
        item = {"group": "C", "last": rows[-1]}
        backlog.add_blockers([item], rows, True)
        self.assertEqual(item["blocker"], "unknown")
        self.assertEqual(attempts.summary(rows)["7F123456"]["failures"], 0)


class PermuterTests(unittest.TestCase):
    def test_timeout(self):
        # Improvements extend the search. Ties do not, and the cap always wins.
        for cap, patience, expected in [(10, 2, 3), (2, 2, 2), (5, 0, 5)]:
            now = 0
            def wait(timeout):
                nonlocal now
                if timeout is not None:
                    now += timeout
                    raise subprocess.TimeoutExpired("test", timeout)
            with patch.object(permute.time, "monotonic", side_effect=lambda: now), \
                    patch.object(permute, "candidates", return_value=[(10, 1, None)]), \
                    patch.object(permute.os, "killpg"), patch("subprocess.Popen") as proc:
                proc.poll.return_value = None
                proc.wait.side_effect = lambda timeout=None: wait(timeout)
                permute.wait_legacy(proc, None, cap, patience, 20)
            self.assertEqual(now, expected)

    def test_match_requires_fncmp_and_success(self):
        item = dict(src="test.cpp", symbol="test", target="test", ndiff=4)
        for rc, label, expected in [(0, "VERIFIED", "VERIFIED"), (1, "VERIFIED", "SKIP"),
                                    (3, "UNVERIFIED", "UNVERIFIED"), (0, "", "SKIP")]:
            out = f"base score 20, best 0, 3 tries in 1.0 s (3.0/s)\nscore0-1.cpp  {label}   2 vs 2 insns, 0 differ"
            with patch.object(subprocess, "run", return_value=subprocess.CompletedProcess([], rc, out, "")):
                self.assertEqual(permute_batch.run_one(item, 3, 1)["status"], expected)


if __name__ == "__main__":
    unittest.main()
