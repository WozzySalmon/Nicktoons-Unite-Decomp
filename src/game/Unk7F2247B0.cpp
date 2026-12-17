#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F2247B0.h"
#include "game/ARandom.h"

TUnk7F2247B0::TUnk7F2247B0()
    : m_oFrames(4, 10), m_oFrameTimes(4, 10)
{
    m_fUnk60 = 0.2f;
    m_fUnk90 = 2.0f;
    m_fFrameRate = 0.5f;
}

TUnk7F2247B0::~TUnk7F2247B0() {}

// Gives every particle a random place round the emitter (lower the faster
// they age), a random age, frame and frame time.
void TUnk7F2247B0::Unk12()
{
    TFLOAT fLifeTime = 1.0f / m_fUnk60;
    TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
    TRandom *pRandom = &rRandom;
    for (TUINT i = 0; i < m_uiCount; i++) {
        m_oPositions[i] = m_vUnk10;
        m_oPositions[i].x += pRandom->GetFloatSigned() * m_fUnk90;
        m_oPositions[i].z += pRandom->GetFloatSigned() * m_fUnk90;
        m_oPositions[i].y -= pRandom->GetFloat() * (fLifeTime * 6.0f);
        m_oAges[i] = pRandom->GetFloat();
        m_oFrames[i] = pRandom->GetInt(4);
        m_oFrameTimes[i] = pRandom->GetFloat();
    }
}

void TUnk7F2247B0::Reset()
{
    SetCount(0);
}

void TUnk7F2247B0::SetCount(TINT a_iCount)
{
    TUnk7F2220F8::SetCount(a_iCount);
    if (!m_oFrames.SetCount(m_uiCount))
        m_uiCount = m_oFrames.GetCapacity();
    if (!m_oFrameTimes.SetCount(m_uiCount))
        m_uiCount = m_oFrameTimes.GetCapacity();
    if (m_uiUnk2 > m_uiCount)
        m_uiUnk2 = m_uiCount;
}

// Writes one quad per particle into the render batches, its texture
// coordinates blended towards the next corner's by the frame time.
void TUnk7F2247B0::Unk15()
{
    if (m_uiUnk2 == 0)
        return;
    TUINT uiBytesLeft = (m_uiUnk2 & 0x3FFF) << 2;
    TUINT i = 0;
    TINT iDone = 0;
    do {
        TUnk7F221854Batch *pBatch = Unk7F21E884(g_pUnk7F221854View, uiBytesLeft, Unk7F2220B4(1), m_iUnk24);
        if (!pBatch) {
            iDone = 1;
            continue;
        }
        TINT iQuads = ((pBatch->m_pMesh->m_uiMaxVertices - pBatch->m_uiNumVertices) >> 2) & 0x3FFF;
        if (iQuads == 0)
            return;
        if (iQuads + (TINT)i >= (TINT)m_uiUnk2) {
            iQuads = m_uiUnk2 - i;
            iDone = 1;
        }
        TINT iBytes = iQuads * 4;
        uiBytesLeft = (TUINT16)(uiBytesLeft - (TUINT16)iBytes);
        if (iQuads > 0) {
            TINT iVertex = 0, iVertex1 = 1, iVertex2 = 2, iVertex3 = 3;
            TINT iRemaining = iQuads;
            do {
                GetFrameUVs(&pBatch->m_pUVs[iVertex1], &pBatch->m_pUVs[iVertex3], &pBatch->m_pUVs[iVertex], &pBatch->m_pUVs[iVertex2], 0, 0);
                TVector2 vFirst;
                vFirst = pBatch->m_pUVs[iVertex];
                pBatch->m_pUVs[iVertex].Lerp(pBatch->m_pUVs[iVertex], pBatch->m_pUVs[iVertex1], m_oFrameTimes[i]);
                pBatch->m_pUVs[iVertex1].Lerp(pBatch->m_pUVs[iVertex1], pBatch->m_pUVs[iVertex3], m_oFrameTimes[i]);
                pBatch->m_pUVs[iVertex3].Lerp(pBatch->m_pUVs[iVertex3], pBatch->m_pUVs[iVertex2], m_oFrameTimes[i]);
                pBatch->m_pUVs[iVertex2].Lerp(pBatch->m_pUVs[iVertex2], vFirst, m_oFrameTimes[i]);
                pBatch->m_pColours[iVertex] = m_oColours[i];
                pBatch->m_pColours[iVertex1] = m_oColours[i];
                pBatch->m_pColours[iVertex2] = m_oColours[i];
                pBatch->m_pColours[iVertex3] = m_oColours[i];
                TFLOAT fSize = (1.0f - m_oAges[i]) * (m_fUnk64 - m_fUnk68) + m_fUnk68;
                TVector4 vCorner0, vCorner1, vCorner2, vCorner3;
                vCorner0.Multiply(g_pUnk7F221854View->m_aCorners[0], fSize);
                vCorner1.Multiply(g_pUnk7F221854View->m_aCorners[2], fSize);
                vCorner2.Multiply(g_pUnk7F221854View->m_aCorners[1], fSize);
                vCorner3.Multiply(g_pUnk7F221854View->m_aCorners[3], fSize);
                TVector4 &rPos = m_oPositions[i];
                i++;
                pBatch->m_pPositions[iVertex].Set(vCorner0.x + rPos.x, vCorner0.y + rPos.y, vCorner0.z + rPos.z);
                pBatch->m_pPositions[iVertex1].x = vCorner1.x + rPos.x;
                pBatch->m_pPositions[iVertex1].y = vCorner1.y + rPos.y;
                pBatch->m_pPositions[iVertex1].z = vCorner1.z + rPos.z;
                pBatch->m_pPositions[iVertex2].Set(vCorner2.x + rPos.x, vCorner2.y + rPos.y, vCorner2.z + rPos.z);
                pBatch->m_pPositions[iVertex3].x = vCorner3.x + rPos.x;
                pBatch->m_pPositions[iVertex3].y = vCorner3.y + rPos.y;
                pBatch->m_pPositions[iVertex3].z = vCorner3.z + rPos.z;
                iVertex += 4;
                iVertex1 += 4;
                iVertex2 += 4;
                iVertex3 += 4;
            } while (--iRemaining != 0);
        }
        pBatch->Unk7F21BF6C(iBytes & 0xFFFC, pBatch->Unk7F21C12C(iQuads));
    } while (!iDone);
}

