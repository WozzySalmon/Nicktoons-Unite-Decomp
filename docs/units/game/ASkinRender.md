# Unit notes: `game/ASkinRender.cpp`

`RenderSkinInTwoPasses` matches. (Older notes: [`docs/archive/unit_notes.md`](../../archive/unit_notes.md).)

## RenderWithSkin: 2 of 608 instructions differ

Both functions are custom render callbacks of a `TModelInstance`
(`m_fnCustomRenderCb`): r3 is the instance, r4 the user data at `AModelInstance` + 0x90.

- **Left:** `pMaterial->m_pTextures[1] = pNext->m_pTextures[0];` is `lwz r9,0x14(r9);
  stw r9,0x18(r10)` in the original; ours goes through r0. The loaded texture is a value
  of its own that nothing uses as an address, so it gets r0. It gets r9 only when it
  shares its variable with the next material: one `void *` holding first the material,
  then its texture. That verifies, but isn't natural, so it isn't written.
- **The PS2 version** (`0x170140`-`0x170218` in SLUS_212.84) has the next material in t1 and
  its texture in v0 (`lw v0,16(t1); sw v0,20(s0)`): two variables. So the shared `void *`
  isn't what the original had.
- **Tried (about 25,000 versions by Astra and Claude):** setters and getters by
  value and reference, null-checked getters, arrays, handles and unions for the two
  tables, loops over the stages, pointer walks, no-effect statements alone and in pairs.
- `GetMeshMaterial` takes the state by `const` reference: that gives the loop's two tests
  their registers (cr4 for skin, cr3 for effects). Any one of the four reads through a
  reference is enough; one getter for all of them is the plainest form.
