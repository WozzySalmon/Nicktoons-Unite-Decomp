// Unit 0x7F158850-0x7F158FB0 (game/APropSwitchSlamRepeating.cpp):
// APropSwitchSlamRepeating (include/game/APropSwitchSlamRepeating.h).

#include <new>
// Nothing here uses it, but the original's .rodata has this header's
// "[ERROR] %s is to long..." (and its "" in the padding after "bad_alloc")
// before "slambutton".
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TVector4.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/AEntityHash.h"
#include "game/APlayerEntity.h"
#include "game/APropSwitchSlamRepeating.h"

extern TPString8 g_strHit;
extern T2GlobalAllocator g_oGlobalAllocator;

TDEFINE_CLASS(APropSwitchSlamRepeating, APropSwitch, 0x10000, 16);

APropSwitchSlamRepeating::APropSwitchSlamRepeating()
    : APropSwitch(TPString8::Create(TStringPools::GetTPString8Pool(), "slambutton")),
      m_pSlamAnimation(TNULL), m_iRepeatState(0)
{
}

APropSwitchSlamRepeating::~APropSwitchSlamRepeating()
{
    if (m_pAnimatable && m_pSlamAnimation) {
        {
            TRef<ANamedAnimationSet> oRef;
            oRef = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
            oRef->RemoveAnimation(m_pSlamAnimation);
        }
        if (m_pSlamAnimation)
            delete m_pSlamAnimation;
    }
}

void APropSwitchSlamRepeating::HandleMessage(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut)
{
    if (m_iSwitched != 0 && m_iTriggerOnce != 0)
        return;
    switch (a_iKey) {
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
        if (m_pSlamAnimation) {
            m_pAnimatable->KillAllAnimations();
            m_pAnimatable->PlayAnimation(g_strHit);
        }
        APropSwitch::HandleMessage(a_pUnk, 0x71, a_pOut);
        m_iSwitched = 1;
        if (m_iTriggerOnce != 0) {
            m_iRepeatState = 2;
            return;
        }
        m_iRepeatState = 1;
        break;
    }
}

void APropSwitchSlamRepeating::PostCreate()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pSlamAnimation = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    if (m_pSlamAnimation->Create(&g_strHit, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec) == 1) {
        pSet->AddAnimation(m_pSlamAnimation);
    } else {
        if (m_pSlamAnimation)
            delete m_pSlamAnimation;
        m_pSlamAnimation = TNULL;
    }
    ANTWorldEntityAnimated::PostCreate();
}

void APropSwitchSlamRepeating::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iRepeatState == 1 && !IsPlayerInRange()) {
        m_pAnimatable->PlayAnimation(g_strHit);
        m_pAnimatable->SetAnimationSpeed(g_strHit, 0.0f);
        m_iRepeatState = 0;
    }
}

TBOOL APropSwitchSlamRepeating::IsPlayerInRange()
{
    TUINT32 uiCount;
    TUINT32 uiIndex = 0;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, 1.0f, &uiCount,
                                                                          TNULL, 0, 0x1F4, 0);

    while (uiIndex < uiCount) {
        const TVector4 &rcPosition = m_vTranslation;
        TVector4 oDelta = pResults[uiIndex].m_pEntity->m_vTranslation - rcPosition;
        if (oDelta.MagnitudeSq() <= 1.0f) {
            if (pResults[uiIndex].m_pEntity->GetClass()->IsA(&APlayerEntity::ms_oClass))
                return TTRUE;
        }
        ++uiIndex;
    }
    return TFALSE;
}
