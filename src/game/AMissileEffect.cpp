// game/AMissileEffect.cpp (0x7F1E69A4-0x7F1E6C70): the missile's helper
// AMissileEffect (include/game/AMissileEffect.h). The value animators after it
// are in game/AOscillatingValue.cpp.

#pragma implementation "AMissileEffect.h"
#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/AMissileEffect.h"
#include "game/AParticleManager.h"
#include "game/AParticleEmitter.h"
#include "game/AParticle.h"

AMissileEffect::AMissileEffect(void *a_pEntity, TINT a_iUnk2, void *a_pUnk1, void *a_pUnk2, TINT a_iUnk3,
                           TFLOAT a_fUnk)
    : m_oShot(a_iUnk3, *(const TPString8 *)a_pUnk2, a_fUnk)
{
    m_pOwnerA0 = a_pEntity;
    m_iAttack = a_iUnk2;
    m_strEffect = *(const TPString8 *)a_pUnk1;
    m_pEffectAC = TNULL;
}

void AMissileEffect::SetEffectOwner(TINT a_iFlags)
{
    m_pOwnerA0 = (void *)a_iFlags;
}

void AMissileEffect::StartShot(const TVector4 &a_rPos, TINT a_iPhase, TFLOAT a_fScale)
{
    m_pEffectAC = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        m_strEffect, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pEffectAC) {
        AParticle *pParticle = m_pEffectAC->GetEmitter(m_strEffect)->EmitOne();
        if (pParticle)
            m_oShot.Start(m_pOwnerA0, pParticle, m_iAttack, a_rPos, a_iPhase, a_fScale, 16.0f, -90.0f, 0.35f);
    }
}

void AMissileEffect::StartRibbon(const TVector4 &a_rVec, TFLOAT a_fScale, TINT a_iUnk1, TINT a_iPhase)
{
    m_iAttack = a_iUnk1;
    m_pEffectAC = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        m_strEffect, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pEffectAC) {
        AParticle *pParticle = m_pEffectAC->GetEmitter(m_strEffect)->EmitOne();
        if (pParticle)
            m_oShot.Start(m_pOwnerA0, pParticle, m_iAttack, a_rVec, a_iPhase, a_fScale, 16.0f, -90.0f, 0.35f);
    }
}

void AMissileEffect::Update(TFLOAT a_fDeltaTime)
{
    TBOOL bActive = m_oShot.Update(a_fDeltaTime);
    if (!bActive && m_pEffectAC) {
        m_pEffectAC->Kill();
        m_pEffectAC = (AParticleSystemGeneric *)bActive;
    }
}

TFLOAT AMissileEffect::UnkStripped()
{
    return -1.0f;
}
