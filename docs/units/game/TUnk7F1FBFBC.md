# Unit notes: `game/TUnk7F1FBFBC.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## AIceCube: TUnk7F1FBFBC is a TSingleton; constructor and random pick match

<!-- archive: L15653-L15657 -->
- The constructor stores `this` in `.sdata` 0x80195D98 before its vtable
  store, and the destructor clears it: a `TSingleton<TUnk7F1FBFBC>` base (the
  empty base is the old `m_iUnk00`). Renamed the pointer and the unit's
  `_GLOBAL_.I/.D` functions; the old `TUnk7F1FBFBCData` split is gone (with
  the destructor the only virtual, GCC 2.95 puts the vptr after the data at 0x288).

<!-- archive: L15658-L15660 -->
- Constructor: three plain index loops, each passing a temporary
  `TString8("...")` (the original loads the virtual function before building
  the string, which a named local does not do).

<!-- archive: L15661-L15662 -->
- `Unk7F1FBEB4`: `TINT iFreeIndex = 0;` must be declared before the
  `GetInt` call (it lives in a saved register across the call).

<!-- archive: L15663-L15667 -->
- `Unk7F1FBD74` is 3 instructions off: the search loop
  (`for ... if (m_apUnk184[i]->m_iUnk188) { bActive = TTRUE; break; }`) loads
  `m_apUnk184[0]` with `lwzx` on a zero register shared with `bActive`, where
  the original uses `lwz 0x184(r29)`. The permuter can't parse this unit.

