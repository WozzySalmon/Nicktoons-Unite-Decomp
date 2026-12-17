# Unit notes: `toshi/TUnk7F2B45F4.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## ABINKMoviePlayer (split from Unk7F051598, NonMatching)

<!-- archive: L13191-L13191 -->
- `DecodeFrame` locks the texture with `TUnk7F2B45F4::Unk7F2B5504`, which fills 8 words (data, mip level count, six level pointers): the local must be that size (the frame size shows it).

<!-- archive: L13192-L13193 -->
- `TUnk7F2B5658::Unk7F2B57C0` takes 9 arguments (it passes all of them on to the `TUnk7F2B45F4` constructor); it was declared with 8. With the ninth and a plain `new` (no null check: the game's `operator new` isn't `throw()`) it matches (`toshi/TVertexFactoryResource.cpp`). `TMaterial::SetTexture` is inline here (the original indexes `m_pTextures` with a register holding 0).


## What is left (2 of 22 functions differ)

- `Unk7F2B4DB8` (builds the mipmap levels) verifies with the level
  addresses held as integers (`TUINT32 uiSrc = (TUINT32)m_pData;`,
  `*(TUINT32 *)(uiSrc + uiSrcPos * 4)`): a `TUINT8 *` local has the
  pointer flag, so its indexed loads put it first with the index in `r0`,
  where the original has the scaled index first and in `r9`. The positions
  are `uiX + uiY * width`.
- `Unk7F2B5154` verifies with the row pointer written as
  `&aLocal[i * uiW + uiX]` inside the row loop (the loop pass then makes
  the walking pointer). `Unk7F2B5278` (2 off) is the last function of the
  unit: `lhz` of the height and `mr` of the destination tie in both
  scheduling passes and the original issues the `mr` first; the
  declaration orders and the same row-pointer form don't fix it (see
  `attempts.tsv`).
