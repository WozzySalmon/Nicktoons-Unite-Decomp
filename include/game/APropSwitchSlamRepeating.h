#ifndef GAME_APROPSWITCHSLAMREPEATING_H
#define GAME_APROPSWITCHSLAMREPEATING_H

#include "game/APropSwitch.h"

class ANamedAnimation;

// The repeating slam switch (0x1A0 bytes): it plays the slam animation again
// from its update while no player is in range. The code is in
// src/game/APropSwitchSlamRepeating.cpp.
class APropSwitchSlamRepeating : public APropSwitch {
    TDECLARE_CLASS();

public:
    APropSwitchSlamRepeating();
    virtual ~APropSwitchSlamRepeating();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void PostCreate(); // slot 35
    virtual TBOOL CanInteract() { return TFALSE; } // slot 48

    // Whether a player entity is inside the search radius.
    TBOOL IsPlayerInRange();

    ANamedAnimation *m_pSlamAnimation; // 0x190: the named animation
    TINT m_iRepeatState;          // 0x194: the repeating state
    TUINT8 m_aUnk198[0x8];   // 0x198..0x19F
};

#endif
