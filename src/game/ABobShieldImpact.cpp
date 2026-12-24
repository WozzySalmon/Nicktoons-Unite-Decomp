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
#include "game/AAnimationBreakpointParticles.h"

ABobShieldImpact::ABobShieldImpact()
    : AShieldEffect(TString8("fx_sbshieldimpact", TNULL), 1.0f)
{
    m_pUnk40 = TNULL;
    m_iUnk48 = 0;
    // The 15 records the particle effect's particles point into.
    m_pUnk44 = new ABobShieldImpactRecord[15];
}

ABobShieldImpact::~ABobShieldImpact()
{
    if (m_pUnk40 != TNULL) {
        TNodeList<AParticle> *pList = &m_pUnk40->m_oParticleList;
        TNodeList<AParticle>::Iterator it;
        for (it = pList->Begin(); it != pList->End(); it++)
            it->m_iUnk6C = 0;
    }
    if (m_pUnk44) {
        delete[] m_pUnk44;
        m_pUnk44 = TNULL;
    }
}

void ABobShieldImpact::Start(const TVector4 &a_rPosition, TVector4 *a_pUnk, void *a_pUnk2)
{
    AShieldEffect::Start(a_rPosition, a_pUnk, a_pUnk2);
    m_iUnk48 = 1;
    TVector4 vDir = *a_pUnk;
    vDir.Substract(a_rPosition);
    vDir.Normalise();
    vDir.w = 1.0f;
    TVector4 vPos = a_rPosition + vDir * lbl_80198388;
    AParticleSystemGeneric *pEffect = AParticleManager::ms_pSingleton->StartEffect(lbl_8019724C, vPos, vDir, 1);
    if (pEffect != TNULL) {
        m_pUnk40 = pEffect->GetEmitter(lbl_8019724C);
        m_pUnk40->EmitCount(0xF);
        TNodeList<AParticle> *pList = &m_pUnk40->m_oParticleList;
        TINT j = 0;
        TNodeList<AParticle>::Iterator it;
        for (it = pList->Begin(); it != pList->End(); it++, j++)
            it->m_iUnk6C = j * sizeof(ABobShieldImpactRecord) + (TINT)m_pUnk44;
        m_pUnk40->FaceCamera();
    }
}

void ABobShieldImpact::Update(TFLOAT a_fDeltaTime)
{
    AShieldEffect::Update(a_fDeltaTime);
    if (m_pUnk40 != TNULL) {
        AParticleSystemGeneric *pEffect = m_pUnk40->m_pUnkC->m_pUnk0;
        if (m_iUnk48 == 0 && pEffect->m_pEmitter->GetNumParticles() == 0) {
            TNodeList<AParticle> *pList = &m_pUnk40->m_oParticleList;
            TNodeList<AParticle>::Iterator it;
            for (it = pList->Begin(); it != pList->End(); it++)
                it->m_iUnk6C = 0;
            pEffect->Kill();
            m_pUnk40 = TNULL;
        } else {
            TNodeList<AParticle> *pList = &m_pUnk40->m_oParticleList;
            TINT j = 0;
            TNodeList<AParticle>::Iterator it;
            for (it = pList->Begin(); it != pList->End(); it++, j++)
                it->m_iUnk6C = j * sizeof(ABobShieldImpactRecord) + (TINT)m_pUnk44;
            m_pUnk40->FaceCamera();
        }
    }
    m_iUnk48 = 0;
}
