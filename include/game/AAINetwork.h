#ifndef GAME_AAINETWORK_H
#define GAME_AAINETWORK_H

#include "toshi/TSingleton.h"
#include "toshi/TMemory.h"
#include "toshi/T2SList.h"
#include "toshi/T2DList.h"
#include "toshi/T2Vector.h"
#include "toshi/T2SortedVector.h"
#include "toshi/T2SortedList.h"
#include "toshi/T2ObjectPool.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"
#include "game/AConsoleVar.h"
#include "game/AAINode.h"
#include "toshi/TMath.h"

class TVector3;
class TMatrix44;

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
// Sorts the open list of the path searches by the total cost (a new entry
// goes before the first one with a higher total).
struct AStarNodeSortResults {
    TINT operator()(const AStarNode &a_rcVal1, const AStarNode &a_rcVal2) const
    {
        if (a_rcVal1.fTotal < a_rcVal2.fTotal)
            return -1;
        if (a_rcVal1.fTotal > a_rcVal2.fTotal)
            return 1;
        return 0;
    }
};

typedef T2SortedList<AStarNode, T2SList<AStarNode>, AStarNodeSortResults> AStarSortedList;

class AAINetwork : public TSingleton<AAINetwork> {
public:
    enum { MAX_NODES = 500 };

    typedef AAINodeHash::NodeRef SortedNodeRef;

    // Sorts the closest nodes by distance, nearest first.
    struct SortNodeByDist {
        TINT operator()(const SortedNodeRef &a_rcVal1, const SortedNodeRef &a_rcVal2) const
        {
            return TMath::Compare(a_rcVal1.fDistSq - a_rcVal2.fDistSq);
        }
    };

    typedef T2SortedVector<SortedNodeRef, T2Vector<SortedNodeRef, MAX_NODES>, SortNodeByDist> ClosestNodes;

    // The link builder's list of candidate nodes.
    // An entry of BuildSegments's two node lists. The empty destructor makes
    // the list's DeleteAll test each entry for TNULL before freeing it, as
    // the original's copy does.
    struct SegmentEntry : public T2DList<SegmentEntry>::Node {
        ~SegmentEntry() {}
        AAINode *m_pNode; // 0x8
    };

    struct NodeArray {
        AAINode **ppNodes;  // 0x0
        TINT iNumNodes;     // 0x4
        TINT iMaxNodes;     // 0x8
    };

    // The most nodes a network file can hold (the size of Load's table from
    // a node's id to the node).
    enum { MAX_FILE_NODES = 32000 };

    // A node of a network file (0x1C bytes).
    struct NodeData {
        TUINT32 uiID;         // 0x00
        TUINT32 uiFlags;      // 0x04
        // The position: not a TVector4, which would start at a multiple of 16.
        TFLOAT fX;            // 0x08
        TFLOAT fY;            // 0x0C
        TFLOAT fZ;            // 0x10
        TFLOAT fW;            // 0x14
        TUINT8 uiSegmentID;   // 0x18
        TUINT8 uiLinksCount;  // 0x19: in version 1 with a flag, and later
    };

    // A link of a network file (0x10 bytes).
    struct LinkData {
        TINT iNodeA;          // 0x00
        TINT iNodeB;          // 0x04
        TUINT32 uiFlags;      // 0x08
        AAILink::MOVETYPE eMoveType; // 0x0C
    };

    // The "Header" symbol of a network file.
    struct Header {
        TUINT32 uiVersion;    // 0x00: low byte flags, high word version
        TINT iNodeCount;      // 0x04
        TINT iLinkCount;      // 0x08
        LinkData *pLinks;     // 0x0C
        NodeData *pNodes;     // 0x10
    };

    AAINetwork();
    ~AAINetwork();

    // Adds 256 entries to the A* pool.
    void FillAStarPool()
    {
        for (TINT i = 256; i != 0; i--)
            m_oAStarPool.PushBack(new AStarNode);
    }

    // Searches from a_pStart for a_pGoal; TTRUE if it is found or a node of
    // segment a_iSegment is linked on the way.
    TBOOL CanReach(AAINode *a_pStart, AAINode *a_pGoal, TINT a_iSegment);

    // Deletes every node and link.
    void Clear();

    AAINode *CreateNode();
    void DeleteNode(AAINode *a_pNode);

