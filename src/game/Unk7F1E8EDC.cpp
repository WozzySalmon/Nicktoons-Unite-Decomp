// Unit 0x7F1E8EDC-0x7F1E939C: a particle laid on the ground under a point,
// TUnk7F1E8F14 (include/game/TUnk7F1E8F14.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "game/TUnk7F1E8F14.h"
#include "game/AParticle.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F063540.h"

extern const TFLOAT g_fTwoPi __asm__("lbl_801984D0");

TUnk7F1E8F14::TUnk7F1E8F14(const TVector4 &a_rcColour, TFLOAT a_fRange, TFLOAT a_fSpinSpeed)
{
    m_pParticle = TNULL;
    Unk7F1E8F20(a_rcColour, a_fRange, a_fSpinSpeed);
}

TUnk7F1E8F14::TUnk7F1E8F14()
{
    m_pParticle = TNULL;
}

void TUnk7F1E8F14::Unk7F1E8F20(const TVector4 &a_rcColour, TFLOAT a_fRange, TFLOAT a_fSpinSpeed)
{
    m_fRange = a_fRange;
    m_fSpinSpeed = a_fSpinSpeed;
    m_vColour = a_rcColour;
}

void TUnk7F1E8F14::Unk7F1E8F50(AParticle *a_pParticle)
{
    m_pParticle = a_pParticle;
    a_pParticle->m_pUnk6C = &m_oMatrix;
    m_oMatrix = TMatrix44::IDENTITY;
    m_fAngle = 0.0f;
}

void TUnk7F1E8F14::Unk7F1E8FDC()
{
    m_pParticle->Reset();
    m_pParticle = TNULL;
}

void TUnk7F1E8F14::Unk7F1E9014(TFLOAT a_fDeltaTime)
{
    m_fAngle = a_fDeltaTime * m_fSpinSpeed + m_fAngle;
    TFLOAT fTwoPi = g_fTwoPi;
    if (!(fTwoPi > m_fAngle)) {
        do
            m_fAngle -= fTwoPi;
        while (fTwoPi <= m_fAngle);
    }
    if (!(m_fAngle >= 0.0f)) {
        do
            m_fAngle += g_fTwoPi;
        while (m_fAngle < 0.0f);
    }
}

void TUnk7F1E8F14::Unk7F1E907C(const TVector4 &a_rcPosition, TFLOAT a_fDeltaTime)
{
    Unk7F1E9014(a_fDeltaTime);
    Unk7F1E90B8(a_rcPosition);
}

void TUnk7F1E8F14::Unk7F1E90B8(const TVector4 &a_rcPosition)
{
    TFLOAT fAlpha = 0.0f;
    TUnk7F063540Hits oHits;
    TFLOAT fDistance = m_fRange;
    oHits.m_iCount = 0;
    for (TINT j = 0; j < 0x100; j++) {
        TUnk7F0649Hit *pHitData = &oHits.m_aHits[j];
        pHitData->m_iUnk0 = 0;
        pHitData->m_iUnk4 = -1;
        pHitData->m_iUnk8 = -1;
        pHitData->m_fUnkC = -1.0f;
        pHitData->m_iUnk10 = 0;
    }
    TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
        a_rcPosition, TVector4::VEC_POSY, fDistance, &oHits, TNULL, TNULL, 1, -0xB1, 0x27);
    if (pHit != TNULL) {
        TUnk7F0649Iterator oCur;
        TUnk7F0649Iterator oEnd;
        Unk7F0649E0(&oCur, &oHits);
        Unk7F0649F4(&oEnd, &oHits);
        TBOOL bHit = oCur.m_iUnk0 != oEnd.m_iUnk0 || oCur.m_pUnk4 != oEnd.m_pUnk4;
        if (bHit) {
            TVector4 vGround = a_rcPosition + TVector4::VEC_POSY * fDistance;
            vGround.y += -0.04f;
            m_pParticle->m_vUnk10 = vGround;
            TUnk7F0649Hit *pHitData = &((TUnk7F063540Hits *)oCur.m_pUnk4)->m_aHits[oCur.m_iUnk0];
            TVector4 vNormal = Unk7F067D3C(pHitData);
            if (TMath::Abs(vNormal.Unk7F299154(TVector4::VEC_POSZ)) < 0.9f) {
                m_oMatrix.Unk7F2933F8(vNormal, TVector4::VEC_POSZ);
                m_oMatrix.Unk7F293358(m_fAngle);
                fAlpha = 1.0f - fDistance / m_fRange;
            }
        }
    }
    m_pParticle->m_uiColour = ((TINT)(m_vColour.x * 255.0f) << 24) | ((TINT)(m_vColour.y * 255.0f) << 16) |
                              ((TINT)(m_vColour.z * 255.0f) << 8) | (TINT)(m_vColour.w * fAlpha * 255.0f);
}

void TUnk7F1E8F14::Unk7F1E9388(TFLOAT a_fAlpha)
{
    m_vColour.w = a_fAlpha;
}

TVector4 *TUnk7F1E8F14::Unk7F1E9390()
{
    return &m_pParticle->m_vUnk10;
}

// Left out by the original linker: only its constant is left.
TSTRIPPED TFLOAT TUnk7F1E8F14_UnkStripped()
{
    return -1.0f;
}
