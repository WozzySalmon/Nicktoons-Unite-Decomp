#ifndef GAME_AAIPATHFINDER_H
#define GAME_AAIPATHFINDER_H

#include "game/AAIMoveProbe.h"
#include "game/AAIPath.h"
#include "game/ANTEntityComponent.h"
#include "game/ANTCharEntity.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"

// AAIPathFinder (OpenToshi's class of the same name). The game's version is
// 0xA0 bytes: an ANTEntityComponent, the last obstruction at 0x18, the path
// flags at 0x1C, two three-node caches at 0x20 and 0x50, and the vector of
// network nodes being made into a path at 0x80. The class registration and
// the functions below are in game/AAIPathFinder.cpp. The names of the path
// entry points are the ones main's header already gives (OpenToshi's).
struct AAIPathNodeCache {
    AAIPathNodeCache() : m_iFilledSize(0) {}

    AAINode *m_apNodes[3]; // 0x00
    TUINT8 m_aUnk0C[4];         // 0x0C..0x0F
    TVector4 m_vPosition;       // 0x10
    TINT m_iFilledSize;         // 0x20
    TUINT8 m_aUnk24[0xC];       // 0x24..0x2F: the caches are 0x30 apart
};

class AAIPathFinder : public ANTEntityComponent {
    TDECLARE_CLASS();

public:
    AAIPathFinder();
    virtual ~AAIPathFinder();
    virtual void ResetComponent(); // ANTEntityComponent's slot 8

    TBOOL AskToStepAside(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TObject *a_pObstruction);
    TINT PathFindLocal(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, AAIPath *a_pPath, TFLOAT a_fRadius);
    TINT PathFindLocal_Imp(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, AAIPath *a_pPath, TFLOAT a_fRadius, TINT a_eMoveKind);
    TINT PathFindNetwork(const TVector4 &a_rvStart, AAINode *a_pGoalNode, AAIPath *a_pPath);
    TINT PathFindNetwork(AAINode *a_pStartNode, AAINode *a_pGoalNode, AAIPath *a_pPath);
    TINT PathFindNetwork(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, AAIPath *a_pPath);
    TBOOL DestinationValid(const TVector4 &a_rvGoal, TVector4 *a_pOutNodePosition);
    AAINode *GetClosestReachableNode(const TVector4 &a_rvPosition, AAIPathNodeCache &a_rCache,
                                         TINT &a_rMoveKind, TBOOL a_bFromNode, TUINT a_uiProbeFlags);
    TBOOL Triangulate(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TVector4 &a_rvOutApex, TFLOAT a_fDistance, TINT a_eMoveKind);
    TBOOL IsBlocked(TINT a_eProbeResult);

    AAIMoveProbe *m_pProbe;               // 0x18: found by ResetComponent
    TINT m_iMoveMask;                        // 0x1C: 0xFF at construction
    AAIPathNodeCache m_oStartCache;           // 0x20
    AAIPathNodeCache m_oEndCache;             // 0x50
    T2DynamicVector<AAINode *> m_oNodes; // 0x80
} __attribute__((aligned(16))); // 0xA0 bytes: the original's TVector4 is 16-aligned

#endif
