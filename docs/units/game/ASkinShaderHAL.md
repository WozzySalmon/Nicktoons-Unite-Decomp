# Unit notes: `game/ASkinShaderHAL.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9534-L9540 -->
- `game/ASkinShaderHAL.cpp` (was `game/Unk7F0489D4.cpp`) has its real source
  but stays NonMatching: 37 of 47 functions verify, 7 differ (StartFlush,
  SetBlendMode, PreRender, the mesh's Render, the shader's Render, the 0xC
  helper and fn_7F049A14). The three classes are OpenBarnyard's HAL skin
  shader/material/mesh (five order tables at 0x34; the material's order table
  is at 0x58 and its word at 0x5C is left unset). The shader's Create creates
  all five tables with priorities -400, 1000, 1010, -390 and 2500.

<!-- archive: L9541-L9546 -->
- The `"bad_alloc"` block at 0x8004CBE0 belongs to `game/ASpriteShader.cpp`, so this NonMatching unit has no rodata range of its own (only `.bss` in splits.txt). The HAL vtables at 0x8004C9F8/CA48/CAA0 and the
  class names after them are in the preceding part of rodata. The float
  labels there have to be declared as unsized `TCHAR` arrays with address
  labels and read through a `TFLOAT *`: an `extern TFLOAT` is addressed with
  sda21 by ProDG instead of lis/lfs. The identity matrix comes from
  `TMatrix44::IDENTITY` (main renamed lbl_8012EE10).

<!-- archive: L9547-L9577 -->
- `TMaterial::PreRender` (shared header) has no argument, but the original's
  slot reads its render packet from r4. No second declaration is bound to the same vtable label, so PreRender and the two large Render functions
  do not match. PreRender's body now reads the material's own
  `m_pTextures[0..2]` and `m_Flags/m_iUnk60/m_iUnk5C/m_eBlendMode`, not a
  cast of the material to TRenderPacket. `Unk7F04A264` uses `m_pTextures[3]`
  and `m_Flags` the same way; its argument is a `TTexture *` whose 0xC list
  and 0x10 count are named fields in main's `TTexture.h` (the 0x18-byte list
  entry is `TUnk7F049A14`). The shader's Render uses `TRenderPacket` fields
  (`m_oModelViewMatrix`, `m_pBones`, a `GXColor` union at 0x7C) and typed
  sub-mesh/bone objects in `include/game/TUnk7F049C5C.h`; the matrices at
  lbl_800E9260/lbl_800EC230 are extern arrays of `TUnk30`, not byte-offset
  casts. The helper classes that duplicated shared classes were deleted
  (`include/game/ASkinShaderHALData.h` is gone). This unit's constants are
  literals; only the pooled string lbl_8004C9C4 is an extern label, once.
  `TRenderPacket.h`'s 0xAC pad is now named `m_aUnkAC` (0xAE is `m_aUnkAE`).
  The byte at 0x7C has its real type `TUINT8`: both this unit's and
  AWorldShaderHAL's assembler use `stb`/`lbz` there, so the union with
  `GXColor` was removed. The skin mesh's Render now assigns the packet's
  typed `m_uiUnk50`, `m_oUnk58`, `m_auiUnk64` and `m_fUnk*` fields instead
  of writing through an int pointer; the ambient colour is read through
  `TVector4` fields. The shader's Render copies `GXColor` fields into the
  `TUnk30` members, calls the stream pointers as `const void *` fields, and
  `fn_7F049A14` is now the constructor of `TUnk7F049A14Entry`; it is declared
  without an `__asm__` label and renamed in `symbols.txt` to the compiled name `__17TUnk7F049A14Entry`. The loop constructs each entry in
  place with placement new. The unused `static Unk7F049A14` declaration in
  `ASkinMaterialHAL.h` was deleted. The shader's singleton pointer is declared
  with the original `.sdata` label `lbl_801957B0` (the linker resolves it to
  the same sda21 offset as `_t10TSingleton1Z11ASkinShader.ms_pSingleton`),
  so the SetBlendMode body needs no cast and no mangled asm label. `ASkinMaterial`'s 0x50/0x54 fields are
  typed as pointers but keep their `m_iUnk50`/`m_iUnk54` names: renaming
  them would require editing `src/game/ASkinShader.cpp` (another unit's source).

<!-- archive: L9578-L9581 -->
- Main's `TOrderTable` calls `Unk7F2B2E24()` / `Unk7F2B2E44(2)` explicitly
  in ASysShaderHAL's constructor and destructor. This unit does the same;
  fn_7F2B2E44 keeps its address name so that unit still links. Main later
  made `DeregisterMaterial` a non-static member (the table is r3), so this unit calls main's declaration in `TOrderTable.h`.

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

## v = a * b sweep (closer only)

<!-- archive: L21699-L21705 -->
- `tools/trysub.py` rewrote `v.Multiply(a, b);` as `v = a * b;` (the
  operator builds a temporary and copies it) in 33 units and kept 21 places
  in 13 units; most of them fix the instruction count (ASkinShaderHAL::Render
  51 -> 5 short, AModelInstance fn_7F05C418 16 -> 0, AProjectileAirBlast
  Unk03 24 -> 8, AWeaponAirBlaster Unk7F18C500 22 -> 5, TUnk7F2204E4 Unk14
  25 -> 4). The `Add`/`Substract` forms (one and two arguments) kept nothing.

