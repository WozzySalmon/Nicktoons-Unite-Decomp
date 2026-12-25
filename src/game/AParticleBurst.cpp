// Unit 0x7F1E6E18-0x7F1E715C: AParticleBurst (include/game/AParticleBurst.h), a
// burst of particles at a transform that starts after a delay. Its inline
// virtual destructor and vtable are emitted here (#pragma implementation).
#pragma implementation "AParticleBurst.h"

#include <new>
// The original has these strings after "bad_alloc" (TRenderName.h's "" and
// message, then the two HAL names), and no code here uses them.
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/AParticleBurst.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticleEmitter.h"
#include "game/AParticle.h"

extern AParticleManager *g_pParticleManager __asm__("g_pParticleManager");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

AParticleBurst::AParticleBurst(const TPString8 &a_rName, TINT a_iUnk, TFLOAT a_fUnk)
{
    m_strEffect = a_rName;
    m_iCount = a_iUnk;
    m_fDelay = a_fUnk;
    m_fTimeLeft = -1.0f;
}

void AParticleBurst::StartDelayed(const TMatrix44 &a_rMatrix)
{
    m_oTransform = a_rMatrix;
    if (m_fDelay == 0.0f)
        Burst();
    else
        m_fTimeLeft = m_fDelay;
}

void AParticleBurst::Burst()
{
    AParticleSystemGeneric *pSystem = g_pParticleManager->StartEffect(
        m_strEffect, *(const TVector4 *)&m_oTransform.m_f41, TVector4::VEC_NEGY, TTRUE);
    if (pSystem) {
        AParticleEmitter *pEmitter = pSystem->GetEmitter(m_strEffect);
        TFLOAT fStep = g_fTwoPi / (TFLOAT)(TUINT)m_iCount;
        for (TUINT i = 0; i < (TUINT)m_iCount; i++) {
            AParticle *pParticle = pEmitter->EmitOne();
            m_oTransform.RotateZ2(fStep);
            if (pParticle) {
                TVector4 vVelocity = pParticle->m_vVelocity;
                TFLOAT fSpeed = vVelocity.Magnitude();
                vVelocity = *(const TVector4 *)&m_oTransform.m_f11 * fSpeed;
                pParticle->m_vVelocity = vVelocity;
            }
        }
        pSystem->StopEmitting(0, 1);
    }
}

void AParticleBurst::Update(TFLOAT a_fDeltaTime)
{
    if (m_fTimeLeft != -1.0f) {
        m_fTimeLeft -= a_fDeltaTime;
        if (m_fTimeLeft <= 0.0f) {
            m_fTimeLeft = -1.0f;
            Burst();
        }
    }
}

void AParticleBurst::Cancel()
{
    m_fTimeLeft = -1.0f;
}
