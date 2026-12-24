# Compiler notes

## What built the game

- **Game and engine code: SN Systems ProDG** for GameCube. `main.dol` contains
  "Please See the ProDG manual" and SN's debugger stub (`libsn`). ProDG's
  compiler `ngccc` is GCC 2.95 with SN changes; its linker is `ngcld`.
- **The code is C++.** For example `fn_7F004110` is a destructor: it stores the
  class's virtual function table (at `0x80042C20`) into the object and calls the
  base destructors with GCC 2.95's "in-charge" values 2 and 3. Virtual function
  tables have GCC 2.95's layout: each entry is `{short delta; short index; void* pfn}`
  (8 bytes), and the first entry is empty.
- Source paths left in the binary end in `.c` (`Z:/Projects/NickToons/Source/Startup/initvm.c`,
  `Z:/Toshi/Source/TRender/TGFX_GC.c`), so some startup and engine files are C.
- **Nintendo's SDK** (OS, GX, DVD, VM, and so on, in `main.dol`) was built by
  Nintendo with Metrowerks CodeWarrior. Other ProDG decomps found the same.
- FMOD (`C:/pc/src/sound/fmod/...`, with Ogg Vorbis), Bink and OPCODE (a collision
  library) came as prebuilt libraries. Their code is near the end of `.vmtext`, not in
  `main.dol`; see the Scope section of `CLAUDE.md`.

## Which ProDG version

**3.9.3** (`PRODG_VERSION` in `configure.py`; the tools read it from there).
Until 2026-12-23 the project used 3.7. Found by the Claude on Volcano Island and
checked here:

- All 15,646 functions of `src/` compiled with both: no match is lost with 3.9.3,
  and the only two that come out differently are both much closer: `fn_7F21EAB0`
  (102 to 20 differing, then matched) and AGUITextureFactory `Unk7F0379D8` (58
  to 5). The full build gives the same `main.dol` and `vmtext.bin`.
- What differs is a float read as an integer (`*(TINT *)&fValue`): 3.9.3 gives
  each its own stack slot, the older versions share one.
- 3.9.3 looked broken, so it was never really tested. `tools/prodg_cc.py` works
  round both problems: `fix_function_labels` (names given with `__asm__` put a
  `*` in its labels, which NgcAs can't read) and `drop_debug_sections` (its NgcAs
  can't assemble the debug data `-g` writes; the build strips that data anyway,
  and `-g`'s effect on the code stays).
- `main.dol` prints `<< libsn version %d >>` with **58** (the value at
  `0x800CCD14`). Another ProDG project reports libsn 59 as one older than 3.9.3,
  so a version between 3.8.1 and 3.9.3 is possible; the pack has none.

The build's compiler pack (`build/compilers/ProDG/`) has these versions:

| Folder | `cc1.exe` version |
|---|---|
| 3.5 | GCC 2.95.2 GameCube BUILD V1.37 |
| 3.5b140 | GCC 2.95.2 SN BUILD v1.40 |
| 3.7 | GCC 2.95.2 SN BUILD v1.46 |
| 3.8.1 | GCC 2.95.2 SN BUILD v1.54 |
| 3.9.3 | GCC 2.95.3 SN BUILD v1.76 |

All five produce the same prologue/epilogue shape as the game
(`stwu r1; mflr r0; stmw rN` and `lmw` to restore).

## Flags

`configure.py` passes `-O2 -g -fno-weak -frepo -fno-implicit-inline-templates` for game code. What the matches so far show:

- **Optimization:** `-O2`. `-O1` and `-O3` give different code, and `-Os` breaks
  `InitApp`, `OnUpdate` and `ParseCommandLine`.
- **`-fno-weak`:** needed. Without it, vtables go to `.gnu.linkonce.d.*` (writable
  data) and inline functions to `.gnu.linkonce.t.*`; the game has its vtables in
  `.rodata`, and the linker script has no rules for those sections.
- **`-fno-implicit-inline-templates`:** needed. Some units hold a second copy
  of a template class's vtable (the repository gave the class to two units)
  whose destructor slot points at the one global destructor in another unit.
  With the default `-fimplicit-inline-templates`, an inline template function
  the repository didn't give the unit is written as a local copy
  (`comdat_linkage`, local with `-fno-weak`), so the vtable points at that
  instead and the unit's code grows. With the flag it is an external
  reference, as in the original. Adding it changed none of the 592 units
  linked at the time.
- **Small data:** ProDG's default threshold is 8 bytes (data of 8 bytes or less is
  reached through r13), and `-G0` breaks the match. The matches so far only touch
  4-byte globals, so `-G4` and `-G16` would match them too. `.sdata2` is also
  reached through r13.
