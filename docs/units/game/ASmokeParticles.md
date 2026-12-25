# Unit notes: `game/ASmokeParticles.cpp`

Everything in the unit matches except `Render`. (The unit's older notes are in
[`docs/archive/unit_notes.md`](../../archive/unit_notes.md).)

## Render: matches with unused code whose exact wording can't be known

The source below is exact on the GameCube (342 of 342 instructions, same constants) and in the
PS2 version of the game (417 of 417, [`tools/ps2`](../../../tools/ps2/README.md)), but five of
its lines are a stand-in: something was worked out from the particle and its result
was never used, so both compilers threw it away.

The two versions left different traces of it, and the PS2's say more. Of the 690
GameCube-exact versions Astra found on 2026-12-24 (a next frame with `% 4`, turned corner offsets), no
kind that was tried is exact on the PS2.

Well supported:

- The particle's age (`m_oAges[i]`) was read before its frame (both versions: the order of the
  addresses set up before the loop).
- The frame, `m_oFrames[i]`, was compared with 1 by `==` or `!=` (GameCube: `cmpwi r0,1`; PS2:
  `li a1,1`, which rules out `< 2` and `> 1`).
- Between `iVertex = j * 4` and the frame's read stood something that split the block on the PS2 and
  left no instruction. An unsigned number turned into a float does that: the PS2 tests its sign bit
  with a branch. Without it 260 of 417 differ in place. No other cause was found.
- The frame was used again after the test's compare: the PS2's frame value is in v0 (without a second
  use: 13 differ).

Not known:

- Which unsigned number: `i` fits, but so does the batch's size (`(TUINT)iSize`).
- Where the frame was used again and how: in an arm of the test or after both; as a float from an
  unsigned value (a signed one: 12 differ) or in a test `< 0`. So the variable can be a `TUINT` or a
  `TINT` with a cast.
- The formula. 480 of 20,520 short versions are exact on both consoles, and 234 of 2,250 that
  use the frame only after the test (Astra, 2026-12-25). A turn by quarters is a plausible one,
  `fPhase = (uiFrame + fPhase) * 0.25f` with `fPhase = m_oAges[i] * 4.0f + i` and a minus sign for frame 1, but
  either way round of the minus matches, and nothing in the class or its siblings says why
  frame 1 would turn back.

So by the project's rule (CLAUDE.md, `DEADCODE`) none is written. Astra, asked for a second
opinion, recommends the same.

Also shown by the PS2 version: `iVertex` is declared at the top of the function, one `TUINT16`
holds first the batch's free vertices and at the end the written ones, and
`GetFreeVertices` returns a `TUINT`.

The source in the repo is still an older shape (76%): the right shape without the
stand-in scores lower in objdiff, because an address and a constant move.

```cpp
// In AParticleQuadBatch (the name is a guess):
//     TUINT GetFreeVertices() const { return m_pMesh->m_uiMaxVertices - m_uiNumVertices; }
void ASmokeParticles::Render()
{
    if (m_uiUnk2 == 0)
        return;
    TINT iSize;
    TINT iVertex;
    TUINT16 uiVerticesLeft = AParticleQuadBatch::GetQuadVertices(m_uiUnk2);
    TINT iDone = 0;
    TUINT i = 0;
    TVector4 vCorner0, vCorner2, vCorner1, vCorner3;
    do {
        TINT iMin = GetDataSize(1);
        AParticleQuadBatch *pBatch = GetBatch(g_pUnk7F221854View, uiVerticesLeft, iMin, m_iUnk24);
        if (!pBatch) {
            iDone = 1;
            continue;
        }
        TUINT16 uiVertices = pBatch->GetFreeVertices();
        iSize = uiVertices / 4;
        if (iSize == 0)
            return;
        if (iSize + (TINT)i >= (TINT)m_uiUnk2) {
            iSize = m_uiUnk2 - i;
            iDone = 1;
        }
        uiVerticesLeft -= AParticleQuadBatch::GetQuadVertices(iSize);
        for (TINT j = 0; j < iSize; j++) {
            iVertex = j * 4;
            TINT iVertex1 = iVertex + 1;
            TINT iVertex2 = iVertex + 2;
            TINT iVertex3 = iVertex + 3;
            // The next five lines are a stand-in: nothing uses fValue.
            TFLOAT fValue = m_oAges[i] + i;
            TUINT uiFrame = m_oFrames[i];
            if (uiFrame == 1)
                fValue = uiFrame;
            else
                fValue = (fValue + uiFrame) * 0.25f;
            GetFrameUVs(&pBatch->GetUV(iVertex1), &pBatch->GetUV(iVertex3), &pBatch->GetUV(iVertex), &pBatch->GetUV(iVertex2), 0, 0);
            TVector2 vFirst = pBatch->GetUV(iVertex);
            pBatch->GetUV(iVertex).Lerp(pBatch->GetUV(iVertex1), m_oFrameTimes[i]);
            pBatch->GetUV(iVertex1).Lerp(pBatch->GetUV(iVertex3), m_oFrameTimes[i]);
            pBatch->GetUV(iVertex3).Lerp(pBatch->GetUV(iVertex2), m_oFrameTimes[i]);
            pBatch->GetUV(iVertex2).Lerp(vFirst, m_oFrameTimes[i]);
            pBatch->SetColour(iVertex, m_oColours[i]);
            pBatch->SetColour(iVertex1, m_oColours[i]);
            pBatch->SetColour(iVertex2, m_oColours[i]);
            pBatch->SetColour(iVertex3, m_oColours[i]);
            TFLOAT fSize = (1.0f - m_oAges[i]) * (m_fUnk64 - m_fUnk68) + m_fUnk68;
            vCorner0.Multiply(g_pUnk7F221854View->m_aCorners[0], fSize);
            vCorner1.Multiply(g_pUnk7F221854View->m_aCorners[2], fSize);
            vCorner2.Multiply(g_pUnk7F221854View->m_aCorners[1], fSize);
            vCorner3.Multiply(g_pUnk7F221854View->m_aCorners[3], fSize);
            pBatch->m_pPositions[iVertex].Add(vCorner0.AsVector3(), m_oPositions[i].AsVector3());
            pBatch->m_pPositions[iVertex1].Add(vCorner1.AsVector3(), m_oPositions[i].AsVector3());
            pBatch->m_pPositions[iVertex2].Add(vCorner2.AsVector3(), m_oPositions[i].AsVector3());
            pBatch->m_pPositions[iVertex3].Add(vCorner3.AsVector3(), m_oPositions[i].AsVector3());
            i++;
        }
        uiVertices = AParticleQuadBatch::GetQuadVertices(iSize);
        pBatch->Advance(uiVertices, pBatch->WriteQuadIndices(iSize));
    } while (!iDone);
}
```
