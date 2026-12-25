// Unit 0x7F0CD640-0x7F0CDF68: ASyndicateGruntW
// (include/game/ASyndicateGruntW.h).

#include <new>
// No code here uses the message, but the original's .rodata starts with
// "bad_alloc" and TRenderName.h's string (checked byte for byte).
#include "toshi/TRenderName.h"
#include "toshi/TMatrix44.h"
#include "game/AAnimatableObject.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ASyndicateGruntW.h"
#include "game/ASyndicateGruntData.h"


TDEFINE_CLASS(ASyndicateGruntW, ASyndicateGrunt, 0x10000, 16);

ASyndicateGruntW::ASyndicateGruntW(TINT a_iUnk)
    : ASyndicateGrunt(1, a_iUnk)
{
    AModelManager *pManager = AModelManager::ms_pSingleton;
    // ANTCharEntity's 0x17C/0x180 are at 0x18C/0x190 in AEnemy's entity.
    m_iHealth = m_iMaxHealth = g_pGruntData->m_pUnk0->m_iUnkC;
    {
        TString8 oName("gruntwhlmt", TNULL);
        m_pModel430 = pManager->CreateInstance(oName);
    }
    m_pModel430->SetVisible(0);
    m_pModel430->SetBlendModeAlpha();
    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        m_iBone434 = oModel->GetBone(TString8("c_spine1", TNULL));
    }
}

ASyndicateGruntW::~ASyndicateGruntW()
{
    if (m_pModel430) {
        AModelInstance *pModel = m_pModel430.Get();
        m_pModel430 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void ASyndicateGruntW::Tick(TFLOAT a_fDeltaTime)
{
    ASyndicateGrunt::Tick(a_fDeltaTime);
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        oModel->GetBoneMatrix(m_iBone434, oMatrix);
    }
    m_pModel430->SetMatrix(oMatrix);
}

void ASyndicateGruntW::PreRenderUpdate()
{
    ANTCharEntity::PreRenderUpdate();
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        oModel->GetBoneMatrix(m_iBone434, oMatrix);
    }
    m_pModel430->SetMatrix(oMatrix);
}

void ASyndicateGruntW::SetVisible(TINT a_iUnk)
{
    m_pModel430->SetVisible(a_iUnk);
    ANTWorldEntityAnimated::SetVisible(a_iUnk);
}

void ASyndicateGruntW::SetEnemyOpacity(TFLOAT a_fUnk)
{
    {
        TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
        ref->SetOpacity(a_fUnk);
    }
    m_pModel430->SetOpacity(a_fUnk);
}

void ASyndicateGruntW::Reset(TINT a_iUnk)
{
    ASyndicateGrunt::Reset(a_iUnk);
    SetVisible(a_iUnk);
}

void ASyndicateGruntW::UpdateScale(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::UpdateScale(a_fDeltaTime);
    AModelInstance *pModel = m_pModel430;
    pModel->m_vScale.Set(m_fCurrentScale, m_fCurrentScale, m_fCurrentScale, 1.0f);
}
