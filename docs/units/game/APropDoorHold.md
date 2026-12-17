# Unit notes: `game/APropDoorHold.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L4890-L4907 -->
- `game/APropDoorHold.cpp` (was `game/Unk7F1401C0.cpp`) has its real source but
  stays NonMatching: 11 of 13 functions are verified, while slot 43
  (`Unk7F08467C__13APropDoorHoldP14ANTWorldEntityPv`, 136/136 instructions,
  102 differ) and slot 11 (`Unk7F082B5C__13APropDoorHoldf`, 80/80, 56 differ)
  differ only in allocated register numbers and the hoisting of a few loads.
  The class adds two countdown floats at 0x1A0, two child-trigger entity
  pointers at 0x1A8 and their count at 0x1B0 to `APropDoor`; slot 34 reads the
  `ChildTriggers` property, slot 43 matches the caller's pooled name against
  those children and slot 11 counts them down. Slot 34 uses main's
  `TUnk7F0699C0` from `TUnk7F069E78.h` and
  `ANTEntityManager::ms_pSingleton->Unk7F081A3C(strName)` (a local pointer to
  the singleton is needed for the load to precede the string-pool call); its count
  really decreases when `m_apUnk1A8[i]` is null, as the original's
  `cmpwi/bne/subi/addi` shows. Slot 11's held-trigger search is a do-while
  pointer walk with the null test at the bottom, as in the asm; its last loop
  reads the timer array with pointer addition. `APropDoor.h` only gains the
  `Unk7F13FA54(const TPString8 &)` declaration the asm calls. Vtables are
  renamed `_vt.13APropDoorHold`, `.12TUnk7F13ED24` and `.7TObject`.

## T2Array members

- Both arrays are `T2Array`s. With them slot 43 (`Unk7F08467C`) verifies,
  and slot 11's two timer loops are plain indexed loops
  (`m_afUnk1A0[j] -= a_fDeltaTime`). Slot 11 is 9 off, all in the
  held-trigger search: the original keeps the count in `r9`, the counter
  in `r10` and its copy of the count in `r8`. A natural `for` loop over
  `m_apUnk1A8` is not rotated (an inline call in the loop test puts a
  block note there, and `duplicate_loop_exit_test` refuses it), so the
  do-while walk stays.
