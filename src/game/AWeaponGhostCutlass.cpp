// Unit 0x7F19315C-0x7F193344 (was game/AWeaponGhostCutlass.cpp): AWeaponGhostCutlass
// (include/game/AWeaponGhostCutlass.h).

#include <new>
#include "game/AWeaponGhostCutlass.h"
#include "toshi/TPString8Static.h"

static TPString8Static s_oModelName __asm__("s_oModelName_AWeaponGhostCutlass") = "ghostpirate_cutlass";

TDEFINE_CLASS(AWeaponGhostCutlass, AWeaponGhostPhaseable, 0x10000, 4);

AWeaponGhostCutlass::AWeaponGhostCutlass()
    : AWeaponGhostPhaseable(s_oModelName.m_oString)
{
}
