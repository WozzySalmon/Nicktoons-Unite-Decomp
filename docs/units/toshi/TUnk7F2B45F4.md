# Unit notes: `toshi/TUnk7F2B45F4.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## ABINKMoviePlayer (split from Unk7F051598, NonMatching)

<!-- archive: L13191-L13191 -->
- `DecodeFrame` locks the texture with `TUnk7F2B45F4::Unk7F2B5504`, which fills 8 words (data, mip level count, six level pointers): the local must be that size (the frame size shows it).

<!-- archive: L13192-L13193 -->
- `TUnk7F2B5658::Unk7F2B57C0` takes 9 arguments (it passes all of them on to the `TUnk7F2B45F4` constructor); it was declared with 8. With the ninth and a plain `new` (no null check: the game's `operator new` isn't `throw()`) it matches (`toshi/TVertexFactoryResource.cpp`). `TMaterial::SetTexture` is inline here (the original indexes `m_pTextures` with a register holding 0).

