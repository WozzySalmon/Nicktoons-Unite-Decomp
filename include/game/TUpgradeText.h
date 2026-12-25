#ifndef GAME_TUPGRADETEXT_H
#define GAME_TUPGRADETEXT_H

#include "toshi/Defines.h"

// The 16 four-word entries at lbl_8009A1E8: two text ids for the upgrade's
// name and description, with a second pair for characters the player has
// (fn_7F196290). The table itself lives in game/AWeaponUpgradeInfoState.cpp.
struct TUpgradeText {
    TINT m_iId1;
    TINT m_iName1;
    TINT m_iId2;
    TINT m_iName2;
};

#endif
