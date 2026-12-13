# Unit notes: `game/TUnk7F1CF054.cpp`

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

## Functions named from their vtable slots (2026-12-05)

<!-- archive: L15297-L15297 -->
- `tools/vtcheck.py` now also compares a compiled vtable whose original still has a `lbl_` name: it finds a function of the unit that loads the table, and reads the label the original loads at the same offset. Run over every unit, it lists slots where our source has a named function and the original slot holds an unnamed `fn_`. The ones fncmp matched (0 differ) were renamed: `_._12TUnk7F067434` (Unk7F064A8C); in Unk7F1CAEC0 TUnk7F1CD46C's ProcessCommand, Unk09, Unk10, TUnk7F1CDE44's Unk05, Unk09, Unk10, TUnk7F1CEA3C's ProcessCommand, Unk01, Unk02, Unk08, Unk09, Unk10, and the destructors of TUnk7F1CBA30 and TUnk7F1CF054; `_._12TUnk80195DA0` (Unk7F1FD52C, now 6/6); `_._11TUnkFxNodeE` and `V2__11TUnkFxNodeE` (Unk7F21C73C).

## game/AFXShader.cpp and game/ASkinShader.cpp linked (2026-12-06)

<!-- archive: L17045-L17056 -->
- `game/Unk7F1CAEC0.cpp`, the upgrade info element's two variants
  (`TUnk7F1D06E4`, `TUnk7F1D0704`; vtables `_vt.12TUnk7F1D06E4` 0x80099850 and
  `_vt.12TUnk7F1D0704` 0x800997C8): `Unk12` (the upgrade text rows) is
  written for both and is 50 instructions off (the original hoists the
  0.0f constant's address into r16; rewrites of the loop didn't move it).
  Writing them emits the vtables here, and with them the implicit
  destructors `_._12TUnk7F1D06E4`/`_._12TUnk7F1D0704`, which match. The
  constructors were inline in the class: ProDG then also wrote them out in
  this unit, which the original doesn't have, so they are now `TSTRIPPED`
  and defined `inline` after the class (game/AWeaponUpgradeState.cpp's
  results are unchanged). TUnk7F1CF054's 0x50 is a `TUnk7F21A4EC *` (the frame) and 0x54
  a `TUnk7F2AE940 **` (the texts).

<!-- archive: L17065-L17070 -->
- `TUnk7F1CF054::Unk12` (0x7F1CFD10: places the frame and the picture at
  0x68 from their sizes, adds the key prompt at 0x8C) matches. The new
  prompt goes through a local (`pPrompt`, stored to m_pUnk8C, then
  `pPrompt->Unk7F203D2C()`), since m_pUnk8C is a plain GUI element pointer
  that the stack takes by address. TUnk7F1CF054's 0x78..0x84 are now the two
  elements' sizes.

<!-- archive: L17071-L17076 -->
- TUnk7F1CF054's builders `Unk7F1CF844` (the title box with two texts; the
  widest text through `TMath::Max`, which takes the widths by address) and
  `Unk7F1CFB28` (the frame and the "HighlightBar" picture) match. The frame's
  x/z position is a `TFLOAT fX = 0.0f` local (the original keeps it in f31).
  TUnk7F1CF054's 0x68..0x74 are now typed (title box, its texts, the bar);
  the texts go on the stack with a cast to `TUnkGUIElement *const *`.

<!-- archive: L17077-L17085 -->
- `TUnk7F1CF054::Tick` (0x7F1CF350, the open/fade/close states 0-5)
  matches. The switch needs the empty `case 2:` and `case 5:` (5 is the
  closed state case 4 sets): case 5 leaves no compare in the code but makes
  4 the pivot of the upper half (`cmpwi 4; beq; blt case3`). The size while
  opening/closing is a file-local `static inline` helper
  (`TUnk7F1CF054_Resize`; as an inline member it got an out-of-line copy,
  whose 0.9f the original's .rodata does not have) with the growth in locals (`fGrowX = (sin(a) - 0.9f) * w * 0.9f`, then
  `SetDimensions(w + fGrowX, h + fGrowY)`); the comparisons are written
  `!(x <= K)` / `!(x >= K)`.

<!-- archive: L17086-L17094 -->
- `lbl_80195698` is `_12TUnk80195698.ms_pSingleton` (TUnk80195698's
  constructor in game/AInputMap.cpp stores `this` there, its destructor
  clears it); the label was 8 bytes, nothing reads its second word, so it is
  4 now. AInputMap goes from 60 to 62 verified, and TUnk7F1CDE44's three
  calls verify. `lbl_800998D8` is `_vt.12TUnk7F1CF054` (its constructor and
  destructor store it), so those verify too (game/Unk7F1CAEC0.cpp 94/102).
  TUnk7F1CF054::Unk11 stays 6 instructions off (the update constant's `lis`
  comes before the loop counter's `li` in the original); its `m_iUnk60 = 0`
  no longer reuses the loop counter.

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

## game/ASoundManager: .rodata identical

<!-- archive: L21499-L21504 -->
- `game/TUnk7F1CF054.cpp` .rodata identical: `game/TUnk7F20EFA4.h` is
  included only before the two option menus (its L"" and a stripped 1.0f sit
  there in the original; TUnk7F1CBB30.h forward-declares the two menu
  classes it points to), and the menus' row height starts from a
  `const TFLOAT fBorder = 4.0f` declared after the width (pool 0, 4, 2).

