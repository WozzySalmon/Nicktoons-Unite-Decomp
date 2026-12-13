# Unit notes: `game/Unk7F04F9F8.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11293-L11308 -->
- `game/Unk7F04F9F8.cpp` has real source for `AFXShaderHAL` (an `AFXShader`,
  0x80 bytes), `AFXMaterialHAL` (an `AFXMaterial`, 0x9C bytes) and
  `AFXMeshHAL` (an `AFXMesh`, 0x28 bytes), but stays NonMatching: 39 of 45
  functions verify. Its `.bss` holds a matrix (`s_aUnk800EF800`, set to
  identity by the static initialiser) and two arrays of 0x500 `TUnk30`s.
  - Not decompiled yet (empty bodies with the original's size):
    `AFXShaderHAL::StartFlush` and `Render`, `AFXMaterialHAL::SetBlendMode`
    and `PreRender`, `AFXMeshHAL::Render`.
  - Near miss: `Unk7F050810` (38 vs 39 instructions: the original walks the
    index bytes with `lbzu`).
  - The material's and the mesh's destructors are implicit: the originals
    have no vtable store, which an empty written destructor adds.
  - `AFXMaterialHAL`'s five pairs at 0x58 are `TVector2`s: the constructor's
    empty five-step loop is their (empty) constructor, and the loop that
    follows clears them with `Set(0.0f, 0.0f)`.
  - `include/dolphin/gx.h` gained `fn_8003A67C` and `fn_8003E58C`.

<!-- archive: L11799-L11829 -->
- `toshi/TOrderTable.cpp` (was `game/Unk7F2B2E24.cpp`, 0x7F2B2E24-0x7F2B38EC,
  had no source) is OpenBarnyard's TOrderTable, TRegMaterial and the
  out-of-line TRenderPacket functions; linked. Differences from OpenBarnyard:
  - The setters (`TRegMaterial::SetOrderTable`/`SetFlags`/`SetMaterial`/
    `SetNextRegMat`, `TRenderPacket::SetNextPacket`/`SetMesh`/
    `SetModelViewMatrix`) are out of line, defined in the file in that order;
    `SetNextPacket` returns the old next packet.
  - `DeregisterMaterial`, `DeregisterAllMaterials` and `AllocRenderPacket`
    are members (callers pass an order table in r3). `Render` tracks the
    maximum packet count; `Flush` prints a "PEAK RENDER PACKETS" line when
    its own peak grows (`s_uiPeakRenderPackets`).
  - The destructor has DestroyStaticData's body written out (inline, its
    `delete[]` emits an extra `operator delete[]`). The packet buffer comes
    from `TMemalign(32, n * 0x80)` but is freed with `delete[]`, so
    TRenderPacket has an empty out-of-line destructor and is 0x80 bytes. The
    skin shader's Render reads fields past 0x80 (`ASkinRenderPacket` in
    `game/ASkinShaderHAL.cpp`, as decompiled so far).
  - CreateStaticData puts the free materials in with InsertHead and returns
    TTRUE; it sets `s_pRenderPackets` and `s_pRegMaterials` to TNULL before
    allocating each. `s_uiOrigMaxRenderPackets` has no initialiser: it is a
    common symbol in `.sbss` (0x80197BD4). `.sdata` ends with a word nothing
    reads (`s_uiUnk8019612C`). The file has no `<new>`, so no `"bad_alloc"`.
  - Two extra functions: `Unk7F2B30A4(size)` takes `size` bytes' worth of
    packets off the end of the buffer and passes them to `fn_800156E8`
    (loading screen, game/Unk7F05EF50); `Unk7F2B30F8` restores the count.
  - Callers changed: the shaders (ASysShaderHAL, AWorldShaderHAL,
    ASkinShaderHAL, AFXShaderHAL in game/Unk7F04F9F8.cpp) now get the
    TOrderTable constructor and destructor from their members (ASysShaderHAL
    has four members instead of an array, see prodg_notes); the renderer's
    list at 0x6B8 is `TPriList<TOrderTable> m_oOrderTables`, flushed with
    `TOrderTable::Flush`.

