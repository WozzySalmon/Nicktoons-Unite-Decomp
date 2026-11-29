#ifndef GAME_AAIPATH_H
#define GAME_AAIPATH_H

#include "game/ANTWorldEntity.h"
#include "game/AAIMoveProbe.h"
#include "game/AAIWaypoint.h"
#include "game/ANTEntityComponent.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

// AAIPath (OpenToshi's class of the same name): 0x20 bytes, the path's
// waypoints in a T2DList at 0x18.
class AAIPath : public ANTEntityComponent {
    TDECLARE_CLASS();

public:
    // OpenToshi's AAIPath::OptimiseParams; the game's values are in
    // ms_oOptimiseParams.
    struct OptimiseParams {
        TFLOAT m_fShortcutDistance; // 0x00
        TFLOAT m_fLookAheadDistance; // 0x04
        TFLOAT m_fStep;             // 0x08
        TINT m_iMaxSteps;           // 0x0C
    };

    AAIPath();
    ~AAIPath();

    void ClearPath();
    TFLOAT Unk7F1BDC98(const TVector4 &a_rvPosition, AAIWaypoint *a_pWaypoint) const;
    void RemoveWaypoints(AAIWaypoint *a_pStart, AAIWaypoint *a_pEnd);
    AAIWaypoint *ShortcutPath(AAIWaypoint *a_pStart, AAIWaypoint *a_pTarget, const TVector4 &a_rvPosition);
    TBOOL LookAheadOptimise(const OptimiseParams &a_rcParams, AAIWaypoint *a_pWaypoint, AAIWaypoint *&a_pNewWaypoint);
    TBOOL LookAheadOptimiseRecursive(AAIWaypoint *a_pWaypoint, const TVector4 &a_rvPosition, const OptimiseParams &a_rcParams,
                                     TBOOL a_bCanShortcut, TFLOAT &a_rfDistanceLeft, TINT &a_riSteps,
                                     AAIWaypoint *a_pStartWaypoint, AAIWaypoint *&a_pNewWaypoint);
    TBOOL CanShortcut(const TVector4 &a_rvPosition) const;
    TBOOL Unk7F1BE2C4(AAIWaypoint *a_pWaypoint) const;
    AAIWaypoint *OptimisePath(AAIWaypoint *a_pStartWaypoint);

    static OptimiseParams ms_oOptimiseParams;

    // The out-of-line copies of these two T2DList<AAIWaypoint> operations
    // live in game/Unk7F1BC44C.cpp.
    static AAIWaypoint *Back(T2DList<AAIWaypoint> *a_pList) __asm__("fn_7F1BD92C");
    static T2DList<AAIWaypoint>::Iterator Unk7F1BD934(T2DList<AAIWaypoint> *a_pList, AAIWaypoint *a_pItem) __asm__("fn_7F1BD934");

    T2DList<AAIWaypoint> m_Path; // 0x18
};

#endif
