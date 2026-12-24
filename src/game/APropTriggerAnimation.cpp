// Unit 0x7F1541D4-0x7F1546BC: APropTriggerAnimation.
#include <new>
// TRenderName.h's two strings follow "bad_alloc" in the original's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropTriggerAnimation.h"
#include "game/AWorldPropAnimated.h"

TDEFINE_CLASS(APropTriggerAnimation, APropTrigger, 0x0, 16);

APropTriggerAnimation::APropTriggerAnimation()
    : m_fSpeed(1.0f), m_iUnk10C(1), m_fUnk11C(0.0f), m_iState120(0),
      m_iUnk108(0), m_iUnk110(0), m_fUnk114(0.0f), m_fUnk118(0.0f)
{
}

APropTriggerAnimation::~APropTriggerAnimation()
{
}

void APropTriggerAnimation::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fUnk114 > 0.0f)
        m_fUnk114 -= a_fDeltaTime;

    TINT iState = m_iState120;
    if (iState == 1) {
        if (m_fUnk11C > 0.0f)
            m_fUnk11C -= a_fDeltaTime;
        else {
            ANTWorldEntity *pEntity = GetFirstTarget();
            TFLOAT fSpeed = m_fSpeed;
            m_fUnk114 = ((AWorldPropAnimated *)pEntity)->PlayNamedAnimation(m_strAnimationName, fSpeed, m_iUnk108);
            m_iUnk110 = iState;
            m_iState120 = 0;
        }
    }
    APropTrigger::Tick(a_fDeltaTime);
}

void APropTriggerAnimation::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);
    a_pProperties->Unk7F06A0D4(m_strAnimationName, "AnimationName");
    a_pProperties->Unk7F069E78(m_fSpeed, "Speed");
    a_pProperties->Unk7F069E98(m_iUnk108, "Loop");
    a_pProperties->Unk7F069E98(m_iUnk10C, "TriggerOnce");
    a_pProperties->Unk7F069C10(m_fUnk118, "Delay");
}

void APropTriggerAnimation::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    ATriggerUtil *pList = this;
    if (pList->GetFirstTarget() == TNULL)
        return;
    AWorldPropAnimated *pProp = (AWorldPropAnimated *)pList->GetFirstTarget();
    TClass *pPropClass = &AWorldPropAnimated::ms_oClass;
    if (pProp->GetClass()->IsA(pPropClass) == false)
        return;
    if (m_iUnk110 != 0 && m_iUnk10C != 0)
        return;
    if (m_fUnk114 > 0.0f)
        return;
    if (AcceptsObject(a_rObject) == false)
        return;
    if (pList->GetFirstTarget() == TNULL)
        return;
    m_iState120 = 1;
    m_fUnk11C = m_fUnk118;
}
