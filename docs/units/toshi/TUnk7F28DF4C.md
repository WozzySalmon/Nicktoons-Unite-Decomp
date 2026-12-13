# Unit notes: `toshi/TUnk7F28DF4C.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L90-L100 -->
- The old `game/Unk7F28DF4C.cpp` held eight source files, each with its
  `"bad_alloc"` in `.rodata` (0x800AD8D0-0x800AD91C, in this order):
  TApplication (its vtable, no `"bad_alloc"`), TBitArray, TDebug
  (`TDebug_FinalPrintf`, then `"%s"`), `game/Unk7F28E5DC.cpp` (a
  one-callback class), TDList (`TGenericDList::RemoveAll` and
  `TGenericPriList::Insert`, OpenBarnyard's TDList.cpp), TEvent (OpenJPOG's
  `TGenericEmitter`/`TGenericListener`, all out of line) and TFreeList. All
  are linked; the math functions before them (0x7F28DF4C-0x7F28E1AC) are
  still `game/Unk7F28DF4C.cpp`. The list that TThreadManager keeps is a
  `TDList` (`include/toshi/TDList.h`): the out-of-line `RemoveAll` shows it
  isn't OpenBarnyard's inline `T2DList`.

<!-- archive: L11854-L11868 -->
- `toshi/TUnk7F28DF4C.cpp` (was `game/Unk7F28DF4C.cpp`, 0x7F28DF4C-0x7F28E1AC)
  is an axis-aligned box (centre at 0, half extents at 0xC) that the
  reference decomps don't have; NonMatching. The empty constructor,
  ClassifyPlane (-1 behind, 1 in front, 0 crossing) and ContainsPoint
  match. ContainsPoint matched only with the first five tests written
  `!(p < min)` / `!(p > max)` (plain `blt`/`bgt` to the false exit) and the
  last one stored as a value (`bInside = p.z <= max.z`, the `mfcr` form)
  inside an `if`. IntersectsSphere differs (30 of 62) only in the loop's
  induction variables: the original indexes the sphere and the box's min
  with one index register (`&vMin` kept in r5) and reaches the max through
  the offset vector's pointer (`-0x10(r7)`); every form tried keeps min,
  max and offset on one pointer. The file's `.rodata` is `"bad_alloc"`,
  0.0f, then 0.5f and 1.0f of stripped functions (0x800AD878-0x800AD890);
  the `"bad_alloc"` at 0x800AD890 belongs to another file (none of this
  range's code uses it).

## Unk7F1ACA78 (split in two, both Matching; all 15 functions verify)

<!-- archive: L12676-L12677 -->
- `symbols.txt` outside the unit: `fn_7F28E008` is now `IntersectsSphere__C12TUnk7F28DF4CRC7TSphere` and `fn_7F28E100` `ContainsPoint__C12TUnk7F28DF4CRC8TVector3` (the box unit `toshi/TUnk7F28DF4C.cpp` stays NonMatching; its sources already define them).

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20710-L20712 -->
- `toshi/TUnk7F28DF4C.cpp` `IntersectsSphere` (30 off, same count): the
  loop reduces `vOffset`'s address to a pointer (`vMax` at -0x10 from it)
  and indexes the sphere and `vMin` by `i*4`; ours reduces `vMin`'s.

