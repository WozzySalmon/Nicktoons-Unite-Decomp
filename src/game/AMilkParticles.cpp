// Unit 0x7F2204E4-0x7F221854: the "milk_particles" effect, a splash particle
// system that also fades its quads along a curve between two corner sets.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/ASplashParticlesInline.h"
#include "toshi/TMath.h"
#include "game/AMilkParticles.h"
#include "game/AParticleManager.h"

inline TBOOL AMilkParticles::IsType(const TString8 &a_rName) { return a_rName.Compare("milk_particles") == 0; }
inline AParticleSystemBase *AMilkParticles::Create() { return new AMilkParticles(); }
inline TINT AMilkParticles::GetType() { return 10; }


AMilkParticles::AMilkParticles() : m_iCurved(0), m_iLastCount(0), m_fUnk1A0(-1.0f), m_oSpawnTimes(4, 10) {}

AMilkParticles::~AMilkParticles() {}

void AMilkParticles::InitParticles()
{
    m_iLastCount = 0;
    m_usMaxCount = m_uiCount = 0;
    CopyViewCorners();
    ASplashParticles::InitParticles();
}

void AMilkParticles::Reset()
{
    ASplashParticles::Reset();
}

void AMilkParticles::CopyViewCorners()
{
    m_vCornerAxis2 = g_pParticleManagerView->m_vCornerTopLeft;
    m_vCornerAxis0 = g_pParticleManagerView->m_vCornerBottomLeft;
    m_vCornerAxis3 = g_pParticleManagerView->m_vCornerTopRight;
    m_vCornerAxis1 = g_pParticleManagerView->m_vCornerBottomRight;
    m_vCornerAxis2.Normalise();
    m_vCornerAxis0.Normalise();
    m_vCornerAxis3.Normalise();
    m_vCornerAxis1.Normalise();
}

TVector4 AMilkParticles::GetCurvePosition(TFLOAT a_fTime, const TVector4 &a_rAxis, const TVector4 &a_rBase)
{
    if (a_fTime > m_fCurveTime)
        a_fTime = m_fCurveTime;
    TFLOAT fT = a_fTime / m_fCurveTime;
    TFLOAT fCurve = TMath::Lerp(m_fStartScale, m_fEndScale, fT);
    TVector4 vLerp;
    vLerp.Lerp4(m_vStartCurve, m_vEndCurve, fT);
    vLerp *= TMath::Abs(TVector4::DotProduct3(a_rAxis, vLerp));
    vLerp = vLerp * (fCurve - 1.0f);
    vLerp.Multiply(0.5f);
    TVector4 vResult = a_rBase + vLerp;
    return vResult;
}

void AMilkParticles::SetCount(TINT a_iCount)
{
    if (!m_oSpawnTimes.SetCount(a_iCount))
        m_uiCount = m_oSpawnTimes.GetCapacity();
    TUINT16 usCount = a_iCount;
    for (TINT i = 0; i < (TINT)m_oSpawnTimes.GetCapacity(); i++)
        m_oSpawnTimes[i] = 0.0f;
    ASplashParticles::SetCount(a_iCount);
    m_usMaxCount = usCount;
}

TBOOL AMilkParticles::Update(TFLOAT a_fDelta)
{
    TBOOL bResult = ASplashParticles::Update(a_fDelta);
    TINT iCount = m_uiCount - m_iLastCount;
    for (TINT i = 0; i < iCount; i++)
        m_oSpawnTimes[m_iLastCount + i] = a_fDelta;
    m_iLastCount = m_uiCount;
    return bResult;
}


// APagedParticles::Render with the corners moved along the curve.
void AMilkParticles::Render()
{
    if (m_uiRenderCount == 0)
        return;
    TINT iSize;
    TINT iDone = 0;
    TUINT16 uiVerticesLeft = AParticleQuadBatch::GetQuadVertices(m_uiRenderCount);
    TUINT i = 0;
    TINT iFrame = 0;
    TVector4 vCorner0, vCorner2, vCorner1, vCorner3;
    do {
        ASysMesh::LockBuffer oLock;
        TINT iMin = GetDataSize(1);
        AParticleQuadBatch *pBatch = g_pParticleManagerView->GetBatch(uiVerticesLeft, iMin, m_pMaterial);
        if (!pBatch) {
            iDone = 1;
            continue;
        }
        iSize = ((pBatch->m_pMesh->m_uiMaxVertices - pBatch->m_uiNumVertices) >> 2) & 0x3FFF;
        if (iSize == 0)
            return;
        if (iSize + (TINT)i >= (TINT)m_uiRenderCount) {
            iSize = m_uiRenderCount - i;
            iDone = 1;
        }
        uiVerticesLeft -= AParticleQuadBatch::GetQuadVertices(iSize);
        for (TINT j = 0; j < iSize; j++) {
            TINT iVertex = j * 4;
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
            TFLOAT fSize = (1.0f - m_oAges[i]) * (m_fStartSize - m_fEndSize) + m_fEndSize;
            vCorner0.Multiply(g_pParticleManagerView->m_vCornerBottomLeft, fSize);
            vCorner1.Multiply(g_pParticleManagerView->m_vCornerTopLeft, fSize);
            vCorner2.Multiply(g_pParticleManagerView->m_vCornerBottomRight, fSize);
            vCorner3.Multiply(g_pParticleManagerView->m_vCornerTopRight, fSize);
            if (m_iCurved != 0) {
                TFLOAT fTime = m_fTime - m_oSpawnTimes[i];
                vCorner0 = GetCurvePosition(fTime, m_vCornerAxis0, vCorner0);
                vCorner1 = GetCurvePosition(fTime, m_vCornerAxis2, vCorner1);
                vCorner2 = GetCurvePosition(fTime, m_vCornerAxis1, vCorner2);
                vCorner3 = GetCurvePosition(fTime, m_vCornerAxis1, vCorner3);
            }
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
