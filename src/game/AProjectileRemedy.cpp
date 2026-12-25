// Unit 0x7F1891C8-0x7F1896A4 (was game/AProjectileRemedy.cpp): AProjectileRemedy
// (include/game/AProjectileRemedy.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileRemedy.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 g_strRemedyProjectile;

TDEFINE_CLASS(AProjectileRemedy, AProjectile, 0x10000, 16);

AProjectileRemedy::AProjectileRemedy()
    : AProjectile(1)
{
    m_pEffect = TNULL;
    m_pParticle = TNULL;
}

AProjectileRemedy::~AProjectileRemedy() {}

void AProjectileRemedy::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();

    m_fTimeLeft = 1.0f;

    TVector4 oDirection(a_rcVelocity);
    oDirection.Normalise();
    m_pEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strRemedyProjectile, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pEffect) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pEffect)->GetEmitter(g_strRemedyProjectile);
        m_pParticle = pObj->EmitOne();
        if (m_pParticle) {
            m_pParticle->m_vPosition = a_rcPosition;
            m_pParticle->m_uiColour = 0xFFFFFFFF;
        }
    }
}

void AProjectileRemedy::Finish()
{
    if (m_iActive == 0)
        return;

    if (m_pParticle) {
        m_pParticle->Reset();
        m_pParticle = TNULL;
    }
    if (m_pEffect) {
        m_pEffect->Kill();
        m_pEffect = TNULL;
    }
    AProjectile::Finish();
}

void AProjectileRemedy::OnLifeTimeEnd()
{
    Finish();
}

void AProjectileRemedy::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive == 0)
        return;

    m_fTimeLeft -= a_fDeltaTime;
    if (m_fTimeLeft > 0.0f)
        goto update;

    Finish();
    return;

update:
    m_vVelocity.y += a_fDeltaTime * 4.0f;
    AProjectile::Update(a_fDeltaTime);

    if (m_pParticle) {
        m_pParticle->m_vPosition = m_vPosition;
        if (m_fTimeLeft < 0.5f) {
            TINT iMask = 0xFFFFFF00;
            m_pParticle->m_uiColour = (TINT)((m_fTimeLeft + m_fTimeLeft) * 255.0f) | iMask;
        }
    }
}
