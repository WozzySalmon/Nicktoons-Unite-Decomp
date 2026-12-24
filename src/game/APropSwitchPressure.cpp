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

TDEFINE_CLASS(APropSwitchPressure, APropSwitch, 0x10000, 16);

APropSwitchPressure::APropSwitchPressure()
    : APropSwitch(TPString8::Create(TStringPools::GetTPString8Pool(), "pressurebutton")),
      m_apPressAnimations(TNULL),
      m_pUnk194(TNULL),
      m_iPressState(3),
      m_iUnk19C(0)
{
}

APropSwitchPressure::~APropSwitchPressure()
{
    if (m_pAnimD0) {
        if (m_apPressAnimations) {
            {
                TRef<ANamedAnimationSet> oRef;
                oRef = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
                oRef->RemoveAnimation(m_apPressAnimations);
            }
            if (m_apPressAnimations)
                delete m_apPressAnimations;
        }
        if (m_pUnk194) {
            {
                TRef<ANamedAnimationSet> oRef;
                oRef = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
                oRef->RemoveAnimation(m_pUnk194);
            }
            if (m_pUnk194)
                delete m_pUnk194;
        }
    }
}

void APropSwitchPressure::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TBOOL bUnk = TTRUE;
    if (lbl_8019727C == *(TINT *)a_pUnk3)
        bUnk = TFALSE;
    if (bUnk != TFALSE)
        return;
    m_fPressTime = 0.2f;
    switch (m_iPressState) {
    case 3:
        m_pAnimD0->PlayAnimation(lbl_80196E70);
        m_iPressState = 1;
        break;
    case 2:
        PlayAnimationFromSamePoint(lbl_80196E70);
        m_iPressState = 1;
        break;
    case 0:
        APropSwitch::HandleMessage(&a_rObject, 0x71, a_pUnk);
        m_iUnk170 = 1;
        break;
    }
}

void APropSwitchPressure::Tick(TFLOAT a_fDeltaTime)
{
    APropSwitch::Tick(a_fDeltaTime);
    if (m_iPressState == 3)
        return;
    m_fPressTime -= a_fDeltaTime;
    if (m_fPressTime <= 0.0f) {
        if (m_iPressState == 1) {
            PlayAnimationFromSamePoint(lbl_80196E6C);
            m_iPressState = 2;
        } else if (m_iPressState == 0) {
            m_pAnimD0->PlayAnimation(lbl_80196E6C);
            m_iPressState = 2;
        }
    }
    if (m_iPressState == 1 && m_pAnimD0->IsAnimationDone(lbl_80196E70) == 1) {
        APropSwitch::HandleMessage((TObject *)this, 0x71, TNULL);
        m_iUnk170 = 1;
        m_iPressState = 0;
    }
    if (m_iPressState == 2 && m_pAnimD0->IsAnimationDone(lbl_80196E6C) == 1)
        m_iPressState = 3;
}

void APropSwitchPressure::PlayAnimationFromSamePoint(const TPString8 &a_rName)
{
    AToshiAnimationRef *pAnimation = m_pAnimD0->m_oUnk18.GetMainAnimation();
    if (pAnimation) {
        TFLOAT fTime = pAnimation->GetDuration() - pAnimation->GetTime();
        m_pAnimD0->PlayAnimation(a_rName);
        pAnimation->SetTime(fTime);
    }
}

void APropSwitchPressure::PostCreate()
{
    ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.GetNamedAnimationSet();

    m_apPressAnimations = new ANamedAnimation(&lbl_80197624);
    m_pUnk194 = new ANamedAnimation(&lbl_80197624);

    ANamedAnimationSettings oVec;
    if (m_apPressAnimations->Create(&lbl_80196E70, m_pAnimD0->GetModelRef()->GetSkeleton(), oVec) == 1)
        pSet->AddAnimation(m_apPressAnimations);
    if (m_pUnk194->Create(&lbl_80196E6C, m_pAnimD0->GetModelRef()->GetSkeleton(), oVec) == 1)
        pSet->AddAnimation(m_pUnk194);

    ANTWorldEntityAnimated::PostCreate();
}
