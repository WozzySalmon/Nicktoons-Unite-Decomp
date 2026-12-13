# Unit notes: `game/TGUIComponent.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8453-L8482 -->
- `game/TGUIComponent.cpp` (was `game/Unk7F279570.cpp`) has its real source
  but stays NonMatching. `TGUIComponent` derives from `TObject` (version
  0x10000, size 0x20, 12 vtable slots at `lbl_800AC2A8`). `TGUIComponentInfo`
  is 0x24 bytes. `TGUIComponentCache` is 0x18 bytes with a `TDList<Data>`
  root; `Data` derives from `TGenericDList::TNode`. The unit's `.bss` is
  0x8012E4A4-0x8012E564 and its `.sdata` 0x80195FB8-0x80195FC4; `.rodata` is
  not linked.
  - Source forms that match: the function-name table is
    `TPString8Static TGUIComponent::ms_saFunctionName[Function_NUMOF] =
    { ... }` filled in the static initialiser (no init helper function or
    extra `.sbss` flag); the default constructor fills `m_apFunctions[i]` in a
    `for (i < Function_NUMOF)` loop; `TGUIComponentCache::Data` derives from
    `TGenericDList::TNode` and the cache methods use the list API
    (`IsEmpty()`, `Begin()/End()/Next()`). The `TGUIElement` union is gone
    (0x1C `m_pTextureSection`, size 0x24), `TGUIComponentInfo`'s destructor
    and `Clear` use `TPString8` and `delete[]`, and the `TPString8Static`
    conversion operators were removed. Helpers that took the object pointer
    as a first argument (`CtorPPropertyValueBool`, `CtorPProperties`,
    `GetStyleParameterName`) are replaced by
    `PPropertyValue(unsigned char) __asm__("fn_7F28A9EC")`,
    `new PProperties()` and `TGUIStyle::GetParameterName(TINT)`.
  - Still differing: the static initialiser (the original has a null-
    constructor loop and then a `Unk7F29F33C` fill loop; a table
    initialiser gives a different shape), the default constructor (one
    instruction), the copy constructor, the destructor, `Deserialise`,
    `Serialise` (written from the asm, differs badly),
    `TGUIComponentInfo`'s destructor/`Clear`/`SetComponentName`/
    `AddElementName`, and `TGUIComponentCache`'s constructor/`SetData`/
    `Invalidate`. `TGUIElement.h` is provisional, and methods of other
    units are declared with address labels.

## game/Unk7F27ADA4 (TGUIElement: .rodata, .data, .bss counted)

<!-- archive: L21126-L21129 -->
- TGUIComponent tried the same way and reverted: its error strings differ
  from the original's ("TGUIComponent: Element parameter '...", "Unspecified
  type for function", "Unknown function type") and its code is 0xCC short.

