# Unit notes: `game/AZombieBase.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/AZombieBase.cpp (was Unk7F1A43FC, NonMatching: 35 of 39 match)

<!-- archive: L13514-L13520 -->
- AZombieBase (ANTCharEntity -> 0x340, align 16), the parent of AZombieMale,
  AZombieFemale and AZombieFemale2. A ghost possesses it (`m_pGhost`, 0x2F0);
  it summons up to four ghosts of its own (`m_apGhosts`, 0x30C) and, from
  the first entry of its property list (fn_7F1A4A48), spawns an enemy with
  pickups (`AZombieBaseSpawn m_oSpawn`, 0x2F4) when the possessing ghost
  leaves. 0x2E0 is the ghost it is reserved for (Unk7F1A6350/63CC, called
  from AGhostBehaviour). The stun (0x328-0x334) uses a TUnk7F1E5D34 effect.

<!-- archive: L13521-L13524 -->
- Vtables: `_vt.11AZombieBase` (0x80092F58) and `_vt.11AZombieBase.7TObject`;
  ANTCharEntity's were renamed `_vt.13ANTCharEntity` (0x800545E8) and
  `_vt.13ANTCharEntity.7TObject`: both units' constructors and destructors
  load them. vtcheck is clean.

<!-- archive: L13525-L13528 -->
- `.rodata` 0x80092E60-0x800934B0; `.bss` 0x8012C4F8-0x8012C5C4 (13
  TPString8Static animation names, then the TClass). The 0.0f at 0x80092F4C
  is slot 25's; the -1.0f after it (0x80092F50) is used by no code: a
  stripped stand-in (`StrippedNegOne`) puts it there, as in AZombieSchedule.

<!-- archive: L13529-L13538 -->
- Not matching (their symbols keep their `fn_` names, declared with
  `__asm__`):
  - fn_7F1A4A48: the original zeroes the "PickupType" pointer with its own
    `li r0,0`; ours reuses r29 (the unused TPString8's zero), one
    instruction shorter.
  - fn_7F1A4FF8 (slot 33): before `Unk7F0D8158(this)` the original sets r4
    before r3 (2 instructions swapped).
  - fn_7F1A5914: float scheduling of the two spawn positions.
  - fn_7F1A5BB0: the loop over the two points; the original walks a pointer
    (r28) to the `.w` fields with no counter.

<!-- archive: L13539-L13544 -->
- Shared header changes: ANTWorldEntity got `ClearUnkB8Bit6()` and
  `SetUnk88()` (inline, TSTRIPPED); AEnemy's 0x3D4 is now
  `TBitField<32> m_oUnk3D4` (the users read `m_oUnk3D4.m_Values[0]`);
  TPString8 got `IsEmpty()`; ANTCharEntity got an inline default
  constructor; TUnk8019599C's 0x3C is a pointer; TUnk80195B88 got named
  floats (ZombieData.trb).

<!-- archive: L13545-L13560 -->
- Matching shapes:
  - Clearing bit 0 of the signed `m_ucUnkB8` needs an unsigned mask
    (`&= ~1u`: `rlwinm 24,30`; `&= 0xFE` gives `clrrwi`). Clearing bit 6 with
    `&= ~0x40` gives the original's `rlwinm 26,24`. AJellyFish's and
    ANTCharEntity's `&= 0xFE` may want the same.
  - Inline non-virtual members of a class whose vtable is emitted in this
    unit (the default constructor, `IsPossessed`) are emitted out of line
    unless declared TSTRIPPED and defined after the class.
  - The inline virtuals are emitted in the order they are defined after the
    class: Unk7F1A6650, Unk7F080484, Unk7F0846BC, Unk7F084688, Unk7F07FA60.
  - Slot 25 keeps the state in r4 only through the `SetUnk88` inline.
  - `m_iMaxPickups = m_iMinPickups = 1` stores the outer one first.
  - Temporaries passed straight to Unk7F0C4380 share one stack slot.
  - fn_7F1A5760 and slot 133 repeat case bodies (0x1B and 0x1C each test
    with `beq`).

## AZombieBase fn_7F1A4FF8 (2 off)

<!-- archive: L19120-L19122 -->
- `pSpawned->Unk7F0D8158(this)`: the original sets r4 before r3. Casting the
  argument (ANTCharEntity*, ANTWorldEntity*) changes nothing.

## AZombieBase fn_7F1A5914 and fn_7F1A4A48 (near misses)

<!-- archive: L19328-L19332 -->
- fn_7F1A5914: `GetTranslation() + vForward +/- vSide` (85 -> 10 off). The
  rest is the same as APhaseSoldier `Unk7F0EC274`: when the sum is copied
  into the argument temporary, the original holds x in `r29` and w in `r0`,
  ours the other way round. Other `operator+` bodies (constructor return,
  `Set`, copy then `+=`) are worse.

<!-- archive: L19333-L19336 -->
- fn_7F1A4A48: 2 off. The original sets `szPickupType = 0` with its own
  `li r0,0`; ours reuses the saved zero of the unused `TPString8` (`r29`).
  Moving the declaration (before the string, outside the block) doesn't
  change it.

<!-- archive: L19337-L19343 -->
- fn_7F1A5BB0 (the two side probes): with `TVector4 &rPoint = avPoints[i]`
  the code is the original's apart from one thing: the original keeps
  `&avPoints[i].w` in its own pointer register (`addi r28,r1,0x3C`, stepped
  by 0x10 after the call), where ours folds it into `12(r30)` (with
  `avPoints[i].w` directly we get an indexed `stfsx`). 2 instructions and
  one saved register short.

