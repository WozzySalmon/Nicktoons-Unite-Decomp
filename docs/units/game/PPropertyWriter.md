# Unit notes: `game/PPropertyWriter.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6502-L6519 -->
- `game/PPropertyWriter.cpp` (was `game/Unk7F28CCCC.cpp`) has its real source but stays NonMatching: 22 of 31 functions verify, including the class registration, both create functions, the constructor, `PutBlockHeader`, both `PutPropertyBlock` overloads' small sibling, all the simple `Put` overloads, `Put(const TPString16 &)`, the buffer helpers and the static initialiser. The class is OpenBarnyard's `PPropertyWriter` (0x24 bytes: `TFile *`, `TArray<TRef<PPropertyBlock>>`, write buffer, used count and the unsigned-as-hex flag); it writes the .gui property blocks. `PutPropertyBlock(int, const PProperties *)`, `string_needs_quotes`, `Put(const PPropertyValue &, int)`, `Put(TCHAR, int)` (one branch idiom), `Put(const TString8 &)` and `PutToken` still differ in register allocation, loop counter choice or switch tree.
  - The merged headers use main's declarations where they are right. `fn_7F28D9CC` loads `"%d"` and never reads `m_bPrintUnsignedAsHex`, so it is the signed `Put(TINT)` (declared `Unk7F28D9CC` because `TBOOL` is `int` here and cannot overload it); `fn_7F28DA04` is the unsigned overload. `PPropertyValue` getters/types, `PProperty` and `PProperties::GetProperties()`, and `TDList<T>::Iterator` (with `IteratorBegin`/`IteratorEnd`, leaving `Begin`/`End` alone) were added to the existing headers. `TRef.h` is untouched.
  - Stand-ins for removed inline functions must be declared TSTRIPPED in the header but **defined out of line in this .cpp**: defining them inline in the header emits `"Can't save: "`, `"["`, `"]"` and `"\n"` into every unit that includes it. That grew `toshi/TGUIDialogBlock.cpp`'s `.rodata` by 0x20 and shifted all later sections, breaking the binary check even though this unit is linked from original bytes.
  - `Put(const TPString16 &)` matches with `if (!m_pPtr) { empty } else { pooled }`; a ternary or a test of the positive pointer makes GCC invert the branch. `Put(TCHAR, int)` matches in length with an unsigned loop counter `TUINT i = a_iCount; while (i-- > 0)`; only the final `bne` instead of `bgt` differs.
  - Later pass (after PPropertyValue was linked): the destructor calls the
    static `TFile::Destroy(m_pFile)`; `Put(const TString8 &)` counts up with
    `TINT iLength = Length(); for (i = 0; i < iLength; i++)` (GCC reverses
    it into the original's `subic.`/`bne` and the CTR shuffle); `PutToken`
    returns `BufferCChar(cChar) != -1` from each case with its own local, in
    the order SEMI, COLON, DOT, ASTERISK, COMMA, ..., and lists EOF and
    IDENT..INCLUDE explicitly as `return TFALSE` (that range makes the
    compare tree split at 17). All three now verify. `Put(const
    PPropertyValue &, int)` writes TPString16 values and String16 ones only
    (not String16A). Still differing: that function's array loop (the
    original calls GetArray twice, for Begin and End, and compares the index
    with -1 directly), `PutPropertyBlock`, `string_needs_quotes` (the
    original keeps `a_iLength == -1` in cr3 and tests it again) and
    `Put(TCHAR, int)`.

## Near-miss pass (one function from linking): what was tried

<!-- archive: L16553-L16556 -->
- `PPropertyWriter::Put(TCHAR, TINT)` (1 off: `bne` vs `bgt`): the unsigned
  counter gives the original's unrotated loop but an unsigned test; every
  signed spelling (`TINT i`, `a_iCount--`, `for`, `>= 1`) gets the exit test
  copied to the top (+2 instructions).

## AWalker `Unk7F0F370C` (state change) verified

<!-- archive: L19525-L19529 -->
- PPropertyWriter `Put(const PPropertyValue &, TINT)`'s array branch calls
  `GetArray()` once for `Begin()` and again for `End()`, takes the element
  reference (`*it`) before each element's output, and ends with `if (!a ||
  !b || !c) return TFALSE; return TTRUE;`. Still off by register choice:
  the original keeps the type from `GetType()` in r3 for the compares.

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20688-L20694 -->
- `game/PPropertyWriter.cpp` `string_needs_quotes` (82 vs 81 -> 81 vs 81,
  57 off): the length loop counts `a_iLength` down in place (no copy).
  Left: the original reuses the first `a_iLength == -1` compare (kept in
  cr3) for the later test, and the shared `return TTRUE` block is the
  length loop's. `Put(TCHAR, TINT)` (1 off): the original's counter is
  signed (`bgt`), but every signed form makes the compiler copy the loop
  test to the top (20 off), so the `TUINT` counter stays.

