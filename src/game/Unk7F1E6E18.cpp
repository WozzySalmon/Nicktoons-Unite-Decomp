// Unit 0x7F1E6E18-0x7F1E715C: TUnk7F1E6E18 (include/game/TUnk7F1E6E18.h), a
// burst of particles at a transform that starts after a delay. Its inline
// virtual destructor and vtable are emitted here (#pragma implementation).
#pragma implementation "TUnk7F1E6E18.h"

#include <new>
// The original has these strings after "bad_alloc" (TRenderName.h's "" and
// message, then the two HAL names), and no code here uses them.
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F1E6E18.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticleEmitter.h"
#include "game/AParticle.h"

extern TUnk7F21D4E8 *lbl_80195DF0 __asm__("lbl_80195DF0");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

TUnk7F1E6E18::TUnk7F1E6E18(const TPString8 &a_rName, TINT a_iUnk, TFLOAT a_fUnk)
{
    m_strUnk00 = a_rName;
    m_iUnk4 = a_iUnk;
    m_fUnk8 = a_fUnk;
    m_fUnkC = -1.0f;
}

void TUnk7F1E6E18::Unk7F1E6E70(const TMatrix44 &a_rMatrix)
{
    m_oUnk10 = a_rMatrix;
    if (m_fUnk8 == 0.0f)
        Unk7F1E6F14();
    else
        m_fUnkC = m_fUnk8;
}

void TUnk7F1E6E18::Unk7F1E6F14()
{
    AParticleSystemGeneric *pSystem = lbl_80195DF0->Unk7F21D4E8(
        m_strUnk00, *(const TVector4 *)&m_oUnk10.m_f41, TVector4::VEC_NEGY, TTRUE);
    if (pSystem) {
        AParticleEmitter *pEmitter = pSystem->Unk7F22CE88(m_strUnk00);
        TFLOAT fStep = lbl_801984D0 / (TFLOAT)(TUINT)m_iUnk4;
        for (TUINT i = 0; i < (TUINT)m_iUnk4; i++) {
            AParticle *pParticle = pEmitter->Unk7F233D80();
            m_oUnk10.Unk7F293358(fStep);
            if (pParticle) {
                TVector4 vVelocity = pParticle->m_vUnk20;
                TFLOAT fSpeed = vVelocity.Magnitude();
                vVelocity = *(const TVector4 *)&m_oUnk10.m_f11 * fSpeed;
                pParticle->m_vUnk20 = vVelocity;
            }
        }
        pSystem->Unk7F22CF48(0, 1);
    }
}

void TUnk7F1E6E18::Unk7F1E7084(TFLOAT a_fDeltaTime)
{
    if (m_fUnkC != -1.0f) {
        m_fUnkC -= a_fDeltaTime;
        if (!(m_fUnkC > 0.0f)) {
            m_fUnkC = -1.0f;
            Unk7F1E6F14();
        }
    }
}

void TUnk7F1E6E18::Unk7F1E70D4()
{
    m_fUnkC = -1.0f;
}
