# Unit notes: `toshi/TGUIFont.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8363-L8375 -->
- The unit holds more than one source file's code. The counted command object
  (`__12TUnk7F26245C`-`Unk7F262524`) and the TGUIFont text layout
  (`GetFontHeight`-`BreakStringEuropean`, apart from `Unk7F26252C`, which is
  TGUIInputContext's accessor) belong to earlier source files: their rodata
  (the floats/strings before 0x800AAE38 and the vtable at 0x800AAE08) is not
  owned by this unit, so the unit should be split there. Done: they are now
  `toshi/TGUIFont.cpp` (0x7F26245C-0x7F262DB4, `.rodata` 0x800AADE8-0x800AAE38:
  "bad_alloc", the stripped "%c", "U+%04x", "%x" format strings (a `TSTRIPPED`
  stand-in) and the vtable), and TGUIInputContext starts at 0x7F262DB4. `TUnk7F26245C` is one
  class whose 0x10 bytes of data put the vptr at +0x10, so GCC writes the
  store; its vtable is `_vt.12TUnk7F26245C`. The old `TUnk7F263134` stand-in
  is `TGUIInputContext::ContextCommandInfo` (its vtable is in
  TGUIInputContext's rodata). The linked rodata range is
  0x800AAE38 (this file's `bad_alloc`) to 0x800AAEC0 (the next file's).

<!-- archive: L8376-L8381 -->
- `TGUIFont` keeps only the data pointer this unit reads:
  `GetLineSpacing` is `lwz r9,0(r3); lbz r3,9(r9)`, i.e.
  `m_poData->m_iLineSpacing`; the stale field at +8 is gone.
  `TGUIDisplayContext`'s DrawFormattedText (`fn_7F261614`) still verifies, and
  no TGUIWidget subclass exists in main's sources, so the two pure virtuals
  added to `TGUIWidget` shift no other vtable (`tools/vtcheck.py`).


- `BreakStringEuropean` (96.5%, 408 vs 410): rewritten from the original;
  the structure matches. Left: the original loads a fresh zero
  (`li r30,0`) after each segment constructor for the temporary
  `TPString16`'s destructor (ours reuses the function-wide zero register),
  and it re-forms `&iLineWidth` (`lhz 0x3a(r1)`, `addi r8,r1,0x38`) in the
  newline and last-line blocks where ours keeps it in a register from the
  first block.
