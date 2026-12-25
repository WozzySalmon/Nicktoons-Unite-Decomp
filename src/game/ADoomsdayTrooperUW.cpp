// Unit 0x7F0D3174-0x7F0D33B8 (was game/ADoomsdayTrooperUW.cpp): ADoomsdayTrooperUW.

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// inline SetName string after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/ADoomsdayTrooperUW.h"
#include "game/AGameplayData.h"

TDEFINE_CLASS(ADoomsdayTrooperUW, ADoomsdayTrooper, 0x10000, 16);

ADoomsdayTrooperUW::ADoomsdayTrooperUW()
    : ADoomsdayTrooper(1)
{
    m_iHealth = m_iMaxHealth = AGameplayData::ms_pSingleton->m_pHealth->m_iDoomsdayTrooperUW;
}

inline ADoomsdayTrooperUW::~ADoomsdayTrooperUW() {}

inline TINT ADoomsdayTrooperUW::GetEnemyType() { return 7; }
