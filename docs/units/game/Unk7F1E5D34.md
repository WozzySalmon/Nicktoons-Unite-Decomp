# Unit notes: `game/Unk7F1E5D34.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Unk7F1E5D34 (the dizzy stars over a character's head, TUnk7F1E5D34)

<!-- archive: L12864-L12864 -->
- `TUnk7F1E5D34` (0xE0 bytes) draws five "head_stars" particles in two tilted rings (three and two) over the owner's head bone ("c_head", turned by pi/2) or its "ch_main_locator" bone, plus a "head_stars_orbit" particle per ring that follows the ring matrix at 0x20/0x60. All instances share the two emitters (`lbl_80195D70`/`lbl_80195D74`, counted by `lbl_80195D78`). The rings swing between -0.25 and 0.25 and spin at 2.5/3.125 and twist at 5/6.25 radians per second; the second ring is tilted a further pi/4 (`s_fRingTilt`, set by the unit's static initialiser).

<!-- archive: L12865-L12865 -->
- Callers (ABob, ADanny, ADoomsdayTrooper, AFleabotBoss, AGhost, AJackFenton, APopper, ASandy, ASyndicateGrunt, ATimmy) now `delete` the object: the old `fn_7F1E5FC0(3)` calls were the deleting destructor (`_._12TUnk7F1E5D34`).

<!-- archive: L12866-L12866 -->
- The star table is a class static member (`ms_afStarDirections`): it sits before "ch_main_locator" in `.rodata`, where GCC 2.95 emits a global; a file-static constant would come after the functions' constants. That makes the unit's static initialiser `_GLOBAL_.I._12TUnk7F1E5D34.ms_afStarDirections`.

<!-- archive: L12867-L12867 -->
- The orbit particles' `0x5C` value is 0x3F75C290, one bit above 0.96f: written `0.96000004f`.

<!-- archive: L12868-L12869 -->
- NonMatching: `fn_7F1E621C` (the update; `m_apStars` is a `T2Array`, one instruction better) is 458 vs 459 instructions, mostly register naming. The original computes `&m_aRings[i]` before the `Multiply` call; assigning the call's result straight to `m_aRings[i]` (or through `oRing`) was worse. The compiled `.rodata` is 0x114 bytes against the original's 0x118 (0x8009BE30-0x8009BF48): the last word (0 at 0x8009BF44) is missing, perhaps a stripped function's `0.0f`. Data ranges are not assigned yet.

## Unk7F037D6C.cpp: the animated picture and the menu element base

<!-- archive: L14981-L14987 -->
- `game/Unk7F1EE95C.cpp` and `game/AShieldTimmy.cpp` now link as `Matching`
  (the glow unit owns .rodata 0x8009D540-0x8009D650 and .sbss
  0x801974F0-0x801974F8). Giving the glow unit its .sbss left the word at
  0x801974EC (`s_fRingTilt`, used by `game/Unk7F1E5D34.cpp`) with no
  object: dtk does not make a gap object for it, ngcld fails silently and
  GNU ld names the undefined `s_fRingTilt`. Fix: `game/Unk7F1E5D34.cpp`
  owns `.sbss 0x801974EC-0x801974F0`.

