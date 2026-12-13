# Unit notes: `game/AAnimatableObject.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L4912-L4912 -->
- `AAnimatableObject::GetModelRef()` was added as an inline accessor returning the counted model; no shared declaration was changed. The three functions first drafted with `fn_` labels now use ordinary declarations renamed through `tools/rename.py`.

## game/AAnimatableObject.cpp (was game/Unk7F0204C4.cpp)

<!-- archive: L13271-L13276 -->
- AAnimatableObject, as OpenBarnyard's Animation/AAnimatableObject.cpp: 14 of
  18 functions match (NonMatching). The event list (TUnk7F022DFCList,
  OpenBarnyard's AnimEventList) stores its count before the 20 events are
  constructed, so its count is a member initializer; its destructor is
  emitted out of line at the end of the unit (declared in the header,
  defined `inline` at the end of the .cpp).

<!-- archive: L13277-L13279 -->
- The destructor body only gives the model back to the model manager
  (`lbl_801958A0`); the 0x50 animation-set ref is released by its own
  member destructor (an explicit Release doubles it).

<!-- archive: L13280-L13284 -->
- A null test on a found pointer written `if (p == TNULL) return X;` or
  `if (p) return Y;` picks which branch falls through (Unk7F020D24 needs the
  first, Unk7F020F20/F98 the second); the TRef temporary from
  GetNamedAnimationSet is destroyed before the result is compared, so the
  result goes into a local first.

<!-- archive: L13285-L13290 -->
- **Not matched:** the destructor (one `mr`: the original tests the model
  ref in r0 and copies it to r30), Unk7F0207F8 (the set assignment loads
  the source ref before the destination), and Update/KillAllAnimations
  (the original keeps `&oEvents` and the events' address in registers
  across the calls; tried pointer loops, a static inline helper, a base
  class for the count, both count initializer forms).

<!-- archive: L13291-L13294 -->
- TUnk7F021524 (include/game/TUnk7F021524.h) is this class seen through its
  private model ref; its Unk7F021188 was removed and callers use
  AAnimatableObject's.

## ~AAnimatableObject (game/AAnimatableObject.cpp) — 1 instruction short

<!-- archive: L15848-L15852 -->
- The original loads the model pointer into r0 for the null test and then copies
  it to r30 (`mr r30, r0`); every natural spelling (test the TRef, test `.Get()`,
  copy first, inline helper, all ProDG versions) gives a direct load into r30.
  The permuter's only match is `pInstance++; pInstance--;` (a hack). Left as is.

