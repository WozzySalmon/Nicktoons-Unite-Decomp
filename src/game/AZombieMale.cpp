// Unit 0x7F1A73BC-0x7F1A75F0 (was game/Unk7F1A73BC.cpp): AZombieMale
// (include/game/AZombieMale.h).

#include <new>
#include "game/AZombieMale.h"
#include "toshi/TPString8Static.h"

// The pooled string the constructor passes to AZombieBase. Declared before
// the TClass so the static initialiser builds it first.
static TPString8Static s_strZombieMale = "zombie_male";

TDEFINE_CLASS(AZombieMale, AZombieBase, 0x10000, 16);

AZombieMale::AZombieMale()
    : AZombieBase(s_strZombieMale.m_oString)
{
}
