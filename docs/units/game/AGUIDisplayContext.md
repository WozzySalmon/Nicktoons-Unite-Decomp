# Unit notes: `game/AGUIDisplayContext.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11309-L11327 -->
- `game/AGUIDisplayContext.cpp` (was `game/Unk7F03014C.cpp`) has its real
  source but stays NonMatching: 30 of 42 functions verify. AGUIDisplayContext
  is the game's `TGUIDisplayContext`: it draws GUI rectangles, lines, texture
  sections and labels through its sprite shader (0x214).
  - Not decompiled yet (empty bodies with the original's size): the
    constructor's body, `BeginScene`, `PushRotation`,
    `Imp_DrawTextureSection`, `DrawTexturePie`, both `DrawLabel`s and the two
    tiled texture functions (`Unk7F032BCC`, `Unk7F0330B4`).
  - `DrawLine`, `Imp_DrawFilledRectangle` and `Imp_DrawOutlineRectangle`
    are near misses (126 vs 125 instructions). Building the two `TVector2`s
    inside the shader call, not as locals, gives the original's order (the
    slot is loaded before the arguments are computed); one register
    assignment still differs.
  - AGUIAudioContext's `.bss` range ended 0x30 bytes too late: it held this
    class's `TClass` (0x800E8D04). It now ends at 0x800E8D04.
  - `DrawLabel` calls slot 4 of the object
    `fn_7F2BA830` returns (`TUnk7F2BA68C`'s word at 0), with four `TUINT16`
    pointers and the time, as a GUI element. AApplication deletes that
    object as a `TUnk7F038FFC`. Which class it is is still open.

## game/AGUIDisplayContext (constructor, BeginScene) and the render context's parameter structs

<!-- archive: L17630-L17630 -->
- The constructor matches with an initialiser list for 0x210..0x220 (three null pointers, both scales 1.0f), `m_iDepth = 0;` in the body, and inline constructors on the two stack classes that set `m_iTop` in their own initialiser lists (`: m_iTop(0) {}`; an assignment in the body addresses the stacks through pointers).

<!-- archive: L17631-L17631 -->
- `BeginScene` matches: an orthographic projection (centre 0,0, scale `m_fScaleX`/`m_fScaleY`, near -6553.5, far 0), `Update()`, an identity model-view, a viewport the size of the current display mode, then the three stacks reset (identity, white, transparent black), `SetMaterial(TNULL)`, `BeginMeshGeneration()` and `m_iDepth = -15`.

## game/AGUIDisplayContext: DrawTexturePie (near-miss, 950 vs 944)

<!-- archive: L17779-L17784 -->
- Written from OpenBarnyard's PGUITRDisplayContext::DrawTexturePie (the JPOG
  version) with the Nicktoons differences: nothing is drawn when the
  section's texture has no material; the centre has no -0.5 offset; the
  texture coordinates are divided by the texture size (no reciprocals); the
  shader call is the 13-float triangle (`Unk7F04AAFC`: three positions, the
  depth, three UVs); the depth is `(TFLOAT)m_iDepth` read once.

<!-- archive: L17785-L17786 -->
- PI is `lbl_801984C8` read from memory (`PI + PI`, `PI * 1.75f`...), not the
  folded `TMath::PI`. Angle wraps are `if (!(a >= 0.0f)) a += 2.0f * PI`.

<!-- archive: L17787-L17788 -->
- GetPieSide is `if (a >= PI*1.75f || !(a > PI*0.25f)) return 0; if (!(a >
  PI*0.75f)) return 1; if (!(a > PI*1.25f)) return 2; return 3;` (matches).

<!-- archive: L17789-L17795 -->
- The two side points come from one inline (`GetPieTriangle(side, from, to,
  x0..y2)`): it wraps `from`, then `to`, then a `switch` sets the centre
  (0, 0), the point at `to`, then the one at `from`. The calls are (start,
  start corner), (end corner, end), (side corner, next corner) in the loop
  and (start, end) for one side, with a special case the JPOG code lacks:
  when both ends are on side 0 the end gets `+ 2 PI` (the switch folds to
  case 0, which is why the original has a second copy of the render there).

<!-- archive: L17796-L17797 -->
- The section's width and height are converted as unsigned 32-bit values
  (the position as signed): `(TFLOAT)(TUINT32)uiWidth`.

<!-- archive: L17798-L17803 -->
- Left (the `fmadds` is gone; 950 vs 944, 833 differ): the original loads
  0.0f and 1.0f into f28/f26 before `SetColour` and uses them only in the
  first `GetPieTriangle` of the two-sides branch (ours loads them there).
  The extra float pressure spills the depth to 0x48 (frame 0x120, ours
  0x118), so every register after it differs. Something before `SetColour`
  used both constants: dead `1.0f / fTexWidth` reciprocals give 746,
  `fX0 = fY0 = 0.0f, fX1 = 1.0f` there 576 but three extra stores.

## game/AGUIDisplayContext: Unk7F0330B4 (near-miss, 1303 vs 1303, 2 differ)

<!-- archive: L17806-L17811 -->
- OpenBarnyard's PGUITRDisplayContext::RenderComplex (the tiled draw when
  the size isn't a whole number of sections; Unk7F032BCC calls it), written
  in the Nicktoons style of Unk7F032BCC: nothing is drawn without a
  material; UVs are divided by the texture size; SetMaterial before
  SetColour; strips through Unk7F032008/Unk7F032190; the whole sections go
  in columns when `iNumX < iNumY`.

<!-- archive: L17812-L17813 -->
- The offsets are tested `>= 0` first; the tile sizes are
  `TMath::Min((TINT)uiWidth, a_iWidth)`.

<!-- archive: L17814-L17819 -->
- Every part (whole sections, the four sides, the four corners) sets the
  same `fX1, fY1, fX2, fY2` (as Unk7F032BCC does) and calls the strip
  function with them. The sides' `TMath::Min` takes the expressions
  (`fY1 + (TFLOAT)iTileHeight`), not the variables: the original keeps each
  argument in its own stack temporary and the loop variables in registers.
  The right/bottom edges are `fX + fWidth - iRight` (not JPOG's order).

- The `fmr` copies came from the right/bottom edges written as `fX1 = fX
  + fWidth - (TFLOAT)iRight; fX2 = fX + fWidth;` (difference first). Also
  needed: the material re-read from the texture at `SetMaterial`, the
  left/top sizes as locals `iLeft`/`iTop` set after the whole-section
  count, x before y in the bottom row and bottom-left corner, and the four
  corners as flat `if (a > 0 && b > 0)` tests.
- Left (2 instructions): `li r4,0` and `fmr f2,f16` before the top row's
  first `Unk7F032008` call come out swapped. Priority and dependents tie
  (`tools/schedrank.py`), so the order before the first scheduling pass
  decides; assignment orders in the top row and the permuter didn't move
  it.

## game/AGUIDisplayContext: function order

<!-- archive: L21474-L21478 -->
- Functions in address order (one-piece `splitunit`; `ClipStack::Top` moved
  back to the end by hand, after `Unk7F034524`, where the original has it).
  The pool now matches up to `DrawTexturePie`, which still differs (its 1.0,
  0.5 come out swapped), as do the two `DrawLabel`s and `Unk7F0330B4`.

