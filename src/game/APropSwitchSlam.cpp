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
    : APropSwitch(TPString8::Create(TUnk80196050::GetTPString8Pool(), "slambutton")),
      m_pUnk190(TNULL)
{
}

APropSwitchSlam::~APropSwitchSlam()
{
    if (m_pAnimD0 && m_pUnk190) {
        {
            TRef<ANamedAnimationSet> oRef;
            oRef = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
            oRef->Unk7F023B6C(m_pUnk190);
        }
        if (m_pUnk190)
            delete m_pUnk190;
    }
}

void APropSwitchSlam::HandleMessage(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut)
{
    if (m_iUnk170 != 0)
        return;
    switch (a_iKey) {
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
        if (m_pUnk190)
            m_pAnimD0->PlayAnimation(lbl_80196C88);
        APropSwitch::HandleMessage(a_pUnk, 0x71, a_pOut);
        m_iUnk170 = 1;
        break;
    }
}

void APropSwitchSlam::PostCreate()
{
    ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.GetNamedAnimationSet();

    m_pUnk190 = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    if (m_pUnk190->Unk7F02322C(&lbl_80196C88, m_pAnimD0->GetModelRef()->Unk7F05BBAC(), oVec) == 1) {
        pSet->Unk7F023B34(m_pUnk190);
    } else {
        if (m_pUnk190)
            delete m_pUnk190;
        m_pUnk190 = TNULL;
    }
    ANTWorldEntityAnimated::PostCreate();
}
