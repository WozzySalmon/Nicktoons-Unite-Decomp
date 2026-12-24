// Unit 0x7F1582C8-0x7F158850 (game/APropSwitchSlam.cpp): APropSwitchSlam
// (include/game/APropSwitchSlam.h).

#include <new>
// Nothing here uses it, but the original's .rodata has this header's
// "[ERROR] %s is to long..." (and its "" in the padding after "bad_alloc")
// before "slambutton".
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/APropSwitchSlam.h"

extern TPString8 lbl_80196C88;
extern T2GlobalAllocator lbl_80197624;

TDEFINE_CLASS(APropSwitchSlam, APropSwitch, 0x10000, 16);

APropSwitchSlam::APropSwitchSlam()
    : APropSwitch(TPString8::Create(TStringPools::GetTPString8Pool(), "slambutton")),
      m_pSlamAnimation(TNULL)
{
}

APropSwitchSlam::~APropSwitchSlam()
{
    if (m_pAnimD0 && m_pSlamAnimation) {
        {
            TRef<ANamedAnimationSet> oRef;
            oRef = m_pAnimD0->m_oAnimations.m_pNamedAnimationSet;
            oRef->RemoveAnimation(m_pSlamAnimation);
        }
        if (m_pSlamAnimation)
            delete m_pSlamAnimation;
    }
}

void APropSwitchSlam::HandleMessage(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut)
{
    if (m_iSwitched != 0)
        return;
    switch (a_iKey) {
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
        if (m_pSlamAnimation)
            m_pAnimD0->PlayAnimation(lbl_80196C88);
        APropSwitch::HandleMessage(a_pUnk, 0x71, a_pOut);
        m_iSwitched = 1;
        break;
    }
}

void APropSwitchSlam::PostCreate()
{
    ANamedAnimationSet *pSet = m_pAnimD0->m_oAnimations.GetNamedAnimationSet();

    m_pSlamAnimation = new ANamedAnimation(&lbl_80197624);

    ANamedAnimationSettings oVec;
    if (m_pSlamAnimation->Create(&lbl_80196C88, m_pAnimD0->GetModelRef()->GetSkeleton(), oVec) == 1) {
        pSet->AddAnimation(m_pSlamAnimation);
    } else {
        if (m_pSlamAnimation)
            delete m_pSlamAnimation;
        m_pSlamAnimation = TNULL;
    }
    ANTWorldEntityAnimated::PostCreate();
}
