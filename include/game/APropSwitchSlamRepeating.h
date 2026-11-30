#ifndef GAME_APROPSWITCHSLAMREPEATING_H
#define GAME_APROPSWITCHSLAMREPEATING_H

#include "game/APropSwitch.h"

class TUnk7F022F6C;

// The repeating slam switch (0x1A0 bytes): it plays the slam animation again
// from its update while no player is in range. The code is in
// src/game/APropSwitchSlamRepeating.cpp.
class APropSwitchSlamRepeating : public APropSwitch {
    TDECLARE_CLASS();

public:
    APropSwitchSlamRepeating();
    virtual ~APropSwitchSlamRepeating();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F084650(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut); // slot 33
    virtual void Unk7F084654(); // slot 35
    virtual TBOOL Unk7F08469C() { return TFALSE; } // slot 48

    // Whether a player entity is inside the search radius.
    TBOOL Unk7F158D78();

    TUnk7F022F6C *m_pUnk190; // 0x190: the named animation
    TINT m_iUnk194;          // 0x194: the repeating state
    TUINT8 m_aUnk198[0x8];   // 0x198..0x19F
};

#endif
