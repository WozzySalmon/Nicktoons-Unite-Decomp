// Unit 0x7F07642C-0x7F0768D4:
// AFriendEntity (include/game/AFriendEntity.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/AFriendEntity.h"
#include "game/AAnimatableObject.h"
#include "game/AHudElementManager.h"
#include "toshi/TMath.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TMemory.h"
#include "toshi/TVector4.h"

TDEFINE_CLASS_NORUNTIME(AFriendEntity, ANTCharEntity, 0x10000, 1);

AFriendEntity::AFriendEntity(const TPString8 &a_rName)
    : ANTCharEntity(a_rName)
{
    m_pHudElement = TNULL;
    m_iIntroOver = 0;
    m_pHelper = TNULL;
}

AFriendEntity::~AFriendEntity()
{
    if (m_pHudElement != TNULL) {
        AHudElementManager::ms_pSingleton->RemoveMessageBox(m_pHudElement);
        delete m_pHudElement;
    }
    delete m_pHelper;
}

void AFriendEntity::CreateHelper()
{
    m_pHelper = new ACharacterVoice(this);
}

TBOOL AFriendEntity::PlayIfNotPlaying(const TPString8 &a_rName)
{
    if (m_pAnimatable->IsPlayingAnimation(a_rName) == TFALSE) {
        m_pAnimatable->PlayAnimation(a_rName);
        return TFALSE;
    }
    return TTRUE;
}

void AFriendEntity::Tick(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::Tick(a_fDeltaTime);
    if (m_pHudElement != TNULL)
        m_pHudElement->Update(a_fDeltaTime);
    if (m_pHelper != TNULL)
        m_pHelper->Update(a_fDeltaTime);
}

void AFriendEntity::SetHudElement(ASandyHudBar *a_pHudElement)
{
    m_pHudElement = a_pHudElement;
    AHudElementManager::ms_pSingleton->AddMessageBox(a_pHudElement);
    m_pHudElement->ShowBossBar(0);
}

void AFriendEntity::ShowHudElement(TINT a_iShow)
{
    if (m_pHudElement != TNULL)
        m_pHudElement->ShowBossBar(a_iShow);
}

void AFriendEntity::HideHudElement()
{
    ShowHudElement(0);
}

void AFriendEntity::OnDeath()
{
    ShowHudElement(0);
}

void AFriendEntity::SayMaybe(TINT a_iCue, TINT a_iRange)
{
    if (m_pHelper != TNULL)
        m_pHelper->SayMaybe(a_iCue, a_iRange);
}

void AFriendEntity::SetIdleCue(TINT a_iIdleCue)
{
    if (m_pHelper != TNULL)
        m_pHelper->m_iIdleCue = a_iIdleCue;
}

void AFriendEntity::SetIdleSound(TINT a_iChance, TFLOAT a_f1, TFLOAT a_f2)
{
    if (m_pHelper != TNULL)
        m_pHelper->SetIdleSound(a_iChance, a_f1, a_f2);
}
