#ifndef GAME_AAIPATHFINDER_H
#define GAME_AAIPATHFINDER_H

#include "game/ANTEntityComponent.h"
#include "game/AAIPath.h"
#include "toshi/TVector4.h"

// AAIPathFinder (OpenToshi's class of the same name, 0x30 bytes). Only the
// entry points AAINavigator uses are declared; its TClass is registered in
// game/Unk7F1BE4B8.cpp, which is still the original's code. AGhostRat finds
// it in its component list in its constructor.
class AAIPathFinder : public ANTEntityComponent {
    TDECLARE_CLASS();

public:
    TINT PathFindLocal(const TVector4 &a_rvStart, const TVector4 &a_rvGoal,
                       AAIPath *a_pPath, TFLOAT a_fRadius) __asm__("fn_7F1BE838");
    TINT PathFindNetwork(const TVector4 &a_rvStart, TUnk7F1B498C *a_pGoalNode,
                         AAIPath *a_pPath) __asm__("fn_7F1BF1C0");
    TINT PathFindNetwork(TUnk7F1B498C *a_pStartNode, TUnk7F1B498C *a_pGoalNode,
                         AAIPath *a_pPath) __asm__("fn_7F1BF2C0");
    TINT PathFindNetwork(const TVector4 &a_rvStart, const TVector4 &a_rvGoal,
                         AAIPath *a_pPath) __asm__("fn_7F1BF464");
    TBOOL DestinationValid(const TVector4 &a_rvGoal, TVector4 *a_pOutNodePosition)
        __asm__("fn_7F1BF644");

    TUINT8 m_aUnk18[0x4]; // 0x18..0x1B
    TINT m_iUnk1C;        // 0x1C: set to 4 by AGhostRat's constructor
};

#endif
