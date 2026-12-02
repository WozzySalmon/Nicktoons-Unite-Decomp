#ifndef GAME_AAINETWORK_H
#define GAME_AAINETWORK_H

#include "toshi/TSingleton.h"
#include "toshi/T2SList.h"
#include "toshi/T2Vector.h"
#include "toshi/T2ObjectPool.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"
#include "game/AConsoleVar.h"
#include "game/AAINode.h"

class ANTWorldEntity;
class TString8;

// An entry of the open and closed lists of AAINetwork's path search (0x18
// bytes, kept in a pool).
struct AStarNode : public T2SList<AStarNode>::Node {
    AAINode *node; // 0x04
    AStarNode *pParent; // 0x08
    TFLOAT fCost;       // 0x0C: from the start
    TFLOAT fGuess;      // 0x10: the guess to the goal
    TFLOAT fTotal;      // 0x14
};

// The level's AI network (OpenToshi's AAINetwork, 0x1008 bytes): lists of
// nodes and links loaded from a file or built by the network editor
// (AAINetworkCreationState), a hash of the nodes, and the A* path search.
class AAINetwork : public TSingleton<AAINetwork> {
public:
    enum { MAX_NODES = 500 };

    typedef AAINodeHash::NodeRef SortedNodeRef;
    typedef T2Vector<SortedNodeRef, MAX_NODES> ClosestNodes;

    AAINetwork();
    ~AAINetwork();

    // Deletes every node and link.
    void Clear();

    AAINode *CreateNode();
    void DeleteNode(AAINode *a_pNode);

    // The closest node within a_fRange that isn't one of a_ppIgnore. (One
    // register differs: it keeps its address's name.)
    AAINode *GetClosestNode(const TVector4 &a_rvPosition, TFLOAT a_fRange, AAINode **a_ppIgnore, TINT a_iNumIgnore)
        __asm__("fn_7F1AE040");
    // Adds the nodes within a_fRange to a_rNodes, sorted by distance (not
    // decompiled yet).
    void GetClosestNodes(const TVector4 &a_rvPosition, ClosestNodes &a_rNodes, TINT a_iMaxNodes, TFLOAT a_fRange,
                         TUINT8 a_uiNodeMaskFlags) __asm__("fn_7F1AE1A8");
    // GetClosestNodes into m_oClosestNodes (cleared first).
    ClosestNodes &GetClosestNodes2(const TVector4 &a_rvPosition, TINT a_iMaxNodes, TFLOAT a_fRange, TUINT8 a_uiNodeMaskFlags);

    // The A* path from a_pStart to a_pGoal into a_pPath (the goal first);
    // TFALSE when there is none. Not decompiled yet; a_iUnk is unused.
    TBOOL FindPath(AAINode *a_pStart, AAINode *a_pGoal, T2GenericDynamicVector *a_pPath, ANTWorldEntity *a_pEntity,
                   TINT a_iFlags, TINT a_iUnk, TFLOAT *a_pCost) __asm__("fn_7F1AEEC0");

    AAILink *CreateLink(AAINode *a_pNodeA, AAINode *a_pNodeB);
    void DeleteLink(AAILink *a_pLink);
    AAILink *FindLink(AAINode *a_pNodeA, AAINode *a_pNodeB);
    AAILink *FindLink(AAINode *a_pNode);

    static AStarNode *FindNodeInList(AAINode *a_pNode, T2SList<AStarNode> &a_rList);

    TFLOAT AStarHeuristic(AStarNode *a_pNode, AAINode *a_pGoal);
    TFLOAT MoveCost(AAINode *a_pFrom, AAINode *a_pTo, ANTWorldEntity *a_pEntity, TUINT8 a_uiStaleFlags);

    TBOOL Load(const TString8 &a_rFileName);

    T2SList<AAILink> *m_pLinks;                      // 0x0004
    T2SList<AAINode> *m_pNodes;                      // 0x0008
    TINT m_iUnk0C;                                        // 0x000C
    TUINT16 m_uiNextNodeID;                               // 0x0010
    T2SList<AStarNode> m_oAStarPool;                      // 0x0014
    AAINodeHash *m_pNodeHash;                             // 0x0018
    T2DynamicObjectPool<AAINode> m_oNodePool;        // 0x001C
    T2DynamicObjectPool<AAILink> m_oLinkPool;        // 0x0034
    ClosestNodes m_oClosestNodes;                         // 0x004C
    AConsoleVar m_oShow;                                  // 0x0FF0: "network_show"
    AConsoleVar m_oShowNodeSegment;                       // 0x0FFC: "network_show_node_segment"
};

#endif
