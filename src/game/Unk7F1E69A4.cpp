// game/Unk7F1E69A4.cpp (0x7F1E69A4-0x7F1E6C70): the missile's helper
// TUnk7F1E6BEC (include/game/TUnk7F1E6BEC.h). The value animators after it
// are in game/Unk7F1E6C70.cpp.

#pragma implementation "TUnk7F1E6BEC.h"
#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F1E6BEC.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticleEmitter.h"
#include "game/AParticle.h"

TUnk7F1E6BEC::TUnk7F1E6BEC(void *a_pEntity, TINT a_iUnk2, void *a_pUnk1, void *a_pUnk2, TINT a_iUnk3,
                           TFLOAT a_fUnk)
    : m_oUnk00(a_iUnk3, *(const TPString8 *)a_pUnk2, a_fUnk)
{
    m_pOwnerA0 = a_pEntity;
    m_iUnkA4 = a_iUnk2;
    m_strUnkA8 = *(const TPString8 *)a_pUnk1;
    m_pEffectAC = TNULL;
}

void TUnk7F1E6BEC::Unk7F1E6A30(TINT a_iFlags)
{
    m_pOwnerA0 = (void *)a_iFlags;
}

void TUnk7F1E6BEC::Unk7F1E6A38(const TVector4 &a_rPos, TINT a_iUnk, TFLOAT a_fUnk)
{
    m_pEffectAC = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        m_strUnkA8, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pEffectAC) {
        AParticle *pParticle = m_pEffectAC->GetEmitter(m_strUnkA8)->Unk7F233D80();
        if (pParticle)
            m_oUnk00.Unk7F1E0024(m_pOwnerA0, pParticle, m_iUnkA4, a_rPos, a_iUnk, a_fUnk, 16.0f, -90.0f, 0.35f);
    }
}

void TUnk7F1E6BEC::Unk7F1E6AEC(const TVector4 &a_rVec, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk)
{
    m_iUnkA4 = a_iUnk1;
    m_pEffectAC = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        m_strUnkA8, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pEffectAC) {
        AParticle *pParticle = m_pEffectAC->GetEmitter(m_strUnkA8)->Unk7F233D80();
        if (pParticle)
            m_oUnk00.Unk7F1E0024(m_pOwnerA0, pParticle, m_iUnkA4, a_rVec, a_iUnk2, a_fUnk, 16.0f, -90.0f, 0.35f);
    }
}

void TUnk7F1E6BEC::Unk7F1E6BA4(TFLOAT a_fDeltaTime)
{
    TBOOL bActive = m_oUnk00.Unk7F1E03A8(a_fDeltaTime);
    if (!bActive && m_pEffectAC) {
        m_pEffectAC->Unk7F22CF78();
        m_pEffectAC = (AParticleSystemGeneric *)bActive;
    }
}

TFLOAT TUnk7F1E6BEC::UnkStripped()
{
    return -1.0f;
}
