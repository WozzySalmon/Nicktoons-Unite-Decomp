# Unit notes: `game/TGUIFrameComponent.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9315-L9315 -->
- `game/TGUIFrameComponent.cpp` (was `game/Unk7F27C82C.cpp`) has its real source but stays NonMatching: `Paint`, `CalculateDimensions` and `CalculateOptimisedSize` differ (349, 58 and 48 instructions). The other 14 functions verify; the two `_GLOBAL_` thunks are UNVERIFIED as usual.

<!-- archive: L9316-L9316 -->
- The class is OpenBarnyard's `TGUIFrameComponent` ("3x3 Frame"): a `TGUIComponent` with nine `TGUIElement`s at 0x20, a 9-element name list, a `Cache` of six 16-bit row/column sizes, a 3x3 paint order, and integer/optimised preferred-size paths. `CalculateOptimisedSize` fits a whole number of repeated top/left edges; `Paint` applies the alpha and size functions through `TGUIFunction::ComputeNormalised`.

<!-- archive: L9317-L9317 -->
- The element array needs `TGUIElement` to have its constructor (`fn_7F27ADA4`, kept with an asm label) and destructor (`fn_7F27ADE4`, renamed to `_._11TGUIElement`): the constructor/destructor/copy constructor and the inherited virtual slot declarations come straight from the vtable at `lbl_800AC830`. `TGUIDisplayContext` only gained a `friend class TGUIFrameComponent` so the inline paint helpers can read `m_fTime` without emitting an out-of-line copy in a linked unit.

<!-- archive: L9318-L9318 -->
- `InitialiseClass` calls `TUnk80196050::GetTPString8Pool()` separately for each string; keeping the pool in a local CSEs the calls and changes 241 instructions. The static `TClass` must be defined before `ms_component_info` so their constructors run in the original order, and the info's symbol name has to match ProDG's mangled static-member name for fncmp to verify its loads.

