// Unit 0x7F150F1C-0x7F15186C: APropTrampPlatform
// (include/game/APropTrampPlatform.h).

#include <new>
// This header's "" and "[ERROR]" message are in this unit's .rodata after
// "bad_alloc", as in APropPausedPlatform's.
#include "toshi/TRenderName.h"
#include "game/APropTrampPlatform.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk7F069E78.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
#include "toshi/TRef.h"

extern TPString8 lbl_80196E4C;
extern TPString8 lbl_80197128;
extern T2GlobalAllocator lbl_80197624;

TDEFINE_CLASS(APropTrampPlatform, APropLift, 0x10000, 16);

APropTrampPlatform::APropTrampPlatform() : m_fUnk278(3.5f), m_iUnk27C(1)
{
    m_pUnk270 = TNULL;
    m_pUnk274 = TNULL;
    Unk7F08461C(0);
}

APropTrampPlatform::~APropTrampPlatform()
{
    if (m_pUnk270 != TNULL)
        delete m_pUnk270;
    if (m_pAnimD0 != TNULL) {
        TRef<ANamedAnimationSet> oSet;
        oSet = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
        oSet->Unk7F023B6C(m_pUnk274);
    }
    if (m_pUnk274 != TNULL)
        delete m_pUnk274;
}

void APropTrampPlatform::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    m_pUnk270->Unk7F082B5C(a_fDeltaTime);

    if (m_iUnk27C == 1) {
        APropLift::Unk7F082B5C(a_fDeltaTime);
        return;
    }
    APropPlatform::Unk7F082B5C(a_fDeltaTime);
}

void APropTrampPlatform::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TPString8 *pName = static_cast<TPString8 *>(a_pUnk3);
    if (lbl_80197128 == *pName) {
        m_pUnk270->Unk7F0836B8(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
        Unk7F150928();
    }
}

void APropTrampPlatform::Unk7F150928()
{
    m_pAnimD0->PlayAnimation(lbl_80196E4C);
    TUnk7F02496C *pAnimation = m_pAnimD0->m_oUnk18.Unk7F024BC8();
    if (pAnimation != TNULL)
        pAnimation->Unk7F0246C8(m_fUnk278);
}

void APropTrampPlatform::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    APropLift::Unk7F0828CC(a_pProperties);

    TPString8Pool *pPool = TUnk80196050::GetTPString8Pool();
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        TPString8 strName = TPString8::Create(pPool, *oModel->Unk7F05BBD0(), TNULL);
        m_pUnk270 = new APropTramp(strName, this);
    }

    Unk7F1515E0();

    a_pProperties->Unk7F069CC4(m_iUnk27C, "LiftPattern");
    a_pProperties->Unk7F069F8C(m_strUnk280, "Stopper");
}

void APropTrampPlatform::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (a_pUnk != TNULL) {
        TINT iCompare;
        {
            const TString8 *pOur = &m_strUnk280.GetString8();
            TPString8 oOther(a_pUnk->m_strUnkB4);
            iCompare = pOur->CompareNoCase(oOther.GetString8().m_pBuffer, -1);
        }
        if (iCompare == 0) {
            m_iUnk170 = 0;
            m_iUnk1D0 = 1;
            return;
        }
    }
    APropLift::Unk7F08467C(a_pUnk, a_pUnk2);
}

void APropTrampPlatform::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::Unk7F083FF4(a_rcTransform);

    m_pUnk270->Unk7F083FF4(a_rcTransform);
}

void APropTrampPlatform::Unk7F084118(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::Unk7F084118(a_rcPosition);

    m_pUnk270->Unk7F084118(a_rcPosition);
}

void APropTrampPlatform::Unk7F1515E0()
{
    ANamedAnimationSet *pSet;
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        pSet = oSet;
    }

    TUnk7F022F6C *pAnimation = new TUnk7F022F6C(&lbl_80197624);
    m_pUnk274 = pAnimation;

    TUnk7F023748 oVec;
    oVec.Initialise();

    TBOOL bAdded;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        bAdded = pAnimation->Unk7F02322C(&lbl_80196E4C, oModel->Unk7F05BBAC(), oVec);
    }
    if (bAdded == 1)
        pSet->Unk7F023B34(pAnimation);
}
