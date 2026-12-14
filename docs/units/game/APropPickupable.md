# Unit notes: `game/APropPickupable.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10265-L10272 -->
- `game/APropPickupable.cpp` (was `game/Unk7F1684F4.cpp`) is real source,
  NonMatching (17 of 30 functions match). APropPickupable is the pickupable
  prop base (0x250 bytes, 16-aligned): a rigid-body force at 0x170, the
  `"ObjectWeight"`, `"BreakOnThrow"`, `"DamageEnemies"`, `"Respawn"`,
  `"RespawnOnBreak"` and `"CanBeThrown"` properties, a collision trace that
  pushes the prop and a search for a nearby respawn point. Its vtables are
  `lbl_80088D08` (primary), `lbl_80088FF0` (TObject) and `lbl_80088CE8`
  (TUnk7F13ED24).

<!-- archive: L10273-L10277 -->
- Slots 85 (`fn_7F16A18C`) and 89 (`fn_7F16A19C`) return `TINT` (the asm
  loads the word into r3, and APropBomb reads it). Slot 88 (`fn_7F168AB8`)
  takes a matrix, a vector, a name and two ints and passes them on to slot 81.
  The two-argument constructor is `fn_7F16859C`, the five-argument one
  `fn_7F16877C`.

<!-- archive: L10278-L10282 -->
- This unit holds two source files: `AEntityHash::Unk7F07596C`, the callback
  `fn_7F168320`/`fn_7F168354`/`fn_7F168398` and the vtables `lbl_80058A38`
  and `lbl_800883E8` belong to the earlier one (now in
  `game/Unk7F1617F0.cpp`). The original destructor `fn_7F168968` stores that
  file's vtables (`lbl_800887E8`, `lbl_800887C8`, `lbl_80088810`).

## Slots 49 and 84 given their real arguments (header change across the prop units)

<!-- archive: L12650-L12650 -->
- Slot 49 (`ANTWorldEntity::Unk7F0846A4`, base `fn_7F0846A4`) is `TBOOL Unk7F0846A4(ANTWorldEntity *a_pOther)`: `APropPickupable::Unk7F08469C` (slot 48) calls it with `li r4,0` (`TNULL`) and `fn_7F09BDF0` with `mr r4,r29` (the player). No override reads r4. The mangled names of the four overrides in `symbols.txt` now end in `P14ANTWorldEntity` (`APropBall`, `APropBomb`, `APropBreakable`, `APropPickupable`). `AAIBehaviour.cpp` never called slot 49: its two "slot 49" calls were really slot 45 (`Unk7F084688`, `fn_7F1B8028`) and `ANTCharEntity` slot 85 (`Unk7F0803B8`, `fn_7F1B91EC`, entity first, then the owner); both now call those (the functions still differ for other reasons).

<!-- archive: L12651-L12651 -->
- Slot 84 of the prop classes (`APropInteractable`, `APropPickupable`, `APropBomb`) is `void Unk84(TINT)`: `APropPickupable::Unk84` stores r4 at 0x1A0 and tests it again at the end (`if (a_iUnk == 1)`); `APropBomb`'s is an empty function. Callers: the player passes 1 when it picks a prop up and 0 on release (`fn_7F0A5498`, `fn_7F0A55FC`, `fn_7F0A2564`), `Unk7F163144` passes 0. `APhaseSoldierSummon::Unk84` (TBOOL), `APlayerEntity`'s slot 84 (`Unk7F07DB8C`) and the `TUnk7F0DB188Target` placeholder are slot 84 of other class trees and were not changed. Names: `Unk84__9APropBombi`, `Unk84__15APropPickupablei`.

<!-- archive: L12652-L12652 -->
- `APropPickupable::Unk84` verifies: the `TRef` is destroyed before the test (`TBOOL bPlain; { TRef ...; bPlain = ref->Unk7F05C628() ^ 1; } if (bPlain) iFlag = 0;`), then one `AModelInstance *pModel = oModel;` for the flag byte, and the clear goes through a `TINT` temporary (`rlwinm`, see the byte-flag rule above). `APropBomb::Unk7F0846A4` is `switch (m_iUnk254) { case 1: case 4: case 5: return Unk86() ^ 1; default: return TFALSE; }` (the `cmpwi 1; beq; blt; cmpwi 5; bgt; cmpwi 4; blt` chain), not `if` chains.

