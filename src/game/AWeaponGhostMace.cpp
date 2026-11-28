// Unit 0x7F193C9C-0x7F193E84 (was game/Unk7F193C9C.cpp): AWeaponGhostMace
// (include/game/AWeaponGhostMace.h).

#include <new>
#include "game/AWeaponGhostMace.h"
#include "toshi/TPString8Static.h"

// The original's .rodata has these strings and a -1.0f between "bad_alloc"
// and the vtable, and no code uses them. The "[ERROR]" message also follows
// "bad_alloc" in other units (AAnimationBreakpointFrame's), so the strings
// may come from an inline function in a header (GCC writes the strings of
// every inline function it parses); the -1.0f needs a function that was
// emitted, then stripped by the linker. This stand-in (TSTRIPPED in
// include/toshi/Defines.h) gives the same bytes; what the code was is
// unknown.
TSTRIPPED void AWeaponGhostMace_StrippedStrings(const TCHAR **a_ppOut, TFLOAT *a_pfOut)
{
    a_ppOut[0] = "";
    a_ppOut[1] = "[ERROR] %s is to long, needs to be less then %d characters\n";
    a_ppOut[2] = "TTextureFactoryHAL";
    a_ppOut[3] = "TTextureResourceHAL";
    *a_pfOut = -1.0f;
}

static TPString8Static s_oModelName __asm__("lbl_8012BDE4") = "GhostGen_Mace";

TDEFINE_CLASS(AWeaponGhostMace, AWeaponGhostPhaseable, 0x10000, 4);

AWeaponGhostMace::AWeaponGhostMace()
    : AWeaponGhostPhaseable(s_oModelName.m_oString)
{
}
