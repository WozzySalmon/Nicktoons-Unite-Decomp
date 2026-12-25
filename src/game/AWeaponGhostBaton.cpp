// Unit 0x7F192F74-0x7F19315C (was game/AWeaponGhostBaton.cpp): AWeaponGhostBaton
// (include/game/AWeaponGhostBaton.h).

#include <new>
#include "game/AWeaponGhostBaton.h"
#include "toshi/TPString8Static.h"

static TPString8Static s_oModelName __asm__("s_oModelName_AWeaponGhostBaton") = "GhostGrd_Baton";

TDEFINE_CLASS(AWeaponGhostBaton, AWeaponGhostPhaseable, 0x10000, 4);

AWeaponGhostBaton::AWeaponGhostBaton()
    : AWeaponGhostPhaseable(s_oModelName.m_oString)
{
}
