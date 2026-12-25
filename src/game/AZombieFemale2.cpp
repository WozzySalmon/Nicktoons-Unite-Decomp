// Unit 0x7F1A7188-0x7F1A73BC (was game/AZombieFemale2.cpp): AZombieFemale2
// (include/game/AZombieFemale2.h).

#include <new>
#include "game/AZombieFemale2.h"
#include "toshi/TPString8Static.h"

// The pooled string the constructor passes to AZombieBase. Declared before
// the TClass so the static initialiser builds it first.
static TPString8Static s_strZombieFemale2 = "zombie_female2";

TDEFINE_CLASS(AZombieFemale2, AZombieBase, 0x10000, 16);

AZombieFemale2::AZombieFemale2()
    : AZombieBase(s_strZombieFemale2.m_oString)
{
}
