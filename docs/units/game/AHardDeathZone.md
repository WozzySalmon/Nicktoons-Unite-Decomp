# Unit notes: `game/AHardDeathZone.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L5520-L5527 -->
- `game/AHardDeathZone.cpp` (was `game/Unk7F15FB5C.cpp`, renamed by
  `link_unit.py`) has its real source but stays NonMatching: the slot-32 body
  `Unk7F0836B8__14AHardDeathZoneR7TObjectP8TVector4PvT3` (145 vs 148, 137 differ)
  and `Unk7F160038__14AHardDeathZone` (160 vs 160, 136 differ) do not match.
  The destructor's single unchecked target remains; everything else verifies.
  AHardDeathZone is a runtime ADeathZone (TClass version 0x10000, size 0x1E0,
  alignment 16) with a list of caught players at 0x1C0, a state at 0x1C8 and a
  timer at 0x1D0.

<!-- archive: L8071-L8071 -->
  - `src/game/AHardDeathZone.cpp` needed edits: after making the list helpers non-static members and renaming the free-list object, its old calls no longer compiled (`TDeathZoneList::IsEmpty(&m_oList)`, `TDeathZoneList::Begin(&m_oList)`, `extern lbl_80197404`). The edits replace those with `m_oList.IsEmpty()`, `m_oList.Begin()` and the single `s_aADeathZoneFreeList80197404` definition declared in ADeathZone.h; its VERIFIED functions still verify (10/14 in that unit, same two differing as before).

