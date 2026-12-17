# Unit notes: `game/Unk7F21A4EC.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F037D6C.cpp (0x7F037D6C-0x7F042AD0): ASoundManager and the GUI elements before it

<!-- archive: L12504-L12513 -->
- `game/Unk7F202744.cpp` (0x7F202744-0x7F21863C, ~346 functions; HUD and menu GUI elements; NonMatching, in progress): 109 of 346 functions VERIFIED (`tools/fncmp.py --all`), no vtable mismatch except slots the base `TUnkGUIElement` leaves unnamed (`Unk2__14TUnkGUIElement` against `fn_7F2AC498`). Classes done: `TUnk7F202744` (a scrolling credits line, a `TUnk7F2AE940` text; slot 1 and `SetText` use the global font `lbl_801956C0` for the height), `TUnk7F2029D8` (plasma background: ctor, dtor, Tick, `Clear`, alpha helpers verify; `Init` (`fn_7F202B1C`, the original keeps constant indexes in registers) and `UpdatePicture` (`fn_7F202D54`, store scheduling) do not), `TUnk7F203068` (AI editor button; now derives from `TUnk7F21A4EC`; `SetText` differs in the order of two stores and `Tick` `fn_7F2032E4` is not written), the whole colour/alpha animation base `TUnk7F20DA24` (all members at 0x4C-0xB0; ctor, Tick, `Unk7F20DC08/DC74/DCDC` (DCDC differs in the store order of the last branch), `Unk17` (alpha step), `Unk7F20E028` verify; `Unk7F20E10C/E14C` and the colour step `fn_7F20A09C` are not written), `TUnk7F20E260` (a picture in a `TUnk7F2AE5C0` at 0xB4) and `TUnk7F20E4B0` (a text in a `TUnk7F2AE940` at 0xB8) with every slot, and the icon classes built on the base: `TUnk7F203F38` (two pictures, slot 18), `TUnk7F204B5C`, `TUnk7F204C60`, `TUnk7F20B0CC`, `TUnk7F20A894`, `TUnk7F20B2E8`, `TUnk7F20C4B8`, `TUnk7F20CD9C`, `TUnk7F20E668` (destructors, setters and the small forwarding functions), and `TUnk7F204E20`, the character HUD whose methods forward to `TUnk7F20B2E8`, two `TUnk7F203F38` and `TUnk7F20CD9C`.
  - Not written: the big constructors (`fn_7F203F38`, `fn_7F20A894`, `fn_7F20B2E8`, `fn_7F20C4B8`, `fn_7F20CD9C`, `fn_7F20E668`, `fn_7F204E20`), the menu code from `fn_7F20EFA4` on (`TUnk7F20EFA4`, its entries, `TUnk7F2103A4` text records), the weapon/character icon tables (`fn_7F205DE8`, `fn_7F208C7C`: sorted-map inserts built from inlined templates) and the sorted-map lookups `fn_7F20992C/9A9C/9C0C`, the colour step `fn_7F20A09C`, `TUnk7F2034D0` and its vector helpers (`fn_7F203A4C-203B2C`, `fn_7F20366C`), `fn_7F203B2C/BBC/C54/CF4/D2C` (the key-prompt text).
  - Names added: `_._12TUnk7F2AE940` (`fn_7F2AE9A0`), `_._12TUnk7F2AE5C0` (`fn_7F2AE610`, its `__asm__` labels in `TUnkGUIElement.h` and `ANickToonsWorldState.cpp` follow), `_._12TUnk7F21A4EC` (`fn_7F21A708`), the destructors of the classes above and their vtables (`_vt.12TUnk7F...`).
  - Idioms: `!(a >= b)` gives the `cror un,eq,gt;bso` form, `!(a < b)` a plain `blt` (see `Unk7F20DE94`); constructor stores in offset order; a member picture/text is destroyed by its own destructor (no hand call).
  - Shared headers changed: `TUnk7F2AE940.h` and `TUnk7F2AE338.h` (split out of `ALoadingScreenState.h` and `AWeaponUpgradeState.h`, which include them), `TUnk7F2AE940` gets a destructor and slots 3, 5 and 6, `TUnk7F2AE5C0` a virtual destructor, `TUnkGUIElement.h` colour helpers (`GetColour`, `SetAlpha`, `GetAlpha`, `SetRGB`) and `Unk7F2AC9C4`, `TUnk7F20DA24` in `TUnk7F219FDC.h` now has all its members and slots 11-17 with types, `TUnk7F20E260.h` derives from it, `AAINetworkCreationState.h`'s button derives from `TUnk7F21A4EC`, `TUnk8019565C00` gets named floats at 0xAC, 0xB8, 0xBC, 0x114, 0x118-0x120 and 0x168. `ACamera.h` still has older partial declarations of `TUnk7F204B5C`, `TUnk7F204E20`, `TUnk7F20A894` and `TUnk7F20E4B0` (never included together with the new headers).
  - Follow-up: `TUnk7F203B2C` (menu line with a key or text, `fn_7F203B2C/BBC/C54`): both constructors and the destructor verify (member stores in the order command, text, fixed for the first; fixed text, text, fixed for the second); `Tick` (`fn_7F203CF4`, load order of two fields) and `Unk7F203D2C` (`fn_7F203D2C`, the first-key text; string-op order and register use differ) do not. `TUnk7F20CD9C`'s constructor is written but differs (the original keeps 255.0 and the 0x4330 conversion constant in float registers across the body, so it needs three saved float registers). `TUnk7F20E668`'s Render and sound start/stop verify. Menu entry classes (vtables `lbl_800A4368` ... `lbl_800A4A50`) were looked at but not written: their slot 17-19 overrides return floats while `TUnk7F038B90` declares them `void`.
  - Menu entries (second follow-up): `TUnk7F038B90`'s slots now have their real types and labels (`Unk14(const TUINT32 *)` returns 0/1/2 from bits 0x10/0x20, `Unk16` returns int 0, `Unk17/Unk18` return floats; `fn_7F038BDC` is its destructor `_._12TUnk7F038B90`); no base bodies are in source (`Unk7F037D6C.cpp` is only the ASoundManager stub). `TUnk7F211480` (picture entry; the on/off entry `TUnk7F2107E0` derives from it) and `TUnk7F21171C` (text entry with its style at 0xC4) are written; the small functions of `TUnk7F2132F0`, `TUnk7F211DF8`, `TUnk7F213EE8` and `TUnk7F215070` verify. Not written: the entries' constructors with records (`fn_7F21171C` initialises the style through a pointer to 0xC4), `Unk11/12/14/Unk16` of the bigger entries, the menu itself (`fn_7F20EFA4` and its add-entry functions) and the text-box drawing. Constructor stores verify only in offset order (`TUnk7F2107E0`).
  - HUD constructors (third follow-up): written, none verify yet. `TUnk7F203F38`'s constructor (`fn_7F203F38`) is down to 11 differing instructions (the scheduler puts `li r25,0xff` for the 0xC0 member first, the original after the second store); `TUnk7F20A894`'s (`fn_7F20A894`, a lives counter: number text from `TUnk80195D0C::Unk7F1C555C`, "LivesBit" picture) differs in register numbers only after the 255.0f fix (the original hoists `lis rX, lbl_800A3860@ha` for the 1.0f passed to `GetTextWidth` and keeps `li r22,1` in a register; a local `TFLOAT fOne` hoists the whole `lfs` instead, so that is not it); `TUnk7F20CD9C`'s and `TUnk7F20E668`'s (`fn_7F20E668(int, w, h)`, a counter with a "LivesBg" picture and two texts) are close (same saved registers, different numbering of `this` and the incoming int). The lookup `fn_7F20992C/9A9C/9C0C` are methods of `TUnk80195DE0` (the HUD manager in `lbl_80195DE0`, ctor `fn_7F205A24`): two `TArray`-layout (OpenJPOG's TArray: grow size 0x0, count 0x4, allocated 0x8, data 0xC) sorted tables at 0x4 (8-byte entries: key, name) and 0x14 (12-byte: key, name, name2), found by binary search then a backward scan to the first equal key; the declarations are in `TUnk80195DE0.h` but the bodies are not written (needs a sorted-array template). Not written: `fn_7F20B2E8`, `fn_7F20C4B8` (calls `fn_7F20CD20` with the owner), `fn_7F204E20`, `TUnk7F2034D0` and `fn_7F20366C` (a menu of text lines: `T2Vector<TUnkGUIElement *, 5>` at 0x4C, `T2Vector` of 12-byte records walked with iterators; `fn_7F203A4C-3AF8` are that vector's `Size/Back/PopBack/Begin/End/PushBack` copies), `fn_7F20A09C`, `fn_7F205DE8`, `fn_7F208C7C`.
  - Shared headers changed in this round: `TUnk8019565C.h` (`TUnk8019565C00` gets named floats at 0x74, 0xB0-0xD0, 0x16C, 0x174, 0x18C, 0x194, 0x1A4-0x1C0; `TUnk8019565C2C` at 0x174-0x184 and 0x18C), `TUnk80195DE0.h` (the three lookup methods), `TUnk7F20E668.h` (constructor arguments, typed children, the number buffer).

