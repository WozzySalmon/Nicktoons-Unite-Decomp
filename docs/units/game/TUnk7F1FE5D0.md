# Unit notes: `game/TUnk7F1FE5D0.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## ADPL1RatCatchingState split into five files

<!-- archive: L20510-L20515 -->
- TUnk7F1FE5D0 (`Unk7F1FF6C8` differs) and TUnk7F1FFB9C (`Unk7F1FFE94`
  differs) have matching `.rodata` now: TRenderName.h then
  TTextureFactory.h, a `TSTRIPPED` -1.0f stand-in at the end of each, and
  TUnk7F1FE5D0.cpp defines the debris model name table `lbl_800B82B4`
  (`.data` 0x800B82B4, not yet in its `splits.txt` range).

## Unk7F1FF6C8

The inline debris owner setter lets ProDG hoist the null owner out of the
loop. The remaining three differences are the order of r3, r4 and r5 setup
for Unk7F1AAA8C. A scratch build verified both the caller (120 instructions)
and callee (225) with `TVector4 Unk7F1AAA8C(TINT, TFLOAT, TFLOAT, TINT)`,
`return oVec;` in the callee and `vVelocity = Unk7F1AAA8C(2, 3.0f, 6.0f, 4);`
here. Changing the shared declaration requires updating its other callers
and the symbol name together.
