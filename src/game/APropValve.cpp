// Unit 0x7F1595C8-0x7F159C30: APropValve (include/game/APropValve.h).

#include <new>
// The original's .rodata has this header's "[ERROR] %s is to long..."
// (and its "" in the padding after "bad_alloc") before "Valve".
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "toshi/TPString8Static.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRef.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/APlayerEntity.h"
#include "game/ATimmy.h"
#include "game/APropValve.h"

extern T2GlobalAllocator g_oGlobalAllocator;

// The pooled animation name. Its definition is after TDEFINE_CLASS so GCC
// writes the class name before it in .rodata and in .bss.
extern TPString8Static s_strAPropValveValveOpen;

TDEFINE_CLASS(APropValve, APropSwitch, 0x10000, 16);

TPString8Static s_strAPropValveValveOpen = "valve_open";

APropValve::APropValve()
    : APropSwitch(TPString8::Create(TStringPools::GetTPString8Pool(), "Valve")),
      m_pValveAnimation(TNULL),
      m_fUnk194(0.0f)
{
}

APropValve::~APropValve()
{
    if (m_pAnimatable && m_pValveAnimation) {
        {
            TRef<ANamedAnimationSet> oRef;
            oRef = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
            oRef->RemoveAnimation(m_pValveAnimation);
        }
        if (m_pValveAnimation)
            delete m_pValveAnimation;
    }
}

void APropValve::Tick(TFLOAT a_fDeltaTime)
{
    APropSwitch::Tick(a_fDeltaTime);
}

void APropValve::HandleMessage(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut)
{
    if (a_iKey == 0x71 && (m_iSwitched == 0 || m_iTriggerOnce == 0)) {
        TObject &rObject = *(TObject *)a_pUnk;
        TClass *pTimmyClass = &ATimmy::ms_oClass;
        if (rObject.GetClass()->IsA(pTimmyClass)
            && static_cast<APlayerEntity &>(rObject).m_iWeapon == 2) {
            if (m_pValveAnimation) {
                m_pAnimatable->PlayAnimation(s_strAPropValveValveOpen.m_oString);
                m_fUseDelay = 1.0f;
            }
            APropSwitch::HandleMessage(a_pUnk, a_iKey, a_pOut);
            m_iSwitched = 1;
        }
    }
}

void APropValve::ProcessParams(AEntityParams *a_pProperties)
{
    APropSwitch::ProcessParams(a_pProperties);
    CreateAnimations();
}

void APropValve::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pValveAnimation = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    if (m_pValveAnimation->Create(&s_strAPropValveValveOpen.m_oString, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec) == 1) {
        pSet->AddAnimation(m_pValveAnimation);
    } else {
        if (m_pValveAnimation)
            delete m_pValveAnimation;
        m_pValveAnimation = TNULL;
    }
}
