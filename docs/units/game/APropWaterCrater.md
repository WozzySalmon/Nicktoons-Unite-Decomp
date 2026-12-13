# Unit notes: `game/APropWaterCrater.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L7641-L7647 -->
- `game/APropWaterCrater.cpp` (was `game/Unk7F13C34C.cpp`) has its real source
  but stays NonMatching: the property reader `Unk7F0828CC`, the setup function
  `Unk7F13C748` and slot 14 (`Unk7F084118`) still differ from the original.
  The class is an `AWorldPropStatic` (0x120 bytes) that reads the `WaterName`,
  `WaterModel`, `WaterLevel`, `WaterDepth`, `InfiniteWater`, `WaterScaleX`,
  `WaterScaleY` and `WaterOffset` properties, creates the water prop with
  `fn_7F080774`, and starts/stops the `ch_nozzle` effect in slot 11.

<!-- archive: L7648-L7652 -->
- The constructor, destructor, both create functions, `GetClass`, the static
  initialiser, slots 11, 12 and 18 all verify. The vtable stores in the
  constructor and destructor only verify after the three vtable labels are
  renamed in `symbols.txt`; ProDG's `-fno-weak` emits a separate vtable for
  each base with a vtable pointer.

<!-- archive: L7653-L7664 -->
- The water prop is main's `include/game/APropWater.h`; the local placeholder
  was deleted. `Unk7F13B418` uses main's argument list. In fn_7F13B418's asm,
  `mr r25,r4` then `mr r4,r25` before the vtable call at `lha 0x70` passes r4 as
  the position (slot 14), and `mr r29,r5` followed by `lwz 0/4/8/0xc(r29)` reads
  r5 as the colour vector (slot 66, then the 0x20 object's `m_vUnk20`). The
  float argument between `a_iLevel` and `a_iInfinite` in main's signature is
  needed because the original copies f1 into `m_fUnk128` first; the registers
  are the same either way. The remaining mismatch in `Unk7F13C748` is the saved
  FPR choice and the caller's stack slots. Main's `ANTEntityManager.h` declares
  the factory. Main's `AModelInstance::m_pUnk18` (0x18) and `TUnk80195870.h` are
  used as they are; the `fn_7F059F60` call uses main's name/mesh pointer
  arguments directly.

<!-- archive: L7665-L7666 -->
- `_GLOBAL_.I`/`_GLOBAL_.D` stay UNVERIFIED (their call to the static
  initialiser has no address name), as expected for this unit.

<!-- archive: L7667-L7669 -->
- Slot 14 reads a `const TVector4 &`, as main's shared entity headers declare.
  Slot 17 returns a `TINT` (its code returns 0 and this unit's slot 11 compares
  it), which is why `Unk7F084614` is declared with that return type.

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20644-L20648 -->
- `game/APropWaterCrater.cpp`, `game/AProjectileCrockerSpawnGrunt.cpp`:
  the `-1.0f` just before the vtables is a removed function (a `TSTRIPPED`
  static stand-in at the end of each file); `.rodata` now matches.

Not fixed:

<!-- archive: L20673-L20675 -->
- `game/APropWaterCrater.cpp` `Unk7F0828CC` (96 vs 97): the original
  stores `m_pUnk20->m_iUnk38 = 0` from a fresh `li r0,0` instead of the
  register holding 0 for the `TPString8` locals.

