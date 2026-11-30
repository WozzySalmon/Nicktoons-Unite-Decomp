// Unit 0x7F157BDC-0x7F1582C8 (was game/Unk7F157BDC.cpp):
// APropSwitchQuarterBackSmash (include/game/APropSwitchQuarterBackSmash.h).

#include <new>
// The original's .rodata has this header's "[ERROR]" message before
// "wallslam", as in game/APropSwitchSlam.cpp.
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/AJimmy.h"
#include "game/AEnemy.h"
#include "game/APropSwitchQuarterBackSmash.h"

extern TPString8 lbl_80196C88;
extern T2GlobalAllocator lbl_80197624;
extern TINT lbl_8019727C;

TDEFINE_CLASS(APropSwitchQuarterBackSmash, APropSwitch, 0x10000, 16);

APropSwitchQuarterBackSmash::APropSwitchQuarterBackSmash()
    : APropSwitch(TPString8::Create(TUnk80196050::GetTPString8Pool(), "wallslam")),
      m_pUnk190(TNULL),
      m_iUnk194(0)
{
}

APropSwitchQuarterBackSmash::~APropSwitchQuarterBackSmash()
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

void APropSwitchQuarterBackSmash::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TBOOL bSkip = 1;
    if (lbl_8019727C == *(TINT *)a_pUnk3)
        bSkip = 0;
    if (bSkip == 0 && (Unk7F15814C(a_rObject) == 1 || Unk7F1580A4(a_rObject) == 1) && m_iUnk194 == 0) {
        m_iUnk194 = 1;
        if (m_pUnk190)
            m_pAnimD0->PlayAnimation(lbl_80196C88);
        APropSwitch::Unk7F084650(&a_rObject, 0x71, TNULL);
    }
}

void APropSwitchQuarterBackSmash::Unk7F084654()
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

TBOOL APropSwitchQuarterBackSmash::Unk7F1580A4(TObject &a_rObject)
{
    TClass *pClass = &AJimmy::ms_oClass;
    if (a_rObject.GetClass()->IsA(pClass) == 1) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(a_rObject);
        if (rEntity.Unk7F084624() == 0x87 || rEntity.Unk7F084624() == 0x88)
            return 1;
    }
    return 0;
}

TBOOL APropSwitchQuarterBackSmash::Unk7F15814C(TObject &a_rObject)
{
    TClass *pClass = &AEnemy::ms_oClass;
    if (a_rObject.GetClass()->IsA(pClass) == 1) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(a_rObject);
        if (rEntity.Unk7F084624() == 0xC)
            return 1;
    }
    return 0;
}
