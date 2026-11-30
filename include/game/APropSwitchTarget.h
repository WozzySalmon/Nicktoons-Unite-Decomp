#ifndef GAME_APROPSWITCHTARGET_H
#define GAME_APROPSWITCHTARGET_H

#include "game/APropSwitch.h"

class TUnk7F022F6C;

// The missile switch (0x1A0 bytes): a switch with a named animation played
// when it is hit. The code is in src/game/APropSwitchTarget.cpp.
class APropSwitchTarget : public APropSwitch {
    TDECLARE_CLASS();

public:
    APropSwitchTarget();
    virtual ~APropSwitchTarget();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F084650(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut); // slot 33
    virtual void Unk7F084654(); // slot 35
    virtual TINT Unk7F084688() { return APropSwitch::Unk7F08469C() ^ 1; } // slot 45
    virtual TBOOL Unk7F084694() { return APropSwitch::Unk7F08469C(); } // slot 47
    virtual TBOOL Unk7F08469C() { return TFALSE; } // slot 48

    TUnk7F022F6C *m_pUnk190; // 0x190: the named animation
    TINT m_iUnk194;          // 0x194
    TFLOAT m_fUnk198;        // 0x198: 17.0f
    TUINT8 m_aUnk19C[4];     // 0x19C..0x19F
};

#endif