## game/AFXShader.cpp and game/ASkinShader.cpp linked (2026-12-06)

<!-- archive: L16977-L16977 -->
- `game/Unk7F202744.cpp`, message box piece and background set-up (`Unk7F216604`, `Unk7F2167FC`) match with the texture section's own getters (OpenBarnyard's `T2GUITextureSection::GetMaterial/GetWidth/GetHeight`, here without the `Abs`): `GetWidth()` returning `TFLOAT` creates the int-to-float conversion's registers in the original's order, where `pSection->m_iUnk10 - pSection->m_iUnk08` written inline gave 11 and 53 register differences. The same rewrite in game/Unk7F21A4EC.cpp and game/Unk7F016E88.cpp changed nothing (those functions are off for other reasons), so they keep the inline subtraction.

<!-- archive: L16980-L16982 -->
- `game/Unk7F1CAEC0.cpp`, start-up screens `TUnk7F1CE4A4` and `TUnk7F1CEA3C` (constructors `__12TUnk7F1CE4A4P20AInGameMainMenuState` / `__12TUnk7F1CEA3CP20AInGameMainMenuState`, vtables at 0x80099430 / 0x800995A8): all their functions verify. The picture is `new TUnk7F21A4EC(-1, 0xFF, 1, 0, ...)` through the real five-argument constructor (the constructor's returned `this` is stored); the old `TUnk7F21A4EC_NoScale` stand-in (`TMalloc` + `Create`) is gone, also from game/Unk7F1D0750.cpp. The anchor and pivot are `SetAttachment(1, 7)`. Both destructors start with `Unk10()` and delete with a plain `delete m_pX; m_pX = TNULL;`: an explicit `if (m_pX) delete m_pX;` keeps the 0 for the `TNULL` stores out of the saved register the original shares.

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

<!-- archive: L17165-L17180 -->
- `game/Unk7F202744.cpp`: the save slot entry `TUnk7F211DF8` (0xBC bytes)
  is written apart from its set-up (fn_7F2121AC), destructor and
  fn_7F211C00: constructor (mem-initialiser list), Unk11/12/13, SetEnabled,
  GetDimensions, the second text's setter `Unk7F212F4C`, `Unk7F212FF4`, and
  the pulse (`Unk7F213088` grows and shrinks `m_fScale` between huddata 0x70
  and 0x74, `Unk7F213190` stops it, `Unk7F2131D8` resets the transform but
  keeps its position, then scales) all verify. Unk11's two
  `RemoveFromParent` calls go straight through the members (a local pointer
  costs one more saved register); Unk12's 0.5f is a local declared just
  before `SetColourA` (`lfs f31` before that call); `Unk7F212F4C` reads the
  huddata scale after the width call, in the argument list.
  `TUnk7F21A4EC::Unk7F21B3A4`/`Unk7F21B3D0` take the alpha they pass on
  (symbols renamed with `f`). The menu's entry getter `Unk7F2101F0` returns
  `TUnk7F038B90*`; the stand-in `TUnk7F2101F0` class is gone, and its two
  callers (Unk7F00E674.cpp, AGoddardSlotSelect.cpp) cast to `TUnk7F211DF8*`.
  The text record's and style's `m_pFont` are `TUnk801956C0*`. Unit: 289/346.

<!-- archive: L17205-L17210 -->
- `game/Unk7F202744.cpp`: the GUI element's colour helpers are written here
  (they sit in this unit): `TUnkGUIElement::GetColour` (the four parts of
  0x3C, each divided by a run-time-converted `TINT iMax = 0xFF`), `SetAlpha`,
  `GetAlpha` and `SetRGB` (the colour helper with the kept parts) verify and
  are renamed; the stand-in declarations in Unk7F21A4EC.cpp,
  TUnk7F20A7EC.h and AFloatHudElement.h now use the new names.


## What is left (2 of the unit's functions differ)

- The icon arrays at 0x50 and 0x70 are `T2Array`s: read through
  `operator[]`, their index takes `r9` as in the original. With that,
  `fn_7F21A918` and `fn_7F21AAD4` verify. Both also compute the far edge
  first (`fLeft`/`fBottom`) and adjust the second corner coordinate first
  (`fY1`/`fX1`).
- `fn_7F21ACAC` (22 differing): only frame offsets. The original's locals
  are 8 bytes bigger, with an 8-byte slot at 0x28 that no instruction
  touches; TSwapValues' temporary is at 0x30 there and at 0x28 here
  (`// FRAMEGAP:` in the source). Tried: `T temp = a` and `T temp(a)` in
  TSwapValues, `aUV` built with an initialiser list, and `aUV` declared at
  the top. None helped.
- `fn_7F21AFE0` (`Render`, 6 differing): sched1 puts the glow picture's
  `m_pFloats54` load after the `fdivs` (the original puts it before), so the
  `m_pUnk90` load gets `r11` instead of sharing `r9`.
