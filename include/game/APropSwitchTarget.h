#ifndef GAME_APROPSWITCHTARGET_H
#define GAME_APROPSWITCHTARGET_H

#include "game/APropSwitch.h"

class ANamedAnimation;

// The missile switch (0x1A0 bytes): a switch with a named animation played
// when it is hit. The code is in src/game/APropSwitchTarget.cpp.
class APropSwitchTarget : public APropSwitch {
    TDECLARE_CLASS();

public:
    APropSwitchTarget();
    virtual ~APropSwitchTarget();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void PostCreate(); // slot 35
    virtual TBOOL IsAttackableProp() { return APropSwitch::CanInteract(); } // slot 47
    virtual TINT IsDead() { return APropSwitch::CanInteract() ^ 1; } // slot 45
    virtual TBOOL CanInteract() { return TFALSE; } // slot 48

    ANamedAnimation *m_pTargetAnimation; // 0x190: the named animation
    TINT m_iUnk194;          // 0x194
    TFLOAT m_fUnk198;        // 0x198: 17.0f
    TUINT8 m_aUnk19C[4];     // 0x19C..0x19F
};

#endif