    // The closest node within a_fRange that isn't one of a_ppIgnore.
    AAINode *GetClosestNode(const TVector4 &a_rvPosition, TFLOAT a_fRange, AAINode **a_ppIgnore, TINT a_iNumIgnore);
    // Adds the nodes within a_fRange to a_rNodes, sorted by distance (at
    // most a_iMaxNodes: then a nearer node replaces the farthest).
    void GetClosestNodes(const TVector4 &a_rvPosition, ClosestNodes &a_rNodes, TINT a_iMaxNodes, TFLOAT a_fRange,
                         TUINT8 a_uiNodeMaskFlags);
    // GetClosestNodes into m_oClosestNodes (cleared first).
    ClosestNodes &GetClosestNodes2(const TVector4 &a_rvPosition, TINT a_iMaxNodes, TFLOAT a_fRange, TUINT8 a_uiNodeMaskFlags);

    // The A* path from a_pStart to a_pGoal into a_pPath (the goal first);
    // TFALSE when there is none. a_iStaleFlags goes to MoveCost; a_iUnk is
    // unused.
    TBOOL FindPath(AAINode *a_pStart, AAINode *a_pGoal, T2DynamicVector<AAINode *> *a_pPath, ANTWorldEntity *a_pEntity,
                   TINT a_iStaleFlags, TINT a_iUnk, TFLOAT *a_pCost);

    AAILink *CreateLink(AAINode *a_pNodeA, AAINode *a_pNodeB);
    void DeleteLink(AAILink *a_pLink);
    AAILink *FindLink(AAINode *a_pNodeA, AAINode *a_pNodeB);
    AAILink *FindLink(AAINode *a_pNode);

    static AStarNode *FindNodeInList(AAINode *a_pNode, T2SList<AStarNode> &a_rList);
    // The position of a_pNode in a_rList (TNULL if it isn't there).
    static T2SList<AStarNode>::Iterator FindInList(AStarNode *a_pNode, T2SList<AStarNode> &a_rList);

    TFLOAT AStarHeuristic(AStarNode *a_pNode, AAINode *a_pGoal);
    TFLOAT MoveCost(AAINode *a_pFrom, AAINode *a_pTo, ANTWorldEntity *a_pEntity, TINT a_iStaleFlags);

    // Does nothing (the network editor and ALevelWorld::Update call it every frame
    // with the frame time).
    void Unk7F1AFBB8(TFLOAT a_fDeltaTime);
    // Deletes the links flagged 1 of every node.
    void DeleteAutoLinks();
    // The editor's Auto Build button: links every node to the nearby nodes
    // that a probe entity can move to, then calls BuildSegments.
    void AutoBuildLinks();
    // Gives every node a segment: nodes that can reach each other share one.
    void BuildSegments();
    // The editor's Auto Place Nodes button: deletes the nodes it placed
    // before (flag 2), then places nodes on the floors of the terrain's
    // collision meshes (only section network_build_segment, unless -1).
    void AutoPlaceNodes();
    // Places a node at the middle of a floor triangle (one that faces up
    // enough, with no edge of 0.5 units or less) if no node is within 1.25
    // units; a triangle bigger than 4 square units is split in three at its
    // middle first. a_bSplit (unused) is set for the parts.
    void PlaceNodeOnTriangle(TVector3 **a_ppVertices, const TMatrix44 &a_rcTransform, TBOOL a_bSplit);
    // Deletes the nodes flagged 2.
    void DeleteAutoNodes();
    // Deletes every link.
    void DeleteAllLinks();
    // Deletes every link of a_pNode.
    void DeleteNodeLinks(AAINode *a_pNode);
    // Deletes the links flagged 1 of a_pNode.
    void DeleteNodeAutoLinks(AAINode *a_pNode);
    // Deletes the nodes without links, and the nodes whose only link goes
    // to a node with only that link.
    void DeleteIsolatedNodes();
    // Adds to a_pNearby the nodes within 4 units of a_pNode that aren't
    // linked to it (and aren't flagged 0x10).
    void FindUnlinkedNearbyNodes(AAINode *a_pNode, NodeArray *a_pNearby);
    // Links a_pNode to each node of a_pNearby that a_pProbeEntity's move
    // probe can walk to and back (within twice its height), or else jump.
    void LinkToNearbyNodes(AAINode *a_pNode, NodeArray *a_pNearby, ANTWorldEntity *a_pProbeEntity);

    // Replaces the network with the one in the file; TFALSE when the file
    // can't be loaded.
    TBOOL Load(const TString8 &a_rFileName);
    void LoadLinks(LinkData *a_pLinks, TINT a_iCount, AAINode **a_ppNodes, TINT a_iMaxNodes, TUINT32 a_uiVersion);
    void LoadNodes(NodeData *a_pNodes, TINT a_iCount, AAINode **a_ppNodes, TINT a_iMaxNodes, TUINT32 a_uiVersion);

    T2SList<AAILink> *m_pLinks;                      // 0x0004
    T2SList<AAINode> *m_pNodes;                      // 0x0008
    TINT m_iNodesShared;                                        // 0x000C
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
