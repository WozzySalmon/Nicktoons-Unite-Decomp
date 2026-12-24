// Unit 0x7F1F8380-0x7F1F8550: TUnk7F1F8380 (include/game/TUnk7F1F8380.h), an
// effect particle that follows an entity.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F1F8380.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"

TUnk7F1F8380::TUnk7F1F8380()
{
    m_pEntity = TNULL;
    m_pParticle = TNULL;
}

void TUnk7F1F8380::Attach(ANTWorldEntity *a_pEntity, AParticle *a_pParticle)
{
    m_pParticle = a_pParticle;
    m_pEntity = a_pEntity;
    TVector4 vPosition;
    a_pEntity->GetTargetPosition(vPosition);
    m_pParticle->m_vUnk10 = vPosition;
}

void TUnk7F1F8380::Detach()
{
    m_pEntity = TNULL;
    m_pParticle->Reset();
    m_pParticle = TNULL;
}

void TUnk7F1F8380::FollowEntity()
{
    if (IsActive()) {
        TVector4 vPosition;
        m_pEntity->GetTargetPosition(vPosition);
        m_pParticle->m_vUnk10 = vPosition;
    }
}

void TUnk7F1F8380::SetAlpha(TFLOAT a_fAlpha)
{
    if (IsActive() && m_pParticle)
        m_pParticle->SetAlpha(a_fAlpha);
}

void TUnk7F1F8380::SetSize(TFLOAT a_fSize)
{
    if (IsActive() && m_pParticle)
        m_pParticle->m_fUnk5C = a_fSize;
}
