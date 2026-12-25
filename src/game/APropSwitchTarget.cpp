// Unit 0x7F158FB0-0x7F1595C8 (game/APropSwitchTarget.cpp): APropSwitchTarget
// (include/game/APropSwitchTarget.h).

#include <new>
// Nothing here uses it, but the original's .rodata has this header's
// "[ERROR] %s is to long..." (and its "" in the padding after "bad_alloc")
// before "missilebutton".
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/APropSwitchTarget.h"

extern TPString8 g_strHit;
extern T2GlobalAllocator g_oGlobalAllocator;

TDEFINE_CLASS(APropSwitchTarget, APropSwitch, 0x10000, 16);

APropSwitchTarget::APropSwitchTarget()
    : APropSwitch(TPString8::Create(TStringPools::GetTPString8Pool(), "missilebutton")),
      m_pTargetAnimation(TNULL),
      m_iUnk194(0),
      m_fUnk198(17.0f)
{
    m_iTriggerOnce = 1;
}

APropSwitchTarget::~APropSwitchTarget()
{
    if (m_pAnimatable && m_pTargetAnimation) {
        {
            TRef<ANamedAnimationSet> oRef;
            oRef = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
            oRef->RemoveAnimation(m_pTargetAnimation);
        }
        if (m_pTargetAnimation)
            delete m_pTargetAnimation;
    }
}

void APropSwitchTarget::Tick(TFLOAT a_fDeltaTime)
{
    if (m_ucEntityBits & 0x10)
        UpdateGlow(a_fDeltaTime);
}

void APropSwitchTarget::HandleMessage(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut)
{
    if ((a_iKey == 0xE || a_iKey == 0xF) && (m_iTriggerOnce == 0 || m_iSwitched == 0)) {
        if (m_pTargetAnimation)
            m_pAnimatable->PlayAnimation(g_strHit);
        APropSwitch::HandleMessage(a_pUnk, 0x71, a_pOut);
        m_iSwitched = 1;
    }
}

void APropSwitchTarget::PostCreate()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pTargetAnimation = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    if (m_pTargetAnimation->Create(&g_strHit, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec) == 1) {
        pSet->AddAnimation(m_pTargetAnimation);
    } else {
        if (m_pTargetAnimation)
            delete m_pTargetAnimation;
        m_pTargetAnimation = TNULL;
    }
    ANTWorldEntityAnimated::PostCreate();
}
