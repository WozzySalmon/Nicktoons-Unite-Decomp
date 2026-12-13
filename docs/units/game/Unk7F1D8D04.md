# Unit notes: `game/Unk7F1D8D04.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F1D9410.cpp (0x7F1D9410-0x7F1DFF10, NonMatching, first round)

<!-- archive: L12385-L12385 -->
- The list at +4 of the first manager is `T2DynamicVector<TUnk7F1D8D04>` (0x30-byte elements, the TVector4 at 0x20 must be `aligned(16)` so the copy skips 0x18-0x1F). Its Begin and End are explicit instantiations (`template X::Iterator X::Begin();`). Its Clear is fn_7F08FDEC from another unit: declare `template <> void T2DynamicVector<T>::Clear() __asm__("fn_7F08FDEC");`. PushBack's element copy still differs (the original loads the first three words before the stores).

## Hidden source files split out and linked

<!-- archive: L13056-L13059 -->
- `game/Unk7F1D8960.cpp` (0x7F1D8960-0x7F1D8D04, Matching): the effects
  manager alone; `.rodata` is the "bad_alloc" at 0x8009AA40. The floor
  marker is `game/Unk7F1D8D04.cpp` (NonMatching: `fn_7F1D8D90`), with the
  floats, the static initialiser and `s_fMaxTilt`.

