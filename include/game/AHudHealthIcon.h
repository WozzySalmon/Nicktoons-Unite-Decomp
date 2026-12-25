#ifndef GAME_AHUDHEALTHICON_H
#define GAME_AHUDHEALTHICON_H

#include "game/AHudIcon.h"

class ANTCharEntity;

// The health icon of a character (0xD8 bytes, constructor AHudHealthIcon::AHudHealthIcon,
// code in game/AHudHealthIcon.cpp; vtable _vt.14AHudHealthIcon): the two-picture icon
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
