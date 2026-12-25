#ifndef GAME_AHUDENERGYICON_H
#define GAME_AHUDENERGYICON_H

#include "game/AHudIcon.h"

class ANTCharEntity;
class APlayerEntity;

// Another character's icon of AHudIcon (0xDC bytes, constructor
// AHudEnergyIcon::AHudEnergyIcon, code in game/AHudEnergyIcon.cpp; vtable _vt.14AHudEnergyIcon).
class AHudEnergyIcon : public AHudIcon {
public:
    AHudEnergyIcon(ANTCharEntity *a_pOwner, const TCHAR *a_szName, TINT a_iIndex);
    virtual ~AHudEnergyIcon();
    virtual void Tick(TFLOAT a_fDeltaTime);

    APlayerEntity *m_pOwner; // 0xCC
    TINT m_iIndex;           // 0xD0
    TINT m_iAboveQuarter;           // 0xD4: 1 until the energy falls below a quarter
    TINT m_iAboveHalf;           // 0xD8: 1 until it falls below half
};

#endif