// Ages the particles (an old one starts again round the emitter), lifts them
// and moves them sideways at random, greys and fades them with age and steps
// their sprite frames. Always TTRUE.
TBOOL TUnk7F2247B0::Unk14(TFLOAT a_fDeltaTime)
{
    // FRAMEGAP: the original's frame has 8 unused bytes at 0x8 (the
    // conversions use 0x10) that no instruction touches; an unused 8-byte
    // local gives that (102 -> 88 off) but is not written. See
    // docs/prodg_notes.md "Frame gaps".
    TFLOAT fRise = a_fDeltaTime * 6.0f;
    TFLOAT fAge = a_fDeltaTime * m_fUnk60;
    TFLOAT fFrame = a_fDeltaTime * m_fFrameRate;
    TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
    TRandom *pRandom = &rRandom;
    for (TUINT i = 0; i < m_uiCount; i++) {
        m_oAges[i] -= fAge;
        TFLOAT &rAge = m_oAges[i];
        if (!(rAge > 0.0f)) {
            rAge = 1.0f - pRandom->GetFloat() * 0.5f;
            m_oPositions[i] = m_vUnk10;
            m_oPositions[i].x += pRandom->GetFloatSigned() * m_fUnk90;
            m_oPositions[i].z += pRandom->GetFloatSigned() * m_fUnk90;
        }
        m_oPositions[i].y -= fRise;
        m_oPositions[i].x += pRandom->GetFloatSigned() * a_fDeltaTime;
        m_oPositions[i].z += pRandom->GetFloatSigned() * a_fDeltaTime;
        TFLOAT fAgeNow = m_oAges[i];
        TFLOAT fGrey = fAgeNow * 0.25f;
        TFLOAT fLevel = fGrey + 0.15f;
        TFLOAT fAlpha;
        if (!(fAgeNow <= 0.7f))
            fAlpha = (0.3f - (1.0f - fAgeNow)) * 0.9166667f;
        else
            fAlpha = fGrey + 0.1f;
        TINT iGrey = fLevel * 255.0f;
        m_oColours[i] = (iGrey << 24) | (iGrey << 16) | (iGrey << 8) | (TINT)(fAlpha * 255.0f);
        m_oFrameTimes[i] += fFrame;
        if (!(m_oFrameTimes[i] <= 1.0f)) {
            m_oFrameTimes[i] -= 1.0f;
            m_oFrames[i]++;
            m_oFrames[i] &= 3;
        }
    }
    return TTRUE;
}
