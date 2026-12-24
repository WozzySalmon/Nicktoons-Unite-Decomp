// Unit 0x7F2204E4-0x7F221854: the "milk_particles" effect, a splash particle
// system that also fades its quads along a curve between two corner sets.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/ASplashParticlesInline.h"
#include "toshi/TMath.h"

// The effect (constructor fn_7F2204E4, vtable lbl_800A57A8, 0x1C0 bytes).
class AMilkParticles : public ASplashParticles {
public:
    AMilkParticles();
    virtual ~AMilkParticles();

    virtual void SetCapacity(TINT a_iCount);       // slot 5
    virtual void InitParticles();                          // slot 11
    virtual void Reset();                          // slot 12
    virtual TBOOL Update(TFLOAT a_fDelta);          // slot 13
    virtual void Render();                          // slot 14
    virtual TBOOL IsType(const TString8 &a_rName) { return a_rName.Compare("milk_particles") == 0; } // slot 15
    virtual AParticleSystemBase *Create() { return new AMilkParticles(); }          // slot 16
    virtual TINT GetType() { return 10; }                                  // slot 17

    // Copies the view's four corner vectors and normalises them.
    void CopyViewCorners();
    // Moves a_rBase along the curve at a_fTime (clamped to m_fUnk140).
    TVector4 GetCurvePosition(TFLOAT a_fTime, const TVector4 &a_rAxis, const TVector4 &a_rBase);

    TVector4 m_vUnk120;      // 0x120
    TVector4 m_vUnk130;      // 0x130
    TFLOAT m_fUnk140;        // 0x140
    TFLOAT m_fUnk144;        // 0x144
    TFLOAT m_fUnk148;        // 0x148
    TINT m_iUnk14C;          // 0x14C
    TINT m_iLastCount;          // 0x150
    TUINT8 m_aUnk154[0xC];   // 0x154
    TVector4 m_vUnk160;      // 0x160
    TVector4 m_vUnk170;      // 0x170
    TVector4 m_vUnk180;      // 0x180
    TVector4 m_vUnk190;      // 0x190
    TFLOAT m_fUnk1A0;        // 0x1A0
    TUnkFloatPages m_oSpawnTimes; // 0x1A4
    TUINT8 m_aUnk1B4[0xC];   // 0x1B4
};

AMilkParticles::AMilkParticles() : m_iUnk14C(0), m_iLastCount(0), m_fUnk1A0(-1.0f), m_oSpawnTimes(4, 10) {}

AMilkParticles::~AMilkParticles() {}

void AMilkParticles::InitParticles()
{
    m_iLastCount = 0;
    m_usMaxCount = m_usCount = 0;
    CopyViewCorners();
    ASplashParticles::InitParticles();
}

void AMilkParticles::Reset()
{
    ASplashParticles::Reset();
}

void AMilkParticles::CopyViewCorners()
{
    m_vUnk160 = g_pUnk7F221854View->m_aCorners[2];
    m_vUnk170 = g_pUnk7F221854View->m_aCorners[0];
    m_vUnk180 = g_pUnk7F221854View->m_aCorners[3];
    m_vUnk190 = g_pUnk7F221854View->m_aCorners[1];
    m_vUnk160.Normalise();
    m_vUnk170.Normalise();
    m_vUnk180.Normalise();
    m_vUnk190.Normalise();
}

TVector4 AMilkParticles::GetCurvePosition(TFLOAT a_fTime, const TVector4 &a_rAxis, const TVector4 &a_rBase)
{
    if (a_fTime > m_fUnk140)
        a_fTime = m_fUnk140;
    TFLOAT fT = a_fTime / m_fUnk140;
    TFLOAT fCurve = TMath::Lerp(m_fUnk144, m_fUnk148, fT);
    TVector4 vLerp;
    vLerp.Lerp4(m_vUnk120, m_vUnk130, fT);
    vLerp *= TMath::Abs(TVector4::DotProduct3(a_rAxis, vLerp));
    vLerp = vLerp * (fCurve - 1.0f);
    vLerp.Multiply(0.5f);
    TVector4 vResult = a_rBase + vLerp;
    return vResult;
}

void AMilkParticles::SetCapacity(TINT a_iCount)
{
    if (!m_oSpawnTimes.SetCount(a_iCount))
        m_usCount = m_oSpawnTimes.GetCapacity();
    TUINT16 usCount = a_iCount;
    for (TINT i = 0; i < (TINT)m_oSpawnTimes.GetCapacity(); i++)
        m_oSpawnTimes[i] = 0.0f;
    ASplashParticles::SetCapacity(a_iCount);
    m_usMaxCount = usCount;
}

TBOOL AMilkParticles::Update(TFLOAT a_fDelta)
{
    TBOOL bResult = ASplashParticles::Update(a_fDelta);
    TINT iCount = m_usCount - m_iLastCount;
    for (TINT i = 0; i < iCount; i++)
        m_oSpawnTimes[m_iLastCount + i] = a_fDelta;
    m_iLastCount = m_usCount;
    return bResult;
}


// APagedParticles::Unk15 with the corners moved along the curve.
void AMilkParticles::Render()
{
    if (m_usUnk2 == 0)
        return;
    TINT iSize;
    TINT iDone = 0;
    TUINT16 uiVerticesLeft = AParticleQuadBatch::GetQuadVertices(m_usUnk2);
    TUINT i = 0;
    TINT iFrame = 0;
    TVector4 vCorner0, vCorner2, vCorner1, vCorner3;
    do {
        ASysMesh::LockBuffer oLock;
        TINT iMin = GetDataSize(1);
        AParticleQuadBatch *pBatch = GetBatch(g_pUnk7F221854View, uiVerticesLeft, iMin, m_iUnk24);
        if (!pBatch) {
            iDone = 1;
            continue;
        }
        iSize = ((pBatch->m_pMesh->m_uiMaxVertices - pBatch->m_uiNumVertices) >> 2) & 0x3FFF;
        if (iSize == 0)
            return;
        if (iSize + (TINT)i >= (TINT)m_usUnk2) {
            iSize = m_usUnk2 - i;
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
            TFLOAT fSize = (1.0f - m_oAges[i]) * (m_fUnk64 - m_fUnk68) + m_fUnk68;
            vCorner0.Multiply(g_pUnk7F221854View->m_aCorners[0], fSize);
            vCorner1.Multiply(g_pUnk7F221854View->m_aCorners[2], fSize);
            vCorner2.Multiply(g_pUnk7F221854View->m_aCorners[1], fSize);
            vCorner3.Multiply(g_pUnk7F221854View->m_aCorners[3], fSize);
            if (m_iUnk14C != 0) {
                TFLOAT fTime = m_fTime - m_oSpawnTimes[i];
                vCorner0 = GetCurvePosition(fTime, m_vUnk170, vCorner0);
                vCorner1 = GetCurvePosition(fTime, m_vUnk160, vCorner1);
                vCorner2 = GetCurvePosition(fTime, m_vUnk190, vCorner2);
                vCorner3 = GetCurvePosition(fTime, m_vUnk190, vCorner3);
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
