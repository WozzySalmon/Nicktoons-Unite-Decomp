# Unit notes: `game/ADeathZone.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L5528-L5535 -->
- ADeathZone derives from ANTWorldEntity: its main vtable lbl_80087060 has only
  seven differences from lbl_80054DD8 (slots 1, 11, 12, 14, 32, 34, 35),
  against 16 from ANTWorldEntityAnimated and 30+ from ANTCharEntity/AEnemy.
  `include/game/ADeathZone.h` declares only those slots, using main's current
  argument lists (slot 14 `const TVector4 &`, slot 32 `TObject &, TVector4 *, void *, void *`).
  The entity reached through slot 32's TObject reference is a
  `static_cast<APlayerEntity *>(&static_cast<ANTWorldEntity &>(a_rObject))`;
  no byte arithmetic is used.

<!-- archive: L8064-L8070 -->
- `game/ADeathZone.cpp` (was `game/Unk7F15E5FC.cpp`) has its real source but stays NonMatching: 7 of its 32 functions still differ (`Unk7F084654`, `Unk7F0836B8`, `Unk7F15EED4`, `Unk7F15EFE4`, `Unk7F15F1B4` by one `rlwinm`/`andi`, `Unk7F082B5C`, `Unk7F15F584`). The constructor, destructor, the property/update slot 34, both transform slots, the free-list helpers, the static initialiser and the globals match.
  - ADeathZone (0x1D0 bytes) derives from ANTWorldEntity. Its 15 `TString8` respawn-point names at 0xD0 are filled from the `RespawnPoints` property (slot 34) and resolved to entities in slot 35; slot 32 adds a named character to the zone's circular list at 0x1C0, slot 11 runs the entry timers and moves characters to respawn points, and slot 12/14 copy the entity's position into the collision filter at 0x20. The entry nodes are 0x18-byte allocations from a global free list at lbl_80197404; eight are created by fn_7F15E834.
  - The class's main vtable is at 0x80087060 and its secondary TObject vtable at 0x800872A8; both are emitted by this unit. Its `.rodata` block is 0x80086FA8-0x800872E8: the strings of `<new>`, TTextureFactory.h's two HAL strings, the two property names and the float constants, then the vtables. The globals are named `s_aADeathZoneUnk8012B260` (0x8012B260, (-1,-1,-1,0)) and `s_aADeathZoneFreeList80197404` (0x80197404, self-linked in the static initialiser); the class prefix avoids SN's silent global-name binding.
  - Header changes proved by this unit's asm: `ANTCharEntity` gained `Unk7F080240` and the two death-zone flags at 0x22C/0x2CC; `AEnemy` gained `m_iUnk3C4`; `APlayerEntity` already had 0x528 as `m_uiFlags528` in main; `TUnk80195960` gained the respawn reference position at 0x1A0; `AWeaponGhostFist.h` gained the two-float overload of `fn_7F312390`; main's `APlayerInputComponent.h` provides the 0.2f write at `m_fUnk98`. ADeathZone's own header keeps main's names, with typed arrays and the list nodes at their asm offsets.
  - The list primitives are the existing `T2GenericDList::Node::Remove`/`InsertBefore` and `T2GenericDList::Size` (fn_7F299E38/00/98); do not declare them again under address names. `TDeathZoneList` is a plain two-word head, not a container base. The component search uses `T2SList<ANTEntityComponent>::Iterator`, whose `static_cast` accounts for the component node's offset; no byte arithmetic is needed. String lengths are read with `TString8::Length()`, not by offset. The nine list helpers are non-static members of `TDeathZoneList` (`IsEmpty`, `PopFront`, `PushBack`, `Begin`, `End`, `Unk7F15F974`, `Unk7F15F9A8`, `Unk7F15FA10`, `Unk7F15FA18`): the list is `this`. `Begin`/`End` return `TDeathZoneNodeRef` by value (hidden return slot in r3) and callers write `TDeathZoneNodeRef oEnd = m_oList.End();`. `ADeathZoneEntry` derives from `T2DList<ADeathZoneEntry>::Node`, so its links are typed and its `Remove`/`InsertBefore` need no casts; `TDeathZoneList` derives from the same template. Entries are created with `new ADeathZoneEntry`: the inline `T2DList` node constructor stores both links, and ProDG emits exactly TMalloc(0x18, 0, 0, -1) and the two stores of the original. `Unk7F15E834`/`Unk7F15E88C` are static ADeathZone members: r3 is unused at their entry in the original. `Unk7F15EED4` is `TVector4 Unk7F15EED4() const` (r3 is the hidden return slot, r4 the zone); the prop branch of slot 33 uses the common base `ANTWorldEntity &`. There is one node class, `ADeathZoneEntry`; AHardDeathZone uses it for its iterator and reads the player's pooled name through `ANTWorldEntity::m_strUnkB4`. The comparison result is not reused as the new entry/player state; both stores are literal 0. AHardDeathZone.cpp uses the same member calls and the one definition of `s_aADeathZoneFreeList80197404` declared in ADeathZone.h; its own `extern lbl_80197404` is gone. `Unk7F15F814` is genuinely a bare `blr` in the asm, so its body is empty with a comment.
  - Main's `APlayerInputComponent.h` is a real 0xA0-byte component with `m_fUnk98` and a `TDECLARE_CLASS()` `ms_oClass`. Slot 32 keeps main's four-argument `Unk7F0836B8(TObject &, TVector4 *, void *, void *)`, slot 35 resolves names with `ANTEntityManager::ms_pSingleton->Unk7F081A3C` (fn_7F081A3C forwards to fn_7F0835F0), and the component search uses `T2SList<ANTEntityComponent>::Iterator`. No new helper declarations were added for model pointers, behaviour slots, schedule slot 17, `TMatrix44::IDENTITY` or operator new: this unit uses none of them.

