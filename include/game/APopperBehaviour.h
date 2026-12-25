#ifndef GAME_APOPPERBEHAVIOUR_H
#define GAME_APOPPERBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"

// The popper enemy's AI behaviour (0x130 bytes). Slot 14 compares the target's
// direction and distance with the tables at APopperData::ms_pSingleton, then starts one of
// APopperSchedule's schedules 0x6C-0x6E. The code is in
// src/game/APopperBehaviour.cpp.
class APopperBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    APopperBehaviour();
    virtual ~APopperBehaviour();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 9
    virtual void OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed); // slot 12
    virtual void SelectSchedule(); // slot 14
    virtual TFLOAT GetSightRange(); // slot 29
    virtual TBOOL GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iWeapon); // slot 60

    // Stand-in for a function the original linker removed: its -1.0f is in
    // this unit's .rodata after the slot-60 constants.
    TFLOAT UnkStripped() TSTRIPPED;

    TFLOAT m_fCountdown; // 0x120
    TUINT8 m_aUnk124[0xC]; // 0x124..0x12F
};

#endif
