// Unit 0x7F1F8550-0x7F1F8870: AFollowerEffectManager (include/game/AFollowerEffectManager.h), the
// manager of the eight entity-following effect particles.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AFollowerEffectManager.h"
#include "game/AParticleManager.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TMemory.h"

AFollowerEffectManager *AFollowerEffectManager::ms_pSingleton = TNULL;

extern TPString8 g_strPhaseGlow;

AFollowerEffectManager::AFollowerEffectManager()
    : AFollowerEffectManagerSingleton(this)
    , m_pEmitter(TNULL)
{
}

AEntityFollowParticle *AFollowerEffectManager::AddFollower(ANTWorldEntity *a_pEntity, TFLOAT a_fValue)
{
    AEntityFollowParticle *pFollower = FindFollower(a_pEntity);
    if (pFollower == TNULL) {
        pFollower = FindFreeFollower();
        if (pFollower != TNULL) {
            if (m_pEmitter == TNULL) {
                AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(g_strPhaseGlow, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pSystem)
                    m_pEmitter = pSystem->GetEmitter(g_strPhaseGlow);
            }
            if (m_pEmitter != TNULL) {
                AParticle *pParticle = m_pEmitter->EmitOne();
                if (pParticle) {
                    pParticle->m_fSize = a_fValue;
                    pFollower->Attach(a_pEntity, pParticle);
                } else {
                    TINT iActive = 0;
                    for (TINT i = 0; i < 8; i++) {
                        AEntityFollowParticle *pCheck = &m_aoFollowers[i];
                        if (pCheck->IsActive())
                            iActive++;
                    }
                    if (iActive == 0) {
                        m_pEmitter->m_pData->m_pSystem->Kill();
                        m_pEmitter = TNULL;
                    }
                }
            }
        }
    }
    return pFollower;
}

void AFollowerEffectManager::UpdateFollowers()
{
    for (TINT i = 0; i < 8; i++)
        m_aoFollowers[i].FollowEntity();
}

void AFollowerEffectManager::RemoveFollower(ANTWorldEntity *a_pEntity)
{
    if (m_pEmitter != TNULL) {
        TINT iActive = 0;
        AEntityFollowParticle *pFollowers = m_aoFollowers;
        for (TINT i = 0; i < 8; i++) {
            if (pFollowers[i].IsActive()) {
                if (a_pEntity == pFollowers[i].m_pEntity)
                    m_aoFollowers[i].Detach();
                else
                    iActive++;
            }
        }
        if (iActive == 0) {
            m_pEmitter->m_pData->m_pSystem->Kill();
            m_pEmitter = TNULL;
        }
    }
}

AEntityFollowParticle *AFollowerEffectManager::FindFreeFollower()
{
    AEntityFollowParticle *pFollower = &m_aoFollowers[0];
    for (TINT i = 0; i < 8; i++) {
        AEntityFollowParticle *pCheck = &m_aoFollowers[i];
        if (!pCheck->IsActive())
            return pFollower;
        pFollower++;
    }
    return TNULL;
}

AEntityFollowParticle *AFollowerEffectManager::FindFollower(ANTWorldEntity *a_pEntity)
{
    for (TINT i = 0; i < 8; i++) {
        if (a_pEntity == m_aoFollowers[i].m_pEntity)
            return &m_aoFollowers[i];
    }
    return TNULL;
}

AFollowerEffectManager::~AFollowerEffectManager()
{
}
