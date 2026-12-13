# Unit notes: `game/Unk7F1DC898.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F1D9410.cpp (0x7F1D9410-0x7F1DFF10, NonMatching, first round)

<!-- archive: L12383-L12383 -->
- The unit is several original files: the effect list manager (singleton `lbl_80195D40`, `TUnk7F1D9410`, fn_7F1D9410-fn_7F1D9644), the phase glow and ring manager (singleton `lbl_80195D48`, `TUnk7F1D9754`, to fn_7F1DA... ), the glow (`TUnk7F1D9EBC`, 0x124) and ring (`TUnk7F1DA5E4`, 0xA8) effects, then the laser beam/glow-green/aiming effects (`TUnk7F1DB3D8`, `TUnk7F1DC898`, `TUnk7F1DDAA8` ... still original code).

## game/Unk7F1D9410.cpp, round two

<!-- archive: L12394-L12394 -->
- Mix-up in `include/game/TUnk80195D40.h`: it describes two objects. `Unk7F1D947C` and `ms_pSingleton` belong to the list manager (`TUnk7F1D9410`, in `include/game/TUnk7F1D9410.h`), while `Unk7F1DC898/DC960/DCBC0/DCDE4/DD090/DD880/DDA30` and the 0x6C field belong to the 0xC0-byte beam object that AGoddardISD embeds at 0x430 (the same one APlankton builds as `TUnk7F1DC898`). The beam is `TUnk7F1DC898Beam` in the unit's header; the shared headers are unchanged.

## game/Unk7F1D9410.cpp, round three (every function written)

<!-- archive: L12407-L12407 -->
- Differing (register naming and operand scheduling only unless noted): `fn_7F1DB3D8` (f1/f2 swapped saves), `fn_7F1DC20C`, `fn_7F1DC66C` (an extra address register for the scale vector), `fn_7F1DC960`, `fn_7F1DCDE4`, `fn_7F1DEEFC`, `fn_7F1DEA7C`/`fn_7F1DDB58` (3 words), `fn_7F1DF154` (11), `fn_7F1DF410`, `fn_7F1DD554`, `fn_7F1DE668`. Not matching structurally: `fn_7F1DBA54` (236 vs 234 instructions; the target vector is a scoped temporary, then `TVector4 vDirection = m_vUnk40 - a_rStart` is a fresh variable, which saves the extra copy slot), `fn_7F1DD090`/`fn_7F1DE254`/`fn_7F1DDF50` (the `a + b * f` hit position: the original builds `b * f` in a temporary and copies three words, then adds), `fn_7F1DF8B0` (ground follow, 309 vs 308).

## game/Unk7F1D9410.cpp split into twelve units (2026-12-05)

<!-- archive: L15316-L15316 -->
- The old unit 0x7F1D9410-0x7F1DFF10 held twelve original files: its `.rodata` (0x8009AAF0-0x8009B4A8) has a `"bad_alloc"` at the start of each, and every class's vtable sits at the end of its own block. The classes are named after their constructors, so each class starts a unit: Unk7F1D9410 (0x8009AAF0), a code-less unit Unk8009AB30 (only header strings), Unk7F1D9754 (0x8009ABE8), Unk7F1D9EBC, Unk7F1DA5E4, Unk7F1DAB10, Unk7F1DB0E0, Unk7F1DB2C4, Unk7F1DB3D8, Unk7F1DC898 (TUnk7F1DC898Beam), Unk7F1DDAA8 (TUnk7F1DDAA8Aim), Unk7F1DE9D0 and Unk7F1DF694 (with the static initialiser and the `.ctors` entry). Each file got the old preamble and its class's functions in address order (tool: `/dev/shm`-only script; the order came from symbols.txt). Labels that crossed the new `.rodata` boundaries were shrunk to the vtable or float they hold (`lbl_8009AB18`, `lbl_8009AC78`, `lbl_8009AD90`, `lbl_8009AE5C`, `lbl_8009AF08`, `lbl_8009AFB8`, `lbl_8009B060`, `lbl_8009B16C`, `lbl_8009B25C`, `lbl_8009B31C`, `lbl_8009B3D4`).

## game/Unk7F1DB3D8, Unk7F1DC898, Unk7F1DDAA8, Unk7F1DE9D0 (.rodata counted)

<!-- archive: L21074-L21076 -->
- Each: `toshi/TRenderName.h` and `toshi/TTextureFactory.h` after `<new>`,
  and a trailing -1.0f stand-in (Unk7F1DE9D0: 0.0f then -1.0f, a
  `x > 0 ? x : -1` stand-in).

<!-- archive: L21077-L21080 -->
- The two stretch weights are a file-level `static const` table (in
  `.sdata2`): as a function-local static, ProDG also left an unused copy of
  its initialiser in `.rodata`, which the original doesn't have.

