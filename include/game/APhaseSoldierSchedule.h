#ifndef GAME_APHASESOLDIERSCHEDULE_H
#define GAME_APHASESOLDIERSCHEDULE_H

#include "game/AEnemySchedule.h"

// The phase soldier's enemy schedule (0x58 bytes). InitialiseClass registers
// the schedules 0x45-0x48 ("Summon", "Teleport", "Strike", "Summon") in the
// table at 0x80129028. The code is in src/game/APhaseSoldierSchedule.cpp.
class APhaseSoldierSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    APhaseSoldierSchedule();

    // Non-virtual helpers, before the static initialiser.
    class APhaseSoldier *GetSoldier();
    class APhaseSoldierBehaviour *GetSoldierBehaviour();

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime);  // slot 17

    // Written out of line after the static initialiser.
    virtual TFLOAT GetAttackMoveTime(); // slot 23

    // Stand-in for an inline member the original linker removed.
    static TSTRIPPED TFLOAT StrippedConstant();
};

inline TFLOAT APhaseSoldierSchedule::GetAttackMoveTime() { return 0.7f; }

#endif
