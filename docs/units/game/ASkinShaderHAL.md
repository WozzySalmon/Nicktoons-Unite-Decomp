# Unit notes: `game/ASkinShaderHAL.cpp`

Active `NonMatching` unit (remove this file once `Matching`). The older notes
are in [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (L9534-L9581).

- 44 of 47 functions verify; the two static initialiser stubs are
  `UNVERIFIED` only because a target isn't named. The one left is
  `ASkinMaterialHAL::PreRender` (476 instructions, 3 differ): before the
  first `pLight0->Unk7F2B459C(0, 0)` the original puts `mr r3, r31` before
  the two `li` arguments, and ours puts it after. Moving the statements
  around (stmtswap), calling through `ppTextures[1]` or `m_pTextures[1]`, and
  setting `bLight0` before the call changed nothing.
- `ASkinShaderHAL::Render` reads only `TRenderPacket` fields (mesh at 0x8,
  the skeleton instance at 0x50, material at 0x54). The bone table entry is
  a count byte, three bone bytes and three weights. The three `.sdata` words
  it reads (1e6 and two light colours, `lbl_801957C0`/`C4`/`C8`) are
  writable globals, not literals. The skin matrices are GX `Mtx`
  (`TUnk30`, `TFLOAT m_af[3][4]`): the transposed copy only matches when it
  is indexed `[k][m]`.
- The unit's `.rodata` pool now matches the original word for word
  (`tools/poolmap.py game/ASkinShaderHAL`).
- Main's `TOrderTable` calls `Unk7F2B2E24()` / `Unk7F2B2E44(2)` explicitly
  in ASysShaderHAL's constructor and destructor. This unit does the same;
  fn_7F2B2E44 keeps its address name so that unit still links.
