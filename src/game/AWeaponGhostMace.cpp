// Unit 0x7F193C9C-0x7F193E84 (was game/AWeaponGhostMace.cpp): AWeaponGhostMace
// (include/game/AWeaponGhostMace.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc" (TRenderName.h's "" and "[ERROR]" message, then the two HAL
// names), so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AWeaponGhostMace.h"
#include "toshi/TPString8Static.h"

// A -1.0f follows those strings, before the vtable, and no code uses it: a
// constant of a function that was emitted, then removed by the linker
// (TSTRIPPED, include/toshi/Defines.h). This stand-in gives it; what the
// function was is unknown.
static TSTRIPPED TFLOAT AWeaponGhostMace_StrippedConstant()
{
    return -1.0f;
}

static TPString8Static s_oModelName __asm__("s_oModelName_AWeaponGhostMace") = "GhostGen_Mace";

TDEFINE_CLASS(AWeaponGhostMace, AWeaponGhostPhaseable, 0x10000, 4);

AWeaponGhostMace::AWeaponGhostMace()
    : AWeaponGhostPhaseable(s_oModelName.m_oString)
{
}
