// Unit 0x7F1F1AF4-0x7F1F1F3C: ABobShieldImpact, AShieldBob's large
// shield-impact effect (include/game/ABobShieldImpact.h). Its .rodata
// (0x8009E250-0x8009E318) has its own "bad_alloc", ending with the vtable.

#include <new>
// Unused here: AShieldVlad.h's stripped inline writes the empty string
// after "bad_alloc", TRenderName.h the "[ERROR] ..." message and
// TTextureFactory.h the two TTexture...HAL names, as in the original.
#include "game/AShieldVlad.h"
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AParticle.h"
#include "game/AShieldEffect.h"
#include "game/ABobShieldImpact.h"
#include "game/AParticleManager.h"

ABobShieldImpact::ABobShieldImpact()
    : AShieldEffect(TString8("fx_sbshieldimpact", TNULL), 1.0f)
{
    m_pEmitter = TNULL;
    m_iJustStarted = 0;
    // The 15 records the particle effect's particles point into.
    m_pRecords = new ABobShieldImpactRecord[15];
}

ABobShieldImpact::~ABobShieldImpact()
{
    if (m_pEmitter != TNULL) {
        TNodeList<AParticle> *pList = &m_pEmitter->m_oParticleList;
        TNodeList<AParticle>::Iterator it;
        for (it = pList->Begin(); it != pList->End(); it++)
            it->m_iUnk6C = 0;
    }
    if (m_pRecords) {
        delete[] m_pRecords;
        m_pRecords = TNULL;
    }
}

void ABobShieldImpact::Start(const TVector4 &a_rPosition, TVector4 *a_pHitPosition, void *a_pAttacker)
{
    AShieldEffect::Start(a_rPosition, a_pHitPosition, a_pAttacker);
    m_iJustStarted = 1;
    TVector4 vDir = *a_pHitPosition;
    vDir.Substract(a_rPosition);
    vDir.Normalise();
    vDir.w = 1.0f;
    TVector4 vPos = a_rPosition + vDir * g_fShieldForwardOffset;
    AParticleSystemGeneric *pEffect = AParticleManager::ms_pSingleton->StartEffect(g_strPooledSplashShieldImpact, vPos, vDir, 1);
    if (pEffect != TNULL) {
        m_pEmitter = pEffect->GetEmitter(g_strPooledSplashShieldImpact);
        m_pEmitter->EmitCount(0xF);
        TNodeList<AParticle> *pList = &m_pEmitter->m_oParticleList;
        TINT j = 0;
        TNodeList<AParticle>::Iterator it;
        for (it = pList->Begin(); it != pList->End(); it++, j++)
            it->m_iUnk6C = j * sizeof(ABobShieldImpactRecord) + (TINT)m_pRecords;
        m_pEmitter->FaceCamera();
    }
}

void ABobShieldImpact::Update(TFLOAT a_fDeltaTime)
{
    AShieldEffect::Update(a_fDeltaTime);
    if (m_pEmitter != TNULL) {
        AParticleSystemGeneric *pEffect = m_pEmitter->m_pData->m_pSystem;
        if (m_iJustStarted == 0 && pEffect->m_pEmitter->GetNumParticles() == 0) {
            TNodeList<AParticle> *pList = &m_pEmitter->m_oParticleList;
            TNodeList<AParticle>::Iterator it;
            for (it = pList->Begin(); it != pList->End(); it++)
                it->m_iUnk6C = 0;
            pEffect->Kill();
            m_pEmitter = TNULL;
        } else {
            TNodeList<AParticle> *pList = &m_pEmitter->m_oParticleList;
            TINT j = 0;
            TNodeList<AParticle>::Iterator it;
            for (it = pList->Begin(); it != pList->End(); it++, j++)
                it->m_iUnk6C = j * sizeof(ABobShieldImpactRecord) + (TINT)m_pRecords;
            m_pEmitter->FaceCamera();
        }
    }
    m_iJustStarted = 0;
}
