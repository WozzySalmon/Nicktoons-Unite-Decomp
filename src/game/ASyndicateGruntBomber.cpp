// Unit 0x7F0CC254-0x7F0CC4AC: ASyndicateGruntBomber
// (include/game/ASyndicateGruntBomber.h).

#include <new>
// No code here uses these strings, but the original's .rodata starts with
// "bad_alloc" and TRenderName.h's message (checked byte for byte).
#include "toshi/TRenderName.h"
#include "game/ASyndicateGruntBomber.h"
#include "game/ASyndicateGruntData.h"

TDEFINE_CLASS(ASyndicateGruntBomber, ASyndicateGrunt, 0x10000, 16);

inline TINT ASyndicateGruntBomber::GetEnemyType() { return 2; }

inline TFLOAT ASyndicateGruntBomber::GetAttackMemoryTime() { return g_pUnk80195B7C->m_pUnk4->m_fUnk8; }

ASyndicateGruntBomber::ASyndicateGruntBomber()
    : ASyndicateGrunt(0, 1)
{
    TINT iUnk = g_pUnk80195B7C->m_pUnk0->m_iUnk8;
    m_iMaxHealth = iUnk;
    m_iHealth = iUnk;
}
