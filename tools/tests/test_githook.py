"""Tests for tools/githooks/prepare-commit-msg (the Agent: commit line).

Run with python3 -m unittest discover -s tools/tests. Each commit runs in a
detached process (setsid) so the agent running the tests isn't its parent;
`exec -a NAME` stands in for an agent program.
"""
import importlib.machinery
import importlib.util
import json
import os
from pathlib import Path
import shlex
import sqlite3
import subprocess
import tempfile
import time
import unittest

HOOKS = Path(__file__).resolve().parents[1] / "githooks"
loader = importlib.machinery.SourceFileLoader("agent_hook", str(HOOKS / "prepare-commit-msg"))
spec = importlib.util.spec_from_loader("agent_hook", loader)
hook = importlib.util.module_from_spec(spec)
loader.exec_module(hook)


class AgentHookTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        self.repo = self.root / "repo"
        subprocess.run(["git", "init", "-q", str(self.repo)], check=True)
        subprocess.run(["git", "-C", str(self.repo), "config", "core.hooksPath", str(HOOKS)], check=True)
        orca = self.root / "orca"
        orca.mkdir()
        con = sqlite3.connect(orca / "agent-session-domain.db")
        con.execute("CREATE TABLE agent_session_records (session_id TEXT PRIMARY KEY, record_json TEXT)")
        for sid, provider, model in (("s-codex", "codex", "gpt-test"),
                                     ("s-agy", "antigravity", "gemini-test"),
                                     ("s-claude", "claude", "claude-test")):
            con.execute("INSERT INTO agent_session_records VALUES (?, ?)",
                        (sid, json.dumps({"provider": provider, "options": {"model": model}})))
        con.commit()
        con.close()
        self.env = {"PATH": os.environ["PATH"], "HOME": str(self.root), "ORCA_USER_DATA": str(orca),
                    "CODEX_HOME": str(self.root / "codex"), "GIT_CONFIG_NOSYSTEM": "1"}

    def tearDown(self):
        self.tmp.cleanup()

    def commit(self, agent=None, amend=False, **env):
        """Commit from a detached process, optionally under a process named AGENT; return the message."""
        done = self.root / "done"
        done.unlink(missing_ok=True)
        flags = "--amend --no-edit --allow-empty" if amend else "--allow-empty -m subject"
        inner = (f"git -c user.name=t -c user.email=t@example.com commit -q {flags}; "
                 f"echo $? > {shlex.quote(str(done))}")
        outer = f"cd {shlex.quote(str(self.repo))} && "
        outer += (f"exec -a {agent} bash -c {shlex.quote(inner)}" if agent
                  else f"bash -c {shlex.quote(inner)}")
        subprocess.run(["setsid", "-f", "bash", "-c", outer], env={**self.env, **env}, check=True)
        for _ in range(200):
            if done.exists() and done.read_text().strip():
                break
            time.sleep(0.05)
        self.assertEqual(done.read_text().strip(), "0")
        return subprocess.run(["git", "-C", str(self.repo), "log", "-1", "--format=%B"],
                              capture_output=True, text=True, check=True).stdout

    def test_by_hand(self):
        self.assertNotIn("Agent:", self.commit())

    def test_agent_with_orca_chat(self):
        msg = self.commit("codex", ORCA_AGENT_SESSION_ID="s-codex")
        self.assertIn("Agent: codex (gpt-test)\nOrca-Session: s-codex", msg)

    def test_detached_agent_named_by_orca(self):
        msg = self.commit(ORCA_AGENT_SESSION_ID="s-agy")
        self.assertIn("Agent: antigravity (gemini-test)", msg)

    def test_orca_chat_of_another_agent(self):
        msg = self.commit("pi", ORCA_AGENT_SESSION_ID="s-claude")
        self.assertIn("Agent: pi\n", msg)
        self.assertNotIn("Orca-Session", msg)

    def test_codex_model_from_session_log(self):
        log = self.root / "codex/sessions/2026/12/18/rollout-2026-12-18T12-00-00-th1.jsonl"
        log.parent.mkdir(parents=True)
        log.write_text(json.dumps({"type": "turn_context", "payload": {"model": "gpt-log"}}) + "\n")
        self.assertIn("Agent: codex (gpt-log)", self.commit("codex", CODEX_THREAD_ID="th1"))

    def test_amend_adds_no_second_line(self):
        self.commit("codex", ORCA_AGENT_SESSION_ID="s-codex")
        msg = self.commit("codex", amend=True, ORCA_AGENT_SESSION_ID="s-codex")
        self.assertEqual(msg.count("Agent:"), 1)

    def test_rebase_keeps_original_lines(self):
        msg = self.commit("codex", ORCA_AGENT_SESSION_ID="s-codex", GIT_REFLOG_ACTION="rebase (pick)")
        self.assertNotIn("Agent:", msg)

    def test_program_name(self):
        self.assertEqual(hook.program_name(["/root/.local/bin/claude", "--verbose"]), "claude")
        self.assertEqual(hook.program_name(["node", "--max-old-space-size=4", "/x/codex/bin/codex.js"]), "codex")
        self.assertEqual(hook.program_name(["/usr/bin/python3", "/x/pi.py"]), "pi")
        self.assertEqual(hook.program_name(["bash", "-c", "x"]), "bash")


if __name__ == "__main__":
    unittest.main()
