# Unit notes: `game/ATimmy.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11101-L11144 -->
- `game/ATimmy.cpp` (was `game/Unk7F0A9A08.cpp`) has its real source but stays
  NonMatching: all 53 functions have zero instruction differences. The
  two global constructor and destructor wrappers still need verification. Timmy
  is an `APlayerEntity` with four weapons (star flinger, chin trail
  `TUnk7F18D708`, freeze ray, remedy box `AWeaponRemedy`), a shield, two
  counted effect models (`TRef<AModelInstance>` at 0x598) and an animation
  state machine. Its main vtable is `lbl_80059B18`, its TObject vtable
  `lbl_8005A158`.
  - `Unk7F0A76E4` verifies when each animation branch sets `m_iUnk56C = 3`
    and each combo case calls `m_pWeapon558->Unk7F18B524(0, 1)` after the
    branches rejoin. Duplicating the weapon call in all four branches lets
    ProDG load the weapon before the state store, changing seven instructions.
  - Constructor: the Timmy weapons are given their owner through
    `ATimmyWeapon` slot 14 (`Unk64(this)`, vtable offset 0x70); the remedy box
    through `AWeapon::Unk7F18BA14` (offset 0x38). `new TUnk7F18D708` needs the
    class's real size (0x48), so the header has padding to 0x48. The ratio at
    `TUnk8019599C`'s entry 0x8 is read as an int (a union now). The bone at
    0x590 comes from the chin trail's model skeleton (`GetBoneID`).
  - Slot 141 (`Unk7F07C86C`): the original computes each animation name's
    full address into a saved register once and passes it to both
    `fn_7F024B3C` and `PlayAnimation`. File-local inline helpers taking the
    name by reference (`FindAnim`, `FindOverlayAnim`) give that; written
    directly, `lis` stays shared and each call gets its own `addi`. The
    walk/run/idle part reads `m_oComponents.GetUnk14()->m_iUnk10` (the getter
    keeps `this+0x9C` in a saved register).
  - Slot 140 (`Unk7F07BB8C`): the frame name compares are written
    `g_strX.m_oString == pFrame->m_strName` (global first gives
    `cmpw r0, r11`).
  - Slot 95 (`Unk7F0803DC`): `TBOOL bOne = a_iState == 1;` is computed first;
    `m_iUnk524 = 0` compiles to `stw r28` because GCC knows r28 is 0 on that
    path. `TUnk80195718Inner` 0x14 and 0x18 are floats for Timmy (0x14 is a
    union: APlankton reads its own as an int).
  - Slot 6 returns `TBOOL` and takes `(TINT, ASSeq *, TINT)` in the whole
    player and actor hierarchy; slot 94 (`Unk7F0803D4`) takes no argument;
    slot 26 (`Unk7F08462C`) takes a float, which the base stores at 0x90.
  - The motor at 0x9C is called through its named slots (`Unk37`, `Unk41`,
    `Unk43`, `Unk7F0BB174`), as the asm's `lwz r0, 8*N+...` loads show.
  - `Unk7F0AB20C` needs an empty `case 1: break;` in its switch on {2, 3} to
    get the original's `cmpwi 2; beq; ble; cmpwi 3; bne`.
  - `Unk7F084708` reads pi and pi/2 from `.sdata2` (`lbl_801984C8`,
    `lbl_801984CC`).

