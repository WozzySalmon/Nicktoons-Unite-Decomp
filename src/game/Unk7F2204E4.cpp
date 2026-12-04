// Unit 0x7F2204E4-0x7F221854: the "milk_particles" effect, a splash particle
// system that also fades its quads along a curve between two corner sets.
#include <new>
#include "game/TUnk7F226548.h"
#include "toshi/TMath.h"
#include "toshi/TTextureFactory.h"

// The effect (constructor fn_7F2204E4, vtable lbl_800A57A8, 0x1C0 bytes).
class TUnk7F2204E4 : public TUnk7F226548 {
public:
    TUnk7F2204E4();
    virtual ~TUnk7F2204E4();

    virtual void SetCapacity(TINT a_iCount);       // slot 5
    virtual void Unk11();                          // slot 11
    virtual void Unk12();                          // slot 12
    virtual TBOOL Unk13(TFLOAT a_fDelta);          // slot 13
    virtual void Unk14();                          // slot 14
    virtual TBOOL IsType(const TString8 &a_rName) { return a_rName.Compare("milk_particles") == 0; } // slot 15
    virtual TUnk7F221854 *Create() { return new TUnk7F2204E4(); }          // slot 16
    virtual TINT GetType() { return 10; }                                  // slot 17

    // Copies the view's four corner vectors and normalises them.
    void Unk7F2208CC();
    // Moves a_rBase along the curve at a_fTime (clamped to m_fUnk140).
    TVector4 Unk7F2209B8(const TVector4 &a_rAxis, const TVector4 &a_rBase, TFLOAT a_fTime);

    TVector4 m_vUnk120;      // 0x120
    TVector4 m_vUnk130;      // 0x130
    TFLOAT m_fUnk140;        // 0x140
    TFLOAT m_fUnk144;        // 0x144
    TFLOAT m_fUnk148;        // 0x148
    TINT m_iUnk14C;          // 0x14C
    TINT m_iUnk150;          // 0x150
    TUINT8 m_aUnk154[0xC];   // 0x154
    TVector4 m_vUnk160;      // 0x160
    TVector4 m_vUnk170;      // 0x170
    TVector4 m_vUnk180;      // 0x180
    TVector4 m_vUnk190;      // 0x190
    TFLOAT m_fUnk1A0;        // 0x1A0
    TUnkFloatPages m_oUnk1A4; // 0x1A4
    TUINT8 m_aUnk1B4[0xC];   // 0x1B4
};

TUnk7F2204E4::TUnk7F2204E4() : m_iUnk14C(0), m_iUnk150(0), m_fUnk1A0(-1.0f), m_oUnk1A4(4, 10) {}

TUnk7F2204E4::~TUnk7F2204E4() {}

void TUnk7F2204E4::Unk11()
{
    m_usUnkCC = 0;
    m_iUnk150 = 0;
    m_usCount = 0;
    Unk7F2208CC();
    TUnk7F226548::Unk11();
}

void TUnk7F2204E4::Unk12()
{
    TUnk7F226548::Unk12();
}

void TUnk7F2204E4::Unk7F2208CC()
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

TVector4 TUnk7F2204E4::Unk7F2209B8(const TVector4 &a_rAxis, const TVector4 &a_rBase, TFLOAT a_fTime)
{
    if (!(a_fTime <= m_fUnk140))
        a_fTime = m_fUnk140;
    TFLOAT fT = a_fTime / m_fUnk140;
    TFLOAT fCurve = TMath::Lerp(m_fUnk144, m_fUnk148, fT);
    TVector4 vLerp;
    vLerp.Lerp4(m_vUnk120, m_vUnk130, fT);
    vLerp.Multiply(TMath::Abs(a_rAxis.Unk7F299154(vLerp)));
    TVector4 vTmp;
    vTmp.Multiply(vLerp, fCurve - 1.0f);
    vLerp = vTmp;
    vLerp.Multiply(0.5f);
    TVector4 vResult;
    vResult.x = a_rBase.x + vLerp.x;
    vResult.y = a_rBase.y + vLerp.y;
    vResult.z = a_rBase.z + vLerp.z;
    vResult.w = a_rBase.w;
    return vResult;
}

void TUnk7F2204E4::SetCapacity(TINT a_iCount)
{
    if (!m_oUnk1A4.SetCount(a_iCount))
        m_usCount = m_oUnk1A4.GetCapacity();
    for (TINT i = 0; i < (TINT)m_oUnk1A4.GetCapacity(); i++)
        m_oUnk1A4.At(i) = 0.0f;
    TUnk7F226548::SetCapacity(a_iCount);
    m_usUnkCC = a_iCount;
}

TBOOL TUnk7F2204E4::Unk13(TFLOAT a_fDelta)
{
    TBOOL bResult = TUnk7F226548::Unk13(a_fDelta);
    TINT iCount = m_usCount - m_iUnk150;
    for (TINT i = 0; i < iCount; i++)
        m_oUnk1A4.At(m_iUnk150 + i) = a_fDelta;
    m_iUnk150 = m_usCount;
    return bResult;
}