## APropPickupable / APropInteractable: shared abstract base TUnk7F168064

<!-- archive: L15465-L15469 -->
- `_._15APropPickupable` (0x7F168968, in APropPickupable's vtable and called
  by APropBall, APropBomb and APropBreakable) stores the vtables at
  0x80088810/0x800887E8/0x800887C8 and calls `~AWorldPropAnimated`. It is
  byte-identical to `fn_7F168064` in APropInteractable's unit, and the
  original `~APropInteractable` ends with the same stores.

<!-- archive: L15470-L15476 -->
- Those tables belong to a data-less abstract class between
  AWorldPropAnimated and both prop classes: `TUnk7F168064`
  (`include/game/TUnk7F168064.h`), with pure virtual slots 84-87 and an
  inline destructor. `#pragma interface` in its header and
  `#pragma implementation "TUnk7F168064.h"` in `Unk7F1617F0.cpp` give the
  one copy of its destructor (`_._12TUnk7F168064`) and vtables
  (`_vt.12TUnk7F168064*`) in APropInteractable's unit.

<!-- archive: L15477-L15480 -->
- Slots 85/86 must have one signature in all three classes, so
  APropInteractable's `Unk85`/`Unk86` lost their `const` (symbols renamed to
  `Unk85__17APropInteractable`/`Unk86__17APropInteractable`) and
  APropPickupable's `Unk85` returns `TBOOL` (same type as `TINT`).

<!-- archive: L15481-L15482 -->
- Both constructors now name `TUnk7F168064()` as their base initialiser.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L15932-L15949 -->
- A scan of every differing function's virtual-call offsets (`lha rX, OFF(rVtbl)`)
  against the original's finds calls to the wrong slot. Fixed so far:
  - APropPickupable::Unk7F169F20 and Unk7F169F7C call slot 33
    (`Unk7F084650(TObject *, 0x6E / 0x6F, ...)`), not slot 32; Unk7F169F20 reads
    `m_pUnk34` of the object itself (no entity adjust); Unk7F169F7C tests the first
    hash result against `this` on every pass (a game bug, kept).
  - APropPickupable::Unk7F084654 tests slot 49 `Unk7F0846A4(TNULL)`, not slot 48.
  - APropDoorElectric::Unk7F083FF4 calls slot 66 `Unk7F082B04(v)`, not slot 65, and
    copies the transform inside the loop (each beam gets one offset, not a running sum).
  - APropBomb::Unk7F126804: a plankton answering 0x77 gets slot 32
    `Unk7F0836B8(*this as TObject, &m_vTranslation, TNULL, TNULL)` (the old source
    called slot 23 `Unk7F084834`), and the hash query's 500 is its fifth argument,
    not its sixth. Still 35 off: the original hoists `&APlankton::ms_oClass` into r25
    and indexes `lwzx r31, offset, base`.
  - ASSeq::DeactivateActors and Unk7F2391D0 call the actor's slot 6
    `Unk6(on, this, actor index)` (not slot 5 with two arguments); Unk7F2391D0
    returns that call's result (1 when there is no actor). StartCommand's
    "TriggerProp" calls slot 43 `Unk7F08467C(TNULL, TNULL)`, not slot 42.


## `.rodata` pool: three vtable copies the unit can't write yet

- The original pool has global copies of `_vt.12TUnk7F0A7C68` (0x138),
  `_vt.12TUnk7F168320` (0x150) and, after `_vt.15APropPickupable.7TObject`,
  the three `TUnk7F168064` vtables, all pointing at functions that live
  only in `game/Unk7F1617F0.cpp`. `#pragma implementation` of
  `TUnk7F168064.h`, `TUnk7F168320.h` and `TUnk7F0A7C68.h` (in that order,
  first in the file) makes the pool match word for word, but also writes
  `_._12TUnk7F168064` and `_._12TUnk7F168320` here (0xE8 bytes of code the
  original doesn't have). Until there is a natural way to keep those two
  destructors out (`TSTRIPPED` would also drop Unk7F1617F0's copies), the
  pool stays shifted and the static initialiser isn't counted.
