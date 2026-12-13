# Unit notes: `game/AGUITextureFactory.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L5981-L6011 -->
- `game/AGUITextureFactory.cpp` (was `game/Unk7F036A68.cpp`) has its real
  source but stays NonMatching: 26 of 37 functions verify byte for byte. The
  class is OpenJPOG's `PGUITRTextureFactory` with the texture list stored as a
  `TArray<Texture *>` at 0x4 (10/0 constructor arguments), an unnamed
  `TString8` at 0x14 and the display-context pointer at 0x20. The three new
  virtual slots are `ReserveTextureID`, `IsTextureIDValid` and
  `LoadTTexture`; the latter builds `m_oUnk14 + "/" + name`, reads the file
  and parses a PNM/PBM header (dimensions must be powers of two).
  - The four words at +0x4 are a `TArray`: its constructor's store order and
    its inline `GrowBy`/`Resize`/iterator are what produce the original's
    stack-heavy loops and allocation code. Using four separate members
    instead never matched the constructor or `fn_7F037080`.
  - `Texture` (0x20 bytes) is JPOG's `PGUITRTextureFactory::Texture` with
    16-bit width/height at 0x12/0x16 and a fourth field (a texture resource
    pointer) at 0xC. `Validate` calls `Create()` on the sprite material,
    attaches the texture the string manager finds by name, and reads its
    dimensions from `m_pTextures[0]`. `TMaterial::PreRender` had to become an
    out-of-line declaration for the other virtual call in that function to
    be emitted through the vtable.
  - The sprite material's texture is a `TTextureResource` subclass with
    width/height at 0x98/0x9A; `ASpriteTexture` in `ASpriteMaterial.h` is a
    placeholder for it. Adding those fields to `TTextureResource` itself
    changes `sizeof(TTextureResource)`, which breaks TTextureResource.cpp's
    TClass registration.
  - Still unmatched: `~AGUITextureFactory` (the `subic.` countdown and the
    store order in `TArray::FreeData`), `Create` (register allocation),
    the two iterator loops, `FindTextureID`, `AllocatedTextureID` (one extra
    instruction), `LoadTTexture` (two extra instructions at the common
    destructor), `Unk7F03795C` and `Unk7F0379D8`. `m2c`'s `fn_7F037080`
    draft calls the texture's `Invalidate(1)`; JPOG's names for the two
    factory-wide loops are not used here.

## AGUISystem (0x7F035CA8-0x7F036A68, was Unk7F035CA8)

<!-- archive: L12814-L12814 -->
- `game/AGUITextureFactory.h` can't be included: through `TTextureResource.h` it adds `TTextureFactory.h`'s two "...HAL" strings, which this unit doesn't have. The unit declares the class itself with the members it uses.

