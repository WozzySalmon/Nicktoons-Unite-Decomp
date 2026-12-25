# Unit notes: `game/ASmokeParticles.cpp`

Everything in the unit matches except `Render`. (The unit's older notes are in
[`docs/archive/unit_notes.md`](../../archive/unit_notes.md).)

## Render: matches with unused code that can't be told apart

The source below is exact (342 of 342 instructions, same constants), but two of
its lines are a stand-in. The original read `m_oFrames[i]`, compared it with 1
(`cmpwi r0,1`) and used nothing of it, right before
`GetFrameUVs(..., 0, 0)`. Something was worked out there from the particle's
frame, and its result was never used. Astra (gpt-6.3) found 690 exact versions
on 2026-12-24, in at least two different families:

- the next frame, with one arm from the age: `iFrame = m_oFrames[i] == 1 ? iFrame :
  (m_oFrames[i] + 1) % 4`; the tests `== 1`, `< 2`, `> 1`, the steps 1, 2, 3
  and several factors (2.9f, 3.9f) all match;
- three corner offsets turned by the frame: `if (iFrame != 1) { a1 = (iFrame + 1) % 4;
  a2 = (iFrame + 2) % 4; a3 = (iFrame + 3) % 4; }`, with a reference to
  `m_oAges` taken at the loop's start.

By the project's rule (CLAUDE.md, `DEADCODE`) none of them is written. No version
that uses the result matched. What is certain:

- The shape is AMilkParticles' `Render`. Outside: `uiVerticesLeft`, `iDone`, `i` in that
  order.
- The unused code had a signed `% 4`: its rounding step reads the
  variable again, so the compiler's early clean-up can't remove it. With `& 3` it
  goes too early, the loop is shorter, and `1.0f` moves out of the loop.
- `m_oAges` was read before `m_oFrames` in the loop (the order of the two
  addresses in the frame).

The source in the repo is still an older shape (76%): the right shape without the
two lines scores lower in objdiff, because an address and a constant move.

```cpp
void ASmokeParticles::Render()
{
    if (m_uiUnk2 == 0)
        return;
    TINT iSize;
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
        iSize = ((pBatch->m_pMesh->m_uiMaxVertices - pBatch->m_uiNumVertices) >> 2) & 0x3FFF;
        if (iSize == 0)
            return;
        if (iSize + (TINT)i >= (TINT)m_uiUnk2) {
            iSize = m_uiUnk2 - i;
            iDone = 1;
        }
        uiVerticesLeft -= AParticleQuadBatch::GetQuadVertices(iSize);
        for (TINT j = 0; j < iSize; j++) {
            TINT iVertex = j * 4;
            TINT iVertex1 = iVertex + 1;
            TINT iVertex2 = iVertex + 2;
            TINT iVertex3 = iVertex + 3;
            // The next two lines are a stand-in: nothing uses iFrame.
            TUINT8 iFrame = m_oAges[i] * 3.9f;
            iFrame = m_oFrames[i] == 1 ? iFrame : (m_oFrames[i] + 1) % 4;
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
        pBatch->Advance(AParticleQuadBatch::GetQuadVertices(iSize), pBatch->WriteQuadIndices(iSize));
    } while (!iDone);
}
```