## ASyndicateGruntBehaviour and APropShieldGenerator (2026-12-06)

<!-- archive: L16457-L16457 -->
- `game/ADeathZone.cpp` (25 of 32 verify, was 21): `Unk7F15EED4` matches; its default result is `(0, 0, 0, 1)` (the old source returned `(0, 1, 0, 0)`), the reference position is copied inside the loop and the test is `!(fDistSq >= fBestSq)`. `Unk7F15EFE4` matches once the list iterator `TDeathZoneNodeRef` has a non-trivial destructor (its stack slots are then 8-aligned like the original's: iterator 0x8, model reference 0x10, `End()` result 0x18) and `operator!=`; `Begin`/`End` then build it with a constructor so they stay 4 instructions. The loops are `while (oIt != m_oList.End()) { pEntry = oIt.m_pNode; oIt.m_pNode = pEntry->NextEntry(); ... }`, with the player's model reference as a temporary. `Unk7F084654` is still 44 off: the original keeps three induction pointers (name, name length, result) and has a dead `cmpwi` on the found entity before storing it.

<!-- archive: L16458-L16458 -->
- `ADeathZone::Unk7F082B5C` (slot 11, still NonMatching, 191 off) now follows the original's logic: an entry in state 2 returns from the whole function (skipping `Unk7F15F814`); an enemy entry gets its flags and hit, is moved to the free list, and still falls through to the state tests; each branch of the player test calls `Unk7F080240` once (the old source called it twice for non-players); the controller test is slot 81 (`Unk7F080388`, the old source called slot 41); the input component is found with `FindComponent<APlayerInputComponent>()`. What blocks the match: the original writes the enemy flags at `0x3C4` from the `ANTCharEntity` pointer and calls slot 33 through the same register, with no null test on the `AEnemy` conversion. A static or reference cast to `AEnemy` always adds the null test in ProDG; only a conversion of a reference inside an inline helper (`static_cast<AEnemy *>(&a_rChar)`) drops it (216 vs 216, 81 off), and that helper is not in the source.

## Routine .rodata fixes (batch)

<!-- archive: L21145-L21150 -->
- ADeathZone, AGhostRat, AProjectileAirBlastGrenade,
  AProjectileCrockerSeekerMissile, TLightingNode, TUnk7F017890,
  TUnk7F20CD9C, Unk7F1DB0E0, Unk7F1F4810, toshi/TSceneObject: `.rodata`
  bytes now match after the routine fixes (`TRenderName.h`/`TTextureFactory.h`
  after `<new>`, original function order, trailing -1.0f stand-in where
  needed). TSceneObject's order still differs around fn_7F2B1C00..1D08.