## Unk7F055728: the model manager's visibility pass (fn_7F05A320)

<!-- archive: L17577-L17583 -->
- `game/Unk7F04F9F8.cpp` and `game/ASysShaderHAL.cpp`: the two shaders'
  `StartFlush` fog setup verifies once the fog values are read into locals
  in this order: `fOne = 1.0f`, the fog colour `TVector4`, `fStart`,
  `fEnd`, `fFar` (TUnk7F055728's 0x14), then the `GXColor` aggregate, then
  the call with the locals. Reading them in the call's argument list
  schedules the loads after the colour code.

## game/Unk7F04F9F8 (AFXMaterialHAL::SetBlendMode, AFXMeshHAL::Render)

<!-- archive: L17618-L17618 -->
- `AFXMaterialHAL::SetBlendMode` matches as a `switch` with one case per mode (0..5), each calling `Unk7F050114(&AFXShaderHAL->m_oUnk34/48/5C, 0)` (0 uses 0x34, 2 uses 0x5C, 1/3/4/5 use 0x48), then `AFXMaterial::SetBlendMode`. Writing the cases separately lets ProDG cross-jump them into the original's layout.

<!-- archive: L17619-L17619 -->
- `AFXMeshHAL::Render` is written (90 vs 90, 22 differ): only the registers of the three 12-byte vector copies (packet 0x58/0x64/0x70 from the context's ambient colour and the first rows of the renderer's light colour and light direction) and of the 255.0f load differ. Tried `AsVector3`/`AsBasisVector3`/`AsBasisVector4().AsVector3()`/casts, the alpha store before or after the world-view copy, and `255.0f * x`: no change. The permuter can't run on it (its only result was a broken file).

<!-- archive: L17620-L17620 -->
- `TRenderPacket` 0x64 and 0x70 are now `TVector3` (`m_oUnk64`, `m_oUnk70`); the skin and world shaders' uses compile the same.

<!-- archive: L17621-L17621 -->
- `AFXShaderHAL::Render` is written (278 vs 281, about 240 differ, nearly all register numbers). Stack layout matches once the light object and the bones' inverse matrix share one buffer (a union: the original passes the same stack address to `GXInitLightPos` and to the matrix inverse) and the locals are declared in the order light buffer, view direction, unused direction vector; the bone matrix is declared in the loop. The original fills a `TVector3` with (0.47, 0.74, 0.47), overwrites it with the packet's direction and never reads it. Still off: the original keeps the `lis` of 1000000.0f in r27 from the first GX call on (a float local initialised early goes to f31 instead), and builds the two light colours through `addi rX, r31, 0x58/0x64` (const references give that but add two instructions).

<!-- archive: L17622-L17622 -->
- `include/dolphin/gx.h` gained `GXLightObj` and by-value `GXColor` overloads of `fn_8003BC28`, `fn_8003BCB0` and `fn_8003BD98` (the SDK's signatures; the skin shader's code still uses the pointer ones).

<!-- archive: L17623-L17623 -->
- `AFXMaterialHAL::PreRender` (17 differ, FRAMEGAP): the original's frame is 48 bytes bigger; a second, unused `TFLOAT[3][4]` after the texture matrix gives that layout (5 off) but is not written. Left: after the `Unk8003D824(1, oFade)` call the original moves `this` (`mr r3,r29`) before the two `li` arguments for each `Unk7F2B4AC8` call (stmtswap: no change).

<!-- archive: L17624-L17625 -->
- `AFXMaterialHAL::PreRender` is written (359 vs 359, 17 differ). Its texture-format test only lines up when the fields are read through inline getters (`TTexture::GetGXFormat()`/`GetGXTlutFormat()`, see below); the `m_iUnk94` switch needs an empty `case 2: break;` to get the original's `cmpwi 1; beq; bgt` tree. Still off: the frame is 0x30 bytes smaller than the original's (the original has a second, unused 0x30 area between the texture matrix and the fade colour; an unused second matrix would fill it, but that is a dummy), and the order of `mr r3`/`li r4`/`li r5` before the two texture uploads in the else branch. The permuter only found a `do { } while (0)` hack (score 10).

