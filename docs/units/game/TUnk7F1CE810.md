# Unit notes: `game/TUnk7F1CE810.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F06FAC0.cpp (0x7F06FAC0-0x7F07496C): TUnk80195960, the camera controller (NonMatching)

<!-- archive: L12251-L12282 -->
- `game/Unk7F1CAEC0.cpp` (new, NonMatching): the in-game (pause) menu's screens
  and the weapon upgrade screen's info element. 44 of 102 functions VERIFY,
  7 more match but are UNVERIFIED (unnamed callees or vtable data), 51 not
  done or differing.
  - `TUnk7F1CAEC0` (include/game/TUnk7F1CAEC0.h, vtable `lbl_80098F10`): the
    base of the in-game menu screens, the pause-menu twin of the front end's
    `TUnk7F00B270` (data first, so the vtable pointer is at 0x11C; two 0x40-char
    text buffers at 0x18 and 0x98). Constructor, destructor, Unk01 (colours),
    SwitchTo, SetDevice, ProcessInput, music/sound-group helpers,
    Unk7F1CB7D0, Rebuild and the small virtuals verify. `Unk7F1CB8A8` needs
    `const TFLOAT fScale = 1.0f` declared after the element delete.
  - Screens (include/game/TUnk7F1CBB30.h, TUnk7F1CEA3C.h): options screen
    `TUnk7F1CBB30` (with its save object `TUnk7F1CBA30`), `TUnk7F1CD46C`,
    `TUnk7F1CDE44`, and the start-up screens `TUnk7F1CEA3C`/`TUnk7F1CE4A4`.
    Their constructors want `m_pSelf = this` stored last in the body; callbacks
    taking the screen as the entry data are static functions taking a struct
    whose first word is the screen.
  - `TUnk7F1CF054` (the 0xEC-byte info element, AWeaponUpgradeState.h):
    constructor, destructor, Unk11 (6 instructions differ: `lis`/`li` order),
    Unk13, `Unk7F1CFEBC`, `Unk7F1CFF98`. `TUnk7F1D0668`'s Push, GetCount and At
    verify (the stack is now in include/game/TUnk7F1D0668.h).
    `TUnk7F1CEFE4::Unk11` takes (command, event); `TUnk7F1CF054::Unk14` is
    slot 14 (takes the index, returns int).
  - `ASoundManager` now declares eight placeholder virtuals (its vtable is
    real; slot 7 is the per-frame update the info element calls) and
    `GetMusicMode()` (0xAAF24 into the object).
  - Not started: the big functions `fn_7F1CBC00` (options screen build, 513
    instructions), `fn_7F1CC56C` (666), `fn_7F1CD594` (364), `fn_7F1CF350`,
    `fn_7F1CF844`, `fn_7F1CFB28`, `fn_7F1D0050`, `fn_7F1D035C`, and the
    second start-up screen family (`lbl_800994C0`: `fn_7F1CE810`,
    `fn_7F1CE898`, `fn_7F1CE928`, `fn_7F1CE6C4`, `fn_7F1CE5C4`).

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

## Unk7F1CAEC0 split into nine files

<!-- archive: L20363-L20367 -->
- `Unk7F1CAEC0.cpp` (the in-game menu screens) was nine source files:
  TUnk7F1CAEC0, TUnk7F1CBB30, TUnk7F1CD46C, TUnk7F1CDE44, TUnk7F1CE4A4,
  TUnk7F1CE810, TUnk7F1CEA3C, TUnk7F1CEFE4 and TUnk7F1CF054 (.cpp), each
  with its own "bad_alloc". TUnk7F1CAEC0, TUnk7F1CD46C, TUnk7F1CDE44,
  TUnk7F1CE4A4 and TUnk7F1CEA3C link.

<!-- archive: L20382-L20385 -->
- TUnk7F1CBB30, TUnk7F1CE810 and TUnk7F1CF054 still have functions that
  differ (`Unk01`, `fn_7F1CE928`, `fn_7F1CF6AC`, `fn_7F1D0050`,
  `fn_7F1D035C`).

