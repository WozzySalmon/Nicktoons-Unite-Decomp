# Nicktoons Unite! (GameCube) decompilation

A matching decompilation of *Nicktoons Unite!* for the Nintendo
GameCube (USA, `GNOE78`). The goal is source code that compiles, with the game's
original compiler, to files byte-identical to the ones on the disc.

No game files are included. You need your own copy of the game.

| | |
|---|---|
| Version | USA, `GNOE78`, revision 0 |
| `sys/main.dol` SHA-1 | `b3a22ad27d8880bd0e929cd3ef66b55193f3f10e` |
| `files/vmtext.bin` SHA-1 | `d4972ba6344c67b7b58230e6b8d6a46ea270591d` |
| Developer / engine | Blue Tongue Software, "Toshi" engine; FMOD sound, Bink video |
| Compiler | SN Systems ProDG for GameCube (`ngccc`, GCC 2.95, C++) and `ngcld`, **not** Metrowerks. Nintendo's SDK inside it was built with Metrowerks. |

## Status

- Both `main.dol` and `vmtext.bin` rebuild byte-identical to the retail disc
  using the original SN Systems ProDG compiler and linker.
- **Toshi engine (`src/toshi/`):** 100% matched (1,826 / 1,826 functions), all
  108 files linked from source.
- **Game code (`src/game/`):** 99.90% matched (13,845 / 13,846 functions), 819
  of 820 files linked from source. Only one function remains non-matching
  (`AModelLighting::RenderWithSkin` in `src/game/ASkinRender.cpp`, differing by
  2 of 608 instructions; its file still links from the original bytes).
- **Overall binary:** 15,671 of 17,953 functions match (79.1% of all code,
  79.2% fuzzy; 927 of 1,114 files linked). The remainder is out-of-scope
  middleware and libraries (Nintendo SDK, `libsn`, FMOD, Bink, OPCODE/Ice) that
  stay linked from the original bytes.
- Units marked `Matching` in `configure.py` link from compiled source along
  with their data; all other units link from the original bytes. Functions
  count as matching only in `objdiff`'s strict mode (every call and data target
  checked).
- `ninja` prints the current numbers at the end of every build, and
  `build/GNOE78/progress.html` shows them per function.
- The disc has no symbol map. 15,529 of the 15,672 game and engine functions
  are named, along with 1,709 of 1,733 classes and structs, more than nine in
  ten class variables, and nearly all globals. Names shared with other Toshi
  decompilations or recovered from strings and disc data are Blue Tongue's own;
  the rest describe what the code does.

## The unusual part: vmtext.bin

`main.dol` holds only about 1,070 functions (startup, libsn, Nintendo SDK,
and 26 of the game's own, in three C files). About 13,500 more are in `files/vmtext.bin`. At startup the game
uses Nintendo's VM library (virtual memory backed by the GameCube's ARAM) to map
that file at address `0x7F004000` (`InitVM` in `src/game/initvm.c` sets this up).

The tools here expect one executable, so `tools/vmdol.py` makes a "combined" DOL:
`main.dol` with `vmtext.bin` added as three extra sections: its code (`.vmtext`),
and the GCC constructor and destructor lists at its end (`.ctors` at `0x7F314920`,
`.dtors` at `0x7F315220`), which are data. The whole build works on that file,
and its last step joins them back into `vmtext.bin`, rebuilds `main.dol`, and
checks both.

## Building

Requirements: Linux, Python 3, `ninja`, `git`, and Rust (`cargo`) to build the
patched decomp-toolkit. Everything else (compilers, binutils, objdiff, wibo) is
downloaded into `build/` by the build.

1. Extract your disc (for example with Dolphin: right-click the game,
   Properties, Filesystem, Extract Entire Disc). Put or link the extracted
   folder (with `sys/` and `files/`) at `orig/GNOE78/disc`, and link the two
   code files:
   ```sh
   ln -s disc/sys orig/GNOE78/sys
   ln -s disc/files orig/GNOE78/files
   ```
2. Build the patched decomp-toolkit: `tools/build_dtk.sh`
3. `python3 configure.py && ninja`
4. Optional: `git config core.hooksPath "$PWD/tools/githooks"` so commits made
   by coding agents name the agent and model (`Agent:` line).

A successful build ends with:

```
build/GNOE78/main.dol: OK
build/GNOE78/vmtext.bin: OK
```