void TUnk7F2204E4::Unk14()
{
    if (m_usUnk2 == 0)
        return;
    TUINT uiBytesLeft = (m_usUnk2 & 0x3FFF) << 2;
    TUINT i = 0;
    TINT iFrame = 0;
    TINT iDone = 0;
    do {
        TUnk7F221854Batch *pBatch = Unk7F21E884(g_pUnk7F221854View, uiBytesLeft, Unk1(1), m_iUnk24);
        if (!pBatch) {
            iDone = 1;
            continue;
        }
        TINT iQuads = ((pBatch->m_pMesh->m_uiMaxVertices - pBatch->m_uiNumVertices) >> 2) & 0x3FFF;
        if (iQuads == 0)
            return;
        if (iQuads + (TINT)i >= (TINT)m_usUnk2) {
            iQuads = m_usUnk2 - i;
            iDone = 1;
        }
        TINT iBytes = iQuads * 4;
        uiBytesLeft = (TUINT16)(uiBytesLeft - (TUINT16)iBytes);
        if (iQuads > 0) {
            TINT iVertex = 0, iVertex1 = 1, iVertex2 = 2, iVertex3 = 3;
            TINT iRemaining = iQuads;
            do {
                TINT iMode = m_iUnk20;
                switch (iMode) {
                case 0:
                    break;
                case 1:
                    if (!(m_oAges.At(i) <= 0.0f))
                        iFrame = (TUINT)(m_oAges.At(i) * 2.9f);
                    else
                        iFrame = 0;
                    break;
                case 2:
                    iFrame = i & 3;
                    break;
                case 3:
                    if (!(m_oAges.At(i) <= 0.0f))
                        iFrame = (TUINT)(m_oAges.At(i) * 15.9f);
                    else
                        iFrame = 0;
                    break;
                case 4: {
                    TFLOAT fOne = 1.0f;
                    TFLOAT fStep = (1.0f - m_oAges.At(i)) * 4.0f;
                    const TFLOAT *pMin = &fOne;
                    if (!(fOne <= fStep))
                        pMin = &fStep;
                    fStep = *pMin;
                    if (!(m_oAges.At(i) <= 0.0f))
                        iFrame = (TUINT)(fStep * 10.0f);
                    else
                        iFrame = 10;
                    break;
                }
                }
                GetFrameUVs(&pBatch->m_pUVs[iVertex1], &pBatch->m_pUVs[iVertex3], &pBatch->m_pUVs[iVertex], &pBatch->m_pUVs[iVertex2], iFrame, iMode);
                TUINT uiColour = m_oColours.At(i);
                pBatch->m_pColours[iVertex] = uiColour;
                pBatch->m_pColours[iVertex1] = uiColour;
                pBatch->m_pColours[iVertex2] = uiColour;
                pBatch->m_pColours[iVertex3] = uiColour;
                TFLOAT fSize = (1.0f - m_oAges.At(i)) * (m_fUnk64 - m_fUnk68) + m_fUnk68;
                TVector4 vCorner0, vCorner1, vCorner2, vCorner3;
                vCorner0.Multiply(g_pUnk7F221854View->m_aCorners[0], fSize);
                vCorner1.Multiply(g_pUnk7F221854View->m_aCorners[2], fSize);
                vCorner2.Multiply(g_pUnk7F221854View->m_aCorners[1], fSize);
                vCorner3.Multiply(g_pUnk7F221854View->m_aCorners[3], fSize);
                if (m_iUnk14C != 0) {
                    TFLOAT fTime = m_fUnkE8 - m_oUnk1A4.At(i);
                    vCorner0 = Unk7F2209B8(m_vUnk170, vCorner0, fTime);
                    vCorner1 = Unk7F2209B8(m_vUnk160, vCorner1, fTime);
                    vCorner2 = Unk7F2209B8(m_vUnk190, vCorner2, fTime);
                    vCorner3 = Unk7F2209B8(m_vUnk190, vCorner3, fTime);
                }
                TVector4 &rPos = m_oPositions.At(i);
                i++;
                pBatch->m_pPositions[iVertex].x = vCorner0.x + rPos.x;
                pBatch->m_pPositions[iVertex].y = vCorner0.y + rPos.y;
                pBatch->m_pPositions[iVertex].z = vCorner0.z + rPos.z;
                pBatch->m_pPositions[iVertex1].x = vCorner1.x + rPos.x;
                pBatch->m_pPositions[iVertex1].y = vCorner1.y + rPos.y;
                pBatch->m_pPositions[iVertex1].z = vCorner1.z + rPos.z;
                pBatch->m_pPositions[iVertex2].x = vCorner2.x + rPos.x;
                pBatch->m_pPositions[iVertex2].y = vCorner2.y + rPos.y;
                pBatch->m_pPositions[iVertex2].z = vCorner2.z + rPos.z;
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
