# Unit notes: `toshi/PProperties.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1470-L1478 -->
- `PProperties` is 0x18 bytes (vtable pointer plus 0x14 bytes of padding;
  `fn_7F285684` constructs it, `_._11PProperties`/`fn_7F285738` destroys it
  with the in-charge flag). A plain local `PProperties` works once that
  destructor has its own symbol: its constructor has the `__asm__("fn_7F285684")`
  label while the destructor declaration stays unlabelled. Putting
  `__asm__` on the destructor makes ProDG drop every `delete` call, including
  ones in already matching units (it silently calls `TObject`'s destructor
  and shortens those functions), so it must not be labelled. The `Save` loop
  increments the iterator before the local block's destructor runs.

<!-- archive: L1479-L1482 -->
- Adding an inline `GetName()` to `PPropertyBlock` makes ProDG emit an unused
  out-of-line copy in `PPropertyBlock.cpp`, shifting that unit and every later
  one by 8 bytes. `Save` uses the public `m_strName` member instead; no header
  change is needed.

<!-- archive: L10202-L10252 -->
- `toshi/PProperties.cpp` (was `game/Unk7F284E8C.cpp`) has its real source
  but stays NonMatching: 35 of 52 functions are VERIFIED and the two static
  wrappers are code-identical (UNVERIFIED until linking). It is OpenBarnyard's
  property list: an intrusive list of named `PPropertyValue`s, parent blocks,
  typed lookups/getters, and a sorted temporary array used by `Sort`.
  - Main now declares the property list as `TDList<PProperty>` and the TTRB
    loader as `PProperties::Unk7F2854F0(void *, PProperties &)`. The source
    follows those declarations. The manual tail insertion in both AddProperty
    cores and the TTRB loader matches; the list traversal/destructor functions
    do not yet match with main's `TDList` iterator and teardown.
  - The converter owner is `TUnk7F284E8C`, not `PPropertyReader`. Its raw
    TTRB records are address-named structs: `TUnk7F284EE0` (name/subname
    char* pair), `TUnk7F285290` (string record), `TUnk7F2852D8Value` (8-byte
    raw value: `m_iType` 0..7 at 0, typed payload union at 4, with an
    `m_oString` overlay for case 7), and `TUnk7F284FCC` (array of raw
    values). `Unk7F2852D8` takes `const TUnk7F2852D8Value &` and reads typed
    union members (no casts). Cases 4/6/7 use `new PPropertyValue(...)` and
    the compiled alloc-before-arg order matches the original asm.
  - `PPropertyValue` keeps `const TClass *m_pType;` at 0 (as in
    OpenBarnyard; compared by class pointer by other units) and a value union
    `m_uValue` at 4 (`m_iValue`/`m_uiValue`/`m_fValue`/`m_bValue`/`m_pValue`).
    `PProperties::GetProperties()` is a TSTRIPPED inline (the original
    linker dropped the extra out-of-line copy). `AddCommentedProperty` has no
    unused `TINT` (r7 unread in the asm).
  - `TArray::GrowBy` keeps its shared `m_iNumAllocElements <
    m_iNumElements + a_iGrowBy` form.
  - Main's `unsigned char` boolean constructor keeps the BOOL and INT
    constructors distinct even though `TBOOL` and `TINT` are both int.
  - Typed property filtering uses the original `GetType`/`IsType` calls, not
    direct reads of `m_pType`. `Sort` compares alphabetically
    (`CompareStrings`), not pooled-pointer order, and rebuilds the list through
    a `TArray` iterator.
  - `TFileLexerUTF8::Token` keeps its original union (`m_iValue`/`m_fValue`/
    `m_pString`), untouched.
  - Later pass (after PPropertyValue was linked): the seven `Unk7F2864D0`..
    `Unk7F2866B0` getters match as `if (pValue && pValue->GetX(a_rOut))
    return TTRUE; return TFALSE;`; `Unk7F284EE0` returns `new
    PPropertyName(TPString8::Create(...), TPString8::Create(...))` (the
    temporaries are released after the constructor); `Unk7F284FCC` matches
    once `TArray::GrowBy` tests `m_iNumElements + a_iGrowBy >
    m_iNumAllocElements` (no linked unit changed). `Unk7F2852D8`'s symbol now
    has the source's argument type (`TUnk7F2852D8Value`).
  - The list loops (`GetProperty`, `FindProperty`, `Clear`) keep both
    iterators on the stack and test them with a plain pointer compare at the
    bottom: OpenBarnyard's `T2Iterator` has a copy constructor and compares
    through `operator K*()`. Giving our `TDList::Iterator` both took
    `GetProperty` to 8 differing instructions (only the stack slots: the copy
    constructor makes the type BLKmode, 8-aligned, where the original's
    slots are 4 apart), but it would move every TDList iterator in the game
    to the stack, so it was not kept. The destructor inlines the list's
    `RemoveAll` loop, which other units call out of line.

