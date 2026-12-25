#ifndef GAME_TUPGRADETEXT_H
#define GAME_TUPGRADETEXT_H

#include "toshi/Defines.h"

// The 16 four-word entries at ms_aUpgradeText: two text ids for the upgrade's
// name and description, with a second pair for characters the player has
// (AWeaponManager::GetLevel). The table itself lives in game/AWeaponUpgradeInfoState.cpp.
struct TUpgradeText {
    TINT m_iId1;
    TINT m_iName1;
    TINT m_iId2;
    TINT m_iName2;
};

#endif
