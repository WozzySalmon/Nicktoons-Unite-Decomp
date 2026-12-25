// Unit 0x7F12FBC8-0x7F1304F4 (was game/APropGoddard.cpp): APropGoddard
// (include/game/APropGoddard.h).

#include <new>
#include "game/APropGoddardStripped.h"
#include "game/AAnimatableObject.h"
#include "game/AApplication.h"
#include "game/ANamedAnimationSet.h"
#include "game/APropGoddard.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ATimmyWeapon.h"
#include "game/ANickToonsWorldState.h"
#include "game/APlayerManager.h"
#include "game/AShadowManager.h"
#include "game/ASSeqController.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "game/AGameStateController.h"


// The pooled name passed to the parent's constructor.
extern TPString8Static s_strAPropGoddard;

// The six animation names, used when the animations are built.
static TCHAR *s_aAPropGoddardAnimations[6] = { "Idle", "Land", "Idle_Ground", "Open", "Close", "TakeOff" };

TDEFINE_CLASS(APropGoddard, AWorldPropAnimated, 0x10000, 16);

APropGoddard::APropGoddard()
    : AWorldPropAnimated(s_strAPropGoddard.m_oString)
{
    m_iState188 = 0;
    TUtil::MemClear(m_apAnimation170, sizeof(m_apAnimation170));

    SetVisible(1);

    m_strActorName = "Goddard";
    AShadowManager::ms_pSingleton->AddShadow(this, 0.85f);
}

APropGoddard::~APropGoddard()
{
    AAnimatableObject *pAnimD0 = m_pAnimatable;
    for (TINT i = 0; i < 6; i++) {
        if (pAnimD0 && m_apAnimation170[i]) {
            pAnimD0->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_apAnimation170[i]);
            delete m_apAnimation170[i];
        }
    }
}

void APropGoddard::Tick(TFLOAT a_fDeltaTime)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() == TTRUE) {
        ANTWorldEntityAnimated::Tick(a_fDeltaTime);
        return;
    }

    if (m_fTimer18C > 0.0f)
        m_fTimer18C -= a_fDeltaTime;

    switch (m_iState188) {
    case 0:
        if (m_fTimer18C > 0.0f)
            break;
        if (APlayerManager::ms_pSingleton->GetClosestPlayerWithin(m_vTranslation, 1, 0, 25.0f) != TNULL)
            SetGoddardState(1);
        else
            m_fTimer18C = 0.2f;
        break;
    case 2:
        if (m_fTimer18C > 0.0f)
            break;
        if (APlayerManager::ms_pSingleton->GetClosestPlayerWithin(m_vTranslation, 1, 0, 25.0f) == TNULL) {
            SetGoddardState(6);
            break;
        }
        m_fTimer18C = 0.2f;
        break;
    case 3:
        if (m_fTimer18C > 0.0f)
            break;
        SetGoddardState(4);
        break;
    case 4:
        if (m_fTimer18C > 0.0f)
            break;
        ANickToonsWorldState::ms_pSingleton->m_iActiveGoddards--;
        SetGoddardState(5);
        break;
    case 1:
        if (m_fTimer18C > 0.0f)
            break;
        SetGoddardState(2);
        break;
    case 5:
        if (m_fTimer18C > 0.0f)
            break;
        SetGoddardState(2);
        break;
    case 6:
        if (m_fTimer18C > 0.0f)
            break;
        SetGoddardState(0);
        break;
    }

    AWorldPropAnimated::Tick(a_fDeltaTime);
}

void APropGoddard::SetGoddardState(TINT a_iState)
{
    switch (a_iState) {
    case 0:
        m_pAnimatable->PlayAnimation(m_apAnimation170[0]->m_oName);
        m_fTimer18C = 0.2f;
        break;
    case 1:
        m_pAnimatable->PlayAnimation(m_apAnimation170[1]->m_oName);
        m_fTimer18C = m_apAnimation170[1]->m_fDuration;
        break;
    case 2:
        m_pAnimatable->PlayAnimation(m_apAnimation170[2]->m_oName);
        m_fTimer18C = 0.2f;
        break;
    case 3:
        ANickToonsWorldState::ms_pSingleton->m_iActiveGoddards++;
        m_pAnimatable->PlayAnimation(m_apAnimation170[3]->m_oName);
        m_fTimer18C = m_apAnimation170[3]->m_fDuration;
        break;
    case 5:
        m_pAnimatable->PlayAnimation(m_apAnimation170[4]->m_oName);
        m_fTimer18C = m_apAnimation170[4]->m_fDuration;
        break;
    case 4:
        m_fTimer18C = 0.1f;
        AGameStateController::ms_pSingleton->PushState(new AWeaponUpgradeState());
        break;
    case 6:
        m_pAnimatable->PlayAnimation(m_apAnimation170[5]->m_oName);
        m_fTimer18C = m_apAnimation170[5]->m_fDuration;
        break;
    }

    m_iState188 = a_iState;
}

void APropGoddard::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    if (a_iMessage == 0x72 && m_iState188 == 2)
        SetGoddardState(3);
}

void APropGoddard::PostCreate()
{
    AAnimatableObject *pAnimD0 = m_pAnimatable;
    ANamedAnimationSettings oVec;

    for (TINT i = 0; i < 6; i++) {
        m_apAnimation170[i] = new ANamedAnimation(&g_oGlobalAllocator);
        oVec.m_iUnk10 = (i == 0 || i == 2);

        ANamedAnimation *pAnimation = m_apAnimation170[i];
        TBOOL bResult;
        {
            TPString8 strName = TPString8::Create(TStringPools::GetTPString8Pool(), s_aAPropGoddardAnimations[i]);
            bResult = pAnimation->Create(&strName, pAnimD0->GetModelRef()->GetSkeleton(), oVec);
        }
        if (bResult)
            pAnimD0->m_oAnimations.GetNamedAnimationSet()->AddAnimation(m_apAnimation170[i]);
    }

    pAnimD0->PlayAnimation(m_apAnimation170[0]->m_oName);
    AWorldPropAnimated::PostCreate();
}

TPString8Static s_strAPropGoddard("goddard");
