#!/usr/bin/env python3
"""List class variables read from a level property under another name.

Usage: tools/propnames.py

`a_pProperties->GetFloat(m_fUnk168, "ShrinkTime")` proves the variable's name:
the string is in the game. Prints the ones still unnamed first, then the ones
whose name isn't the property's (fine when a base class needs a longer name).
"""
import re
from pathlib import Path

SRC = Path(__file__).resolve().parent.parent / "src"
READ = re.compile(r'Get(?:Float|Value|Flag|String|IntAsBool|Int|Vector\w*)\(\s*(?:this->)?(m_[a-z]*)(\w+)\s*,\s*"(\w+)"')

rows = []
for path in sorted(SRC.rglob("*.cpp")):
    for n, line in enumerate(path.read_text(errors="replace").splitlines(), 1):
        for prefix, name, prop in READ.findall(line):
            if name.lower() != prop.lower():
                rows.append((not name.startswith("Unk"), f'{path.relative_to(SRC.parent)}:{n}: {prefix}{name} "{prop}"'))
for named, text in sorted(rows):
    print("other name" if named else "unnamed   ", text)
