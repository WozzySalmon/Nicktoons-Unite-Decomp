#ifndef GAME_AAISTEER_H
#define GAME_AAISTEER_H

#include "game/ANTEntityComponent.h"
#include "game/AIMoveGoal.h"
#include "game/AAIWaypoint.h"
#include "game/AAIMoveSolver.h"
#include "game/AStack.h"
#include "toshi/TVector4.h"

class ANTWorldEntity;

// AAISteer (OpenToshi's class of the same name, 0xDC bytes): steers an AI
// character around what blocks its move. Free directions (suggestions) and
// blocked ones (constraints) around the wanted facing are probed and handed
// to an AAIMoveSolver; the solution becomes a temporary waypoint. The code
// is in game/AAISteer.cpp; AEntityComponentList::AddComponent reads its class object.
class AAISteer : public ANTEntityComponent {
    TDECLARE_CLASS();

public:
    AAISteer();
    virtual ~AAISteer();
    virtual void ResetComponent(); // slot 8: OpenToshi's ResetComponent

    // A waypoint that steers around what blocks the move to a_rcGoal
    // (TNULL when nothing does).
    AAIWaypoint *AttemptSteer(TFLOAT a_fDeltaTime, const AIMoveGoal_t &a_rcGoal);
    // The debug render, compiled out (empty and out of line here).
    void RenderConstraints();

private:
    TBOOL IsSolveable(ANTWorldEntity *a_pBlocker, const AIMoveGoal_t &a_rcGoal);
    void AdjustSuggestions();
    TBOOL ProbeYaw(TFLOAT a_fYaw, TFLOAT a_fSpan, const TVector4 &a_rcPosition, TFLOAT a_fDistance,
                   TFLOAT a_fWeight);
    void AddMoveConstraints(TFLOAT a_fDistance);
    void AddWorldConstraint(TFLOAT a_fYaw, TFLOAT a_fSpan, TFLOAT a_fDistance);
    void AddNPCConstraint(TFLOAT a_fYaw, TFLOAT a_fSpan, TFLOAT a_fDistance);

    AAIMoveSolver m_oSolver;                         // 0x18
    AAIMoveSolver::ConstraintList m_lSuggestions;    // 0x48
    TVector4 m_vToGoal;                              // 0x60
    TUINT8 m_uiBlockerSide;                          // 0x70: AAIMoveSolver::SIDE of m_pBlocker
    ANTWorldEntity *m_pBlocker;                      // 0x74: the entity that blocks the move
    ANTWorldEntity *m_pLastBlocker;                  // 0x78: m_pBlocker of the last solution
    TFLOAT m_fLastSolution;                          // 0x7C
    AStack<ANTWorldEntity *, 20> m_lMovingBlockers;  // 0x80
    TUINT8 m_aUnkD4[0xC];                            // 0xD4..0xDF
};

#endif
