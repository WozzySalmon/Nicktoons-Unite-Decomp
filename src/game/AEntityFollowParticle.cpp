// Unit 0x7F1F8380-0x7F1F8550: AEntityFollowParticle (include/game/AEntityFollowParticle.h), an
// effect particle that follows an entity.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AEntityFollowParticle.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"

AEntityFollowParticle::AEntityFollowParticle()
{
    m_pEntity = TNULL;
    m_pParticle = TNULL;
}

void AEntityFollowParticle::Attach(ANTWorldEntity *a_pEntity, AParticle *a_pParticle)
{
    m_pParticle = a_pParticle;
    m_pEntity = a_pEntity;
    TVector4 vPosition;
    a_pEntity->GetTargetPosition(vPosition);
    m_pParticle->m_vPosition = vPosition;
}

void AEntityFollowParticle::Detach()
{
    m_pEntity = TNULL;
    m_pParticle->Reset();
    m_pParticle = TNULL;
}

void AEntityFollowParticle::FollowEntity()
{
    if (IsActive()) {
        TVector4 vPosition;
        m_pEntity->GetTargetPosition(vPosition);
        m_pParticle->m_vPosition = vPosition;
    }
}

void AEntityFollowParticle::SetAlpha(TFLOAT a_fAlpha)
{
    if (IsActive() && m_pParticle)
        m_pParticle->SetAlpha(a_fAlpha);
}

void AEntityFollowParticle::SetSize(TFLOAT a_fSize)
{
    if (IsActive() && m_pParticle)
        m_pParticle->m_fSize = a_fSize;
}
