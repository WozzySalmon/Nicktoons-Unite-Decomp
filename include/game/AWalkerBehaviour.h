#ifndef GAME_AWALKERBEHAVIOUR_H
#define GAME_AWALKERBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"

// The walking boss's behaviour (0x130 bytes, parent AEnemyBehaviour). Its
// unit is src/game/AWalkerBehaviour.cpp. AAIBehaviour's slot 24 reports the
// state checked here, and slot 15 of the entity (AEnemy::OnFellOutOfWorld) says
// whether the behaviour may pick a new schedule. New virtual slots 67 and
// 68 count nearby ghost guards and ask the navigator to move away.
class AWalkerBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AWalkerBehaviour();
    ~AWalkerBehaviour();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 9
    virtual void SelectSchedule(); // slot 14: choose a schedule
    virtual TVector4 GetWanderPosition(TFLOAT a_fDeltaTime); // slot 19
    virtual TBOOL GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2); // slot 25
    virtual TFLOAT GetSightRange(); // slot 29
    virtual TINT CountGhostGuards(); // slot 67: number of ghost guards nearby
    virtual void MoveAwayFromEnemy(TFLOAT a_fMin, TFLOAT a_fMax); // slot 68: move away

    TBOOL IsFacingEnemy(); // true when the target is within the facing angle

    // An inline member the original linker removed: its "" is the four
    // zero bytes after "bad_alloc" in this unit's .rodata.
    const TCHAR *UnkStripped() TSTRIPPED;

    TUINT8 m_aUnk120[0x4]; // 0x120..0x123
    TFLOAT m_fCountdown; // 0x124: -1 at first, then a countdown
    TINT m_iLastRoll;   // 0x128: set for the chosen schedule
    TUINT8 m_aUnk12C[0x4]; // 0x12C..0x12F
};

inline const TCHAR *AWalkerBehaviour::UnkStripped() { return ""; }

#endif
