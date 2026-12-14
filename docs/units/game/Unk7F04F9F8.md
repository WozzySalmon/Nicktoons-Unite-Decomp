# Unit notes: `game/Unk7F04F9F8.cpp`

Active `NonMatching` unit (remove this file once `Matching`). The older notes
are in [`docs/archive/unit_notes.md`](../../archive/unit_notes.md)
(L11293-L11308, L17618-L17625).

- `AFXShaderHAL` (an `AFXShader`, 0x80 bytes), `AFXMaterialHAL` (an
  `AFXMaterial`, 0x9C bytes) and `AFXMeshHAL` (an `AFXMesh`, 0x28 bytes).
  45 of 48 functions verify; the two static initialiser stubs are
  `UNVERIFIED` only because a target isn't named. The `.rodata` pool matches
  the original word for word (`tools/poolmap.py game/Unk7F04F9F8`).
- `AFXShaderHAL::Render`'s 1000000.0f is a function-local
  `static const TFLOAT` declared after the first `if`. Its `.rodata` word
  comes before the 255.0f, and the `lis` of its address is kept in r27 from
  the first GX call on. A literal, a float local or a file-scope static does
  not give that. The light colours read the packet vectors through
  `const TVector3 &` locals, and the model-view matrix through a
  `const TMatrix44 &` declared before the bone loop.
- Left: `AFXMaterialHAL::PreRender` (359 vs 359, 17 differ), parked with a
  `FRAMEGAP` comment.
  - The original's frame is 0x30 bytes bigger. An unused second
    `TFLOAT[3][4]` after the texture matrix gives that layout (5 off), but
    it is a padding local, so it is not written.
  - After `Unk8003D824(1, oFade)` the original moves `this` (`mr r3,r29`)
    before the two `li` arguments of each `Unk7F2B4AC8` call. Moving the
    statements (stmtswap) changed nothing. `ASkinMaterialHAL::PreRender` has
    the same `mr r3` order difference.
  - Its texture-format test only lines up when the fields are read through
    the inline getters `TTexture::GetGXFormat()`/`GetGXTlutFormat()`. The
    `m_iUnk94` switch needs an empty `case 2: break;` to get the original's
    `cmpwi 1; beq; bgt` tree.
- `StartFlush`'s fog setup verifies once the fog values are read into locals
  in this order: `fOne = 1.0f`, the fog colour `TVector4`, `fStart`,
  `fEnd`, `fFar`, then the `GXColor` aggregate, then the call.
- The material's and the mesh's destructors are implicit: the originals
  have no vtable store, which an empty written destructor adds.
