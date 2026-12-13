# Unit notes: `game/Unk7F1DF694.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F1D9410.cpp, round two

<!-- archive: L12398-L12398 -->
- Differing: fn_7F1DB18C (the original computes 2.0f*period again inside the wrap loop and copies the phase first), fn_7F1DF694 (the original's array-constructor loop of 4 empty element constructors is kept), fn_7F1DFD80 (load order), fn_7F1DFE7C (a static `50.0f * 0.01745f` evaluated at run time from two `.rodata` constants; folded when written as a literal, so left out).

## game/Unk7F1D9410.cpp, round three (every function written)

<!-- archive: L12403-L12403 -->
- All the functions that were not started now have source. Verified (0 differing words; some say UNVERIFIED only because a callee such as `fn_7F1DB148` or `fn_7F1DF6DC` has no mangled name in `symbols.txt` yet): the glow-green destructor `fn_7F1DB770` (the effect's inline destructors have to be in the header: `virtual ~TUnk7F1DAB10() {}`, `virtual ~TUnk7F1DB0E0() {}`), `fn_7F1DC84C`, `fn_7F1DBDFC` (the update state machine), the Aim destructor `fn_7F1DDD34` and the third effect's destructor `fn_7F1DEC58`, `fn_7F1DEE74`, `fn_7F1DF754`, `fn_7F1DFE7C` (the 50-degree static).

<!-- archive: L12407-L12407 -->
- Differing (register naming and operand scheduling only unless noted): `fn_7F1DB3D8` (f1/f2 swapped saves), `fn_7F1DC20C`, `fn_7F1DC66C` (an extra address register for the scale vector), `fn_7F1DC960`, `fn_7F1DCDE4`, `fn_7F1DEEFC`, `fn_7F1DEA7C`/`fn_7F1DDB58` (3 words), `fn_7F1DF154` (11), `fn_7F1DF410`, `fn_7F1DD554`, `fn_7F1DE668`. Not matching structurally: `fn_7F1DBA54` (236 vs 234 instructions; the target vector is a scoped temporary, then `TVector4 vDirection = m_vUnk40 - a_rStart` is a fresh variable, which saves the extra copy slot), `fn_7F1DD090`/`fn_7F1DE254`/`fn_7F1DDF50` (the `a + b * f` hit position: the original builds `b * f` in a temporary and copies three words, then adds), `fn_7F1DF8B0` (ground follow, 309 vs 308).

<!-- archive: L12409-L12409 -->
- `fn_7F1DFE7C` is `static TFLOAT s_fMaxTilt = DegreesToRadians(50.0f)` with an inline function `a * 0.0174532942f`: that is the form that stays unfolded (the literal's bits must be `0x3C8EFA36`; `0.0174532925f` gives `...35`). `fn_7F1DFEE4` is the unit's `_GLOBAL_.I` and calls it with (1, 0xFFFF).

<!-- archive: L12410-L12411 -->
- Shared-header changes: `TUnk7F1DB3D8.h` (real members; the constructor's third argument is now a `const TPString8 &`, `AWalker.cpp` passes `lbl_80197040` as a `TPString8` and calls `pStates->Unk7F1DC84C()`), `TUnk7F1D9410.h` (inline destructors, `Init` of `TUnk7F1DB0E0`, new members).

## game/Unk7F1D9410.cpp split into twelve units (2026-12-05)

<!-- archive: L15316-L15316 -->
- The old unit 0x7F1D9410-0x7F1DFF10 held twelve original files: its `.rodata` (0x8009AAF0-0x8009B4A8) has a `"bad_alloc"` at the start of each, and every class's vtable sits at the end of its own block. The classes are named after their constructors, so each class starts a unit: Unk7F1D9410 (0x8009AAF0), a code-less unit Unk8009AB30 (only header strings), Unk7F1D9754 (0x8009ABE8), Unk7F1D9EBC, Unk7F1DA5E4, Unk7F1DAB10, Unk7F1DB0E0, Unk7F1DB2C4, Unk7F1DB3D8, Unk7F1DC898 (TUnk7F1DC898Beam), Unk7F1DDAA8 (TUnk7F1DDAA8Aim), Unk7F1DE9D0 and Unk7F1DF694 (with the static initialiser and the `.ctors` entry). Each file got the old preamble and its class's functions in address order (tool: `/dev/shm`-only script; the order came from symbols.txt). Labels that crossed the new `.rodata` boundaries were shrunk to the vtable or float they hold (`lbl_8009AB18`, `lbl_8009AC78`, `lbl_8009AD90`, `lbl_8009AE5C`, `lbl_8009AF08`, `lbl_8009AFB8`, `lbl_8009B060`, `lbl_8009B16C`, `lbl_8009B25C`, `lbl_8009B31C`, `lbl_8009B3D4`).

## game/Unk7F2204E4 Unk11 verified; game/Unk7F1DF694 constructor closer

<!-- archive: L17919-L17922 -->
- `TUnk7F1DF694`'s constructor clears the emitter before setting `m_iOn`
  (18 vs 18 now, was 19 vs 18); the original still sets up the loop count
  before the two stores (scheduling only, the permuter found nothing).

