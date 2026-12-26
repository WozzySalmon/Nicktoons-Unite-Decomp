#!/usr/bin/env python3
"""Show what the game's data files (.trb, .ttl) hold, word by word.

  tools/trbdump.py FILE...              the symbols of a file and the words of "Main" (or its only symbol)
  tools/trbdump.py -s SYMBOL FILE       the words of another symbol
  tools/trbdump.py --texts [FILTER]     the game's texts: number, the developers' name, the English text

Files are looked up in NU_Extracted_Files/files/Data without regard to case. A pointer is
shown as the text or the four floats it points at. The game loads its settings straight into
its structures, so this shows the type and the value of a member even if no code reads it.
"""
import argparse
import struct
import sys
from pathlib import Path

DATA = Path(__file__).resolve().parent.parent / "NU_Extracted_Files/files/Data"


class TRB:
    """A TSF file: chunks with their names backwards and big-endian numbers."""

    def __init__(self, path):
        b = Path(path).read_bytes()
        self.sections, self.symbols, self.pointers = [], {}, {}
        sizes, i = [], 12
        while i + 8 <= len(b):
            tag, size = b[i:i + 4][::-1], struct.unpack(">I", b[i + 4:i + 8])[0]
            d = b[i + 8:i + 8 + size]
            if tag == b"HDRX":
                count = struct.unpack(">i", d[4:8])[0]
                sizes = [struct.unpack(">I", d[12 + 16 * k:16 + 16 * k])[0] for k in range(count)]
            elif tag == b"SECT":
                at = 0
                for s in sizes:
                    self.sections.append(d[at:at + s])
                    at += s
            elif tag == b"RELC":
                for k in range(struct.unpack(">I", d[:4])[0]):
                    section, target, offset = struct.unpack(">hhI", d[4 + 8 * k:12 + 8 * k])
                    self.pointers[section, offset] = target
            elif tag == b"SYMB":
                count = struct.unpack(">i", d[:4])[0]
                names = d[4 + 12 * count:]
                for k in range(count):
                    section, name, _, _, offset = struct.unpack(">hHHHI", d[4 + 12 * k:16 + 12 * k])
                    self.symbols[names[name:names.index(b"\0", name)].decode("latin1")] = (section, offset)
            i += 8 + ((size + 3) & ~3)

    def word(self, section, offset):
        return struct.unpack(">I", self.sections[section][offset:offset + 4])[0]

    def follow(self, section, offset):
        """(section, offset) that the pointer there points at, or None."""
        target = self.pointers.get((section, offset))
        return None if target is None else (target, self.word(section, offset))

    def text(self, section, offset, wide=False):
        d = self.sections[section]
        if wide:
            end = offset
            while d[end:end + 2] not in (b"\0\0", b""):
                end += 2
            return d[offset:end].decode("utf-16-be")
        return d[offset:d.index(b"\0", offset)].decode("latin1")

    def show(self, section, offset):
        to = self.follow(section, offset)
        if to:
            raw = self.sections[to[0]][to[1]:to[1] + 200].split(b"\0")[0]
            if len(raw) > 2 and all(32 <= c < 127 for c in raw):
                return repr(raw.decode())
            four = self.sections[to[0]][to[1]:to[1] + 16]
            return "-> " + ", ".join(f"{x:.4g}" for x in struct.unpack(">4f", four)) if len(four) == 16 else "->"
        raw = self.sections[section][offset:offset + 4]
        f = struct.unpack(">f", raw)[0]
        return f"{f:.6g}f" if 1e-5 < abs(f) < 1e7 else str(struct.unpack(">i", raw)[0])


def find(name):
    if Path(name).is_file():
        return Path(name)
    hits = [p for p in DATA.rglob("*") if str(p.relative_to(DATA)).lower().endswith(name.lower())]
    if not hits:
        sys.exit(f"{name}: not found in {DATA}")
    return min(hits, key=lambda p: len(str(p)))


def texts():
    def table(name, wide):
        t = TRB(find(name))
        section, offset = t.symbols["LocaleStrings"]
        to = t.follow(section, offset + 4)
        at = (t.follow(to[0], to[1] + 4 * i) for i in range(t.word(section, offset)))
        return [t.text(*x, wide=wide) if x else "" for x in at]

    return list(zip(table("Locale/enumMap.trb", False), table("Locale/eng.trb", True)))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*")
    ap.add_argument("-s", "--symbol")
    ap.add_argument("--texts", action="store_true")
    args = ap.parse_args()
    if args.texts:
        want = args.files[0].lower() if args.files else ""
        for i, (name, text) in enumerate(texts()):
            if want in name.lower() or want in text.lower():
                print(f"{i:#05x} {name}  {text!r}")
        return
    if not args.files:
        ap.error("a file, or --texts")
    for name in args.files:
        path = find(name)
        t = TRB(path)
        print(f"== {path.name}: {', '.join(list(t.symbols)[:12])}")
        symbol = args.symbol or ("Main" if "Main" in t.symbols else next(iter(t.symbols), None))
        if symbol not in t.symbols:
            print("   no such symbol")
            continue
        section, start = t.symbols[symbol]
        # It ends where the next symbol or the first thing it points at begins.
        ends = [o for s, o in t.symbols.values() if s == section and o > start]
        ends += [t.word(section, o) for (s, o), to in t.pointers.items() if s == section == to and t.word(section, o) > start]
        end = min(ends + [len(t.sections[section])])
        for offset in range(start, end - 3, 4):
            print(f"  {offset - start:#06x}  {t.show(section, offset)}")


if __name__ == "__main__":
    main()
