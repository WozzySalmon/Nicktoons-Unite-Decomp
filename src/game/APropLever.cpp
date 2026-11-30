// Unit 0x7F15648C-0x7F156B48 (was game/Unk7F15648C.cpp): APropLever
// (include/game/APropLever.h).

#include <new>
// The original's .rodata has this header's unused "[ERROR]" message after
// "bad_alloc", before "lever", the float constants and the vtables.
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/APropLever.h"

extern T2GlobalAllocator lbl_80197624;

TDEFINE_CLASS(APropLever, APropSwitch, 0x10000, 16);

// The pooled animation name is this unit's TPString8Static at 0x8012AF90.
static TPString8Static s_strPulled = "Pulled";

APropLever::APropLever()
    : APropSwitch(TPString8::Create(TUnk80196050::GetTPString8Pool(), "lever")),
      m_pUnk190(TNULL)
{
    m_fUnk194 = 0.0f;
}

APropLever::~APropLever()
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

void APropLever::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropSwitch::Unk7F082B5C(a_fDeltaTime);
}

void APropLever::Unk7F084650(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut)
{
    if (a_iKey == 0x71) {
        if (m_pUnk190) {
            m_pAnimD0->PlayAnimation(s_strPulled.m_oString);
            m_fUnk180 = 1.0f;
        }
        if (!m_iUnk170 || !m_iUnk174) {
            APropSwitch::Unk7F084650(a_pUnk, 0x71, a_pOut);
            m_iUnk170 = 1;
        }
    }
}

void APropLever::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    APropSwitch::Unk7F0828CC(a_pProperties);
    {
        TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
        oRef->Unk7F05CB24();
    }
    Unk7F15686C();
}

void APropLever::Unk7F15686C()
{
    ANamedAnimationSet *pFirst;
    {
        TRef<ANamedAnimationSet> oRef(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        pFirst = oRef.Get();
    }

    m_pUnk190 = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.Initialise();

    TBOOL bResult;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        bResult = m_pUnk190->Unk7F02322C(&s_strPulled.m_oString, oModel->Unk7F05BBAC(), oVec);
    }

    if (bResult == 1) {
        pFirst->Unk7F023B34(m_pUnk190);
    } else {
        if (m_pUnk190)
            delete m_pUnk190;
        m_pUnk190 = TNULL;
    }
}
