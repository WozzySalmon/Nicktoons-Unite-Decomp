#ifndef GAME_APROPSWITCHSLAM_H
#define GAME_APROPSWITCHSLAM_H

#include "game/APropSwitch.h"

class ANamedAnimation;

// The slam switch (0x1A0 bytes): a switch with a named animation played when
// it is hit. The code is in src/game/APropSwitchSlam.cpp.
class APropSwitchSlam : public APropSwitch {
    TDECLARE_CLASS();

public:
    APropSwitchSlam();
    virtual ~APropSwitchSlam();

    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void PostCreate();                                                                  // slot 35
    virtual TBOOL CanInteract() { return TFALSE; }                                               // slot 48

    ANamedAnimation *m_pSlamAnimation; // 0x190: the named animation
    TUINT8 m_aUnk194[0xC];   // 0x194..0x19F
};

#endif
