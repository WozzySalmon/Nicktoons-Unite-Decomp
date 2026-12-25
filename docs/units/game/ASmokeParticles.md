# Unit notes: `game/ASmokeParticles.cpp`

Everything in the unit matches except `Render`. (The unit's older notes are in
[`docs/archive/unit_notes.md`](../../archive/unit_notes.md).)

## Render: matches with unused code whose exact wording can't be known

The source below is exact on the GameCube (342 of 342 instructions, same constants) and in the
PS2 version of the game (417 of 417, [`tools/ps2`](../../../tools/ps2/README.md)), but five of
its lines are a stand-in: something was worked out from the particle and its result
was never used, so both compilers threw it away.

The two versions left different traces of it, and the PS2's say more. Astra's 690
GameCube-exact versions of 2026-12-24 (a next frame with `% 4`, turned corner offsets) have
neither of the last two points below; none of those kinds is exact on the PS2. What the
original had, in this order:

1. The particle's age (`m_oAges[i]`), read before the frame (both versions: the order of the
   addresses set up before the loop).
2. After `iVertex = j * 4` and before the frame is read: `i` turned into a float. The PS2 has no
   instruction for an unsigned number, so it tests the sign bit with a branch, which leaves no
   instruction once its two sides are gone. Without it the frame's code starts in another order
   (PS2: 8 differ).
3. The frame, `m_oFrames[i]`, in a `TUINT` of its own, and a test `== 1` on it (GameCube:
   `cmpwi r0,1`; PS2: `li a1,1`, which rules out `< 2` and `> 1`).
4. A second use of the frame in one of the test's arms, again as a float: that puts the PS2's frame
   value in v0 (without it: 13 differ). A test `uiFrame < 0` does the same, but is less likely.

480 of 20,520 short versions of that shape are exact on both, with different meanings (what is
added, the arms, the factors), so by the project's rule (CLAUDE.md, `DEADCODE`) none of them is
written without the owner's decision.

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
