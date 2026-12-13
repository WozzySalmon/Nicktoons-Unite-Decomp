# Unit notes: `game/ASpriteShader.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6263-L6285 -->
- `game/ASpriteShader.cpp` (was `game/Unk7F04A5A8.cpp`) has its real source
  but stays NonMatching: 42/51 functions verify, 7 differ
  (`__13ASpriteShader`, `_._13ASpriteShader`, `Create__13ASpriteShader`,
  `Unk7F04AAFC`, `Unk7F04AEA0`, `Unk7F04B288`, `Unk7F04B6F8`).
  The three classes are OpenToshi's sprite shader, material and mesh: a
  `TNodeList` of the 256 meshes of the pool, a line and a fill material, and
  direct GX FIFO generation of triangles, rectangles, strips and lines. The
  names of `CreateMaterial`, `CreateMesh`, `CreateMeshPool`, `SetMaterial`,
  `SetColour`, `Create`, `Lock`, `Unlock`, `Validate` and `Invalidate` come
  from OpenToshi; the rest keep their addresses' names.
  Surprises: the constructor's render-state array has a float at 0x18 (the
  original loads 1.0f from `.rodata` with `lfs`); `SetTransformEnabled` is bit
  26 of a 32-bit flags word and only matched with a bit-field assignment;
  `SetBlendMode`/`SetPrimitiveType`/`SetTransformEnabled` return void here (the
  original leaves r3 alone). `ASpriteMesh::Create` takes one argument in the
  already-linked HAL unit although the base shader's `Create()` sets up three
  arguments for the same virtual slot; the base declaration was restored to
  one argument so the HAL unit keeps compiling. The original's
  `fn_7F2B1440` is called with one argument in every function of this unit
  (m2c's draft of `Unk7F04AEA0` misreads an unrelated `lis` as a second one).
  Remaining differences are register allocation and loop/branch shape around
  the GX setup, which could not be reproduced with the shared headers'
  declarations.

<!-- archive: L9541-L9546 -->
- The `"bad_alloc"` block at 0x8004CBE0 belongs to `game/ASpriteShader.cpp`, so this NonMatching unit has no rodata range of its own (only `.bss` in splits.txt). The HAL vtables at 0x8004C9F8/CA48/CAA0 and the
  class names after them are in the preceding part of rodata. The float
  labels there have to be declared as unsized `TCHAR` arrays with address
  labels and read through a `TFLOAT *`: an `extern TFLOAT` is addressed with
  sda21 by ProDG instead of lis/lfs. The identity matrix comes from
  `TMatrix44::IDENTITY` (main renamed lbl_8012EE10).

## ASpriteShader: constructor and destructor match

<!-- archive: L15737-L15739 -->
- The TSingleton pointer is now named (`lbl_801957D0` ->
  `_t10TSingleton1Z13ASpriteShader.ms_pSingleton`); the destructor no longer
  clears it a second time by hand.

<!-- archive: L15740-L15742 -->
- Destructor: `TNodeList`'s own inline destructor deletes the mesh nodes, so
  the hand-written loop ran twice; each material pointer is read once into a
  local (`pMaterial->OnDestroy(); delete pMaterial;`).

<!-- archive: L15743-L15748 -->
- Constructor: `ASpriteMeshLockBuffer` has an inline constructor (as in
  OpenToshi; `pBuffer` before `uiOffset`), `m_itCurrentMesh(TNULL)` is in the
  initializer list, and the body order (found by a statement-order hill
  climb) is close to OpenToshi's: counts, materials, mesh limits, flags,
  render state, material, colour, the two vectors, the transform.

