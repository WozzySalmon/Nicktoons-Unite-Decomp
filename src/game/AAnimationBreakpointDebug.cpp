// Unit 0x7F025DE4-0x7F02603C (was game/AAnimationBreakpointDebug.cpp):
// AAnimationBreakpointDebug (include/game/AAnimationBreakpointDebug.h).

#include <new>
#include "game/AAnimationBreakpointDebug.h"

// The pooled string "Message" (a TPString8Initialiser table fills it in).
extern TPString8 g_strMessage __asm__("g_strMessage");

TDEFINE_CLASS(AAnimationBreakpointDebug, AAnimationBreakpoint, 0x10000, 4);

AAnimationBreakpointDebug::AAnimationBreakpointDebug()
{
}

TBOOL AAnimationBreakpointDebug::Create(const PProperties *a_pProperties)
{
    TBOOL bResult = AAnimationBreakpoint::Create(a_pProperties);
    a_pProperties->GetOptionalPropertyValue(m_strMessage, g_strMessage);
    return bResult;
}

void AAnimationBreakpointDebug::Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime)
{
}