### Why a patched decomp-toolkit?

`tools/dtk-prodg.patch` changes upstream dtk 1.9.1 in four ways:

- ProDG relocation analysis, from the
  [Sims: Bustin' Out decomp](https://github.com/daftblazer/bustin-out-decomp):
  GCC uses `lis`/`ori` only for integer constants, never for addresses, so only
  the hand-written startup code in `.init` treats those pairs as addresses.
- SN's assert trap word (`0x00000001`) ends a block instead of hanging the
  analysis, from the
  [Dragon Ball Z: Sagas decomp](https://github.com/thebabyhippo303/dbzsagas-decomp).
- dtk's section alignment guess looped forever on the gap between `.vmtext`
  (`0x7F004000`) and `.init` (`0x80003100`). It now stops guessing at 4 KB.
- GCC's constructor/destructor lists (`-1`, entries, `0`, then zero padding) are
  recognized as `.ctors`/`.dtors`, so each source file gets its own entries.

## Running the rebuilt game

`tools/run_dolphin.sh [SECONDS]` makes a disc folder in `build/GNOE78/disc`
with the rebuilt files and boots it in Dolphin without a window, dumping video
frames. It needs `dolphin-emu-nogui` on `PATH`.

## Working on it

- `build/GNOE78/asm/` has the disassembly of every object.
- `config/GNOE78/splits.txt` assigns address ranges to source files, and
  `config/GNOE78/symbols.txt` names symbols. `docs/dtk/splits.md` and
  `docs/dtk/symbols.md` describe both formats.
- Add a file to `configure.py` as `Object(NonMatching, "path.cpp")` inside a
  `GameLib(...)`, and switch it to `Matching` once the whole object matches.
- `objdiff.json` is generated for [objdiff](https://github.com/encounter/objdiff).
- `build/GNOE78/progress.html` is an offline function-level progress heatmap
  generated on every build by `tools/progress_map.py`.
- `tools/m2c.sh FUNCTION` turns one function's assembly into a first C draft
  with m2c. Install m2c once with
  `python3 -m venv .venv && .venv/bin/pip install git+https://github.com/matt-kempster/m2c.git`.
- Ghidra: import `main.dol` with the
  [GameCube Loader](https://github.com/Cuyler36/Ghidra-GameCube-Loader) and run
  `tools/ghidra/AddVmtext.java` to add `vmtext.bin`. `tools/ghidra/ExportDtkSymbols.java`
  exports Ghidra's functions in `symbols.txt` format.
- See `docs/README.md` for the documentation index (`docs/compiler.md` for the
  compiler, `docs/prodg_notes.md` for ProDG codegen rules, `docs/toshi_engine.md`
  for Toshi conventions, and `docs/unit_notes.md` for per-unit findings).

### Backlog & tooling

Only `AModelLighting::RenderWithSkin` remains open in this project (see
[`docs/units/game/ASkinRender.md`](docs/units/game/ASkinRender.md)); the
backlog and search helpers below are kept for working on it or reusing on other
ProDG GameCube decompilations:

```sh
tools/backlog.py --refresh --group C --by-blocker -n 2
tools/backlog.py --blocker registers --history --max-failures 1
tools/permute_batch.py --blocker registers --max-failures 1 --top 5 --dry-run
```

`backlog.py` groups open functions by likely compiler blocker using clues from
`config/GNOE78/attempts.tsv`, and `permute_batch.py` runs short automated
searches across the selected candidates (remove `--dry-run` to run; pass
`--patience` or `-s` to adjust timeouts). Always review candidate source and
confirm `tools/fncmp.py` reports `VERIFIED` before accepting a match.

To inspect or refresh cached comparison snapshots, run
`tools/fncmp_snapshot.py --stale --dry-run` (or omit the flags for a full
refresh). To run the tooling unit tests:

```sh
python3 -m unittest discover -s tools/tests
```

## Credits & Thanks

This project relies on many open-source tools, reference decompilations (Toshi
engine and ProDG GameCube projects), and community resources. See
[`CREDITS.md`](CREDITS.md) for the full list and acknowledgments.

## License

The project's own work is dedicated to the public domain under CC0 1.0 (see
`LICENSE`). Parts of the build system and the dtk patch come from
[dtk-template](https://github.com/encounter/dtk-template) and the Bustin' Out and
Dragon Ball Z: Sagas decomps, which are also CC0.
