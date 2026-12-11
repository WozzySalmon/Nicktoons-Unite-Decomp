#!/usr/bin/env python3
"""check_labels.py [REPO]: __asm__("fn_X"/"lbl_X") labels in main's sources
that symbols.txt no longer has (the function was renamed when its unit was
decompiled). Such a declaration is a second, stale name for a decompiled
function; NonMatching units aren't linked, so nothing else notices.
Exit 1 when there are any."""
import glob, re, sys
R = (sys.argv[1] if len(sys.argv) > 1 else "/root/projects/Nicktoons_Unite_Decomp").rstrip("/") + "/"
syms = set(re.findall(r"^(\S+) = ", open(R + "config/GNOE78/symbols.txt").read(), re.M))
bad = {}
for f in glob.glob(R + "include/**/*.h", recursive=True) + glob.glob(R + "src/**/*.cpp", recursive=True):
    text = open(f, errors="replace").read()
    for m in re.finditer(r'__asm__\("((?:fn|lbl)_[0-9A-F]{8})"\)', text):
        if m.group(1) not in syms:
            bad.setdefault(m.group(1), set()).add(f[len(R):])
    # A plain C name (extern "C" void fn_X(...)) works as a label too.
    code = re.sub(r"//[^\n]*|/\*.*?\*/|\"(?:[^\"\\\n]|\\.)*\"", "", text, flags=re.S)
    # (A C++ name that has an __asm__ label of its own is only a C++ name.)
    own = set(re.findall(r"\b((?:fn|lbl)_[0-9A-F]{8})\s*(?:\[[^]]*\]|\([^;{]*\))?\s*(?:const\s*)?__asm__\(", code))
    for m in re.finditer(r"\b((?:fn|lbl)_[0-9A-F]{8})\b", code):
        if m.group(1) not in syms and m.group(1) not in own:
            bad.setdefault(m.group(1), set()).add(f[len(R):])
for k, v in sorted(bad.items()):
    print(f"stale label {k}: {', '.join(sorted(v))}")
print(f"labels: {len(bad)} stale")
sys.exit(1 if bad else 0)
