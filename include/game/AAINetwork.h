#ifndef GAME_AAINETWORK_H
#define GAME_AAINETWORK_H

#include "toshi/TSingleton.h"
#include "toshi/T2SList.h"
#include "toshi/T2Vector.h"
#include "toshi/T2ObjectPool.h"
#include "toshi/TVector4.h"
#include "game/AConsoleVar.h"
#include "game/TUnk7F1B4744.h"

class ANTWorldEntity;
class TString8;

// The node hash (OpenToshi's AAINodeHash), in game/AAISteer.cpp and not
// decompiled yet.
class AAINodeHash {
public:
    // A node found by VicinityHashCompare and its squared distance.
    struct NodeRef {
        TUnk7F1B4744 *pNode; // 0x0
        TFLOAT fDistSq;      // 0x4
    };

    AAINodeHash(TFLOAT a_fMinX, TFLOAT a_fMinY, TFLOAT a_fMaxX, TFLOAT a_fMaxY, TUINT a_uiDivX, TUINT a_uiDivY)
        __asm__("fn_7F1B4D10");
    ~AAINodeHash();

    void Hash(TUnk7F1B4744 *a_pNode) __asm__("fn_7F1B4F58");
    NodeRef *VicinityHashCompare(const TVector4 &a_rvPosition, TFLOAT a_fRange, TUINT &a_ruiNumNodes, TUINT a_uiMaxNodes,
                                 TUINT8 a_uiNodeMaskFlags) __asm__("fn_7F1B5220");
};

// An entry of the open and closed lists of AAINetwork's path search (0x18
// bytes, kept in a pool).
struct AStarNode : public T2SList<AStarNode>::Node {
    TUnk7F1B4744 *node; // 0x04
    AStarNode *pParent; // 0x08
    TFLOAT fCost;       // 0x0C: from the start
    TFLOAT fGuess;      // 0x10: the guess to the goal
    TFLOAT fTotal;      // 0x14
};

// The level's AI network (OpenToshi's AAINetwork, 0x1008 bytes): lists of
// nodes and links loaded from a file or built by the network editor
// (AAINetworkCreationState), a hash of the nodes, and the A* path search.
// The object at lbl_80195C58 that include/game/TUnk80195C58.h stands in
// for.
class AAINetwork : public TSingleton<AAINetwork> {
public:
    enum { MAX_NODES = 500 };

    typedef AAINodeHash::NodeRef SortedNodeRef;
    typedef T2Vector<SortedNodeRef, MAX_NODES> ClosestNodes;

    AAINetwork();
    ~AAINetwork();

    // Deletes every node and link.
    void Clear();

    TUnk7F1B4744 *CreateNode();
    void DeleteNode(TUnk7F1B4744 *a_pNode);

    // The closest node within a_fRange that isn't one of a_ppIgnore.
    TUnk7F1B4744 *GetClosestNode(const TVector4 &a_rvPosition, TFLOAT a_fRange, TUnk7F1B4744 **a_ppIgnore, TINT a_iNumIgnore);
    void GetClosestNodes(const TVector4 &a_rvPosition, ClosestNodes &a_rNodes, TINT a_iMaxNodes, TFLOAT a_fRange,
                         TUINT8 a_uiNodeMaskFlags);
    ClosestNodes &GetClosestNodes2(const TVector4 &a_rvPosition, TINT a_iMaxNodes, TFLOAT a_fRange, TUINT8 a_uiNodeMaskFlags);

    TUnk7F15A3D4 *CreateLink(TUnk7F1B4744 *a_pNodeA, TUnk7F1B4744 *a_pNodeB);
    void DeleteLink(TUnk7F15A3D4 *a_pLink);
    TUnk7F15A3D4 *FindLink(TUnk7F1B4744 *a_pNodeA, TUnk7F1B4744 *a_pNodeB);
    TUnk7F15A3D4 *FindLink(TUnk7F1B4744 *a_pNode);

    static AStarNode *FindNodeInList(TUnk7F1B4744 *a_pNode, T2SList<AStarNode> &a_rList);

    TFLOAT AStarHeuristic(AStarNode *a_pNode, TUnk7F1B4744 *a_pGoal);
    TFLOAT MoveCost(TUnk7F1B4744 *a_pFrom, TUnk7F1B4744 *a_pTo, ANTWorldEntity *a_pEntity, TUINT8 a_uiStaleFlags);

    TBOOL Load(const TString8 &a_rFileName);

    T2SList<TUnk7F15A3D4> *m_pLinks;                      // 0x0004
    T2SList<TUnk7F1B4744> *m_pNodes;                      // 0x0008
    TINT m_iUnk0C;                                        // 0x000C
    TUINT16 m_uiNextNodeID;                               // 0x0010
    T2SList<AStarNode> m_oAStarPool;                      // 0x0014
    AAINodeHash *m_pNodeHash;                             // 0x0018
    T2DynamicObjectPool<TUnk7F1B4744> m_oNodePool;        // 0x001C
    T2DynamicObjectPool<TUnk7F15A3D4> m_oLinkPool;        // 0x0034
    ClosestNodes m_oClosestNodes;                         // 0x004C
    AConsoleVar m_oShow;                                  // 0x0FF0: "network_show"
    AConsoleVar m_oShowNodeSegment;                       // 0x0FFC: "network_show_node_segment"
};

#endif
