// Unit 0x7F1F8550-0x7F1F8870: TUnk80195D88 (include/game/TUnk80195D88.h), the
// manager of the eight entity-following effect particles.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/TUnk80195D88.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TMemory.h"

extern TPString8 lbl_80197148 __asm__("lbl_80197148");

TUnk80195D88::TUnk80195D88()
    : TUnk80195D88Singleton(this)
    , m_pEmitter(TNULL)
{
}

TUnk7F1F8380 *TUnk80195D88::AddFollower(ANTWorldEntity *a_pEntity, TFLOAT a_fValue)
{
    TUnk7F1F8380 *pFollower = FindFollower(a_pEntity);
    if (pFollower == TNULL) {
        pFollower = FindFreeFollower();
        if (pFollower != TNULL) {
            if (m_pEmitter == TNULL) {
                AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->StartEffect(lbl_80197148, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pSystem)
                    m_pEmitter = pSystem->GetEmitter(lbl_80197148);
            }
            if (m_pEmitter != TNULL) {
                AParticle *pParticle = m_pEmitter->EmitOne();
                if (pParticle) {
                    pParticle->m_fUnk5C = a_fValue;
                    pFollower->Attach(a_pEntity, pParticle);
                } else {
                    TINT iActive = 0;
                    for (TINT i = 0; i < 8; i++) {
                        TUnk7F1F8380 *pCheck = &m_aoFollowers[i];
                        if (pCheck->IsActive())
                            iActive++;
                    }
                    if (iActive == 0) {
                        m_pEmitter->m_pUnkC->m_pUnk0->Kill();
                        m_pEmitter = TNULL;
                    }
                }
            }
        }
    }
    return pFollower;
}

void TUnk80195D88::UpdateFollowers()
{
    for (TINT i = 0; i < 8; i++)
        m_aoFollowers[i].FollowEntity();
}

void TUnk80195D88::RemoveFollower(ANTWorldEntity *a_pEntity)
{
    if (m_pEmitter != TNULL) {
        TINT iActive = 0;
        TUnk7F1F8380 *pFollowers = m_aoFollowers;
        for (TINT i = 0; i < 8; i++) {
            if (pFollowers[i].IsActive()) {
                if (a_pEntity == pFollowers[i].m_pEntity)
                    m_aoFollowers[i].Detach();
                else
                    iActive++;
            }
        }
        if (iActive == 0) {
            m_pEmitter->m_pUnkC->m_pUnk0->Kill();
            m_pEmitter = TNULL;
        }
    }
}

TUnk7F1F8380 *TUnk80195D88::FindFreeFollower()
{
    TUnk7F1F8380 *pFollower = &m_aoFollowers[0];
    for (TINT i = 0; i < 8; i++) {
        TUnk7F1F8380 *pCheck = &m_aoFollowers[i];
        if (!pCheck->IsActive())
            return pFollower;
        pFollower++;
    }
    return TNULL;
}

TUnk7F1F8380 *TUnk80195D88::FindFollower(ANTWorldEntity *a_pEntity)
{
    for (TINT i = 0; i < 8; i++) {
        if (a_pEntity == m_aoFollowers[i].m_pEntity)
            return &m_aoFollowers[i];
    }
    return TNULL;
}

TUnk80195D88::~TUnk80195D88()
{
}
