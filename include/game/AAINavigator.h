#ifndef GAME_AAINAVIGATOR_H
#define GAME_AAINAVIGATOR_H

#include "game/ANavigatingComponent.h"
#include "game/AIMoveGoal.h"
#include "game/AAIPath.h"
#include "game/AAIWaypoint.h"
#include "game/AAIPathFinder.h"
#include "game/AAISteer.h"
#include "game/AGndMotorComponent.h"
#include "game/ANTCharEntity.h"
#include "game/AConsoleVar.h"

// AAINavigator (OpenToshi's class of the same name) follows the current
// waypoint with the ground motor. This older build has one path rather than
// OpenToshi's double-buffered pair.
class AAINavigator : public ANavigatingComponent {
    TDECLARE_CLASS();

public:
    enum STATE { STATE_None = 0, STATE_Moving = 1, STATE_Finished = 2 };
    enum RESULT { RESULT_Reached = 0, RESULT_Failed = 1, RESULT_None = 2 };
    enum eGroundGoal { GROUNDGOAL_Keep = 0, GROUNDGOAL_Ground = 1 };

    AAINavigator();
    virtual ~AAINavigator();
    virtual void ResetComponent(); // ResetComponent
    virtual void Tick(TFLOAT a_fDeltaTime); // Tick

    void DrawWaypoints();
    void Unk7F1BCC78();

    void Stop(TBOOL a_bStopMotor);
    TBOOL GetEndGoal(TVector4 &a_rvOutGoal);
    TINT GetNumWaypointsLeft() const;
    TBOOL IsNearEndGoal(TFLOAT a_fDistance);
    TBOOL FaceDirection(const TVector4 &a_rvFacing);
    TBOOL DestinationValid(const TVector4 &a_rvGoal, TVector4 *a_pOutNodePosition);
    // Both take the goal as a network node (APlayerSchedule passes TNULL for
    // a_pUnk and a_pFacing and 0.01 for a_fRadius); the start is the
    // entity's position (BuildPathLocal) or a node. a_pUnk is never read,
    // nor is BuildPathNetwork's radius. BuildPathLocal saves f1 before r6,
    // so the radius comes before the facing; BuildPathNetwork is given the
    // same order.
    TBOOL BuildPathLocal(AAINode *a_pGoalNode, void *a_pUnk, TFLOAT a_fRadius,
                         const TVector4 *a_pFacing);
    TBOOL BuildPathNetwork(AAINode *a_pStartNode, AAINode *a_pGoalNode, void *a_pUnk,
                           TFLOAT a_fRadius, const TVector4 *a_pFacing);
    // Builds a path to a_rvGoal, first moved to the ground below it: the
    // local search, then the network (same arguments as BuildPathLocal).
    TBOOL BuildPath(const TVector4 &a_rvGoal, void *a_pUnk, TFLOAT a_fRadius,
                      const TVector4 *a_pFacing);

    // The schedule reads the state word at 0x18 as an integer (1 or 2).
    TSTRIPPED TINT GetStateUnk18() const;
    // AAISchedule reads the result and the current goal's move type.
    TSTRIPPED RESULT GetResult() const;
    TSTRIPPED TINT GetMoveType() const;

    static AConsoleVar cvShowWaypoints;
    static AConsoleVar cvShowSteering;
    static AConsoleVar cvOptimisePath;
    static AConsoleVar cvShowGoal;

private:
    void SetGoalWaypoint(AAIWaypoint *a_pWaypoint, const TVector4 *a_pFacing);
    void OnReachedGoal();
    TBOOL AttemptSteer(TFLOAT a_fDeltaTime);
    void CheckProgress();

    STATE m_eState;                    // 0x18
    AAIWaypoint *m_pCurrentWaypoint;    // 0x1C
    AAILink *m_pCurrentLink;       // 0x20
    TUINT8 m_aUnk24[0xC];               // 0x24..0x2F
    AIMoveGoal_t m_CurrentGoal;         // 0x30
    AIMoveGoal_t m_SteerGoal;           // 0x60
    RESULT m_eResult;                   // 0x90
    AAIPathFinder *m_pPathFinder;       // 0x94
    AAIPath *m_pPath;                   // 0x98
    AGndMotorComponent *m_pMotor;       // 0x9C
    TFLOAT m_fUnkA0;                    // 0xA0
    TUINT8 m_aUnkA4[0x3C];              // 0xA4..0xDF
    TFLOAT m_fSteerEndTime;             // 0xE0
    TFLOAT m_fTimeSincePathBuilt;                    // 0xE4
public:
    TUINT8 m_uiFlags;                   // 0xE8
    TUINT8 m_aUnkE9[0x7];               // 0xE9..0xEF
private:
    TVector4 m_vLastPosition;           // 0xF0
    TFLOAT m_fStuckTime;                // 0x100
    TUINT8 m_aUnk104[0xC];              // 0x104..0x10F
};

// TSTRIPPED and defined after the class: no copies in AAINavigator.cpp.
inline TINT AAINavigator::GetStateUnk18() const { return (TINT)m_eState; }
inline AAINavigator::RESULT AAINavigator::GetResult() const { return m_eResult; }
inline TINT AAINavigator::GetMoveType() const { return m_CurrentGoal.m_eMoveType; }

#endif
