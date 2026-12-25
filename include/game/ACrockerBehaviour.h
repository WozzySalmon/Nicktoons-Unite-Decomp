#ifndef GAME_ACROCKERBEHAVIOUR_H
#define GAME_ACROCKERBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "toshi/TVector4.h"

class ACrockerStages;

// Crocker's enemy behaviour (0x140 bytes). Its slot 14 watches the boss's
// state and starts one of the schedules 0x91/0x93..0x96; slot 35 starts
// 0x90 or 0x97. The other functions search the table of stage waypoints
// the behaviour allocates in CreateWaypoints, and set the target position
// used by ACrocker. The code is in src/game/ACrockerBehaviour.cpp.
class ACrockerBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    ACrockerBehaviour();
    virtual ~ACrockerBehaviour();

    virtual void SelectSchedule(); // slot 14
    virtual void HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition); // slot 35

    void PickNextWaypoint(TVector4 *a_pUnk);
    void GoToNearestWaypoint(TVector4 *a_pUnk);
    void GetWaypointPosition(TVector4 &a_rOut);
    void SetStage(TINT a_iStage);
    TBOOL IsAtWaypoint();
    void CreateWaypoints();
    TFLOAT GetStageTime(TINT a_iStage);

    TINT m_iStage;          // 0x120: stage (-1, 0, 1, 2)
    TINT m_iSearchState;          // 0x124: search state
    ACrockerStages *m_pStages; // 0x128: the waypoint table
    TINT m_iUnk12C;          // 0x12C: not written by this unit
    TVector4 m_vTargetPosition;      // 0x130: the target position
};

#endif
