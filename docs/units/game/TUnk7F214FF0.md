# Unit notes: `game/TUnk7F214FF0.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/AFXShader.cpp and game/ASkinShader.cpp linked (2026-12-06)

<!-- archive: L16989-L17001 -->
- `game/Unk7F1CAEC0.cpp`, the start-up screens' messages: `TUnk7F1CE4A4::Unk7F1CE6C4`
  (message and hint text box), `TUnk7F1CE810`'s constructor and destructor
  (vtable `_vt.12TUnk7F1CE810`, 0x800994C0) and `TUnk7F1CEA3C::Unk7F1CEDF4`
  (pushes "FrontEndInputMap", sets the prompt and its colour) verify. The
  stand-in `TUnk7F214FF0` in TUnk7F1CEA3C.h is gone; the header includes the
  real one (TUnk7F2132F0.h). Unk7F1CEDF4 needs `SetFlag(1, TTRUE)` (not
  `m_uiFlags |= 1`) so the 1 stays in a saved register for `m_iUnk128 = TTRUE`,
  and the colour as one `TUINT32` local set in an if/else (both arms the whole
  packed expression; cross-jumping merges their tails).
  `TUnk7F1CE810::Unk7F1CE928` (the character's picture) is 15 instructions off:
  the original loads the material first and copies each corner float right
  after loading it; four `TVector2(x, y)` locals give the same instructions in
  another order (float arrays add address registers). Left with its label.

