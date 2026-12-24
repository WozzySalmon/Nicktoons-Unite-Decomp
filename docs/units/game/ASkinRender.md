# Unit notes: `game/ASkinRender.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## AMultiViewportManager: fn_7F054400 (near-miss, 26 register differences)

<!-- archive: L17689-L17705 -->
fn_7F054400 and fn_7F054764 are not AModelLighting members: they are the two
custom render callbacks of a TModelInstance (m_fnCustomRenderCb, picked by
fn_7F05B9B0 from the model's flag 8). r3 is the TModelInstance (model at
0x0, skeleton instance at 0x4, LOD at 0x14) and r4 the user data at
AModelInstance + 0x90 ({scale vector, the instance}), so ASkinRenderData is
now that 8-byte record and both are declared as free functions under their
old symbols. fn_7F054400 saves the LOD's mesh materials, renders the LOD
twice (pass 0 with g_pSkinMaterial's material, pass 1 with AModelInstance
0x98's) under the model-view matrix scaled by the instance's scale
(lbl_8010D990 keeps the unscaled one), then restores the materials. The
pass choice is a `switch` (its `cmpwi cr7,1` is shared with the loop
test); each mesh loop has its own counter. Left: the loop registers are
numbered one higher in the original (`lwzx r9,r8,r9` loads the mesh over
the array base); a mesh temporary, a LOD pointer and an inline helper for
the loops change nothing.

## AMultiViewportManager: fn_7F054764 (near-miss, same code apart from registers)

<!-- archive: L17707-L17726 -->
The normal custom render callback. It starts from g_pLightingData's colours
blended `a + ((b - a) * (TINT)(1.0f * 255.0f) >> 8)` (a float blend amount:
with a literal 255 GCC uses shift-and-subtract instead of `mulli`, and the
`255.0f` load is what keeps f30 = 255.0 for the later conversions). The
instance's ambient (m_vUnk60), sun (m_vUnk80, direction m_vUnk70 into the
light direction matrix) and extra (m_vUnk50, added and clamped with
TMath::Round and TMath::Clip) colours override them; then the light colour
matrix, the context's ambient colour, the scaled model-view matrix, and a
material pick per mesh: skin meshes take AModelInstance 0x98[4]'s material,
effects meshes the same, with 0x98[5]'s first texture as their second
texture and m_fUnkB0 as AFXMaterialHAL::m_fUnk98 when the two differ.
Class tests are `IsExactly` (the class address loads before the call) and
the world and skin flags are cleared before the first test. Left: the
original keeps the model in r31 and the skeleton in r29 (swapped here), and
does not keep `&vDirection` in a register across Normalise (one `mr` more
here); six forms of the direction copy and three declaration orders gave
the same code. TUnk7F054764.h (a stand-in AFXMeshHAL) is gone: the unit
includes the real mesh headers.

