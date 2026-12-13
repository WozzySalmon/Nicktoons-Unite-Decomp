# Unit notes: `game/APropWater.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L7161-L7164 -->
- `game/APropWater.cpp` (was `game/Unk7F13AFD4.cpp`) has its real source but
  stays NonMatching: 20 functions verify and 6 still differ (the constructor,
  destructor, `Unk7F13B418` and slots 11/14/34). Both binary checks pass
  because the unit is linked from the original bytes.

<!-- archive: L7165-L7169 -->
- APropWater is a 0x1C0-byte `AWorldPropStatic` with real `TUnk7F1F6E64` and
  `TRef<AModelInstance>` members. Its `WaterLevel`, `WaterDepth` and
  `InfiniteWater` properties set the level; `Model%d` names up to three extra
  models whose UV scroll is set by `UVScroll%d_U/V`. The WATER_LEVEL_* strings
  are emitted by a `TSTRIPPED` stand-in.

<!-- archive: L7170-L7176 -->
- Main's declarations are used throughout: `TMatrix44::IDENTITY`,
  `TUnk801958A0::ms_pSingleton`, `TUnk80195870::ms_pSingleton`, main's
  `TUnk7F1F6E64`, `AProjectileWaterSpray` and `TUnk8019599C` headers,
  `AModelInstance` as one class and `TVector4::operator*`. No union or
  `reinterpret_cast` is used, and no source outside this unit was changed.
  The only shared-header edits left are the slot 13/51/60 declarations in
  `ANTWorldEntity.h`, each proved by this unit's asm.

<!-- archive: L7177-L7180 -->
- Function order in the file matters for `.rodata`: with the functions in the
  original's order and the static float used for both the scroll-speed
  argument and `m_fUnk14C`, the bytes at `lbl_80079724`/`30`/`3C` match the
  original exactly (`WaterLevel`, `WaterDepth`, `InfiniteWater`).

## Inline getter sweep (+1108)

<!-- archive: L21725-L21729 -->
- tools/sweep.py tried every one-line inline getter in include/
  (`T GetX() const { return m_x; }`, 139 field/getter pairs) in place of
  direct reads of its field. Matched: AWalkerShield::Unk7F082B5C (+688) and
  one ASSeqState function (+420); closer in 13 more units (Unk7F27ADA4
  104 -> 39, APropWater 207 -> 129, ANickToonsWorldState 98 -> 75, ...).

