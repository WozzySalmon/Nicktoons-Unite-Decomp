// Unit 0x7F1A6F54-0x7F1A7188 (was game/AZombieFemale.cpp): AZombieFemale
// (include/game/AZombieFemale.h).

#include <new>
#include "game/AZombieFemale.h"
#include "toshi/TPString8Static.h"

// The pooled string the constructor passes to AZombieBase. Declared before
// the TClass so the static initialiser builds it first.
static TPString8Static s_strUnk = "zombie_female";

TDEFINE_CLASS(AZombieFemale, AZombieBase, 0x10000, 16);

AZombieFemale::AZombieFemale()
    : AZombieBase(s_strUnk.m_oString)
{
}
