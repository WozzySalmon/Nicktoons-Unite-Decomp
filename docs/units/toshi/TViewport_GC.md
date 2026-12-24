# Unit notes: `toshi/TViewport_GC.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9966-L9972 -->
- The six TViewport SKU hooks at 0x7F2B6120-0x7F2B66BC (`fn_7F2B6120`,
  `fn_7F2B6148`, `fn_7F2B614C`, `fn_7F2B6150`, `fn_7F2B66B8`, `fn_7F2B66BC`)
  are not part of this unit: they are in the separate unit
  `toshi/TViewport_GC.cpp` (was `game/Unk7F2B6120.cpp`, 0x7F2B6120-0x7F2B66C0). Their
  `__asm__` labels are in `include/toshi/TViewport.h` and their symbols are
  `fn_` names. `TRenderContextGC::Update` keeps its label on slot 4 of that
  object's vtable (`fn_7F2B3FCC`), which `BeginSKU` calls.

## TViewport_GC (was Unk7F2B6120, NonMatching: 5 of 6 functions match)

<!-- archive: L13254-L13260 -->
- `src/toshi/TViewport_GC.cpp`: TViewport's SKU hooks, as OpenBarnyard's
  TViewport_DX8.cpp. BeginSKU (when EnableDefaultBeginRender is set) scales
  the height by the video mode's efbHeight / xfbHeight (`g_oRenderMode` is
  the GXRenderModeObj), clamps the box to 0..0x6AC, sets the GX viewport and
  scissor, then clears: through the copy clear colour when the renderer's
  `lbl_80196138` flag is set, otherwise by drawing a quad in the background
  colour through the GX FIFO.

<!-- archive: L13261-L13264 -->
- **BeginSKU (fn_7F2B6150) doesn't match:** 13 instructions at the start of
  the FIFO writes are scheduled differently (the original loads 0.0f before
  the three colour bytes). Tried: the colour before/after/between the
  writes, inline vertex helpers, plain volatile pointers, a union pointer.

<!-- archive: L13265-L13268 -->
- The unit's `.rodata` is 0x800B1908-0x800B1978 (`"bad_alloc"`, TRenderName's
  `""`/`[ERROR]`, the two int-to-float constants, 0.0f, 1.0f and
  -16777215.0f).

