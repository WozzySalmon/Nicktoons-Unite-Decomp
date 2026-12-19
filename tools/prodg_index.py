#!/usr/bin/env python3
"""Check and fix the line numbers in docs/prodg/INDEX.md.

Each INDEX entry points at a rule in a topic file:

    - `loops_branches_sched.md:152` (L756-L771) — Loop-invariant motion ...

When a topic file grows, the numbers go stale and an agent reading "only
that slice" reads the wrong rule. This tool finds each entry's rule again:

1. An entry with an archive range `(Lxxx-Lyyy)` is re-anchored to the line
   after the topic file's `<!-- archive: Lxxx-Lyyy -->` marker (exact).
2. Otherwise, when the line the entry names has changed since the last
   commit, the line it named in the committed file (`git show HEAD:...`) is
   looked up in the current file (exact text, nearest to the old number):
   this follows rules that moved because lines were added above them.
3. Otherwise the entry's text is compared with every rule start in the file
   (a line starting with "- " or "#"), and the best match wins if it is
   clearly similar (difflib score >= 0.45, mostly on the first 80
   characters of the rule).

It also refreshes the Lines and Size columns of the topic-file table.

Usage:
  tools/prodg_index.py          report stale entries (exit 1 if any)
  tools/prodg_index.py --fix    rewrite INDEX.md with the fixed numbers
"""
import difflib
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DOCS = os.path.join(ROOT, "docs", "prodg")
INDEX = os.path.join(DOCS, "INDEX.md")

ENTRY = re.compile(r"^- `([\w.-]+\.md):(\d+)`( \((L\d+-L\d+)\))? — (.*)$")


def is_rule_start(line):
    return line.startswith("- ") or line.startswith("#")


def rule_text(lines, i):
    """The rule starting at line index i, joined, up to ~200 characters."""
    out = [lines[i]]
    j = i + 1
    while j < len(lines) and len(" ".join(out)) < 200:
        if is_rule_start(lines[j]) or lines[j].startswith("<!--") or not lines[j].strip():
            break
        out.append(lines[j].strip())
        j += 1
    return " ".join(out)[:200]


def norm(s):
    s = re.sub(r"[`*_]", "", s)
    s = re.sub(r"^- ", "", s)
    return s.lower()


def committed_lines(fname):
    """The topic file as of the last commit (empty if it isn't committed)."""
    try:
        out = subprocess.run(["git", "show", f"HEAD:docs/prodg/{fname}"], cwd=ROOT,
                             capture_output=True, text=True, check=True).stdout
    except (subprocess.CalledProcessError, OSError):
        return []
    return out.split("\n")


def main():
    fix = "--fix" in sys.argv[1:]
    idx = open(INDEX).read().split("\n")
    cache = {}
    old_cache = {}
    stale = fixed = unresolved = 0
    for k, line in enumerate(idx):
        m = ENTRY.match(line)
        if not m:
            continue
        fname, n, arch, text = m.group(1), int(m.group(2)), m.group(4), m.group(5)
        path = os.path.join(DOCS, fname)
        if not os.path.exists(path):
            print(f"missing file: {line[:100]}")
            unresolved += 1
            continue
        if fname not in cache:
            cache[fname] = open(path).read().split("\n")
        lines = cache[fname]
        cur = lines[n - 1] if 0 < n <= len(lines) else ""
        target = None
        if arch:
            marker = f"<!-- archive: {arch} -->"
            for i, l in enumerate(lines):
                if l.strip() == marker:
                    target = i + 2  # the line after the marker, 1-based
                    break
        if target is None:
            if fname not in old_cache:
                old_cache[fname] = committed_lines(fname)
            old = old_cache[fname]
            was = old[n - 1] if 0 < n <= len(old) else ""
            if was != cur and is_rule_start(was):
                hits = [i for i, l in enumerate(lines) if l == was]
                if hits:
                    target = min(hits, key=lambda i: abs(i + 1 - n)) + 1
        if target is None:
            # The summary usually starts with the rule's own first words, so
            # the first 80 characters weigh most; among equal scores the
            # rule nearest the old number wins (files grow, rules move down).
            want = norm(text)
            best, best_i = 0.0, None
            for i, l in enumerate(lines):
                if not is_rule_start(l):
                    continue
                have = norm(rule_text(lines, i))
                head = difflib.SequenceMatcher(None, want[:80], have[:80]).ratio()
                full = difflib.SequenceMatcher(None, want[:200], have[:200]).ratio()
                r = 0.7 * head + 0.3 * full - abs(i + 1 - n) * 1e-5
                if r > best:
                    best, best_i = r, i
            if best_i is not None and best >= 0.45:
                target = best_i + 1
        ok_now = is_rule_start(cur) or cur.startswith("<!--")
        if target is None:
            if not ok_now:
                unresolved += 1
                print(f"unresolved {fname}:{n}: {text[:80]}")
            continue
        if target != n:
            if not ok_now or arch:
                stale += 1
                if fix:
                    idx[k] = line.replace(f"`{fname}:{n}`", f"`{fname}:{target}`", 1)
                    fixed += 1
                else:
                    print(f"stale {fname}:{n} -> {target}: {text[:70]}")
    # Lines and size columns of the topic table.
    for k, line in enumerate(idx):
        m = re.match(r"^\| \[`([\w.-]+\.md)`\]\(\1\) \| (\d+) \| (\d+) \| ([\d.]+) KB \|(.*)$", line)
        if not m:
            continue
        path = os.path.join(DOCS, m.group(1))
        if not os.path.exists(path):
            continue
        data = open(path, "rb").read()
        nl = data.count(b"\n")
        new = f"| [`{m.group(1)}`]({m.group(1)}) | {m.group(2)} | {nl} | {len(data) / 1024:.1f} KB |{m.group(5)}"
        if new != line:
            stale += 1
            if fix:
                idx[k] = new
                fixed += 1
            else:
                print(f"table: {m.group(1)} lines/size out of date")
    if fix:
        open(INDEX, "w").write("\n".join(idx))
        print(f"fixed {fixed} entries, {unresolved} unresolved")
    else:
        print(f"{stale} stale, {unresolved} unresolved")
    sys.exit(1 if (stale and not fix) or unresolved else 0)


if __name__ == "__main__":
    main()
