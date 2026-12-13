# Unit notes: `game/AWeaponCleftBoyWonder.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/AWeaponCleftBoyWonder.cpp (was Unk7F18D698, NonMatching: 16 of 18 match)

<!-- archive: L13376-L13379 -->
- Timmy's Cleft weapon (0x48): the "timmychin" model, a TUnk7F1E6BEC shot
  helper and four "fx_ttchintrail" trails (TRef array at 0x24, times at
  0x34), on ATimmyWeapon. ATimmy's m_pWeapon558; replaces the
  `TUnk7F18D708.h` placeholder.

<!-- archive: L13380-L13386 -->
- Matching shapes: the destructor's loop needs `if (m_aTrails[i]) {
  AModelInstance *p = m_aTrails[i]; ... }` (the original loads into r4 and
  copies); the trail offsets are a per-case `TVector4 vOffset =
  ...Unk7F084050(); vOffset.Multiply(k); vPos.Add(vOffset);` (cross-jumped
  between cases 2 and 3); the first test is `!(t <= 0.0f)` (`cror un,eq,lt;
  bso`); Unk7F18E018's switch has separate `case 0`, `case 2` and `case 3`
  bodies (separate compares for 2 and 3; merged code).

<!-- archive: L13387-L13390 -->
- Not matched: slot 6 (`fn_7F18DD4C`, the final call's `fmr f1` and `mr r5`
  are swapped; tried declaration orders, a copy and a used result) and
  fn_7F18E808 (the ground search: the original's frame is 0x10 bigger and
  its two distance floats sit after all the vector temporaries).

<!-- archive: L13391-L13394 -->
- TUnk8019599C fields: Object4C 0x20-0x34 (the three attacks' reach and aim
  angle), Inner 0xE8/0xF4/0xF8/0xFC (shot speed, height, ground search,
  height above ground), Entry 0x14/0x18 as floats (the shot range).

## Near-miss pass findings (2026-12-05, second round)

<!-- archive: L14117-L14119 -->
- game/AWeaponCleftBoyWonder.cpp: the C++ class derives from ATimmyWeapon,
  but its `TDEFINE_CLASS` names `AWeapon` as the TClass parent (the static
  initialiser passes `_7AWeapon.ms_oClass`).

