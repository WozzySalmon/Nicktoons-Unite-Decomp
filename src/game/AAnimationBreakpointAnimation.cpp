// Unit 0x7F025A88-0x7F025DE4 (was game/AAnimationBreakpointAnimation.cpp):
// AAnimationBreakpointAnimation (include/game/AAnimationBreakpointAnimation.h).

#include <new>
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointAnimation.h"

// Pooled strings (TPString8Initialiser tables fill them in).
extern TPString8 g_strMode __asm__("g_strMode");
extern TPString8 g_strPlayAnimation __asm__("g_strPlayAnimation");
extern TPString8 g_strAnimation __asm__("g_strAnimation");

TDEFINE_CLASS(AAnimationBreakpointAnimation, AAnimationBreakpoint, 0x10000, 4);

AAnimationBreakpointAnimation::AAnimationBreakpointAnimation()
    : m_eMode(MODE_PLAY_ANIMATION)
{
}

TBOOL AAnimationBreakpointAnimation::Create(const PProperties *a_pProperties)
{
    TBOOL bResult = AAnimationBreakpoint::Create(a_pProperties);

    TPString8 strMode;
    a_pProperties->GetRequiredPropertyValue(strMode, g_strMode);
    if (strMode == g_strPlayAnimation)
        m_eMode = MODE_PLAY_ANIMATION;

    a_pProperties->GetRequiredPropertyValue(m_strAnimation, g_strAnimation);
    return bResult;
}

void AAnimationBreakpointAnimation::Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime)
{
    AAnimatableObject *pTarget = TNULL;
    if (m_eMode == MODE_PLAY_ANIMATION)
        pTarget = a_pObject;

    if (pTarget)
        pTarget->PlayAnimation(m_strAnimation);
}
