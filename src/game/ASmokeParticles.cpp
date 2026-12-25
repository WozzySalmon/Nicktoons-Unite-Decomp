#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ASmokeParticles.h"
#include "game/ARandom.h"

ASmokeParticles::ASmokeParticles()
    : m_oFrames(4, 10), m_oFrameTimes(4, 10)
{
    m_fUnk60 = 0.2f;
    m_fSpawnRadius = 2.0f;
    m_fFrameRate = 0.5f;
}

ASmokeParticles::~ASmokeParticles() {}

// Gives every particle a random place round the emitter (lower the faster
// they age), a random age, frame and frame time.
void ASmokeParticles::InitParticles()
{
    TFLOAT fLifeTime = 1.0f / m_fUnk60;
    TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
    TRandom *pRandom = &rRandom;
    for (TUINT i = 0; i < m_uiCount; i++) {
        m_oPositions[i] = m_vUnk10;
        m_oPositions[i].x += pRandom->GetFloatSigned() * m_fSpawnRadius;
        m_oPositions[i].z += pRandom->GetFloatSigned() * m_fSpawnRadius;
        m_oPositions[i].y -= pRandom->GetFloat() * 6.0f * fLifeTime;
        m_oAges[i] = pRandom->GetFloat();
        m_oFrames[i] = pRandom->GetInt(4);
        m_oFrameTimes[i] = pRandom->GetFloat();
    }
}

void ASmokeParticles::Reset()
{
    SetCount(0);
}

void ASmokeParticles::SetCount(TINT a_iCount)
{
    APagedParticles::SetCount(a_iCount);
    if (!m_oFrames.SetCount(m_uiCount))
        m_uiCount = m_oFrames.GetCapacity();
    if (!m_oFrameTimes.SetCount(m_uiCount))
        m_uiCount = m_oFrameTimes.GetCapacity();
    if (m_uiUnk2 > m_uiCount)
        m_uiUnk2 = m_uiCount;
}

// Writes one quad per particle into the render batches, its texture
// coordinates blended towards the next corner's by the frame time.
void ASmokeParticles::Render()
{
    if (m_uiUnk2 == 0)
        return;
    TUINT uiBytesLeft = (m_uiUnk2 & 0x3FFF) << 2;
    TINT iDone = 0;
    TUINT i = 0;
    do {
        TINT iSize = GetDataSize(1);
        AParticleQuadBatch *pBatch = GetBatch(g_pUnk7F221854View, uiBytesLeft, iSize, m_iUnk24);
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
        TINT iBytes = iSize * 4;
        uiBytesLeft = (TUINT16)(uiBytesLeft - (TUINT16)iBytes);
        if (iSize > 0) {
            TINT iVertex = 0;
            TINT iRemaining = iSize;
            do {
                TVector4 vCorner0, vCorner2, vCorner1, vCorner3;
                TINT iVertex1 = iVertex + 1;
                TINT iVertex2 = iVertex + 2;
                TINT iVertex3 = iVertex + 3;
                GetFrameUVs(&pBatch->m_pUVs[iVertex1], &pBatch->m_pUVs[iVertex3], &pBatch->m_pUVs[iVertex], &pBatch->m_pUVs[iVertex2], 0, 0);
                TVector2 vFirst = pBatch->m_pUVs[iVertex];
                pBatch->m_pUVs[iVertex].Lerp(pBatch->m_pUVs[iVertex1], m_oFrameTimes[i]);
                pBatch->m_pUVs[iVertex1].Lerp(pBatch->m_pUVs[iVertex3], m_oFrameTimes[i]);
                pBatch->m_pUVs[iVertex3].Lerp(pBatch->m_pUVs[iVertex2], m_oFrameTimes[i]);
                pBatch->m_pUVs[iVertex2].Lerp(vFirst, m_oFrameTimes[i]);
                pBatch->m_pColours[iVertex] = m_oColours[i];
                pBatch->m_pColours[iVertex1] = m_oColours[i];
                pBatch->m_pColours[iVertex2] = m_oColours[i];
                pBatch->m_pColours[iVertex3] = m_oColours[i];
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
                iVertex += 4;
            } while (--iRemaining != 0);
        }
        pBatch->Advance(iBytes & 0xFFFC, pBatch->WriteQuadIndices(iSize));
    } while (!iDone);
}

// Ages the particles (an old one starts again round the emitter), lifts them
// and moves them sideways at random, greys and fades them with age and steps
// their sprite frames. Always TTRUE.
TBOOL ASmokeParticles::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT fAge = a_fDeltaTime * m_fUnk60;
    TFLOAT fFrame = a_fDeltaTime * m_fFrameRate;
    TFLOAT fRise = a_fDeltaTime * 6.0f;
    // DEADSTORE: nothing reads this 0.0f. The match shows it, and the constants'
    // order (6.0f, then 0.0f) that it comes after fRise. That the variable is
    // fAlpha is a guess: fGrey, fLevel and fAgeNow match as well.
    TFLOAT fAlpha = 0.0f;
    TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
    TRandom *pRandom = &rRandom;
    for (TUINT i = 0; i < m_uiCount; i++) {
        m_oAges[i] -= fAge;
        TFLOAT &rAge = m_oAges[i];
        if (rAge <= 0.0f) {
            rAge = 1.0f - pRandom->GetFloat() * 0.5f;
            m_oPositions[i] = m_vUnk10;
            m_oPositions[i].x += pRandom->GetFloatSigned() * m_fSpawnRadius;
            m_oPositions[i].z += pRandom->GetFloatSigned() * m_fSpawnRadius;
        }
        m_oPositions[i].y -= fRise;
        m_oPositions[i].x += pRandom->GetFloatSigned() * a_fDeltaTime;
        m_oPositions[i].z += pRandom->GetFloatSigned() * a_fDeltaTime;
        TFLOAT fAgeNow = m_oAges[i];
        TFLOAT fGrey = fAgeNow * 0.25f;
        TFLOAT fLevel = fGrey + 0.15f;
        if (fAgeNow > 0.7f) {
            fAlpha = 0.3f - (1.0f - fAgeNow);
            fAlpha *= 0.9166667f;
        } else
            fAlpha = fGrey + 0.1f;
        TINT iGrey = fLevel * 255.0f;
        m_oColours[i] = (iGrey << 24) | (iGrey << 16) | (iGrey << 8) | (TINT)(fAlpha * 255.0f);
        m_oFrameTimes[i] += fFrame;
        if (m_oFrameTimes[i] > 1.0f) {
            m_oFrameTimes[i] -= 1.0f;
            m_oFrames[i]++;
            m_oFrames[i] &= 3;
        }
    }
    return TTRUE;
}
