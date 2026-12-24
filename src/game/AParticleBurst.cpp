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

extern AParticleManager *lbl_80195DF0 __asm__("lbl_80195DF0");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

AParticleBurst::AParticleBurst(const TPString8 &a_rName, TINT a_iUnk, TFLOAT a_fUnk)
{
    m_strUnk00 = a_rName;
    m_iUnk4 = a_iUnk;
    m_fUnk8 = a_fUnk;
    m_fUnkC = -1.0f;
}

void AParticleBurst::StartDelayed(const TMatrix44 &a_rMatrix)
{
    m_oUnk10 = a_rMatrix;
    if (m_fUnk8 == 0.0f)
        Burst();
    else
        m_fUnkC = m_fUnk8;
}

void AParticleBurst::Burst()
{
    AParticleSystemGeneric *pSystem = lbl_80195DF0->StartEffect(
        m_strUnk00, *(const TVector4 *)&m_oUnk10.m_f41, TVector4::VEC_NEGY, TTRUE);
    if (pSystem) {
        AParticleEmitter *pEmitter = pSystem->GetEmitter(m_strUnk00);
        TFLOAT fStep = lbl_801984D0 / (TFLOAT)(TUINT)m_iUnk4;
        for (TUINT i = 0; i < (TUINT)m_iUnk4; i++) {
            AParticle *pParticle = pEmitter->EmitOne();
            m_oUnk10.RotateZ2(fStep);
            if (pParticle) {
                TVector4 vVelocity = pParticle->m_vUnk20;
                TFLOAT fSpeed = vVelocity.Magnitude();
                vVelocity = *(const TVector4 *)&m_oUnk10.m_f11 * fSpeed;
                pParticle->m_vUnk20 = vVelocity;
            }
        }
        pSystem->StopEmitting(0, 1);
    }
}

void AParticleBurst::Update(TFLOAT a_fDeltaTime)
{
    if (m_fUnkC != -1.0f) {
        m_fUnkC -= a_fDeltaTime;
        if (m_fUnkC <= 0.0f) {
            m_fUnkC = -1.0f;
            Burst();
        }
    }
}

void AParticleBurst::Cancel()
{
    m_fUnkC = -1.0f;
}
