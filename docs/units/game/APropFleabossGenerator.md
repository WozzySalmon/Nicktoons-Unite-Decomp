# Unit notes: `game/APropFleabossGenerator.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6104-L6109 -->
- `game/APropFleabossGenerator.cpp` (was `game/Unk7F12B05C.cpp`) has its real
  source but stays NonMatching: six functions still differ. The 0x190-byte AWorldPropStatic generator builds
  four named dummy models, two charge effects and a glow/sphere effect and
  starts/stops a particle effect from slot 19. The overrides are slots 11,
  19, 22, 34 and 35 of lbl_800757D8; its destructor is also the TObject and
  TUnk7F13ED24 destructor.

<!-- archive: L6110-L6115 -->
- Main's shared headers now supply TUnk7F1F6E64's base class and its
  `m_fUnk0`/`m_fUnk4`, `AModelInstance::Unk7F05BBDC(const TMatrix44 &)` (r3 =
  model, r4 = matrix) and `AWorldPropStatic(const TPString8 &)`. Counting
  models are `TRef<AModelInstance>` members. `TMatrix44::IDENTITY` replaces
  the old extern lbl_8012EE10. The unit's `.rodata` now matches the original
  byte for byte up to the first vtable (0x800757C4).

<!-- archive: L6116-L6120 -->
- Corrected constants from the original's float table: slot 34 passes
  `TVector4(1.7f, 2.8f, 1.7f)` to slot 66; slot 11 uses a 0.05f timer, the
  random value in [0.75, 1.0) from `TRandom::GetFloat()` and resets the timer
  to 0.0f. The three counters at 0x13C/0x150/0x164 come from
  fn_7F1F6E64(-0.5, 0), (-1, 0) and (0, 1.5).

<!-- archive: L6121-L6124 -->
- Main's TUnk7F1F69B8 virtual destructor reproduces the original destructor's
  second set of implicit counted-pointer releases and its vtable restores;
  only register allocation and the singleton load differ there now (327 vs
  327 insns, 27 differ).

<!-- archive: L6125-L6127 -->
- Slot 35 passes the translation of the dead matrix at sp8 (address sp+0x38)
  to fn_7F05BEC0, so the vector is uninitialised. The three returned matrices
  from fn_7F083F24 reuse one temporary stack slot.

<!-- archive: L6128-L6129 -->
- Remaining differences are register allocation / constant hoisting in the
  constructor and slots 11/19/34/35.

