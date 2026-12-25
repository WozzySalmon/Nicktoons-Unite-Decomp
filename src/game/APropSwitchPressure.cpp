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

extern TPString8 g_strAnimOff;
extern TPString8 g_strAnimOn;
extern TINT g_strSwitch;
extern T2GlobalAllocator g_oGlobalAllocator;

TDEFINE_CLASS(APropSwitchPressure, APropSwitch, 0x10000, 16);

APropSwitchPressure::APropSwitchPressure()
    : APropSwitch(TPString8::Create(TStringPools::GetTPString8Pool(), "pressurebutton")),
      m_pPressAnimation1(TNULL),
      m_pPressAnimation2(TNULL),
      m_iPressState(3),
      m_iUnk19C(0)
{
}

APropSwitchPressure::~APropSwitchPressure()
{
    if (m_pAnimatable) {
        if (m_pPressAnimation1) {
            {
                TRef<ANamedAnimationSet> oRef;
                oRef = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
                oRef->RemoveAnimation(m_pPressAnimation1);
            }
            if (m_pPressAnimation1)
                delete m_pPressAnimation1;
        }
        if (m_pPressAnimation2) {
            {
                TRef<ANamedAnimationSet> oRef;
                oRef = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
                oRef->RemoveAnimation(m_pPressAnimation2);
            }
            if (m_pPressAnimation2)
                delete m_pPressAnimation2;
        }
    }
}

void APropSwitchPressure::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TBOOL bUnk = TTRUE;
    if (g_strSwitch == *(TINT *)a_pUnk3)
        bUnk = TFALSE;
    if (bUnk != TFALSE)
        return;
    m_fPressTime = 0.2f;
    switch (m_iPressState) {
    case 3:
        m_pAnimatable->PlayAnimation(g_strAnimOn);
        m_iPressState = 1;
        break;
    case 2:
        PlayAnimationFromSamePoint(g_strAnimOn);
        m_iPressState = 1;
        break;
    case 0:
        APropSwitch::HandleMessage(&a_rObject, 0x71, a_pUnk);
        m_iSwitched = 1;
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
            PlayAnimationFromSamePoint(g_strAnimOff);
            m_iPressState = 2;
        } else if (m_iPressState == 0) {
            m_pAnimatable->PlayAnimation(g_strAnimOff);
            m_iPressState = 2;
        }
    }
    if (m_iPressState == 1 && m_pAnimatable->IsAnimationDone(g_strAnimOn) == 1) {
        APropSwitch::HandleMessage((TObject *)this, 0x71, TNULL);
        m_iSwitched = 1;
        m_iPressState = 0;
    }
    if (m_iPressState == 2 && m_pAnimatable->IsAnimationDone(g_strAnimOff) == 1)
        m_iPressState = 3;
}

void APropSwitchPressure::PlayAnimationFromSamePoint(const TPString8 &a_rName)
{
    AToshiAnimationRef *pAnimation = m_pAnimatable->m_oAnimations.GetMainAnimation();
    if (pAnimation) {
        TFLOAT fTime = pAnimation->GetDuration() - pAnimation->GetTime();
        m_pAnimatable->PlayAnimation(a_rName);
        pAnimation->SetTime(fTime);
    }
}

void APropSwitchPressure::PostCreate()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pPressAnimation1 = new ANamedAnimation(&g_oGlobalAllocator);
    m_pPressAnimation2 = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    if (m_pPressAnimation1->Create(&g_strAnimOn, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec) == 1)
        pSet->AddAnimation(m_pPressAnimation1);
    if (m_pPressAnimation2->Create(&g_strAnimOff, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec) == 1)
        pSet->AddAnimation(m_pPressAnimation2);

    ANTWorldEntityAnimated::PostCreate();
}
