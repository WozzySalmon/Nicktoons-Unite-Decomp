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

extern T2GlobalAllocator g_oGlobalAllocator;

TDEFINE_CLASS(APropLever, APropSwitch, 0x10000, 16);

// The pooled animation name is this unit's TPString8Static at 0x8012AF90.
static TPString8Static s_strPulled = "Pulled";

APropLever::APropLever()
    : APropSwitch(TPString8::Create(TStringPools::GetTPString8Pool(), "lever")),
      m_pLeverAnimation(TNULL)
{
    m_fUnk194 = 0.0f;
}

APropLever::~APropLever()
{
    if (m_pAnimatable && m_pLeverAnimation) {
        {
            TRef<ANamedAnimationSet> oRef;
            oRef = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
            oRef->RemoveAnimation(m_pLeverAnimation);
        }
        if (m_pLeverAnimation)
            delete m_pLeverAnimation;
    }
}

void APropLever::Tick(TFLOAT a_fDeltaTime)
{
    APropSwitch::Tick(a_fDeltaTime);
}

void APropLever::HandleMessage(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut)
{
    if (a_iKey == 0x71) {
        if (m_pLeverAnimation) {
            m_pAnimatable->PlayAnimation(s_strPulled.m_oString);
            m_fUseDelay = 1.0f;
        }
        if (!m_iSwitched || !m_iTriggerOnce) {
            APropSwitch::HandleMessage(a_pUnk, 0x71, a_pOut);
            m_iSwitched = 1;
        }
    }
}

void APropLever::ProcessParams(AEntityParams *a_pProperties)
{
    APropSwitch::ProcessParams(a_pProperties);
    {
        TRef<AModelInstance> oRef(m_pAnimatable->GetModelRef());
        oRef->SetUVMode0();
    }
    CreateAnimations();
}

void APropLever::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pLeverAnimation = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    if (m_pLeverAnimation->Create(&s_strPulled.m_oString, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec) == 1) {
        pSet->AddAnimation(m_pLeverAnimation);
    } else {
        if (m_pLeverAnimation)
            delete m_pLeverAnimation;
        m_pLeverAnimation = TNULL;
    }
}
