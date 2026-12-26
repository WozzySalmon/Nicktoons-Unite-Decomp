// Unit 0x7F0CD3EC-0x7F0CD640: ASyndicateGruntUWMelee
// (include/game/ASyndicateGruntUWMelee.h).

#include <new>
// The "[ERROR]" message comes from TRenderName.h's inline SetName.
#include "toshi/TRenderName.h"
#include "game/ASyndicateGruntUWMelee.h"

TDEFINE_CLASS(ASyndicateGruntUWMelee, ASyndicateGruntW, 0x10000, 16);

ASyndicateGruntUWMelee::ASyndicateGruntUWMelee()
    : ASyndicateGruntW(2)
{
    // ANTCharEntity's 0x17C/0x180 are at 0x18C/0x190 in AEnemy's entity.
    m_iHealth = m_iMaxHealth = g_pGruntData->m_pHealth->m_iMelee;
}
