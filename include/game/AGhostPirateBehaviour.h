#ifndef GAME_AGHOSTPIRATEBEHAVIOUR_H
#define GAME_AGHOSTPIRATEBEHAVIOUR_H

#include "game/AGhostBehaviour.h"

// The ghost pirate's AI behaviour (0x130 bytes), in
// src/game/AGhostPirateBehaviour.cpp. Only the slots it overrides are
// declared: slots 12, 14, 29, 33 and 60. Everything else is inherited from
// AGhostBehaviour, AEnemyBehaviour and AAIBehaviour.
class AGhostPirateBehaviour : public AGhostBehaviour {
    TDECLARE_CLASS();

public:
    AGhostPirateBehaviour();

    virtual void OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed);   // slot 12
    virtual void SelectSchedule();                            // slot 14
    virtual TFLOAT GetSightRange();                          // slot 29
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual TBOOL GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iWeapon); // slot 60

    void SwitchEnemy();

    // Stand-in for a function the original linker removed: its -1.0f is
    // in this unit's .rodata, after the slot-33 switch's constant.
    TFLOAT UnkStripped() TSTRIPPED;
};

#endif
