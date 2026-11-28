// Unit 0x7F02603C-0x7F026294 (was game/Unk7F02603C.cpp):
// AAnimationBreakpointFrame (include/game/AAnimationBreakpointFrame.h).

#include <new>
#include "game/AAnimationBreakpointFrame.h"

// The original's .rodata has this message right after "bad_alloc", then a
// zero word (an empty string), and no code uses them. GCC writes the strings of every inline function it parses,
// even one it never emits, so it likely comes from an inline function in a
// header the original includes (game/AWeaponGhostMace.cpp has it too). This
// stand-in, never emitted, gives the same bytes; the real function is
// unknown.
inline void AAnimationBreakpointFrame_UnusedStrings(const TCHAR **a_ppOut)
{
    a_ppOut[0] = "[ERROR] %s is to long, needs to be less then %d characters\n";
    a_ppOut[1] = "";
}

// The pooled string "Name" (a TPString8Initialiser table fills it in).
extern TPString8 g_strName __asm__("lbl_80196CFC");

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
