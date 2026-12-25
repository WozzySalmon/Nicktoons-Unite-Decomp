#ifndef GAME_AHUDHEALTHICON_H
#define GAME_AHUDHEALTHICON_H

#include "game/AHudIcon.h"

class ANTCharEntity;

// The health icon of a character (0xD8 bytes, constructor fn_7F204C60,
// code in game/AHudHealthIcon.cpp; vtable lbl_800A34C0): the two-picture icon
// of AHudIcon that follows the character's health.
class AHudHealthIcon : public AHudIcon {
public:
    AHudHealthIcon(ANTCharEntity *a_pOwner, const TCHAR *a_szName, TINT a_iIndex);
    virtual ~AHudHealthIcon();
    virtual void Tick(TFLOAT a_fDeltaTime);

    ANTCharEntity *m_pOwner; // 0xCC
    TINT m_iIndex;           // 0xD0
    TINT m_iWarnWhenLow;           // 0xD4
};

#endif
