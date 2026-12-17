# Unit notes: `game/TUnk7F20EFA4.cpp`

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

## Unk7F202744.cpp: more HUD and menu functions (third batch)

<!-- archive: L14379-L14380 -->
- `TUnk7F20EFA4`'s destructor verifies with plain `delete` for m_pUnk2C and
  m_pUnk38 (see docs/prodg_notes.md).

<!-- archive: L14387-L14393 -->
- `TUnk7F20EFA4::Unk7F20F5DC` (fn_7F20F5DC) is one instruction short: the
  original copies the font argument to a second register before the `new`
  and numbers the float registers differently. `TUnk7F20DA24::Unk7F20DCDC`
  is 4 instructions off after storing m_fUnk64 before m_uiUnk58 (the other
  orders let the compiler share the m_uiUnk58 store with the other path).

## game/AFXShader.cpp and game/ASkinShader.cpp linked (2026-12-06)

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

## Unk7F1CAEC0 split into nine files

<!-- archive: L20368-L20372 -->
- The empty texts are `L""`, not `TS16_LITERAL("\000\000")`: the char
  string is a second zero word, while `L""` merges with `TUnk7F20EFA4.h`'s.
  `TUnk7F1CAEC0.h` only forward-declares TUnk7F20EFA4, so the files that
  don't want that `L""` don't get it; the others include `TUnk7F20EFA4.h`
  themselves.

## game/TUnk7F20EFA4 (.rodata counted)

<!-- archive: L21160-L21163 -->
- Header strings and original order; `Unk7F2103A4` places the text at half
  the box height (`fHeight * 0.5f`, the original's constant; it was 0.1f).
  The function is still 16 instructions off (register choice).

## game/ASoundManager: .rodata identical

<!-- archive: L21499-L21504 -->
- `game/TUnk7F1CF054.cpp` .rodata identical: `game/TUnk7F20EFA4.h` is
  included only before the two option menus (its L"" and a stripped 1.0f sit
  there in the original; TUnk7F1CBB30.h forward-declares the two menu
  classes it points to), and the menus' row height starts from a
  `const TFLOAT fBorder = 4.0f` declared after the width (pool 0, 4, 2).

## game/TUnk7F203B2C (linked)

<!-- archive: L21563-L21564 -->
- `game/TUnk7F20EFA4.h` puts a 4-byte `L""` after `"bad_alloc"`; the original has none, so the unit includes the three small headers it needs instead.


## Still differing

- `fn_7F20EFA4` (the menu's constructor), 63 instructions: the code body
  matches; what is left is at the top. The original stores the vtable
  pointer second (after `m_iCount`) and loads the three float constants
  after the integer stores; here the float `lis`/`lfs` come first (higher
  scheduler priority), the vtable store waits, the colour's `srwi`/`extrwi`
  move ahead of the first `GetAllocator`, and one more saved register
  (`r18`) follows. The original's frame is also 8 bytes bigger (its
  conversion temporary is at `0x10`, with nothing at `0x8`).
- `fn_7F20F5DC` (2) and `fn_7F2103A4` (6), as noted above.
