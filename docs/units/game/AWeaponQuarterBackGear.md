# Unit notes: `game/AWeaponQuarterBackGear.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L7118-L7118 -->
- `game/AWeaponQuarterBackGear.cpp` (was `game/Unk7F1974E8.cpp`) has its real source but stays NonMatching. Jimmy's gear keeps TRef-counted helmet/pads models, their spine/head bones, attack timers and motor/particle state. 16 of 26 functions verify, including the constructor, destructor and registration. The remaining differences are temporary TRef register allocation, direct TRef null tests (the original calls a comparison helper), reflection/vector scheduling, local vector subtraction, three zero stores, the particle timer's block layout, and the final two state-word loads. Slot 47 is now declared from AGndMotorComponent's real vtable as `Unk7F0BABB4`; no placeholder pure-virtual slot remains.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16162-L16166 -->
- `game/AWeaponQuarterBackGear.cpp` (20/26 VERIFIED): Unk7F18B490 tests
  both counted models with `Unk7F0D11F4(0, &ref)` (the out-of-line TRef
  test) before calling them; Unk7F198BD0 is `if (!(m_fUnk44 < 0.0f))
  m_fUnk44 -= dt; else { spawn; m_fUnk44 = 0.1f; }` (the subtraction is the
  fall-through).

