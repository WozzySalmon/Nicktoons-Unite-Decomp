# Unit notes: `game/TUnk7F1CBB30.cpp`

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

<!-- archive: L17005-L17012 -->
- `game/Unk7F1CAEC0.cpp`, TUnk7F1CBB30's vibration option: `Unk7F1CD1EC`
  (switch it on or off, for this screen's controller when 0x144 is set,
  else for all), `Unk7F1CD294` (one controller: the input map's command
  flag, the save data when it is the main device, and a test rumble) and
  `Unk7F1CD3A8` (shows the state) verify. `(x & 1) == 0 || ...` matches
  where `!(x & 1) || ...` adds an `xori`; Unk7F1CD294 keeps
  `TClass *pClass = &TInputDeviceController::ms_oClass;` before the
  `GetClass()` call and the input map commands as separate statements.

<!-- archive: L17013-L17018 -->
- `game/Unk7F1CAEC0.cpp`, TUnk7F1CDE44: `Unk02` (was written empty; it
  calls `TUnk80195698::Unk7F026EB8(0, 1)`), `ProcessCommand` and `Unk08`
  (opens TUnk7F1CBB30 or TUnk7F1C86F0, or closes the menu) match.
  ProcessCommand reads the event's source into a local before
  `m_pDevice == pSource` (the original loads the source first but compares
  m_pDevice first).

<!-- archive: L17102-L17119 -->
- `game/Unk7F1CAEC0.cpp` follow-up: the hoisted constant addresses in
  `TUnk7F1CD46C::Unk01` (1.0f in r22) and the upgrade element's two `Unk12`
  (0.0f in r16) come from source that names the constant before any real
  use of it: the colours are built by an inline
  `UnkColour(r, g, b, 1.0f)` (the `1.0f * 255.0f` alpha folds to `| 0xFF`
  but its 1.0f is already in the constant pool, and its address is kept for
  the later 1.0f uses), and the text rows start with `TFLOAT fWidth = 0.0f;`
  (a dead store). TUnk7F1CD46C::Unk01 is now 4 off (f12/f13 in two transform
  moves), the two `Unk12` 5 off. `TUnk7F1CBB30::Unk01` (the options screen:
  vibration and music-mode toggles, the two volume sliders, leave) is
  written, 15 off: the second slider record's colour defaults are stored
  through the r1+8 base in the original (through r1 in ours). The slider
  record is `TUnk7F213EE8Record` (TUnk7F20EFA4.h): built by a full
  mem-initialiser list with `TColor` colours (that gives the original's
  r1-relative stores for the first record); the duplicate slider class
  `TUnk7F20F76C` is gone (TUnk7F213EE8 is the real one, with `Init`
  fn_7F214204), and `Unk7F20F76C` takes the record (symbol renamed).
  TUnk8019565C34 (0x0..0x50) and TUnk8019565C2C's 0x0..0x10 are typed.

<!-- archive: L17120-L17126 -->
- `TUnk7F1CBB30::Unk08` (the options screen's tick: pauses the music while
  its slider is selected, applies or restores the volumes and leaves, and
  every 0.1 s sets the sound groups to the sliders) verifies. Its timer test
  is `if (!(m_fUnk134 >= 0.1f))` (`cror un, eq, gt`; `< 0.1f` gives `bge`).
  AApplication.h has its own TUnk7F0115C4 stand-in, so the unit pushes the
  save state with its `Unk7F011918` (PushState); including
  game/TUnk7F0115C4.h as well makes ProDG write an empty object.

## Unk7F1CAEC0 split into nine files

<!-- archive: L20363-L20367 -->
- `Unk7F1CAEC0.cpp` (the in-game menu screens) was nine source files:
  TUnk7F1CAEC0, TUnk7F1CBB30, TUnk7F1CD46C, TUnk7F1CDE44, TUnk7F1CE4A4,
  TUnk7F1CE810, TUnk7F1CEA3C, TUnk7F1CEFE4 and TUnk7F1CF054 (.cpp), each
  with its own "bad_alloc". TUnk7F1CAEC0, TUnk7F1CD46C, TUnk7F1CDE44,
  TUnk7F1CE4A4 and TUnk7F1CEA3C link.

<!-- archive: L20382-L20385 -->
- TUnk7F1CBB30 and TUnk7F1CF054 still have functions that differ
  (`Unk01`, `fn_7F1CF6AC`, `fn_7F1D0050`, `fn_7F1D035C`). TUnk7F1CE810
  links: `fn_7F1CE928` reads the material into a local first and builds
  the four UV pairs with `TVector2(const TFLOAT[2])`.

