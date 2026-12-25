// Unit 0x7F02603C-0x7F026294 (was game/AAnimationBreakpointFrame.cpp):
// AAnimationBreakpointFrame (include/game/AAnimationBreakpointFrame.h).

#include <new>
// For the strings at the start of .rodata (see AAnimatableObject.h).
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointFrame.h"

// The pooled string "Name" (a TPString8Initialiser table fills it in).
extern TPString8 g_strName __asm__("g_strName");

TDEFINE_CLASS(AAnimationBreakpointFrame, AAnimationBreakpoint, 0x10000, 4);

AAnimationBreakpointFrame::AAnimationBreakpointFrame()
{
}

TBOOL AAnimationBreakpointFrame::Create(const PProperties *a_pProperties)
{
    TBOOL bResult = AAnimationBreakpoint::Create(a_pProperties);
    a_pProperties->GetRequiredPropertyValue(m_strName, g_strName);
    return bResult;
}

void AAnimationBreakpointFrame::Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime)
{
}
