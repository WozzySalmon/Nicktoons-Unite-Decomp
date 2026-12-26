#ifndef GAME_TUPGRADETEXT_H
#define GAME_TUPGRADETEXT_H

#include "toshi/Defines.h"

// The 16 four-word entries at ms_aUpgradeText, one per weapon: for its first and its
// second upgrade the number of the text that describes it and of the text with
// the power it uses then (ALocaleString). The table itself lives in game/AWeaponUpgradeInfoState.cpp.
struct TUpgradeText {
    TINT m_iText1;
    TINT m_iPowerUse1;
    TINT m_iText2;
    TINT m_iPowerUse2;
};

#endif
