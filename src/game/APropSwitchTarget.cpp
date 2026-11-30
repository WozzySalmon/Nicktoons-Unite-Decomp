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

extern TPString8 lbl_80196C88;
extern T2GlobalAllocator lbl_80197624;

static inline ANamedAnimationSet *GetSet(APropSwitchTarget *a_pThis)
{
    return a_pThis->m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
}

TDEFINE_CLASS(APropSwitchTarget, APropSwitch, 0x10000, 16);

APropSwitchTarget::APropSwitchTarget()
    : APropSwitch(TPString8::Create(TUnk80196050::GetTPString8Pool(), "missilebutton")),
      m_pUnk190(TNULL),
      m_iUnk194(0),
      m_fUnk198(17.0f)
{
    m_iUnk174 = 1;
}

APropSwitchTarget::~APropSwitchTarget()
{
    if (m_pAnimD0 && m_pUnk190) {
        {
            TRef<ANamedAnimationSet> oRef;
            oRef = GetSet(this);
            oRef->Unk7F023B6C(m_pUnk190);
        }
        if (m_pUnk190)
            delete m_pUnk190;
    }
}

void APropSwitchTarget::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_ucUnkB8 & 0x10)
        Unk7F156F48(a_fDeltaTime);
}

void APropSwitchTarget::Unk7F084650(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut)
{
    if ((a_iKey == 0xE || a_iKey == 0xF) && (m_iUnk174 == 0 || m_iUnk170 == 0)) {
        if (m_pUnk190)
            m_pAnimD0->PlayAnimation(lbl_80196C88);
        APropSwitch::Unk7F084650(a_pUnk, 0x71, a_pOut);
        m_iUnk170 = 1;
    }
}

void APropSwitchTarget::Unk7F084654()
{
    ANamedAnimationSet *pSet = GetSet(this);
    ANamedAnimationSet *pFirst;
    {
        TRef<ANamedAnimationSet> oRef;
        oRef = pSet;
        pFirst = oRef.Get();
    }

    m_pUnk190 = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.Initialise();
    TUnk7F022F6C *pAnim = m_pUnk190;

    TBOOL bResult;
    {
        TRef<AModelInstance> oRef;
        oRef = m_pAnimD0->GetModelInstance();
        bResult = pAnim->Unk7F02322C(&lbl_80196C88, oRef->Unk7F05BBAC(), oVec);
    }

    if (bResult == 1) {
        pFirst->Unk7F023B34(m_pUnk190);
    } else {
        if (m_pUnk190)
            delete m_pUnk190;
        m_pUnk190 = TNULL;
    }
    ANTWorldEntityAnimated::Unk7F084654();
}
