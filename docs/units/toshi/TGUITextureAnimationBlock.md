# Unit notes: `toshi/TGUITextureAnimationBlock.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6012-L6012 -->
- `toshi/TGUITextureAnimationBlock.cpp` (was `game/Unk7F28210C.cpp`) is linked as NonMatching: the constructor, destructor, class registration, static init and the two simple class functions match, but `Load` and `Save` differ in instruction order/register allocation from the original (872 and 428 instructions differ respectively), so the unit keeps the original bytes.

<!-- archive: L6013-L6013 -->
- Class `TGUITextureAnimationBlock` derives from `PPropertyBlock`; its header is `include/toshi/TGUITextureAnimationBlock.h`. The block reads `[textureanimations]` sections and writes them back.

<!-- archive: L6014-L6014 -->
- Header changes: `PPropertyReader` gained `GetValue`, `IsType`, copy constructor and `operator=` for `PPropertyValue`, `CanBeTypeArray`, and `TYPE_INT`; `PPropertyWriter` gained `Put(TFLOAT)` and `Put(const PPropertyValue &, TINT)`; `TGUITextureAnimation` gained `friend class TGUITextureAnimationBlock`.

