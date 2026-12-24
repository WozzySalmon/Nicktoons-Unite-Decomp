// Unit 0x7F0CC4AC-0x7F0CC704: ASyndicateGruntMelee
// (include/game/ASyndicateGruntMelee.h).

#include <new>
// No code here uses these strings, but the original's .rodata starts with
// "bad_alloc" and TRenderName.h's message (checked byte for byte).
#include "toshi/TRenderName.h"
#include "game/ASyndicateGruntMelee.h"
#include "game/ASyndicateGruntData.h"

TDEFINE_CLASS(ASyndicateGruntMelee, ASyndicateGrunt, 0x10000, 16);

inline TINT ASyndicateGruntMelee::GetEnemyType() { return 1; }

inline TFLOAT ASyndicateGruntMelee::GetAttackMemoryTime() { return g_pUnk80195B7C->m_pUnk4->m_fUnk4; }

ASyndicateGruntMelee::ASyndicateGruntMelee()
    : ASyndicateGrunt(0, 2)
{
    TINT iUnk = g_pUnk80195B7C->m_pUnk0->m_iUnk4;
    m_iMaxHealth = iUnk;
    m_iHealth = iUnk;
}
