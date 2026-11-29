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

void APropTriggerAnimation::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk114 <= 0.0f))
        m_fUnk114 -= a_fDeltaTime;

    TINT iState = m_iState120;
    if (iState == 1) {
        if (!(m_fUnk11C <= 0.0f))
            m_fUnk11C -= a_fDeltaTime;
        else {
            ANTWorldEntity *pEntity = Unk7F13F218();
            TFLOAT fSpeed = m_fSpeed;
            m_fUnk114 = ((AWorldPropAnimated *)pEntity)->Unk7F13DC64(m_strAnimationName, fSpeed, m_iUnk108);
            m_iUnk110 = iState;
            m_iState120 = 0;
        }
    }
    APropTrigger::Unk7F082B5C(a_fDeltaTime);
}

void APropTriggerAnimation::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    APropTrigger::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F06A0D4(m_strAnimationName, "AnimationName");
    a_pProperties->Unk7F069E78(m_fSpeed, "Speed");
    a_pProperties->Unk7F069E98(m_iUnk108, "Loop");
    a_pProperties->Unk7F069E98(m_iUnk10C, "TriggerOnce");
    a_pProperties->Unk7F069C10(m_fUnk118, "Delay");
}

void APropTriggerAnimation::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TUnk7F13ED24 *pList = this;
    if (pList->Unk7F13F218() == TNULL)
        return;
    AWorldPropAnimated *pProp = (AWorldPropAnimated *)pList->Unk7F13F218();
    TClass *pPropClass = &AWorldPropAnimated::ms_oClass;
    if (pProp->GetClass()->IsA(pPropClass) == false)
        return;
    if (m_iUnk110 != 0 && m_iUnk10C != 0)
        return;
    if (m_fUnk114 > 0.0f)
        return;
    if (Unk7F153FCC(a_rObject) == false)
        return;
    if (pList->Unk7F13F218() == TNULL)
        return;
    m_iState120 = 1;
    m_fUnk11C = m_fUnk118;
}
