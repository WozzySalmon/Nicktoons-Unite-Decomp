// Unit 0x7F1891C8-0x7F1896A4 (was game/Unk7F1891C8.cpp): AProjectileRemedy
// (include/game/AProjectileRemedy.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileRemedy.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 lbl_801971DC;

TDEFINE_CLASS(AProjectileRemedy, AProjectile, 0x10000, 16);

AProjectileRemedy::AProjectileRemedy()
    : AProjectile(1)
{
    m_pUnk44 = TNULL;
    m_pUnk4C = TNULL;
}

AProjectileRemedy::~AProjectileRemedy() {}

void AProjectileRemedy::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    ResetLifeTime();

    m_fUnk40 = 1.0f;

    TVector4 oDirection(a_rUnk20);
    oDirection.Normalise();
    m_pUnk44 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        lbl_801971DC, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk44) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pUnk44)->GetEmitter(lbl_801971DC);
        m_pUnk4C = pObj->EmitOne();
        if (m_pUnk4C) {
            m_pUnk4C->m_vUnk10 = a_rUnk10;
            m_pUnk4C->m_uiColour = 0xFFFFFFFF;
        }
    }
}

void AProjectileRemedy::Finish()
{
    if (m_iUnk30 == 0)
        return;

    if (m_pUnk4C) {
        m_pUnk4C->Reset();
        m_pUnk4C = TNULL;
    }
    if (m_pUnk44) {
        m_pUnk44->Kill();
        m_pUnk44 = TNULL;
    }
    AProjectile::Finish();
}

void AProjectileRemedy::OnLifeTimeEnd()
{
    Finish();
}

void AProjectileRemedy::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    m_fUnk40 -= a_fDeltaTime;
    if (m_fUnk40 > 0.0f)
        goto update;

    Finish();
    return;

update:
    m_vUnk20.y += a_fDeltaTime * 4.0f;
    AProjectile::Update(a_fDeltaTime);

    if (m_pUnk4C) {
        m_pUnk4C->m_vUnk10 = m_vUnk10;
        if (m_fUnk40 < 0.5f) {
            TINT iMask = 0xFFFFFF00;
            m_pUnk4C->m_uiColour = (TINT)((m_fUnk40 + m_fUnk40) * 255.0f) | iMask;
        }
    }
}
