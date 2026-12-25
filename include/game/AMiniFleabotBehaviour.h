#ifndef GAME_AMINIFLEABOTBEHAVIOUR_H
#define GAME_AMINIFLEABOTBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"

// The mini fleabot's enemy behaviour (0x130 bytes), in
// src/game/AMiniFleabotBehaviour.cpp. Slot 14 writes 0.2f at 0x18, slot 57
// writes 1 at the enemy's 0x404 and slot 40 stores the target at 0xC4.
// Slot 14 chooses between the "MiniFleabot_Move" (0x63) and
// "MiniFleabot_Missile" (0x64) schedules from a distance and an angle. Only the slots it
// overrides are declared; the rest come from AEnemyBehaviour and
// AAIBehaviour.
class AMiniFleabotBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AMiniFleabotBehaviour();
    virtual ~AMiniFleabotBehaviour();

    virtual void OnScheduleFinished(TINT a_iSchedule, void *a_pFailed); // slot 12
    virtual void SelectSchedule(); // slot 14
    virtual TFLOAT GetSightRange(); // slot 29
    // The original's AEnemyBehaviour::SetSelectedEnemy stores its second argument at 0xC4, so
    // this slot takes the target pointer (AAIBehaviour's declaration had
    // no argument).
    virtual void SetSelectedEnemy(AAIEnemyNode *a_pTarget); // slot 40
    virtual void OnLureStarted(); // slot 57

    // Stand-in for a function the original linker removed: its -1.0f is
    // in this unit's .rodata, after slot 14's float constants.
    static TFLOAT StrippedNegOne() TSTRIPPED;

    TINT m_iUnk120; // 0x120: set to 0 by the constructor and slot 14
    TUINT8 m_aUnk124[0xC]; // 0x124..0x12F
};

#endif
