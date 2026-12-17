# Unit notes: `game/AEnemy.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L5640-L5641 -->
- `AEnemy::Unk7F0C0840` (slot 158) is declared TINT: both AEnemySchedule's
  own code and this unit's slots 16/17 test its result.

<!-- archive: L5642-L5643 -->
- The object at 0x18 is `TUnk7F1C2810`: slot 16 reads the index at 0x8, but
  slot 17 reads the different index at 0x0. Both read the pair list at 0x4.

<!-- archive: L5644-L5646 -->
- The turn-task array is `s_aTurnTasksPopper`: AFleabotBossSchedule, linked by
  a newer main, also defines `s_aTurnTasks`, and the collision changed a
  relocation in this unit's original bytes until the name was made unique.

<!-- archive: L5647-L5652 -->
- Matching notes: the case bodies of
  slot 16 have to be written in the order 0x8E, 0x8F, 0x8D for ProDG to lay
  them out as in the original; a local AEnemy pointer in the 9-0xE cases
  makes the `subi` precede the vptr load; `if (!(time <= 0.67f))` gives the
  original `cror`/`bso`. A `TSTRIPPED` stand-in emits the second -1.0f
  between 0.67f and the vtable.

## Virtual slot signatures fixed (AEnemy slot 156, APlayerEntity slot 150)

<!-- archive: L12731-L12731 -->
- `AEnemy::Unk7F0BFB04(TINT a_iUnk)` (slot 156): the base, `AWalker`, `AVlad` and `AJackFenton` all use r4; the overrides pass `a_iUnk ^ 1` to `ANTWorldEntity::Unk7F08461C` and `a_iUnk` on to the base. `AVlad::Unk7F0BFB04` is now written (43 of 43), `AWalker` and `AJackFenton` verify. `TUnk80195AE0::Unk7F0C47C0/Unk7F0C4380` pass `m_iUnk1B4` / the new value (they still differ for other reasons: iterator loop shape).

## game/AEnemy.cpp (was Unk7F0BC9B8, NonMatching: 74 of 78 match)

<!-- archive: L13660-L13664 -->
- AEnemy (0x400 bytes, ANTCharEntity at 0x10): the base of every enemy.
  `include/game/AEnemy.h` was rewritten from the code (fields 0x2F8-0x3FC,
  slots 146-178). Its `.rodata` (0x8005C638-0x8005CE40) and `.bss`
  (0x80127C4C-0x80127CC4, six `TPString8Static`s renamed
  `s_strEnemy*`) match byte for byte.

<!-- archive: L13665-L13671 -->
- Later fixes (with AEnemyBehaviour): `TUnk80195D14::m_apPlayers` became a
  `T2Array`, which fixed `GetPlayer`'s register order. `Unk7F0BE5E0__6AEnemy`
  (was fn_7F0BE5E0) then verified once `config.yml` got an `add_relocations`
  `ha` entry for 0x7F0BE670 (both branches load the same `@ha`; the `@l` is
  after the join). fn_7F0BE034 is down to 2 instructions: the players
  singleton load is scheduled before `cmpwi r30,3` instead of after it, with
  every form tried (the scale read into a `TINT iScale` first fixed the rest).

<!-- archive: L13672-L13680 -->
- Not matching (they keep their labels): fn_7F0BD818 (slot 33, 349 vs 348:
  the `ref->m_vUnk50 = Unk7F080504()` temporary keeps its address in a
  register, see the TVector4-temporary note in prodg_notes), fn_7F0BE034 and
  fn_7F0BE5E0 (`GetPlayer`'s base and index registers are swapped:
  `addi r11,r11,4; slwi r9` in the original), fn_7F0BE2BC (slot 46, 13
  differing: the motor state and the stored `m_iUnk24` are one variable,
  which gives the original's `li r0,0x40` after the compare. Left: the
  original keeps the zero for `m_pUnk20->m_iUnk38` in r29 but loads a fresh
  0 for `m_iUnk180`, and loads the next vtable into r9 (r11 here), so CSE's
  path seems to end right after the `m_iUnk38` store; every form tried
  shares r29 for both), fn_7F0C00D4
  (slot 173: one `lis` of `TVector4::VEC_ZERO` is hoisted out of the loop in
  the original only).

<!-- archive: L13681-L13683 -->
- Twelve stripped functions left a -2.0f, -5.0f and 1.0f each
  (0x8005C758-0x8005C7E7) and one a -1.0f (0x8005C7F8); the `.cpp` has
  `TSTRIPPED` stand-ins for them.

<!-- archive: L13684-L13687 -->
- The `AEntityHash` callback of slot 173 is a file-local class
  (`TUnk7F0C09E0`, vtable 0x8005C800) with a two-argument inline
  constructor: constructed in one statement, its stack slot comes before
  `FindComponent`'s iterator, as in the original.

<!-- archive: L13688-L13698 -->
- Signature fixes in other units: slots 100/101 take `const TVector4 &`,
  slot 150 takes `(TINT, void *, TINT, TVector4 *)`, slot 153
  `ANTCharEntity *`, slot 154 a `TINT`, slot 159 `const TVector4 &`, slot
  160 `TUnk7F129738 *`, slots 162/164 a `TBOOL`, slot 175 a `TFLOAT`
  (renamed overrides in AWalker, AFleabotBoss, AJellyFishHarvester,
  AJackFenton, APopper, AEnemyBoss, ASyndicateGrunt(W), ADoomsdayTrooper).
  `TUnk8019599C::m_piUnk04` is a table of ints (AEnemy converts its first
  word to float). AEnemySchedule now calls `GetEnemy()->Unk7F0BE44C()` (the
  original passes the enemy in r3); ADoomsdayTrooper's slot 20 calls
  `AEnemy::Unk7F083414`.

