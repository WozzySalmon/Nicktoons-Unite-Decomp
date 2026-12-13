# Unit notes: `game/APropPlatform.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8238-L8239 -->
- APropPlatform now names the word at 0x174 `m_iUnk174`; the following opaque
  bytes start at 0x178, so no other class's offsets change.

<!-- archive: L8240-L8242 -->
- `fn_7F14ECA8` (APropPlatform's destructor) was renamed to
  `_._13APropPlatform` with `tools/rename.py`: a derived destructor cannot
  call a destructor carrying an `__asm__` label.

<!-- archive: L10402-L10402 -->
- `game/APropPlatform.cpp` (was `game/Unk7F14E698.cpp`) has its real source but stays NonMatching: 21 of 38 functions verify (GetClass, CreateTObject, CreateTObjectInPlace, InitialiseClass, DeinitialiseClass, Unk7F14F178, Unk7F14FDE4, Unk7F150388, Unk7F082B04, Unk7F08467C, Unk7F084654, Unk7F1505B0, Unk7F1505C4, Unk7F150608, Unk7F150758, Clear, __static_initialization_and_destruction_0, Unk7F150928, Unk7F15092C, _._12TUnk7F0D5074).

<!-- archive: L10403-L10403 -->
- TUnk7F0D5074 now inherits T2GenericDynamicVector and constructs it in the init list (removing the placement-new over `this`); I kept T2GenericDynamicVector rather than T2DynamicVector<TUnk7F14E150> as the base because overriding the dtor on top of T2DynamicVector's own virtual dtor double-executes the body and breaks the 28-insn deleting dtor match. Clear/PushBack and the deleting dtor fn_7F150930 (_._12TUnk7F0D5074) are written out in the unit; Unk7F0846CC is an inline slot 54 returning `m_iUnk198 != 1`.

<!-- archive: L10404-L10404 -->
- TUnk7F15039CGroup is a real 0xC-byte sub-struct member at APropPlatform's 0x1D4; Unk7F15039C is its member (r3 = struct address). Flat access macros in APropPlatform.h keep other units compiling. The invented standalone TUnk7F15039C.h is removed.

<!-- archive: L10405-L10405 -->
- Unk7F150758's 1.0f comes from lbl_80080F58; ASoundManager::Unk7F03D2F4 is (TINT, TFLOAT) as the original call site sets only r4/f1. The -0.001f/0.0f/0.001f clamps in Unk7F15000C match the original rodata bytes at 0x80080F38/3C/40.

<!-- archive: L10406-L10406 -->
- Still far from matching: the two ctors, _._13APropPlatform, Unk7F0828CC, Unk7F082B5C (528 vs 459 insns), Unk7F14F90C, Unk7F14FC98, Unk7F14FEEC, Unk7F15000C (174 vs 223), Unk7F15039C (5 vs 6, store order), Unk7F0836B8, Unk7F084834, Unk7F150660, PushBack (42 vs 44), Unk7F0846CC (6 vs 5, branch vs subfic/adde booleanize).

## Bomb projectiles linked (WaterBomb, FleabotBomb, FleabotBossBomb, GruntBomb)

<!-- archive: L13004-L13010 -->
- `Unk03` in each: an attached branch (GetModelRef), else a ray cast into a
  `TUnk7F063540Hits` buffer with `TINT iMask = -0x93` (GruntBomb picks mask
  and hit code from `m_pUnk40->m_iUnk2B4`) and `lbl_80198068`; on a hit it
  damages a character or shield (`IsA`, reference casts), plays the effect,
  walks the hits with `TUnk7F063540HitsIterator` (`=`, `!=`, `++` added) and
  stops at the first null entity or `APropPlatform`, then calls `Unk06`.
  Hit codes: GruntBomb 0x3B, FleabotBomb 0x54, FleabotBossBomb 0x56.

## APropPlatform family: constructors, slot 86/87/88, update and entry list

<!-- archive: L16292-L16292 -->
- Both `APropPlatform` constructors verify with member initialisers for every member from 0x170 to 0x254 (the original sets them all before the entry list at 0x230 is built); the 0x1D4 group has an out-of-line constructor (`__17TUnk7F15039CGroup`, it returns `this`) with initialisers. The named constructor's model setup is the same block as `AWorldPropAnimated`'s (`GetModelRef()->m_pUnk18->m_iUnk44`, a new `TUnk7F067DE0` with the model's 0x4 object).

<!-- archive: L16293-L16293 -->
- The entry list's (`TUnk7F0D5074`) destructor is inline in the class (the original inlines it into `~APropPlatform` and emits its copy after the inline virtuals). `PushBack` is `Grow` plus a placement copy (`new (&...) TUnk7F14E150(a_rEntry)`: the null test is placement new's).

<!-- archive: L16294-L16294 -->
- Slot 88 (`Unk7F14FEEC`) splits the from/to difference into steps of at most `a_fStep` along the longest axis and writes the per-step vector to `a_pOut` (the old code wrote `m_vUnk180`). Its from/to are passed by value: every caller copies them, so `AJellyFish::Unk7F0D4780` and the curve platform no longer make their own copies.

<!-- archive: L16295-L16295 -->
- Slot 87 (`Unk7F15000C`, renamed to its real parameter types) takes from, to and the step by value and the position and offset by reference. It pushes step components between -0.001 and 0.001 out to ±0.001, moves both vectors by the step on each axis that still has distance, snaps to `to` when an axis passes it (the comparisons are written `!(to <= from)` / `!(pos > to)`, the forms the original's branches show) and sets that axis's 0x1D4 flag. Left: 6 instructions, a register choice for `to.x` in each axis's distance test.

<!-- archive: L16296-L16296 -->
- Slot 86 (`Unk7F14F90C`) verifies: it calls slot 87 with `m_vUnk1E0 * dt` (computed in the argument list), sweeps from the entity's slot-29 position, and a door hit puts the platform in state 2; a trampoline or shield hit is ignored, a character gets slot 89, anything else sets 0x22C and returns. The entity reference comes from `TObject &rObject = *pHit->m_pUnk34; ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);` (no null test).

<!-- archive: L16297-L16297 -->
- Slot 11 (`Unk7F082B5C`) verifies: it calls slot 84 (`Unk7F1505B0`, not slot 85) and slot 88 with the previous entry's 0x20 float, and plays the 0x248 sound, not 0x24C. The entry list is read through an inline `GetEntries()` (the original keeps `&m_oEntries` in a register), with `++m_iUnk194`/`--m_iUnk194` inside the index (the list pointer is read before the store).

<!-- archive: L16298-L16298 -->
- Also verified: slot 54 returns `m_iUnk198 == 1` (the old code had `!= 1`), slot 32 (`TObject::IsA` and the TObject part of `this` for slot 33), `Unk7F150660` (`!(d <= m_fUnk254)` and `GetTranslation()`), `Unk7F14FC98` (store orders).

## game/APhaseSoldier, game/Unk7F135708 (.rodata counted)

<!-- archive: L20957-L20959 -->
- APropPlatform tried the same way: Unk7F0828CC and Unk7F084834 differ and
  their constants with them, so its data can't match yet.

