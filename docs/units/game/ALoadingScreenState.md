# Unit notes: `game/ALoadingScreenState.cpp`

Active `NonMatching` unit; remove this file once `Matching`. The older notes
are in [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (L2050-L2081, L8526).

- Only `OnInsertion` (`fn_7F009388`) differs: 353 vs 354 instructions, the
  same code apart from a frame gap (see its `// FRAMEGAP:` comment). The
  original's frame is 0x70 bytes with r19 saved and an unused 8-byte slot at
  sp+0x20, and it keeps `&oString` in r20 for the destructor call.
- The loading-name table is `const TCHAR *const [4][4]`: the original indexes
  it with `slwi r28,r28,4` and a byte add, which is a row index, not
  `table + group * 16`.
- The text elements use `TUnk7F2AE940::SetText`/`SetUnk58` (one load of the
  element for both `SetText` stores) and pass `GetTextWidth`'s result straight
  to `SetFont`. The second text uses the `lbl_801956C0` font.
