# Unit notes: `game/Unk7F27ADA4.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Effect units, second round: 7F1E1E94 and 7F1F8024 split, 7F1E37D8 trail

<!-- archive: L12718-L12718 -->
- `game/Unk7F27ADA4.cpp` (0x7F27ADA4-0x7F27C82C, first source; 22 of 23 functions verify, the unit isn't linked): `TGUIElement` as in OpenBarnyard's `TGUIElement.cpp`, with the Nicktoons notes (the label is the address of the label pointer, the texture section and the font share 0x1C). `InitialiseStatic` and `DeinitialiseStatic` are empty: the strings are `TPString8Static` objects set by the unit's static initialiser (the four enumeration-name arrays are `TPString8StaticArray<N>`, a made-up wrapper whose constructor sets each string with `Unk7F29F33C` after the elements are constructed). `.rodata` is 0x800AC390-0x800AC7A8 (one "bad_alloc", inside `lbl_800AC384`, so link with `split_labels` 0x800AC390), `.data` 0x800B8550-0x800B8584, `.bss` 0x8012E564-0x8012E684, and the data symbols are renamed already. `TGUIColour` got OpenBarnyard's copy constructor and `operator=` (red, green, blue, then alpha: the original copies the colour bytes in that order), `operator*=`, `GetARGB` and `GetPacked`. `fn_7F27C218` (`PaintTextureSection`) still differs only in register allocation: the original moves the rectangle pointer to r12 and keeps `iHeight` in r6.

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20802-L20803 -->
- `game/TUnk7F1FFB9C.cpp`, `game/Unk7F27ADA4.cpp` `fn_7F27C218` (107 vs
  108): register and copy differences only.

## game/Unk7F27ADA4 (TGUIElement: .rodata, .data, .bss counted)

<!-- archive: L21122-L21123 -->
- `.rodata 0x800AC390-0x800AC7A8` (its own "bad_alloc" block; the block
  before is TGUIComponent's), `.data 0x800B8550-0x800B8584`, `.bss`.

<!-- archive: L21124-L21125 -->
- The four `ms_csa...NameStr` tables are `const TCHAR *` arrays (in
  `.data`), not `const TCHAR *const` (which put them in `.rodata`).

## Inline getter sweep (+1108)

<!-- archive: L21725-L21729 -->
- tools/sweep.py tried every one-line inline getter in include/
  (`T GetX() const { return m_x; }`, 139 field/getter pairs) in place of
  direct reads of its field. Matched: AWalkerShield::Unk7F082B5C (+688) and
  one ASSeqState function (+420); closer in 13 more units (Unk7F27ADA4
  104 -> 39, APropWater 207 -> 129, ANickToonsWorldState 98 -> 75, ...).

