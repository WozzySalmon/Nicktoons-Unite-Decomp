// Unit 0x7F157324-0x7F157BDC (game/APropSwitchPressure.cpp):
// APropSwitchPressure (include/game/APropSwitchPressure.h).

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR] %s is to long..."
// before "pressurebutton".
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/APropSwitchPressure.h"

extern TPString8 lbl_80196E6C;
extern TPString8 lbl_80196E70;
extern TINT lbl_8019727C;
extern T2GlobalAllocator lbl_80197624;

static inline ANamedAnimationSet *GetSet(APropSwitchPressure *a_pThis)
{
    return a_pThis->m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
}

TDEFINE_CLASS(APropSwitchPressure, APropSwitch, 0x10000, 16);

APropSwitchPressure::APropSwitchPressure()
    : APropSwitch(TPString8::Create(TUnk80196050::GetTPString8Pool(), "pressurebutton")),
      m_pUnk190(TNULL),
      m_pUnk194(TNULL),
      m_iUnk198(3),
      m_iUnk19C(0)
{
}

APropSwitchPressure::~APropSwitchPressure()
{
    if (m_pAnimD0) {
        if (m_pUnk190) {
            {
                TRef<ANamedAnimationSet> oRef;
                oRef = GetSet(this);
                oRef->Unk7F023B6C(m_pUnk190);
            }
            if (m_pUnk190)
                delete m_pUnk190;
        }
        if (m_pUnk194) {
            {
                TRef<ANamedAnimationSet> oRef;
                oRef = GetSet(this);
                oRef->Unk7F023B6C(m_pUnk194);
            }
            if (m_pUnk194)
                delete m_pUnk194;
        }
    }
}

void APropSwitchPressure::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TBOOL bUnk = TTRUE;
    if (lbl_8019727C == *(TINT *)a_pUnk3)
        bUnk = TFALSE;
    if (bUnk != TFALSE)
        return;
    m_fUnk1A0 = 0.2f;
    switch (m_iUnk198) {
    case 3:
        m_pAnimD0->PlayAnimation(lbl_80196E70);
        m_iUnk198 = 1;
        break;
    case 2:
        Unk7F1577D8(lbl_80196E70);
        m_iUnk198 = 1;
        break;
    case 0:
        APropSwitch::Unk7F084650(&a_rObject, 0x71, a_pUnk);
        m_iUnk170 = 1;
        break;
    }
}

void APropSwitchPressure::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropSwitch::Unk7F082B5C(a_fDeltaTime);
    if (m_iUnk198 == 3)
        return;
    m_fUnk1A0 -= a_fDeltaTime;
    if (!(m_fUnk1A0 > 0.0f)) {
        if (m_iUnk198 == 1) {
            Unk7F1577D8(lbl_80196E6C);
            m_iUnk198 = 2;
        } else if (m_iUnk198 == 0) {
            m_pAnimD0->PlayAnimation(lbl_80196E6C);
            m_iUnk198 = 2;
        }
    }
    if (m_iUnk198 == 1 && m_pAnimD0->Unk7F020ECC(lbl_80196E70) == 1) {
        APropSwitch::Unk7F084650((TObject *)this, 0x71, TNULL);
        m_iUnk170 = 1;
        m_iUnk198 = 0;
    }
    if (m_iUnk198 == 2 && m_pAnimD0->Unk7F020ECC(lbl_80196E6C) == 1)
        m_iUnk198 = 3;
}

void APropSwitchPressure::Unk7F1577D8(const TPString8 &a_rName)
{
    TUnk7F02496C *pAnimation = m_pAnimD0->m_oUnk18.Unk7F024BC8();
    if (pAnimation) {
        TFLOAT fTime = pAnimation->Unk7F024674() - pAnimation->Unk7F02470C();
        m_pAnimD0->PlayAnimation(a_rName);
        pAnimation->Unk7F024680(fTime);
    }
}

void APropSwitchPressure::Unk7F084654()
{
    ANamedAnimationSet *pFirst;
    {
        TRef<ANamedAnimationSet> oRef(GetSet(this));
        pFirst = oRef.Get();
    }

    m_pUnk190 = new TUnk7F022F6C(&lbl_80197624);
    m_pUnk194 = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.Initialise();

    TUnk7F022F6C *pFirstAnim = m_pUnk190;
    TUnk7F022F6C *pSecondAnim = m_pUnk194;
    TBOOL bFirst;
    {
        TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
        TUnk7F05BBAC *pModel = oRef->Unk7F05BBAC();
        bFirst = pFirstAnim->Unk7F02322C(&lbl_80196E70, pModel, oVec);
    }
    if (bFirst == 1)
        pFirst->Unk7F023B34(m_pUnk190);

    TBOOL bSecond;
    {
        TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
        TUnk7F05BBAC *pModel = oRef->Unk7F05BBAC();
        bSecond = pSecondAnim->Unk7F02322C(&lbl_80196E6C, pModel, oVec);
    }
    if (bSecond == 1)
        pFirst->Unk7F023B34(m_pUnk194);

    ANTWorldEntityAnimated::Unk7F084654();
}
