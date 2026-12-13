# Unit notes: `game/TUnk7F1FFB9C.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## ADPL1RatCatchingState: TUnk7F1FFB9C is a TSingleton (fn_7F1FFBE8 is its destructor)

<!-- archive: L15644-L15647 -->
- `fn_7F1FFBE8` (was `Unk7F1FFBE8__12TUnk7F1FFB9Ci`) releases the fifteen pair
  targets, clears `lbl_80195DC0`, then frees `this` when `flag & 1`: it is the
  deleting destructor `_._12TUnk7F1FFB9C`. Its only caller in Unk7F1D8960 does
  `if (p) p->dtor(3)`, which is plain `delete p`.

<!-- archive: L15648-L15651 -->
- The class derives from `TSingleton<TUnk7F1FFB9C>` (empty base at 0x0;
  `lbl_80195DC0` renamed `_t10TSingleton1Z12TUnk7F1FFB9C.ms_pSingleton`). The
  destructor loop is a plain indexed `for` with an `if` around the clears.

## ADPL1RatCatchingState: TUnk7F1FFB9C::Unk7F1FFE94 (near-miss, 24 of 279 differ)

<!-- archive: L17647-L17658 -->
Written: three tries at a random spot ahead of the free camera (side
offset in [-5, 5], forward offset in [3, 15], forward row flattened to
y = 0), a 50-unit ray up (VEC_POSY) with the 0x100-record hit array set up
as in AAINetworkCreationState::PickGround, flags `1, -0xB1, 0x27`, and on a
hit Unk7F2002F0 at the ray's end. The ARandom pointer is loaded once before
the loop. The copy of the forward row is followed by a dead `w = 1.0f`
store (dropping the copy's w gives 277 instructions). What is left is
register numbering: the original makes `&vForward` (r29) before the row
pointers and writes the w through r29; six orders of the copies and field
stores did not change that.

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20671-L20672 -->
- `game/TUnk7F1FFB9C.cpp` `Unk7F1FFE94` (24 off, same count): scheduling of
  the second `GetFloatMinMax`'s constants and the forward-vector copy.

<!-- archive: L20802-L20803 -->
- `game/TUnk7F1FFB9C.cpp`, `game/Unk7F27ADA4.cpp` `fn_7F27C218` (107 vs
  108): register and copy differences only.

