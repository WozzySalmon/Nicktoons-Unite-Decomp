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
#include "game/ATimmyWeapon.h"
#include "game/APlayerEntity.h"
#include "game/ATimmy.h"
#include "game/APropValve.h"

extern T2GlobalAllocator lbl_80197624;

// The pooled animation name. Its definition is after TDEFINE_CLASS so GCC
// writes the class name before it in .rodata and in .bss.
extern TPString8Static s_strAPropValveValveOpen;

TDEFINE_CLASS(APropValve, APropSwitch, 0x10000, 16);

TPString8Static s_strAPropValveValveOpen = "valve_open";

APropValve::APropValve()
    : APropSwitch(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Valve")),
      m_pUnk190(TNULL),
      m_fUnk194(0.0f)
{
}

APropValve::~APropValve()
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

void APropValve::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropSwitch::Unk7F082B5C(a_fDeltaTime);
}

void APropValve::Unk7F084650(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut)
{
    if (a_iKey == 0x71 && (m_iUnk170 == 0 || m_iUnk174 == 0)) {
        TObject &rObject = *(TObject *)a_pUnk;
        TClass *pTimmyClass = &ATimmy::ms_oClass;
        if (rObject.GetClass()->IsA(pTimmyClass)
            && static_cast<APlayerEntity &>(rObject).m_iUnk174 == 2) {
            if (m_pUnk190) {
                m_pAnimD0->PlayAnimation(s_strAPropValveValveOpen.m_oString);
                m_fUnk180 = 1.0f;
            }
            APropSwitch::Unk7F084650(a_pUnk, a_iKey, a_pOut);
            m_iUnk170 = 1;
        }
    }
}

void APropValve::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    APropSwitch::Unk7F0828CC(a_pProperties);
    Unk7F159944();
}

void APropValve::Unk7F159944()
{
    ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
    ANamedAnimationSet *pFirst;
    {
        TRef<ANamedAnimationSet> oRef(pSet);
        pFirst = oRef.Get();
    }

    m_pUnk190 = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.Initialise();

    TBOOL bResult = TFALSE;
    {
        TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
        bResult = m_pUnk190->Unk7F02322C(&s_strAPropValveValveOpen.m_oString, oRef->Unk7F05BBAC(), oVec);
    }

    if (bResult == 1) {
        pFirst->Unk7F023B34(m_pUnk190);
    } else {
        if (m_pUnk190)
            delete m_pUnk190;
        m_pUnk190 = TNULL;
    }
}
