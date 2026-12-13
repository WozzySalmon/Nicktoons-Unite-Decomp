# Unit notes: `game/AIceCube.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6955-L6955 -->
- `game/AIceCube.cpp` (was `game/Unk7F1FBA84.cpp`) has its real source but stays NonMatching. The unit builds pools of 96 ice crystals, 32 fire crystals and 32 fire-crack crystals (`TUnk7F1FBFBC`), plus the 0x250-byte `AIceCube` static-mesh entity. `AIceCube` attaches to an entity, grows a `fx_waterpool` model through four keyframed values, fades, and emits ten `fx_iceshred` projectiles. 21 of 32 functions verify; the compiler-written global initialisers match apart from their same-unit static-initialiser call. The remaining differences are chiefly register allocation and scheduling in the pool constructor, attachment code, update state machine and projectile loop. Main's `TUnk7F1FBA84` placeholder is left unchanged; `APropCrockerValve` and `ANTWorldEntity` now use the real `AIceCube` pointer, while the pool manager uses the destructor's address-derived name so the two layouts do not collide. The manager's only virtual function is its destructor (vtable `lbl_800A1EA0`, 0x18 bytes: the 8-byte header, the destructor's entry and ProDG's empty closing entry); with the extra pure slot gone, `~TUnk7F1FBFBC` verifies. `ANTWorldEntity` slot 57 takes an output vector and slot 60 returns an integer; the original callers prove those declarations. With main's current `TRef<AModelInstance>` destructor, removing the redundant explicit final release makes `AIceCube::~AIceCube()` verify exactly.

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

## AIceCube: attach and crystal placement match (26/32)

<!-- archive: L16187-L16187 -->
- Both `Unk7F1FC59C` and `Unk7F1FC928` call `ANTWorldEntity` slot 52 (`Unk7F0846BC`, vtable 0x1A0), not slot 48.

<!-- archive: L16188-L16188 -->
- `Unk7F1FC928` verifies: the radius is `!(x <= z) ? x : z`; each found character entity is raised by `m_vUnk240.y` (not `.w`) unless its height is already above `-m_vUnk240.y`.

<!-- archive: L16189-L16190 -->
- `Unk7F1FC59C` verifies: no inner blocks; the colour vector is `m_vUnk220 * 0.001f` stored in `m_oUnkD0.m_vUnk10`, then reused through `oColour.Set(x, z, y, 1.0f)` (the original swaps y and z; `Set` writes w through the pointer), halved and passed to `Unk7F082B04`. The earlier extra `Unk7F0847A8` call into `m_vUnk10` was not in the original.

