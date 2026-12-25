#include <new>
#include "toshi/TColor.h"
#include "toshi/TTextureFactory.h"
#include "game/ARandom.h"
#include "game/APagedParticles.h"
#include "toshi/TMath.h"
#include "game/AParticleManager.h"


extern "C" TFLOAT sinf(TFLOAT a_fValue);
extern "C" TFLOAT cosf(TFLOAT a_fValue);


// Makes the three arrays hold pages for m_uiCount particles; the count is cut
// to what the pool could supply.
inline void APagedParticles::AllocatePages()
{
    if (!m_oPositions.SetCount(m_uiCount))
        m_uiCount = m_oPositions.GetCapacity();
    if (!m_oAges.SetCount(m_uiCount))
        m_uiCount = m_oAges.GetCapacity();
    if (!m_oColours.SetCount(m_uiCount))
        m_uiCount = m_oColours.GetCapacity();
}

APagedParticles::APagedParticles()
    : m_oPositions(4, 10), m_oAges(4, 10), m_oColours(4, 10)
{
    m_uiCount = 0;
    APagedParticles::Reset();
}

APagedParticles::~APagedParticles() {}


void APagedParticles::SetCount(TINT a_iCount)
{
    TUINT16 uiCount = a_iCount;
    m_uiCount = uiCount;
    AllocatePages();
    if (m_uiRenderCount > m_uiCount)
        m_uiRenderCount = m_uiCount;
}

// Places every particle on a spiral around the emitter.
TBOOL APagedParticles::Update(TFLOAT a_fDeltaTime)
{
    for (TUINT i = 0; i < m_uiCount; i++) {
        m_oPositions[i] = m_vEmitPosition;
        TFLOAT fIndex = i;
        m_oPositions[i].y -= fIndex;
        m_oPositions[i].x += sinf(fIndex);
        m_oPositions[i].z += cosf(fIndex);
        m_oAges[i] = 0.8f;
        m_oColours[i] = Unk7F211480Colour(0.5f, 0.5f, 0.9f, 0.5f);
    }
    return TTRUE;
}


// Gives every particle a random age, the emitter position and a white colour.
void APagedParticles::InitParticles()
{
    AllocatePages();
    TRandom &rRandom = ARandom::ms_pSingleton->m_oRandom;
    for (TUINT i = 0; i < m_uiCount; i++) {
        m_oAges[i] = 1.0f - rRandom.GetFloat() * 0.3f;
        m_oPositions[i] = m_vEmitPosition;
        TUINT uiColour = 0xFFFFFFFF;
        m_oColours[i] = uiColour;
    }
}

void APagedParticles::Reset()
{
    SetCount(0);
    m_uiRenderCount = 0;
    m_fUnk60 = 0.2f;
    m_fUnk64 = 10.0f;
    m_fUnk68 = 2.0f;
    m_iUnk20 = 0;
}

// Writes one quad per particle into the render batches.
void APagedParticles::Render()
{
    if (m_uiRenderCount == 0)
        return;
    TINT iDone = 0;
    TUINT16 uiVerticesLeft = AParticleQuadBatch::GetQuadVertices(m_uiRenderCount);
    TUINT i = 0;
    TINT iFrame = 0;
    do {
        TINT iMin = GetDataSize(1);
        AParticleQuadBatch *pBatch = g_pParticleManagerView->GetBatch(uiVerticesLeft, iMin, m_pMaterial);
        if (!pBatch) {
            iDone = 1;
            continue;
        }
        TINT iSize = ((pBatch->m_pMesh->m_uiMaxVertices - pBatch->m_uiNumVertices) >> 2) & 0x3FFF;
        if (iSize == 0)
            return;
        if (iSize + (TINT)i >= (TINT)m_uiRenderCount) {
            iSize = m_uiRenderCount - i;
            iDone = 1;
        }
        uiVerticesLeft -= AParticleQuadBatch::GetQuadVertices(iSize);
        for (TINT j = 0; j < iSize; j++) {
            TINT iVertex = j * 4;
            TVector4 vCorner0, vCorner2, vCorner1, vCorner3;
            TINT iVertex1 = iVertex + 1;
            TINT iVertex2 = iVertex + 2;
            TINT iVertex3 = iVertex + 3;
            switch (m_iUnk20) {
            case 0:
                break;
            case 1:
                if (m_oAges[i] > 0.0f)
                    iFrame = (TUINT)(m_oAges[i] * 2.9f);
                else
                    iFrame = 0;
                break;
            case 2:
                iFrame = i & 3;
                break;
            case 3:
                if (m_oAges[i] > 0.0f)
                    iFrame = (TUINT)(m_oAges[i] * 15.9f);
                else
                    iFrame = 0;
                break;
            case 4: {
                // CONSTLOCAL: the constant pool has 10.0f before the step's 1.0f and
                // 4.0f, and the code loads it before the clamp; the name is a guess.
                TFLOAT fFrames = 10.0f;
                TFLOAT fStep = (1.0f - m_oAges[i]) * 4.0f;
                fStep = TMath::Min(1.0f, fStep);
                if (m_oAges[i] > 0.0f)
                    iFrame = (TUINT)(fStep * fFrames);
                else
                    iFrame = 10;
                break;
            }
            }
            GetFrameUVs(&pBatch->m_pUVs[iVertex1], &pBatch->m_pUVs[iVertex3], &pBatch->m_pUVs[iVertex], &pBatch->m_pUVs[iVertex2], iFrame, m_iUnk20);
            TUINT32 &rColour = m_oColours[i];
            pBatch->SetColour(iVertex, rColour);
            pBatch->SetColour(iVertex1, rColour);
            pBatch->SetColour(iVertex2, rColour);
            pBatch->SetColour(iVertex3, rColour);
            TFLOAT fSize = (1.0f - m_oAges[i]) * (m_fUnk64 - m_fUnk68) + m_fUnk68;
            vCorner0.Multiply(g_pParticleManagerView->m_vCornerBottomLeft, fSize);
            vCorner1.Multiply(g_pParticleManagerView->m_vCornerTopLeft, fSize);
            vCorner2.Multiply(g_pParticleManagerView->m_vCornerBottomRight, fSize);
            vCorner3.Multiply(g_pParticleManagerView->m_vCornerTopRight, fSize);
            TVector4 &rPos = m_oPositions[i];
            i++;
            pBatch->m_pPositions[iVertex].Add(vCorner0.AsVector3(), rPos.AsVector3());
            pBatch->m_pPositions[iVertex1].Add(vCorner1.AsVector3(), rPos.AsVector3());
            pBatch->m_pPositions[iVertex2].Add(vCorner2.AsVector3(), rPos.AsVector3());
            pBatch->m_pPositions[iVertex3].Add(vCorner3.AsVector3(), rPos.AsVector3());
        }
        pBatch->Advance(AParticleQuadBatch::GetQuadVertices(iSize), pBatch->WriteQuadIndices(iSize));
    } while (!iDone);
}
