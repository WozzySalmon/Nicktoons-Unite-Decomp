# Unit notes: `game/AGhostPirate.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8626-L8637 -->
- `game/AGhostPirate.cpp` (was `game/Unk7F0DCBC4.cpp`) has its real source but stays NonMatching: 23/32 functions verify, the constructor and five helpers still differ in instruction order/register allocation.

  The class is the sword-wielding ghost (0x4B0, parent AGhost): a cutlass locator, a rotating swing, a homing rage projectile aimed at the nearest shield/player, stun/reaction animations and a trigger flag. Nine pooled strings and two colour tables come from its static initialiser and slot 126.

  Things worth keeping:
  - Slot 133 (`fn_7F0DDD94`) reads r4; main's `AGhost.h` still declared it with no arguments, so it was changed to take a `TINT` (the asm proves the argument). `AEnemy.h`/`ANTCharEntity.h` also take the `TINT`, with a default of 0 because other compiled units call the base with no argument. Slot 174 in `AGhost.h` was likewise given its two arguments (`fn_7F0D8B6C` reads r4/r5); without that change the override lands in an extra vtable slot.
  - `AMotorComponent::Unk18` returns a TBOOL (the ghost tests the result); `AStaticMotor.h` had to be updated. Its inline body must stay empty: adding `return TFALSE` changes AStaticMotor's linked code and the OK check fails.
  - Slots 126, 141, 172, 173, 174 and AEnemy's `Unk7F0BE268` also take arguments the shared headers omit; their declarations were fixed where no other linked unit is affected.
  - The original `.rodata` block before this unit's `"bad_alloc"` starts with the previous unit's `"AGhostGuard"` string and ends with three floats from removed inline members (`0.0f, 0.0f, -1.0f`) after `0.7f`. ProDG constant-folds `180.0f * 0.017453294f`, which changes the emitted float table; the unit cannot be linked as Matching until that table is reproduced.
  - All offsets into the entity bases are written as `static_cast` to the class that owns the member (`ANTCharEntity`, `AEnemy`, `ANTWorldEntity`, `TUnk7F13ED24`); no byte-offset casts remain. The schedule lookup uses `FindComponent<AGhostSchedule>()`.
  - Main now supplies `include/game/ATriggerCounter.h`; the old placeholder was dropped and its real `ms_oClass` is used. The two colour tables are class-prefixed globals (`s_aAGhostPirateColourNormal`, `s_aAGhostPirateColourStunned`).
  - ProDG's linker exits 99 with no message when this object is linked (matching = true), even before data ranges are added.

## AWalker `Unk7F0F370C` (state change) verified

<!-- archive: L19473-L19474 -->
- AGhostPirate `Unk7F0DD3C4` verified: the `TVector2(0.2f, 0.2f)` for
  `Unk7F0BB14C` is a named local built before the call.

