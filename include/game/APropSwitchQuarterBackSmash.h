#ifndef GAME_APROPSWITCHQUARTERBACKSMASH_H
#define GAME_APROPSWITCHQUARTERBACKSMASH_H

#include "game/APropSwitch.h"

class TPString8;
class ANamedAnimation;

// The quarter-back-smash switch (0x1A0 bytes): a switch that fires when a
// player or an enemy of a certain type touches it, playing "wallslam" once.
// Its code is in src/game/APropSwitchQuarterBackSmash.cpp.
class APropSwitchQuarterBackSmash : public APropSwitch {
    TDECLARE_CLASS();

public:
    APropSwitchQuarterBackSmash();
    virtual ~APropSwitchQuarterBackSmash();

    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void PostCreate(); // slot 35
    virtual TBOOL CanInteract() { return TFALSE; } // slot 48

    // The helpers in this unit: the first recognises Jimmy (slot 24 is 0x87
    // or 0x88), the second an enemy whose slot 24 is 0xC.
    TBOOL IsJimmySmashing(TObject &a_rObject);
    TBOOL IsEnemyLaunched(TObject &a_rObject);

    ANamedAnimation *m_pSmashAnimation; // 0x190: the named animation
    TINT m_iFired;          // 0x194: already fired
    TUINT8 m_aUnk198[0x8];   // 0x198..0x19F
};

#endif
