# Unit notes: `game/TUnk7F211DF8.cpp`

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

<!-- archive: L17151-L17164 -->
- `game/Unk7F202744.cpp`: `TUnk7F2132F0` (vtable lbl_800A4700; the 0x88-byte
  entry with two texts and a picture that turns while selected, two of them
  in the save slot entry) is written: constructor (a full mem-initialiser
  list; assignments in the body come out in another order), destructor,
  Unk11/12/13, SetEnabled, GetDimensions and the two picture helpers verify.
  0x7F2132F0 is its destructor, not its constructor (0x7F21327C).
  `Init` (fn_7F2134AC, record `TUnk7F2132F0Record`, 0x30 bytes) is 26 off:
  the original stores the first text record's default colours through the
  record's address register (as plain `TUINT32` fields do) and the second
  record's through r1 (as `TColor` fields do). A plain first record and a
  `TColor` second one verifies, but only with a cast, so it stays off. The
  colours come from an inline `Colour(r, g, b, 1.0f)` (255 x each part), which
  puts 1.0f first in the pool. `TUnk8019565C3C`'s 0x64..0x7C are floats
  (0x7C: the picture's turning speed, degrees per second). Unit: 279/346.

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

<!-- archive: L17181-L17184 -->
- `game/Unk7F202744.cpp`: `TUnk7F211DF8`'s destructor (frees the text copies
  at 0xA4/0xA8, then removes and deletes twelve parts) and the selected
  text's shake callback `Unk7F211C00` (two `GetFloatMinMax(-1.0f, 1.0f)`
  into its out-parameters; its first parameter is unused) verify.

<!-- archive: L17185-L17201 -->
- `game/Unk7F202744.cpp`: the save slot entry's set-up `Unk7F2121AC`
  (fn_7F2121AC, 592 instructions) is written, 155 off. Its constant pool is
  0.0, 1.0, 255.0, 1.25, 0.5, 0.9, 0.35, 0.65, 1.2, 1.5: 1.0 and 255.0 are
  named before the text record's 1.25, and 1.0's address high half is kept
  in r20 from the start, yet 255.0 is first loaded (into f25, kept to the
  glow colour at the end) just before the first two-text entry's `Init`.
  `TUnk7F2132F0Record` getting a constructor (section TNULL, 0.0f, scales
  0.9f/1.0f) put 0.9 before 0.35; a colour default built with the colour
  helper (`Unk7F211480Colour(0, 0, 0, 1.0f)`, a guess: both records
  overwrite it) gives the 255.0f load at that place (311 off without it).
  Building the bar record's default colour with the helper fixes the pool
  order but loads 255.0f at the bar (311 off). The half height is computed
  between the text record's width and its set-up call; the second text's
  `m_oText.SetUnk58(0)` and a transform pointer for the `+= huddata 0x64`
  give the original's address forms. `TUnk8019565C3C` 0x84 (the frame's
  0xA8) and 0x88 (glow colour) are typed. One colour helper
  (`Unk7F211480Colour`, TUnk7F211480.h) replaces the unit's static copy.

<!-- archive: L17258-L17272 -->
- `game/Unk7F202744.cpp`: the on/off entry's set-up
  `TUnk7F2107E0::Unk7F2109F4` (fn_7F2109F4, 340 instructions) verifies: a
  picture record, four colours from huddata block 0x34 (0x30, 0x0C, 0x18,
  0x24 triples, in that order), then the "on" text, the "off" text (both
  in a frame `m_pUnk68`), the title (`m_oText.SetUnk58(0)`), and the outer
  frame `m_pUnk64` (now typed `TUnk7F2AE5C0 *`, as are both frames); each
  text record is built in its own block, so all three share one stack
  slot. The original keeps 255.0 in f31 from the top of the function: the
  picture record's default colour is built with the colour helper
  (`Unk7F211480Colour(0, 0, 0, 1.0f)`, folded to 0xFF), whose 255.0 load is
  reused by the four colours after two calls. This also puts 1.0 and 255.0
  before 1.25 in the pool, as the original has in fn_7F2121AC, but that
  function then keeps 255.0 from its bar record to the end (311 off, up
  from 155): its original loads 255.0 again before the first two-text
  entry.

## game/TUnk7F211DF8 (.rodata counted)

<!-- archive: L21033-L21036 -->
- The save slot entry (`TUnk7F211DF8`) is now declared before
  `TUnk7F2132F0` in include/game/TUnk7F2132F0.h, so its vtable comes second
  (0x800A47B0), as in the original; both vtables named.

