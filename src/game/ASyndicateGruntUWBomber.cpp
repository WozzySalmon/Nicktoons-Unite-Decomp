// Unit 0x7F0CD198-0x7F0CD3EC: ASyndicateGruntUWBomber
// (include/game/ASyndicateGruntUWBomber.h).

#include <new>
// The "[ERROR]" message comes from TRenderName.h's inline SetName.
#include "toshi/TRenderName.h"
#include "game/ASyndicateGruntUWBomber.h"

TDEFINE_CLASS(ASyndicateGruntUWBomber, ASyndicateGruntW, 0x10000, 16);

ASyndicateGruntUWBomber::ASyndicateGruntUWBomber()
    : ASyndicateGruntW(1)
{
    // ANTCharEntity's 0x17C/0x180 are at 0x18C/0x190 in AEnemy's entity.
    m_iHealth = m_iMaxHealth = g_pGruntData->m_pHealth->m_iBomber;
}
