#ifndef GAME_APPROPENDLEVEL_H
#define GAME_APPROPENDLEVEL_H

#include "game/AWorldPropStatic.h"

class AEntityParams;

// A static world prop (0x120 bytes) that, when a DoodleBob projectile passes
// the level's end, gathers the nearby enemies and jellyfish and tells them to
// react to it. The "ShowGoddard" property is read in slot 34. The code is in
// src/game/APropEndLevel.cpp.
class APropEndLevel : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropEndLevel();
    virtual ~APropEndLevel();

    // Slots 33, 34 and 48 of AWorldPropStatic (the declarations in
    // include/game/ANTWorldEntity.h). Slot 48 is inline: GCC writes it after
    // the static initialiser in the original.
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition);
    virtual void ProcessParams(AEntityParams *a_pProperties);
    TBOOL CanInteract() { return TTRUE; }

    TINT m_iShowGoddard;            // 0x110: the "ShowGoddard" flag
    TUINT8 m_aUnk114[0xC];     // 0x114..0x11F: tail padding to 0x120
};

#endif
