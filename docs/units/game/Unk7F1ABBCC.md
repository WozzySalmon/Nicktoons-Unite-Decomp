# Unit notes: `game/Unk7F1ABBCC.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10153-L10169 -->
- `game/TLightingNode.cpp` (TLightingNode, 0x7F2B0324-0x7F2B086C): every
  function matches and the unit is linked (`Matching`).
  - The renderer's slots 0xC8/0xD0 (`fn_7F2B1584`/`fn_7F2B15F0`) are
    OpenBarnyard's `SetLightDirectionMatrix` / `SetLightColourMatrix`: each
    copies a `TMatrix44` to `TRenderInterface` 0xA0 (`m_LightDirection`) or
    0xE0 (`m_LightColour`). The shader units' "words at 0xE0" are the colour
    matrix's first row (`m_f11..m_f13`, packet `m_afUnk64`).
  - The context's 0x19C/0x1A0 pair (0.6, 0.4) is copied as one 8-byte value
    in `Render`, as is the node's 0xDC/0xE0: both are `TVector2`.
  - `Render` saves the four context vectors with copy-initialised locals
    (`TVector4 vOldAmbient = pContext->m_AmbientColor;`) and sets and
    restores them through inline setters on TRenderContext
    (`SetAmbientColour`, OpenBarnyard's, and `SetUnk180/190/19C`). Plain
    assignments (`pContext->m_AmbientColor = vOldAmbient;`) keep each local's
    address in a saved register (4 extra instructions). The TVector3 local
    needed a user-declared TVector3 copy constructor; TSphere then got one
    too, so game/Unk7F1ABBCC.cpp's sphere copy stays a word copy.

## Unk7F1EE4F8 (Jimmy's shield glow) and Unk7F1ABBCC (streaming areas)

<!-- archive: L12792-L12793 -->
- `game/Unk7F1ABBCC.cpp` (NonMatching): 27 of 28 match or only miss names; `fn_7F1AC0D4` (the area switch, 266 vs 265 instructions) differs from the start in register choice (r29/r30 swapped for the argument and `&m_oVisible`). Written by a worker agent before the usage limit; `ATerrainInterface::Unk7F045F84` now returns the section (no change in ATerrainInterface's counts).

