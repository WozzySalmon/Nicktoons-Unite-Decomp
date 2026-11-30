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
#include "game/TUnk801959A0.h"
#include "game/APlayerEntity.h"
#include "game/APropSwitchSlamRepeating.h"

extern TPString8 lbl_80196C88;
extern T2GlobalAllocator lbl_80197624;

static inline ANamedAnimationSet *GetSet(APropSwitchSlamRepeating *a_pThis)
{
    return a_pThis->m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
}

TDEFINE_CLASS(APropSwitchSlamRepeating, APropSwitch, 0x10000, 16);

APropSwitchSlamRepeating::APropSwitchSlamRepeating()
    : APropSwitch(TPString8::Create(TUnk80196050::GetTPString8Pool(), "slambutton")),
      m_pUnk190(TNULL), m_iUnk194(0)
{
}

APropSwitchSlamRepeating::~APropSwitchSlamRepeating()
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

void APropSwitchSlamRepeating::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk194 == 1 && !Unk7F158D78()) {
        m_pAnimD0->PlayAnimation(lbl_80196C88);
        m_pAnimD0->Unk7F021050(lbl_80196C88, 0.0f);
        m_iUnk194 = 0;
    }
}

void APropSwitchSlamRepeating::Unk7F084650(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut)
{
    if (m_iUnk170 != 0 && m_iUnk174 != 0)
        return;
    switch (a_iKey) {
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
        if (m_pUnk190) {
            m_pAnimD0->Unk7F0210AC();
            m_pAnimD0->PlayAnimation(lbl_80196C88);
        }
        APropSwitch::Unk7F084650(a_pUnk, 0x71, a_pOut);
        m_iUnk170 = 1;
        if (m_iUnk174 != 0) {
            m_iUnk194 = 2;
            return;
        }
        m_iUnk194 = 1;
        break;
    }
}

void APropSwitchSlamRepeating::Unk7F084654()
{
    ANamedAnimationSet *pFirst;
    {
        TRef<ANamedAnimationSet> oRef;
        oRef = GetSet(this);
        pFirst = oRef.Get();
    }

    m_pUnk190 = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.Initialise();

    TBOOL bResult;
    {
        TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
        bResult = m_pUnk190->Unk7F02322C(&lbl_80196C88, oRef->Unk7F05BBAC(), oVec);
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

TBOOL APropSwitchSlamRepeating::Unk7F158D78()
{
    TUINT32 uiCount;
    TUINT32 uiIndex = 0;
    TUnk7F075B94Result *pResults = TUnk801959A0::ms_pSingleton->Unk7F075B94(
        &m_vTranslation, &uiCount, TNULL, 0, 0x1F4, 0,
        1.0f);

    while (uiIndex < uiCount) {
        TVector4 oDelta = pResults[uiIndex].m_pEntity->m_vTranslation
            - m_vTranslation;
        if (!(oDelta.MagnitudeSq() > 1.0f)) {
            if (pResults[uiIndex].m_pEntity->GetClass()->IsA(&APlayerEntity::ms_oClass))
                return TTRUE;
        }
        ++uiIndex;
    }
    return TFALSE;
}
