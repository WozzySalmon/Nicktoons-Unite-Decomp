#ifndef GAME_APROPVALVE_H
#define GAME_APROPVALVE_H

#include "game/APropSwitch.h"

class ANamedAnimation;

// The valve switch (0x1A0 bytes, alignment 16): a switch that plays its
// "valve_open" named animation when Timmy uses it. Its code is in
// src/game/APropValve.cpp.
class APropValve : public APropSwitch {
    TDECLARE_CLASS();

public:
    APropValve();
    virtual ~APropValve();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34

    void CreateAnimations();

    ANamedAnimation *m_pValveAnimation; // 0x190: the named animation
    TFLOAT m_fUnk194;        // 0x194
    TUINT8 m_aUnk198[0x8];   // 0x198..0x19F

    // GCC writes inline virtual functions after the static initialiser.
    virtual TFLOAT GetMarkerHeight() { TFLOAT f = 0.4f; return f + f; } // slot 69
    virtual TINT HasGlow() { return 0; } // slot 85
};

#endif
