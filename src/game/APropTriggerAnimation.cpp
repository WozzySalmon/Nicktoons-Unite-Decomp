// Unit 0x7F1541D4-0x7F1546BC: APropTriggerAnimation.
#include <new>
// TRenderName.h's two strings follow "bad_alloc" in the original's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropTriggerAnimation.h"
#include "game/AWorldPropAnimated.h"

TDEFINE_CLASS(APropTriggerAnimation, APropTrigger, 0x0, 16);

APropTriggerAnimation::APropTriggerAnimation()
    : m_fSpeed(1.0f), m_iTriggerOnce(1), m_fDelayTime(0.0f), m_iState120(0),
      m_iLoop(0), m_iPlaying(0), m_fTimeLeft(0.0f), m_fDelay(0.0f)
{
}

APropTriggerAnimation::~APropTriggerAnimation()
{
}

void APropTriggerAnimation::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fTimeLeft > 0.0f)
        m_fTimeLeft -= a_fDeltaTime;

    TINT iState = m_iState120;
    if (iState == 1) {
        if (m_fDelayTime > 0.0f)
            m_fDelayTime -= a_fDeltaTime;
        else {
            ANTWorldEntity *pEntity = GetFirstTarget();
            TFLOAT fSpeed = m_fSpeed;
            m_fTimeLeft = ((AWorldPropAnimated *)pEntity)->PlayNamedAnimation(m_strAnimationName, fSpeed, m_iLoop);
            m_iPlaying = iState;
            m_iState120 = 0;
        }
    }
    APropTrigger::Tick(a_fDeltaTime);
}

void APropTriggerAnimation::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);
    a_pProperties->GetValue(m_strAnimationName, "AnimationName");
    a_pProperties->GetValue(m_fSpeed, "Speed");
    a_pProperties->GetFlag(m_iLoop, "Loop");
    a_pProperties->GetFlag(m_iTriggerOnce, "TriggerOnce");
    a_pProperties->GetFloat(m_fDelay, "Delay");
}

void APropTriggerAnimation::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    ATriggerUtil *pList = this;
    if (pList->GetFirstTarget() == TNULL)
        return;
    AWorldPropAnimated *pProp = (AWorldPropAnimated *)pList->GetFirstTarget();
    TClass *pPropClass = &AWorldPropAnimated::ms_oClass;
    if (pProp->GetClass()->IsA(pPropClass) == false)
        return;
    if (m_iPlaying != 0 && m_iTriggerOnce != 0)
        return;
    if (m_fTimeLeft > 0.0f)
        return;
    if (AcceptsObject(a_rObject) == false)
        return;
    if (pList->GetFirstTarget() == TNULL)
        return;
    m_iState120 = 1;
    m_fDelayTime = m_fDelay;
}