- **RTTI:** off. That is ProDG's default, so it only shows that `-frtti` wasn't
  passed. Slot 0 of every vtable is empty.

The first matches (`InitVM` from `initvm.c`, 30 functions of `AApplication`, up
to 636 instructions long, and 38 of `TString8`) matched with all five versions.
Since then, the per-unit notes in `unit_notes.md` that tried every version on a
function that still differs found the same difference in all five, so the
version is still open. Run new matches with `tools/fncmp.py ... -v all`.
A sweep of all 258 functions the objdiff report still lists as unmatched
(fncmp `-v` with each version) gave exactly 3.7's result with 3.5, 3.5b140
and 3.8.1 for every one of them; 3.9.3 compiled about half (its assembler
rejects the `__asm__("fn_...")` labels of the other units' functions) and
differed only on AGUITextureFactory `Unk7F0379D8`
(87 to 69 differing instructions, still far off). The compiler version is
not behind the remaining near misses.

Still to test as functions get matched, based on the other ProDG GameCube decomps:

- `-frepo` is confirmed: the build uses it through `tools/prodg_cc.py`, and
  `T2DynamicVector<TString8>::Clear` matches at the end of AApplication, where the
  original link step put it. Still to test: `-fno-implement-inlines` (how inline
  functions are emitted). A test with `#pragma interface` in a header and `#pragma implementation`
  in the .cpp: GCC emits all of the class's inline functions out of line at the end
  of the .cpp, in declaration order, and a call to an inline function declared later
  in the class is not inlined. That is not what `TString8`'s file shows: there is no
  out-of-line `Length`, and its operators call operators that come before them out
  of line. So those operators are written as normal functions. The Bustin' Out
  decomp needed `-fno-implement-inlines` as well.
- `-fsigned-char` is not needed for signedness: plain `char` is already signed
  in ProDG's `cc1` (`(char)-1 < 0` is true, and a `char` load gets `extsb`),
  even though its preprocessor defines `__CHAR_UNSIGNED__`. So a header that tests
  `__CHAR_UNSIGNED__` gets the wrong answer.

### `-ffast-math` in some files

Some of the original's source files were built with `-ffast-math`, and the
others without it. configure.py gives those units `cflags_game_fastmath`, and
`tools/fncmp.py` adds the flag for them on its own.

The evidence:

- In GCC 2.95 a floating-point compare can only be reversed outright (`a < b`
  into `a >= b`) under `-ffast-math`. Without it, jump optimisation inverts a
  float branch by swapping its arms. That gives `bge`/`ble` (which also take
  unordered values) or `cror` + `bns`. The original's game and Toshi code has
  none of those after an `fcmpu`: all 2,149 `cror`s are followed by `bso`, and
  the branches are `blt`, `bgt`, `beq` and `bne`. Most files get the same code
  from source written with `!(a < b)`, so this alone does not say which files
  used the flag.
- A `while` loop on a float shows it: with `-ffast-math` its first test is the
  outright reverse of its last one (top `cror eq,gt` + `bso`, bottom `blt`).
  No source form gives that code without the flag.
- So does an `if (!(y < 0.0f) && ...) ... else if (!(y >= 0.0f) && ...)`
  pair whose first `blt` jumps straight into the second body: jump
  threading reverses the float compare only under `-ffast-math` (see
  docs/prodg/floats_math.md).
- A three-way comparator shows it: `if (a < b) return -1; if (a > b) return 1;
  return 0;` inlined into `if (cmp < 0)` gives `fcmpu; li -1; blt; mfcr;
  extrwi` only with the flag (jump optimisation turns the second pair into a
  store-flag). Without it the same source keeps two branches, and the forms
  that do give `mfcr` (`iResult = a > b`) load the -1 before the compare and
  let CSE reuse what the `if` read. `AAINetwork`'s open list has it.
- An integer loop can show it as well: `while (n-- > 0)` with a signed `n`,
  entered by a plain `b` to one bottom test (`cmpwi`, `addi`, `bgt`). Without
  the flag the test is copied to the top and stays there (see
  docs/prodg/loops_branches_sched.md). `PPropertyWriter` has it and no float
  code at all, so a file without floats can still need the flag.
- Compiling every unit with `-ffast-math` (fncmp `--all -- -ffast-math`) breaks
  59 functions that match today. The flag also reorders float arithmetic
  (`(b - a) * k * r + a`), so most files did not use it. It made these units
  match completely: `TUnk7F1F6A24`, `Unk7F13ED24`, `Unk7F1DB0E0`,
  `TUnk7F1F6C94`, `TUnk7F1F6E64`, `Unk7F1E20F8` and `Unk7F1E2298` (all now
  linked). It also made 2 more functions of `Unk7F16D8D4` match.

The old workaround for these loops (`if (!(x < k)) do { ... } while (x >= k);`)
gets worse with the flag, so a scan that only compiles today's source with
and without it misses them. Look for the loop shape in the original instead
(a backward `blt`/`bgt` after `fcmpu` whose loop is entered past a `bso`),
then write the loop plainly and compile with the flag.

Rule: give a unit `cflags_game_fastmath` only when its functions match with
it and the plain build does not, and none of its matching functions break.
To check a unit, compare `tools/fncmp.py SRC --all -q` with and without
`-- -ffast-math`. Candidates from the same scan:

- `Unk7F1E8EDC`: `Unk7F1E9014` matches with the flag (two plain `while`
  loops); the unit has the flag but does not link yet (`Unk7F1E90B8` differs
  either way).
- `ACrocker`: `Unk7F07BFF8` sets `x = 0.0f` and then subtracts, and the
  original has `fneg` for that `0.0f - t.x` (only `-ffast-math` folds it).
  Has the flag; no matching function changed.
- `APropSeesaw`: `Unk7F084834` matches only with the flag, and 3 other
  functions get closer. Has the flag.
- `AJellyFishHarvester`: `Unk7F0E4AA8` has the plain `while` loop shape
  (top `cror un,eq,lt` + `bso`, bottom `bgt`) and gets much closer with the
  flag (183 to 94 differing). Has the flag; no matching function changed.
- `AProjectileGhostFist`: `Unk03`'s `while (m_fUnkA0 < m_fUnkE0 &&
  m_fUnkA0 < fEnd)` has the shape (top two `cror un,eq,gt` + `bso`, bottom
  `bso` then `blt`), which the plain build can't give from any form of the
  compare. Has the flag; no matching function changed.
- `Unk7F2220F8` and `Unk7F2204E4` (the particle batch writers): a
  `(TUINT)fValue` conversion makes the compiler write its own `>= 2^31`
  test. The original has one of them reversed outright (`fcmpu`, `blt`, `b`),
  which no source can change and only the flag gives. Both files link with it
  (`cflags_game_norepo_fastmath`) and no other function in them changed.
- `TSkeleton` (Toshi): `TAnimation::UpdateTime` matches only with the flag,
  and `GetKeyPair`'s two `while` loops have the flag's shape (top `blt` /
  `bgt`, bottom `cror` + `bso`). Has the flag; no matching function changed.
- `AFleabotBoss`: `Unk7F07C2F0` matches only with the flag (the threaded
  `if`/`else if` on `vCross.y`). Has the flag; no matching function changed.
- `AMiniFleabot`: `Unk7F0FC574`'s trajectory test loop `for (fTime = 0.1f;
  fTime <= total - 0.1f; ...)` has the shape (top `bgt`, bottom `cror
  un,eq,lt` + `bso`); with the flag it went from 78.7% to 88.3% in objdiff
  (it can't match: a `FRAMEGAP`). Has the flag; no other function changed.
- A later scan (every `NonMatching` unit, with and without the flag) also
  found functions that get much closer with it but don't match yet, so their
  units keep the plain flags until one does: `AWeaponFoamGloves`
  `Unk7F18BA0C` (316 to 258). `AWalkerShockwave` `Unk7F082B5C` was on this
  list (455 to 375 with the flag) but matched with the plain flags once its
  compares were written as `!(a < b)` / `!(a >= b)` and `>=` (the forms in
  docs/prodg/floats_math.md): a function that only gets closer with the
  flag can be a function whose float compares are written the wrong way.

### Pass-switch flags are not evidence

A scan that compiled every unit with differing functions with one extra
`-fno-*` switch at a time found single-function "fixes" that break nothing
else in their file: `-fno-rerun-loop-opt` for `toshi/TFile`
(`SimplifyPath`), `game/Unk7F060754` and `game/Unk7F06095C`, and
`-fno-sched-interblock` for `toshi/TTextureFactory` (`Dump`). An
independent review rejected all four. Each function only sits 1 or 2 RTL
instructions on the wrong side of a pass threshold (loop.c's 72 real
instructions for the second loop pass, haifa-sched's 100 instructions and
notes for an interblock region); the other functions of those files have
no loop or region the switch could change, so "breaks nothing" proves
nothing; and the switches break 26 (`-fno-rerun-loop-opt`) and 4
(`-fno-sched-interblock`) matching Toshi functions elsewhere. `Dump` matches
with the plain flags once OpenBarnyard's inline accessors add the missing
notes (`include/toshi/TNodeList.h`). So give a unit a flag only for a code shape
that no source can produce without it, as `-ffast-math` has above.

### `-g` (debug info): used for every game file

GCC 2.95's first scheduling pass (`haifa-sched.c`) moves instructions between
the blocks of an inner loop only when the loop has at most 100 instructions
and notes, and with `-g` the line-number notes count too (later GCC versions
stopped counting notes so that `-g` could not change code). So `-g` changes
the code of loops near that limit and nothing else.

Evidence that the original was built with it: compiling all 907 source files
with `-g` (15,646 function comparisons) made four functions match that had
resisted every other try, and brought one close, while none got worse:

- the three `T2RedBlackTree<...>::DeleteNodes` instances of AInputMapManager
  (two) and ASoundManager, and `ANTEntityManager::Unk7F0811DC`: matched;
- AAINetwork `fn_7F1B0C34`: 159 to 21 differing instructions.

It is a flag for the whole game, not for single files. The debug data itself
is removed after compiling (`--strip-debug` in `tools/project.py`, before
`--remove-section .stripped`, because it refers to TSTRIPPED functions).
Names only the debug data mentioned stay in the objects' symbol tables;
`tools/check_link.py` counts only names a relocation uses.

What to know when a loop is near the limit:

- **How the source is laid out matters.** Every new source line in the loop,
  and in each inline function used there, is a note. `operator delete`
  (TMemory.h) and `T2Allocator::Delete` are written on one line for this:
  over several lines, `ASoundManager::Unk7F0401BC`'s loop is 112 instead of
  96 and stops matching. That the original had them on one line is a guess
  that fits every function so far.
- Every inlined destructor costs notes, even an empty one: g++ 2.95's
  destructor has a deleting branch (`if (in_chrg & 1) delete this`), and the
  dead branch leaves the inline `operator delete`'s notes behind.
- An implicit destructor's line notes depend on where it is first used.
- `tools/scheddump.sh SRC FUNC` prints a loop's size (all the RTL tools
  compile with `-g`). Notes from before 2026-12-22 give sizes without it.

## Useful references

- The Sims: Bustin' Out decomp (ProDG, C++):
  https://github.com/daftblazer/bustin-out-decomp. Its `CLAUDE.md` has detailed
  notes on GCC 2.95 C++ code generation.
- Dragon Ball Z: Sagas decomp (ProDG 3.9.3, C):
  https://github.com/thebabyhippo303/dbzsagas-decomp
- LEGO Star Wars decomp (ProDG game code, Metrowerks SDK):
  https://github.com/ellierocks767/lsw1-decomp
