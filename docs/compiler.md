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
  (102 to 20 differing, then matched) and AGUITextureFactory `LoadPNM` (58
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
function that still differed found the same difference in all five. That
looked as if the version didn't matter, but 3.9.3 wasn't really tested then
(see above). Run new matches with `tools/fncmp.py ... -v all`.
A sweep of all 258 functions the objdiff report still lists as unmatched
(fncmp `-v` with each version) gave exactly 3.7's result with 3.5, 3.5b140
and 3.8.1 for every one of them; 3.9.3 compiled about half (its assembler
rejects the `__asm__("fn_...")` labels of the other units' functions) and
differed only on AGUITextureFactory `LoadPNM`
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

### `-ffast-math`: the whole game

The whole game and the engine were built with `-ffast-math` (`cflags_game`), as
Volcano Island was. Until 2026-12-24 only 17 units had it here.

The evidence:

- The original has no `bge`, `ble` or `bns` after an `fcmpu` (2,149 `cror`s, all
  followed by `bso`). Without the flag GCC 2.95 gives those for every plain
  `a < b`; with it the same source gives the original's `cror` + `bso`.
- Constants that are reciprocals: `3.7037036` is 1 / 0.27, `7.5757575` is
  1 / 0.132, `1.1764705` is 1 / 0.85. Only the flag turns `x / 0.27f` into a
  multiplication.
- Float `while` loops test the exact reverse at the top of what they test at the
  bottom. So do integer ones: a signed `while (n-- > 0)` entered by a plain `b`
  to one bottom test (PPropertyWriter `Put`).
- `if (a < b) return -1; if (a > b) return 1; return 0;` inlined gives
  `fcmpu; li -1; blt; mfcr` only with it (AAINetwork's open list, AAIBehaviour's
  enemy list).
- With the flag on for all 15,646 functions, 31 matching ones broke. All 31 match
  again with it, written more plainly than before: `fB * fB - 4.0f * fA * fC`,
  `iHealth * (iScale / 100.0f)`, `iR / 255.0f`, `fDistance / 1.2f`. The build
  gives the same `main.dol` and `vmtext.bin`.

How to write float code:

- The natural way: `a < b` (never `!(a >= b)`), plain `while` loops, divisions by
  the round number. Much of `src/` still has `!(a >= b)` from before; it gives
  the same code, so change it when you touch it. An odd constant is probably a
  reciprocal: try 1 / it.
- The flag moves constants around inside one expression: `2.0f * a * (t * k)` is
  regrouped. If the original multiplies in the order of the source, part of the
  product was in a variable of its own (`TFLOAT fT = t / 0.27f;`) or went
  through an inline.
- `x - x` is folded to 0. An `fsubs f1,f1,f1` in the original is two variables
  with the same value (ABob `GetMarkerHeight`).
- Advice in `docs/prodg/` and notes in `docs/units/` that say a file does or
  doesn't use the flag, or to write `!(a >= b)`, are from before this was known.

### Pass-switch flags are not evidence

A scan that compiled every unit with differing functions with one extra
`-fno-*` switch at a time found single-function "fixes" that break nothing
else in their file: `-fno-rerun-loop-opt` for `toshi/TFile`
(`SimplifyPath`), `game/AModelLoaderFX` and `game/AModelLoaderSkin`, and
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
  (two) and ASoundManager, and `ANTEntityManager::LinkTargets`: matched;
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
  over several lines, `ASoundManager::CancelCueEvents`'s loop is 112 instead of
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

## The C math library (newlib's libm)

`0x7F310084`-`0x7F31491C` is newlib 1.8.2's `libm` (38 functions). Eight match
its source byte for byte when compiled with ProDG 3.9.3 `-O2` (`__ieee754_sqrt`,
`__ieee754_sqrtf`, `fabs`, `fabsf`, `finite`, `finitef`, `copysign`,
`copysignf`). The others differ only in how registers are saved and addresses
are formed (an unknown compiler version or setting), and are named from this
proof:

- The instruction sequence (mnemonics and large constants, without register
  numbers) is closest to one newlib function for each, by a wide margin
  (0.74-0.99, the next unrelated function at most 0.5-0.6; the double, float,
  sine and cosine twins of a function are the only close seconds).
- In address order they are the files of newlib's archive in its order: the
  `e_*` and `s_*` double functions, then the `ef_*` and `sf_*` float ones,
  then `libm/common`, then the kernels.
- Their calls fit: `cosf`, `sinf` and `tanf` call `__ieee754_rem_pio2f` and the
  `__kernel_*f` functions, and compare with 0x3F490FD8 and 0x7F7FFFFF.

The game calls the `__ieee754_` functions directly (`sqrtf` in the source is
`__ieee754_sqrtf`), so its headers defined the wrappers away.
