# Unit notes: `game/ANTWorldEntityAnimated.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/ANTWorldEntityAnimated.cpp (was Unk7F0848B4, NonMatching: 34 of 37 match)

<!-- archive: L13629-L13632 -->
- ANTWorldEntityAnimated (ANTWorldEntity + an animation object at 0xD0, up to
  two attachments at 0x100 and five particle systems at 0x114), the parent of
  the props and characters with animations. Console variables
  "entity_show_anims" / "entity_render_skel" (`.bss` 0x80126CB0/CBC).

<!-- archive: L13633-L13634 -->
- Not matching: fn_7F08568C (slot 21, 202 vs 206), fn_7F086264 (slot 81,
  173 vs 168) and fn_7F086538 (slot 78, 175 vs 172); they keep their labels.

<!-- archive: L13635-L13638 -->
- Slots 72 (fn_7F086BE0, sets the animation object) and 77 (fn_7F086BE8, sets
  the vector to 0,0,0,1) are inline in the header. Defined out of line, the
  1.0f moves in front of the vtable; the original has it last in `.rodata`.
  No other unit emits a copy.

<!-- archive: L13639-L13640 -->
- `lbl_80055074` was split: 0x80055074 (4 bytes) belongs to the unit before
  (ANTWorldEntity), 0x80055078 starts this unit's `.rodata`.

<!-- archive: L13641-L13646 -->
- Shared signature fixes: slot 5 (`Unk5`) and slot 8 return TBOOL in
  ANTWorldEntity / TUnk7F23A0D8 / ANTCharEntity / APropPortal /
  AActorFlyingDutchmanShip; slot 10 is `Unk7F23A160(ANTWorldEntity *)`;
  slot 13 takes two vectors; ADoomsdayTrooper's slot 77 takes `TVector4 &`.
  Symbols renamed to match: `Unk7F23A160__12TUnk7F23A0D8P14ANTWorldEntity`,
  `Unk7F086BE8__16ADoomsdayTrooperR8TVector4`.

<!-- archive: L13647-L13651 -->
- Fields removed from the header because the original doesn't have them
  there: `m_ucUnk118` (APropShakable now calls `ClearUnkB8Bit6()`),
  `m_fUnk148/14C` (APhaseSoldier stores 0x158/0x15C). AJellyFishHarvester's
  `Unk7F0840B4(0)` call was not in the original and was removed;
  Unk7F11C6BC called slot 81 by name but the original calls `Unk7F080388`.

<!-- archive: L13652-L13654 -->
- AAbilityPod's function at 0x7F1202A8 is slot 35 (`Unk7F084654`), not
  slot 23: renamed `Unk7F084654__11AAbilityPod` (vtcheck of game/Unk7F11C6BC
  is clean now).

<!-- archive: L13655-L13657 -->
- `ASSeq.h` gained `AnimationInstruction` (type, flags, name at 0x10, loops
  at 0x14), read by slot 76.

