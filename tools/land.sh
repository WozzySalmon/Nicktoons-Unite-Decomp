#!/bin/bash
# tools/land.sh "MESSAGE" PATH...
#
# Builds, checks and only then commits the given paths and pushes. Stops
# without committing when a check fails:
#   ninja; both files' hashes; tools/check_link.py; tools/report_diff.py
#   against the report from before the build (nothing got worse).
# Files already staged for deletion (git rm) are part of the commit too.
# The report from before is build/GNOE78/report_landed.json, kept from the last
# landing (so several builds in between don't hide a drop).
set -euo pipefail
cd "$(dirname "$0")/.."
msg=$1
shift
rep=build/GNOE78/report.json
old=build/GNOE78/report_landed.json
[ -f "$old" ] || cp "$rep" "$old"
ninja >/tmp/land.$$ 2>&1 || { grep -E "FAILED|rror" /tmp/land.$$ | head; rm -f /tmp/land.$$; echo "land: the build failed, nothing committed"; exit 1; }
rm -f /tmp/land.$$
sha1sum -c config/GNOE78/build.sha1
python3 tools/check_link.py | tail -1 | tee /dev/stderr | grep -q " 0 missing"
python3 tools/report_diff.py "$old" "$rep"
git add -A -- "$@"
git commit -q -m "$msg"
git push -q
cp "$rep" "$old"
git log --oneline -1
git status -sb | head -5
