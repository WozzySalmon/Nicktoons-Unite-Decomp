// Unit 0x7F193C9C-0x7F193E84 (was game/Unk7F193C9C.cpp): AWeaponGhostMace
// (include/game/AWeaponGhostMace.h).

#include <new>
#include "game/AWeaponGhostMace.h"
#include "toshi/TPString8Static.h"

// The original has a function here that nothing calls, so the linker left it
// out; its strings and a -1.0f are still in .rodata, before the vtable
// (TSTRIPPED in include/toshi/Defines.h). No other unit has them. The
// message looks like a check of a resource name's length, but what the
// function did is unknown.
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
