# Unit notes: `game/AWorldShaderHAL.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L7792-L7834 -->
- `game/AWorldShaderHAL.cpp` (was `game/Unk7F04D634.cpp`) has its real source
  but stays NonMatching: the GameCube world shader, world material and world
  mesh (the same three platform classes as OpenBarnyard's DX8/GL ports). The
  shader owns four 0x14-byte order tables at 0x20/0x34/0x48/0x5C, a mutex shared
  by most of its methods and a default "no_mat" material at 0x74; the material
  keeps its assigned order table at 0x5C, and the mesh keeps a model/bounds
  pointer at 0x14 and a flag at 0x18. Its three `TClass` objects are constructed
  shader-first; the shader's `InitialiseClass` allocates and creates
  `lbl_801957EC`'s mutex. The static initialiser also has a six-iteration empty
  loop whose source is unknown. `StartFlush`, `EndFlush`, `PreRender`, both
  `Render`s and that initialiser still differ in register allocation/branch
  shape (37/45 functions verify, two `_GLOBAL_`s are expected to stay UNVERIFIED
  until a matching link). The source uses no `fn_800...` C++ names, and the 30
  function/vtable renames are in `symbols.txt`. Main's versions of
  AApplication.h, TOrderTable.h and TTexture.h are used: AApplication already
  had `TUnk7F055728::m_fUnk14`, TTexture has `m_iUnk70/74`, and only TOrderTable
  needed two word members at 0x0/0x4. The byte-pointer casts in this unit were
  replaced by `TRenderContext::m_aFrustumPlanes[]` and real `TRenderPacket`
  members (matrix at 0x10, colour/alpha fields), so no byte arithmetic remains.
  Token-pasting wrappers were removed: the remaining SDK declarations moved into
  main's `include/dolphin/gx.h`, `GXWorld.h` was deleted, and `Unk8003DC98` is
  the single GXSetFog declaration with a `GXColor` value argument used by both
  call sites. There are no byte casts in the unit now. The six differing
  functions are unchanged after this cleanup; their remaining differences are
  register allocation/branch shape. The remaining cast-function hack was
  removed: `DeregisterMaterial` is main's static member and is called with
  object syntax (the original passes the table in r3, which costs a
  four-instruction difference in SetOrderTable). The ambient colour is copied
  with `TVector3`, the mesh pointer is reached by `static_cast` through `TMesh`,
  the world mesh's bounds are a typed `TSphere *`, and the GX stream arguments
  are pointer-typed members. Main's member `TOrderTable::DeregisterMaterial` is
  now called on `m_pUnk5C`. `AWorldMeshHAL::m_pUnk14` is typed as
  `TUnk7F04E78C *`, whose first member is the `TSphere` used by the cull call,
  and `Unk7F04E78C` takes that type. The casts on `TMaterial::m_pTextures[0]`,
  `m_pRegMaterial` and `AddRenderPacket` were removed by typing those
  members/returns; there was no dead `uiColour` store in PreRender (the one in
  the shader's Render is live). The six functions listed earlier still differ.
  `TRenderPacket::m_pMesh` is a `TMesh *`; `ASysShaderHAL.cpp:83` needed a
  matching `static_cast<ASysMesh *>` and the world shader uses
  `static_cast<AWorldMeshHAL *>`. The header change makes the old line in
  `ASysShaderHAL.cpp` ill-typed, so that one-line change is required. The
  redundant casts in `Unk7F04E78C` were removed. The six world-shader functions
  still differ.

## game/AWorldShaderHAL, game/ASysShaderHAL (material PreRender)

<!-- archive: L17627-L17628 -->
- `AWorldMaterialHAL::PreRender` and `ASysMaterialHAL::PreRender` now match. Both test the texture's GX format (5 RGB5A3, 6 RGBA8, 14 CMPR, 8 C4, 9 C8, 10 C14X2) and palette format (0 IA8, 2 RGB5A3) through inline getters; with a plain field GCC 2.95 folds `f == 5 || f == 6` and `f == 8 || f == 9` into range tests. The sys one is one `if` with `||`/`&&` (format 5, 6, or palette 2 and format 8/9/10).

