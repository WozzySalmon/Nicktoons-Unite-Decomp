#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ASmokeParticles.h"
#include "game/ARandom.h"
#include "game/AParticleManager.h"

inline TBOOL ASmokeParticles::IsType(const TString8 &a_rName) { return a_rName.Compare("smoke_particles") == 0; }
inline AParticleSystemBase *ASmokeParticles::Create() { return new ASmokeParticles(); }
inline TINT ASmokeParticles::GetType() { return 10; }

ASmokeParticles::ASmokeParticles()
    : m_oFrames(4, 10), m_oFrameTimes(4, 10)
{
    m_fAgeSpeed = 0.2f;
    m_fSpawnRadius = 2.0f;
    m_fFrameRate = 0.5f;
}

ASmokeParticles::~ASmokeParticles() {}

// Gives every particle a random place round the emitter (lower the faster
// they age), a random age, frame and frame time.
void ASmokeParticles::InitParticles()
{
    TFLOAT fLifeTime = 1.0f / m_fAgeSpeed;
    TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
    TRandom *pRandom = &rRandom;
    for (TUINT i = 0; i < m_uiCount; i++) {
        m_oPositions[i] = m_vEmitPosition;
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
    if (m_uiRenderCount > m_uiCount)
        m_uiRenderCount = m_uiCount;
}

// Writes one quad per particle into the render batches, its texture
// coordinates blended towards the next corner's by the frame time.
void ASmokeParticles::Render()
{
    if (m_uiRenderCount == 0)
        return;
    TINT iSize;
    TINT iVertex;
    TUINT16 uiVerticesLeft = AParticleQuadBatch::GetQuadVertices(m_uiRenderCount);
    TINT iDone = 0;
    TUINT i = 0;
    TVector4 vCorner0, vCorner2, vCorner1, vCorner3;
    do {
        TINT iMin = GetDataSize(1);
        AParticleQuadBatch *pBatch = g_pParticleManagerView->GetBatch(uiVerticesLeft, iMin, m_pMaterial);
        if (!pBatch) {
            iDone = 1;
            continue;
        }
        TUINT16 uiVertices = pBatch->GetFreeVertices();
        iSize = uiVertices / 4;
        if (iSize == 0)
            return;
        if (iSize + (TINT)i >= (TINT)m_uiRenderCount) {
            iSize = m_uiRenderCount - i;
            iDone = 1;
        }
        uiVerticesLeft -= AParticleQuadBatch::GetQuadVertices(iSize);
        for (TINT j = 0; j < iSize; j++) {
            iVertex = j * 4;
            TINT iVertex1 = iVertex + 1;
            TINT iVertex2 = iVertex + 2;
            TINT iVertex3 = iVertex + 3;
            // DEADCODE: a guess, written in by the owner's decision (2026-12-25): the original worked
            // something out here that nothing uses. Shown by the GameCube and PS2 versions: the age is read
            // before the frame, the frame is compared with 1. That it is a turn by quarters, the
            // names and the factors are guesses; many other formulas match as well (tools/ps2/README.md).
            TFLOAT fPhase = m_oAges[i] * 4.0f + i;
            TUINT uiFrame = m_oFrames[i];
            if (uiFrame == 1)
                fPhase = (uiFrame - fPhase) * 0.25f;
            else
                fPhase = (uiFrame + fPhase) * 0.25f;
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
            TFLOAT fSize = (1.0f - m_oAges[i]) * (m_fStartSize - m_fEndSize) + m_fEndSize;
            vCorner0.Multiply(g_pParticleManagerView->m_vCornerBottomLeft, fSize);
            vCorner1.Multiply(g_pParticleManagerView->m_vCornerTopLeft, fSize);
            vCorner2.Multiply(g_pParticleManagerView->m_vCornerBottomRight, fSize);
            vCorner3.Multiply(g_pParticleManagerView->m_vCornerTopRight, fSize);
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

// Ages the particles (an old one starts again round the emitter), lifts them
// and moves them sideways at random, greys and fades them with age and steps
// their sprite frames. Always TTRUE.
TBOOL ASmokeParticles::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT fAge = a_fDeltaTime * m_fAgeSpeed;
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
            m_oPositions[i] = m_vEmitPosition;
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
