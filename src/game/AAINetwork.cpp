// Unit 0x7F1ADB7C-0x7F1B1768: the level's AI network (OpenToshi's
// PathFinding/AAINetwork.cpp; include/game/AAINetwork.h). This version
// keeps its nodes and links in lists, so the network editor
// (game/AAINetworkCreationState.cpp) can add and remove them, and builds
// links itself by probing the world between nearby nodes.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AAINetwork.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AConsoleVar.h"
#include "game/ATerrainInterface.h"
#include "game/AAIMoveProbe.h"
#include "game/ANTWorldEntity.h"
#include "game/ACollisionFunctor.h"
#include "game/ACollisionManager2.h"
#include "game/TResetMonitor.h"
#include "game/TLoadingCallback.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/TPlane.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "toshi/TUtil.h"
#include "toshi/TVector3.h"


// The global allocator (OpenToshi's GetGlobalAllocator()).
extern T2GlobalAllocator g_oGlobalAllocator;

// Tests one of the entity's flags (bit 2: it can jump).
static inline TBOOL HasPathFlag(ANTWorldEntity *a_pEntity, TINT a_iBit)
{
    return a_pEntity->m_oEntityFlags.IsSet(a_iBit);
}

template <> AAINetwork *TSingleton<AAINetwork>::ms_pSingleton = TNULL;

// The highest cost CanReach goes on from.
static TFLOAT s_fMaxReachCost = 10000.0f;

// FindPath gives up on paths that cost more than this times the straight
// distance.
static TFLOAT s_fMaxPathCostFactor = 2.0f;

// The cost factor of a jump link for an entity that can jump.
static TFLOAT s_fJumpCostFactor = 1.414f;

AAINetwork::AAINetwork()
    : m_uiNextNodeID(0), m_pNodeHash(TNULL), m_oNodePool(&g_oGlobalAllocator, 1), m_oLinkPool(&g_oGlobalAllocator, 1),
      m_oShow("network_show", false), m_oShowNodeSegment("network_show_node_segment", true)
{
    FillAStarPool();

    m_pLinks = new T2SList<AAILink>;
    m_pNodes = new T2SList<AAINode>;
    m_iNodesShared = 0;
}

AAINetwork::~AAINetwork()
{
    m_oAStarPool.DeleteAll();

    Clear();

    if (m_pNodeHash)
        delete m_pNodeHash;

    if (m_iNodesShared == 0) {
        if (m_pLinks)
            delete m_pLinks;
        if (m_pNodes)
            delete m_pNodes;
    }
}

void AAINetwork::Clear()
{
    if (m_iNodesShared == 0) {
        while (!m_pLinks->IsEmpty()) {
            TLoadingCallback::ms_pInstance->RunCallback();
            TResetMonitor::ms_pSingleton->CheckReset(1);
            AAILink *pLink = (AAILink *)m_pLinks->PopBack();
            if (pLink)
                delete pLink;
        }

        while (!m_pNodes->IsEmpty()) {
            AAINode *pNode = (AAINode *)m_pNodes->PopBack();
            if (pNode)
                delete pNode;
        }
    }

    m_uiNextNodeID = 0;
}

AAINode *AAINetwork::CreateNode()
{
    AAINode *pNode = new AAINode(++m_uiNextNodeID, 4);
    m_pNodes->PushBack(pNode);
    return pNode;
}

void AAINetwork::DeleteNode(AAINode *a_pNode)
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++) {
        if (it == a_pNode) {
            m_pNodes->Erase(it);
            break;
        }
    }

    AAILink *pLink;
    while ((pLink = FindLink(a_pNode)) != TNULL)
        DeleteLink(pLink);

    if (a_pNode)
        delete a_pNode;
}

AAINode *AAINetwork::GetClosestNode(const TVector4 &a_rvPosition, TFLOAT a_fRange, AAINode **a_ppIgnore,
                                         TINT a_iNumIgnore)
{
    AAINode *pClosest = TNULL;
    TFLOAT fClosestSq = a_fRange * a_fRange;
    TUINT uiNumNodes = 0;
    SortedNodeRef *pRefs = m_pNodeHash->VicinityHashCompare(a_rvPosition, a_fRange, uiNumNodes, MAX_NODES, 0xFF);

    // DEADCODE: nothing uses this zero, the loop sets the counter again. The
    // original starts it as a copy of pClosest's zero (`mr r6,r29`), which
    // needs the counter set twice; Volcano Island's copy of the function has
    // the same instruction.
    TUINT i = 0;
    for (i = 0; i < uiNumNodes; i++) {
        TBOOL bIgnored = TFALSE;

        if (a_iNumIgnore > 0) {
            for (TINT j = 0; j < a_iNumIgnore; j++) {
                if (pRefs[i].pNode == a_ppIgnore[j]) {
                    bIgnored = TTRUE;
                    break;
                }
            }
        }

        if (!bIgnored && pRefs[i].fDistSq < fClosestSq) {
            pClosest = pRefs[i].pNode;
            fClosestSq = pRefs[i].fDistSq;
        }
    }

    return pClosest;
}

AAINetwork::ClosestNodes &AAINetwork::GetClosestNodes2(const TVector4 &a_rvPosition, TINT a_iMaxNodes, TFLOAT a_fRange,
                                                       TUINT8 a_uiNodeMaskFlags)
{
    m_oClosestNodes.Clear();
    GetClosestNodes(a_rvPosition, m_oClosestNodes, a_iMaxNodes, a_fRange, a_uiNodeMaskFlags);
    return m_oClosestNodes;
}

void AAINetwork::GetClosestNodes(const TVector4 &a_rvPosition, ClosestNodes &a_rNodes, TINT a_iMaxNodes, TFLOAT a_fRange,
                                 TUINT8 a_uiNodeMaskFlags)
{
    TUINT uiNumNodes = 0;
    TFLOAT fRangeSq = a_fRange * a_fRange;
    TUINT i = 0;
    SortedNodeRef *pNodes = m_pNodeHash->VicinityHashCompare(a_rvPosition, a_fRange, uiNumNodes, MAX_NODES, a_uiNodeMaskFlags);

    for (; i < uiNumNodes; i++) {
        SortedNodeRef oRef;
        oRef.pNode = pNodes[i].pNode;
        oRef.fDistSq = pNodes[i].fDistSq;

        if (oRef.fDistSq > fRangeSq)
            continue;

        if (a_rNodes.Size() == a_iMaxNodes) {
            // Full: the farthest node goes if this one is nearer.
            TBOOL bNotUnique;
            if (a_rNodes.FindInsertionPoint(oRef, bNotUnique) != a_rNodes.End()) {
                a_rNodes.PopBack();
                a_rNodes.Push(oRef);
            }
        } else {
            a_rNodes.Push(oRef);
        }
    }
}

AAILink *AAINetwork::CreateLink(AAINode *a_pNodeA, AAINode *a_pNodeB)
{
    AAILink *pLink = FindLink(a_pNodeA, a_pNodeB);
    if (pLink)
        return pLink;

    pLink = new AAILink(a_pNodeA, a_pNodeB);
    m_pLinks->PushBack(pLink);
    a_pNodeA->AddLink(pLink);
    a_pNodeB->AddLink(pLink);
    return pLink;
}

void AAINetwork::DeleteLink(AAILink *a_pLink)
{
    T2SList<AAILink>::Iterator it = m_pLinks->Begin();
    T2SList<AAILink>::Iterator end = m_pLinks->End();
    for (; it != end; it++) {
        if (it == a_pLink) {
            a_pLink->m_pNodeA->RemoveLink(a_pLink);
            a_pLink->m_pNodeB->RemoveLink(a_pLink);
            m_pLinks->Erase(it);
            break;
        }
    }

    if (a_pLink)
        delete a_pLink;
}

AAILink *AAINetwork::FindLink(AAINode *a_pNodeA, AAINode *a_pNodeB)
{
    T2SList<AAILink>::Iterator it = m_pLinks->Begin();
    T2SList<AAILink>::Iterator end = m_pLinks->End();
    for (; it != end; it++) {
        if ((it->m_pNodeA == a_pNodeA && it->m_pNodeB == a_pNodeB) || (it->m_pNodeA == a_pNodeB && it->m_pNodeB == a_pNodeA))
            return it;
    }
    return TNULL;
}

AAILink *AAINetwork::FindLink(AAINode *a_pNode)
{
    T2SList<AAILink>::Iterator it = m_pLinks->Begin();
    T2SList<AAILink>::Iterator end = m_pLinks->End();
    for (; it != end; it++) {
        if (it->m_pNodeA == a_pNode || it->m_pNodeB == a_pNode)
            return it;
    }
    return TNULL;
}

AStarNode *AAINetwork::FindNodeInList(AAINode *a_pNode, T2SList<AStarNode> &a_rList)
{
    T2SList<AStarNode>::Iterator end = a_rList.End();
    T2SList<AStarNode>::Iterator it = a_rList.Begin();
    for (; it != end; it++) {
        if (it->node == a_pNode)
            return it;
    }
    return TNULL;
}

T2SList<AStarNode>::Iterator AAINetwork::FindInList(AStarNode *a_pNode, T2SList<AStarNode> &a_rList)
{
    T2SList<AStarNode>::Iterator end = a_rList.End();
    T2SList<AStarNode>::Iterator it = a_rList.Begin();
    for (; it != end; it++) {
        if (it == a_pNode)
            return it;
    }
    return TNULL;
}

TBOOL AAINetwork::CanReach(AAINode *a_pStart, AAINode *a_pGoal, TINT a_iSegment)
{
    T2SList<AStarNode> oClosedList;
    AStarSortedList oOpenList;
    AStarNode *pNode;

    if (m_oAStarPool.IsEmpty())
        FillAStarPool();

    AStarNode *pStartNode = m_oAStarPool.PopBack();
    pStartNode->node = a_pStart;
    pStartNode->pParent = TNULL;
    pStartNode->fCost = 0.0f;
    pStartNode->fGuess = 0.0f;
    pStartNode->fTotal = 0.0f;
    a_pStart->SetFlag(AAINode::FLAG_InOpenList);
    pStartNode->fGuess = AStarHeuristic(pStartNode, a_pGoal);
    pStartNode->fTotal = pStartNode->fCost + pStartNode->fGuess;
    oOpenList.Push(pStartNode);

    TBOOL bReached = TFALSE;

    while (!oOpenList.IsEmpty() && !bReached) {
        AStarNode *pCurNode = oOpenList.PopFront();
        pCurNode->node->ClearFlag(AAINode::FLAG_InOpenList);

        if (pCurNode->node->m_oLinks.Size() == 0) {
            oClosedList.PushBack(pCurNode);
            pCurNode->node->SetFlag(AAINode::FLAG_InClosedList);
            continue;
        }

        if (pCurNode->node == a_pGoal) {
            for (AStarNode *pPathNode = pCurNode; pPathNode != TNULL; pPathNode = pPathNode->pParent) {
                pPathNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                pPathNode->node->ClearFlag(AAINode::FLAG_InClosedList);
            }

            m_oAStarPool.PushBack(pCurNode);
            pCurNode->node->ClearFlag(AAINode::FLAG_InClosedList);
            pCurNode->node->ClearFlag(AAINode::FLAG_InClosedList);

            while (!oClosedList.IsEmpty()) {
                pNode = oClosedList.PopBack();
                pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
                m_oAStarPool.PushBack(pNode);
            }

            while (!oOpenList.IsEmpty()) {
                pNode = oOpenList.PopBack();
                pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
                m_oAStarPool.PushBack(pNode);
            }

            return TTRUE;
        }

        T2DynamicVector<AAILink *> &rLinks = pCurNode->node->m_oLinks;
        T2DynamicVector<AAILink *>::Iterator itEnd = rLinks.End();
        T2DynamicVector<AAILink *>::Iterator it = rLinks.Begin();

        for (; it != itEnd; ++it) {
            AAILink *pLink = it.Value();
            AAINode *pOtherNode = (pCurNode->node == pLink->m_pNodeA) ? pLink->m_pNodeB : pLink->m_pNodeA;

            if (pOtherNode->m_uiSegmentID == a_iSegment) {
                bReached = TTRUE;
                break;
            }

            TFLOAT fCost = pCurNode->fCost;
            if (fCost > s_fMaxReachCost)
                continue;

            AStarNode *pOpenNode;
            if (pOtherNode->IsFlagged(AAINode::FLAG_InOpenList)) {
                pOpenNode = FindNodeInList(pOtherNode, oOpenList);
                if (pOpenNode && pOpenNode->fCost <= fCost)
                    continue;
            } else {
                pOpenNode = TNULL;
            }

            AStarNode *pClosedNode;
            if (pOtherNode->IsFlagged(AAINode::FLAG_InClosedList)) {
                pClosedNode = FindNodeInList(pOtherNode, oClosedList);
                if (pClosedNode && pClosedNode->fCost <= fCost)
                    continue;
            } else {
                pClosedNode = TNULL;
            }

            AStarNode *pComparisonNode;

            if (pOpenNode) {
                pComparisonNode = pOpenNode;
                pComparisonNode->pParent = pCurNode;
            } else if (pClosedNode) {
                // Reopened
                pComparisonNode = pClosedNode;
                pComparisonNode->pParent = pCurNode;
                T2SList<AStarNode>::Iterator itClosed = FindInList(pComparisonNode, oClosedList);
                oClosedList.Erase(itClosed);
                pComparisonNode->node->ClearFlag(AAINode::FLAG_InClosedList);
            } else {
                if (m_oAStarPool.IsEmpty())
                    FillAStarPool();

                pComparisonNode = m_oAStarPool.PopBack();
                AAILink *pNewLink = it.Value();
                pComparisonNode->node = (pCurNode->node == pNewLink->m_pNodeA) ? pNewLink->m_pNodeB : pNewLink->m_pNodeA;
                pComparisonNode->pParent = pCurNode;
                pComparisonNode->fCost = 0.0f;
                pComparisonNode->fGuess = 0.0f;
                pComparisonNode->fTotal = 0.0f;
            }

            pComparisonNode->fCost = fCost;
            pComparisonNode->fGuess = AStarHeuristic(pComparisonNode, a_pGoal);
            pComparisonNode->fTotal = pComparisonNode->fCost + pComparisonNode->fGuess;

            if (pOpenNode == TNULL) {
                oOpenList.Push(pComparisonNode);
                pComparisonNode->node->SetFlag(AAINode::FLAG_InOpenList);
            }
        }

        oClosedList.PushBack(pCurNode);
        pCurNode->node->SetFlag(AAINode::FLAG_InClosedList);
    }

    while (!oClosedList.IsEmpty()) {
        pNode = oClosedList.PopBack();
        pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
        pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
        m_oAStarPool.PushBack(pNode);
    }

    while (!oOpenList.IsEmpty()) {
        pNode = oOpenList.PopBack();
        pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
        pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
        m_oAStarPool.PushBack(pNode);
    }

    return bReached;
}

TBOOL AAINetwork::FindPath(AAINode *a_pStart, AAINode *a_pGoal, T2DynamicVector<AAINode *> *a_pPath,
                          ANTWorldEntity *a_pEntity, TINT a_iStaleFlags, TINT a_iUnk, TFLOAT *a_pCost)
{
    if (a_pStart->m_uiSegmentID != a_pGoal->m_uiSegmentID)
        return TFALSE;

    if (a_pStart == a_pGoal) {
        a_pPath->PushBack(a_pStart);
        if (a_pCost)
            *a_pCost = 0.0f;
        return TTRUE;
    }

    TFLOAT fMaxCost = TVector4::Distance(a_pStart->m_vPosition, a_pGoal->m_vPosition) * s_fMaxPathCostFactor;
    T2SList<AStarNode> oClosedList;
    AStarSortedList oOpenList;
    AStarNode *pNode;

    if (m_oAStarPool.IsEmpty())
        FillAStarPool();

    AStarNode *pStartNode = m_oAStarPool.PopBack();
    pStartNode->node = a_pStart;
    pStartNode->pParent = TNULL;
    pStartNode->fCost = 0.0f;
    pStartNode->fGuess = 0.0f;
    pStartNode->fTotal = 0.0f;
    a_pStart->SetFlag(AAINode::FLAG_InOpenList);
    pStartNode->fGuess = AStarHeuristic(pStartNode, a_pGoal);
    pStartNode->fTotal = pStartNode->fCost + pStartNode->fGuess;
    oOpenList.Push(pStartNode);

    T2DynamicVector<AAILink *>::Iterator itEnd;
    T2DynamicVector<AAILink *>::Iterator it;

    while (!oOpenList.IsEmpty()) {
        AStarNode *pCurNode = oOpenList.PopFront();
        pCurNode->node->ClearFlag(AAINode::FLAG_InOpenList);

        if (pCurNode->node->m_oLinks.Size() == 0) {
            oClosedList.PushBack(pCurNode);
            pCurNode->node->SetFlag(AAINode::FLAG_InClosedList);
            continue;
        }

        if (pCurNode->node == a_pGoal) {
            if (a_pCost) {
                *a_pCost = pCurNode->pParent->fTotal;
                *a_pCost += MoveCost(pCurNode->pParent->node, pCurNode->node, a_pEntity, a_iStaleFlags);
                *a_pCost += AStarHeuristic(pCurNode->pParent, pCurNode->node);
            }

            for (AStarNode *pPathNode = pCurNode; pPathNode != TNULL; pPathNode = pPathNode->pParent) {
                pPathNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                pPathNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                a_pPath->PushBack(pPathNode->node);
            }

            m_oAStarPool.PushBack(pCurNode);
            pCurNode->node->ClearFlag(AAINode::FLAG_InClosedList);
            pCurNode->node->ClearFlag(AAINode::FLAG_InClosedList);

            while (!oClosedList.IsEmpty()) {
                pNode = oClosedList.PopBack();
                pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
                m_oAStarPool.PushBack(pNode);
            }

            while (!oOpenList.IsEmpty()) {
                pNode = oOpenList.PopBack();
                pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
                m_oAStarPool.PushBack(pNode);
            }

            return TTRUE;
        }

        T2DynamicVector<AAILink *> &rLinks = pCurNode->node->m_oLinks;
        itEnd = rLinks.End();
        it = rLinks.Begin();

        for (; it != itEnd; ++it) {
            AAILink *pLink = it.Value();
            AAINode *pOtherNode = (pCurNode->node == pLink->m_pNodeA) ? pLink->m_pNodeB : pLink->m_pNodeA;

            TFLOAT fCost = pCurNode->fCost + MoveCost(pCurNode->node, pOtherNode, a_pEntity, a_iStaleFlags);
            if (fCost > fMaxCost)
                continue;

            AStarNode *pOpenNode;
            if (pOtherNode->IsFlagged(AAINode::FLAG_InOpenList)) {
                pOpenNode = FindNodeInList(pOtherNode, oOpenList);
                if (pOpenNode && pOpenNode->fCost <= fCost)
                    continue;
            } else {
                pOpenNode = TNULL;
            }

            AStarNode *pClosedNode;
            if (pOtherNode->IsFlagged(AAINode::FLAG_InClosedList)) {
                pClosedNode = FindNodeInList(pOtherNode, oClosedList);
                if (pClosedNode && pClosedNode->fCost <= fCost)
                    continue;
            } else {
                pClosedNode = TNULL;
            }

            AStarNode *pComparisonNode;

            if (pOpenNode) {
                pComparisonNode = pOpenNode;
                pComparisonNode->pParent = pCurNode;
            } else if (pClosedNode) {
                // Reopened
                pComparisonNode = pClosedNode;
                pComparisonNode->pParent = pCurNode;
                T2SList<AStarNode>::Iterator itClosed = FindInList(pComparisonNode, oClosedList);
                oClosedList.Erase(itClosed);
                pComparisonNode->node->ClearFlag(AAINode::FLAG_InClosedList);
            } else {
                if (m_oAStarPool.IsEmpty())
                    FillAStarPool();

                pComparisonNode = m_oAStarPool.PopBack();
                AAILink *pNewLink = it.Value();
                pComparisonNode->node = (pCurNode->node == pNewLink->m_pNodeA) ? pNewLink->m_pNodeB : pNewLink->m_pNodeA;
                pComparisonNode->pParent = pCurNode;
                pComparisonNode->fCost = 0.0f;
                pComparisonNode->fGuess = 0.0f;
                pComparisonNode->fTotal = 0.0f;
            }

            pComparisonNode->fCost = fCost;
            pComparisonNode->fGuess = AStarHeuristic(pComparisonNode, a_pGoal);
            pComparisonNode->fTotal = pComparisonNode->fCost + pComparisonNode->fGuess;

            if (pOpenNode == TNULL) {
                oOpenList.Push(pComparisonNode);
                pComparisonNode->node->SetFlag(AAINode::FLAG_InOpenList);
            }
        }

        oClosedList.PushBack(pCurNode);
        pCurNode->node->SetFlag(AAINode::FLAG_InClosedList);
    }

    while (!oClosedList.IsEmpty()) {
        pNode = oClosedList.PopBack();
        pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
        pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
        m_oAStarPool.PushBack(pNode);
    }

    while (!oOpenList.IsEmpty()) {
        pNode = oOpenList.PopBack();
        pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
        pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
        m_oAStarPool.PushBack(pNode);
    }

    return TFALSE;
}

TFLOAT AAINetwork::AStarHeuristic(AStarNode *a_pNode, AAINode *a_pGoal)
{
    return TVector4::Distance(a_pNode->node->m_vPosition, a_pGoal->m_vPosition);
}

TFLOAT AAINetwork::MoveCost(AAINode *a_pFrom, AAINode *a_pTo, ANTWorldEntity *a_pEntity, TINT a_iStaleFlags)
{
    TFLOAT fCost = TVector4::Distance(a_pFrom->m_vPosition, a_pTo->m_vPosition);
    AAILink *pLink = a_pFrom->GetLinkTo(a_pTo);

    if (a_pEntity && pLink->m_iMoveType == 1) {
        if (!HasPathFlag(a_pEntity, 2))
            fCost += 10000.0f;
        else
            fCost *= s_fJumpCostFactor;
    }

    if (pLink->IsFlagged(0x10) || !(pLink->m_uiFlags & a_iStaleFlags) || pLink->IsStaleImp())
        fCost += 10000.0f;

    return fCost;
}

TBOOL AAINetwork::Load(const TString8 &a_rFileName)
{
    TLoadingCallback::ms_pInstance->RunCallback();
    TResetMonitor::ms_pSingleton->CheckReset(1);

    Clear();

    if (m_pNodeHash)
        delete m_pNodeHash;
    m_pNodeHash = TNULL;

    TBOOL bLoaded = TTRUE;
    TTRB oTRB;
    TUINT32 uiVersion = 0;

    if (oTRB.Load(a_rFileName, 0) == TTRB::ERROR_OK) {
        Header *pHeader = (Header *)oTRB.GetSymbolAddress("Header");
        uiVersion = pHeader->uiVersion;

        AAINode **ppNodes = new AAINode *[MAX_FILE_NODES];
        TUtil::MemClear(ppNodes, MAX_FILE_NODES * sizeof(AAINode *));

        LoadNodes(pHeader->pNodes, pHeader->iNodeCount, ppNodes, MAX_FILE_NODES, uiVersion);
        TLoadingCallback::ms_pInstance->RunCallback();
        TResetMonitor::ms_pSingleton->CheckReset(1);

        LoadLinks(pHeader->pLinks, pHeader->iLinkCount, ppNodes, MAX_FILE_NODES, uiVersion);
        TLoadingCallback::ms_pInstance->RunCallback();
        TResetMonitor::ms_pSingleton->CheckReset(1);

        if (ppNodes)
            delete[] ppNodes;
    } else {
        bLoaded = TFALSE;
    }

    TLoadingCallback::ms_pInstance->RunCallback();
    TResetMonitor::ms_pSingleton->CheckReset(1);

    if (bLoaded) {
        TFLOAT fMin = -400.0f;
        TFLOAT fMax = 400.0f;
        m_pNodeHash = new AAINodeHash(fMin, fMin, fMax, fMax, 32, 32);

        T2SList<AAINode>::Iterator it = m_pNodes->Begin();
        // The original sets a second iterator to TNULL and doesn't use it.
        T2SList<AAINode>::Iterator itEnd = TNULL;
        for (; it != T2SList<AAINode>::Iterator(m_pNodes->End()); it++) {
            AAINode *pNode = it;
            m_pNodeHash->Hash(pNode);

            // Version 0 files have the meaning of flag 8 the other way round.
            if (uiVersion == 0) {
                if (!pNode->IsFlagged(8))
                    pNode->SetFlag(8);
                else
                    pNode->ClearFlag(8);
            }
        }
    }

    return bLoaded;
}

void AAINetwork::LoadLinks(LinkData *a_pLinks, TINT a_iCount, AAINode **a_ppNodes, TINT a_iMaxNodes,
                           TUINT32 a_uiVersion)
{
    for (TINT i = 0; i < a_iCount; i++) {
        if (i == 5000) {
            TLoadingCallback::ms_pInstance->RunCallback();
            TResetMonitor::ms_pSingleton->CheckReset(1);
        }

        AAINode *pNodeA = a_ppNodes[a_pLinks[i].iNodeA];
        AAINode *pNodeB = a_ppNodes[a_pLinks[i].iNodeB];
        AAILink *pLink = new AAILink(pNodeA, pNodeB, a_pLinks[i].eMoveType);
        pLink->m_uiFlags = a_pLinks[i].uiFlags;

        pNodeA->AddLink(pLink);
        pNodeB->AddLink(pLink);
        m_pLinks->PushBack(pLink);
    }
}

void AAINetwork::LoadNodes(NodeData *a_pNodes, TINT a_iCount, AAINode **a_ppNodes, TINT a_iMaxNodes,
                           TUINT32 a_uiVersion)
{
    TUINT16 uiVersion = a_uiVersion >> 16;
    TUINT8 uiFlags = a_uiVersion;

    for (TINT i = 0; i < a_iCount; i++) {
        TUINT32 uiNodeFlags = a_pNodes[i].uiFlags;
        TUINT32 uiID = a_pNodes[i].uiID;
        // Built from the components (the copy constructor gives other code).
        const TVector4 &rvFilePosition = a_pNodes[i].vPosition;
        TVector4 vPosition(rvFilePosition.x, rvFilePosition.y, rvFilePosition.z, rvFilePosition.w);
        TUINT8 uiNumLinks = 16;

        if ((uiVersion == 1 && uiFlags != 0) || uiVersion > 1)
            uiNumLinks = a_pNodes[i].uiLinksCount;

        AAINode *pNode = new AAINode(uiID, uiNumLinks);
        pNode->m_uiFlags = uiNodeFlags;
        pNode->ClearFlag(0x80);
        pNode->m_vPosition = vPosition;
        pNode->m_uiSegmentID = a_pNodes[i].uiSegmentID;
        m_pNodes->PushBack(pNode);

        if (uiID > m_uiNextNodeID)
            m_uiNextNodeID = uiID + 1;

        a_ppNodes[pNode->m_uiID] = pNode;
    }
}

void AAINetwork::Unk7F1AFBB8(TFLOAT a_fDeltaTime)
{
}

void AAINetwork::DeleteAutoLinks()
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++)
        DeleteNodeAutoLinks(it);
}

void AAINetwork::DeleteAutoNodes()
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    while (it != T2SList<AAINode>::Iterator(m_pNodes->End())) {
        AAINode *pNode = it;
        it++;
        if (pNode->IsFlagged(2))
            DeleteNode(pNode);
    }
}

void AAINetwork::DeleteAllLinks()
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++)
        DeleteNodeLinks(it);
}

// The console variables network_build_segment (-1: every terrain section)
// and network_clear_isolated_nodes (1: the link builder deletes the dead
// ends, DeleteIsolatedNodes) are in game/AConsoleVars.cpp.

// sqrtf.
TFLOAT sqrtf(TFLOAT a_fValue) __asm__("__ieee754_sqrtf");

// a_rOut = a_rcVector rotated by a_rcMatrix, without the translation. The
// code reads only these three arguments (TMatrix44.h declares it with the
// skin shader's longer list).

#include "game/AAINetworkProbeEntity.h"

// cos(50 degrees), read from .sdata2 and negated at run time.
extern const TFLOAT g_fProbeGroundCos __asm__("g_fProbeGroundCos");

// The link builder's ground search: only floors flatter than 50 degrees.
// The original's vtable (_vt.22AAINetworkGroundFilter) has a null destructor slot.
class AAINetworkGroundFilter : public AGroundSearchFunctor {
public:
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal) { return a_rcNormal.y < -g_fProbeGroundCos; }
};

void AAINetwork::AutoBuildLinks()
{
    if (m_pNodes->IsEmpty())
        return;

    AAINetworkProbeEntity *pEntity = new AAINetworkProbeEntity;
    AAIMoveProbe *pProbe = (AAIMoveProbe *)AAIMoveProbe::ms_oClass.CreateObject();
    pProbe->SetOwner(pEntity);
    pProbe->m_pOwner = pEntity;
    pProbe->InsertAfter(&pEntity->m_oComponentList.m_oRoot);
    pEntity->m_oComponents.AddComponent(pProbe);
    pEntity->m_iCollisionFlags = 0x41;

    {
        T2SList<AAINode>::Iterator it = m_pNodes->Begin();
        T2SList<AAINode>::Iterator end = m_pNodes->End();
        for (; it != end; it++)
            DeleteNodeAutoLinks(it);
    }

    TINT iCount = 0;
    TINT iNumNodes = m_pNodes->Size();
    NodeArray oNearby;
    oNearby.iMaxNodes = m_pNodes->Size();
    oNearby.ppNodes = new AAINode *[oNearby.iMaxNodes];

    AAINetworkGroundFilter oFilter;
    ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;

    T2SList<AAINode>::Iterator itNode = m_pNodes->Begin();
    T2SList<AAINode>::Iterator itEnd = m_pNodes->End();
    for (; itNode != itEnd; itNode++) {
        AAINode *pNode = itNode;
        oNearby.iNumNodes = 0;

        if (pNode->IsFlagged(0x10))
            continue;

        // Only the nodes the probe entity can stand at.
        TVector4 vPosition = pNode->m_vPosition;
        vPosition.y -= pEntity->GetHalfSize()->y;
        if (pWorld->CollideAABB(vPosition, pEntity->GetHalfSize(), pEntity->m_pCollision, &oFilter, 8,
                                pEntity->m_iCollisionFlags, 0x27) != TNULL)
            continue;

        iCount++;
        FindUnlinkedNearbyNodes(pNode, &oNearby);
        LinkToNearbyNodes(pNode, &oNearby, pEntity);
        if (iCount > 40)
            iCount = 0;
    }

    if (g_cvNetworkClearIsolatedNodes.m_iValue)
        DeleteIsolatedNodes();

    if (pEntity)
        delete pEntity;
    if (oNearby.ppNodes)
        delete[] oNearby.ppNodes;

    BuildSegments();
}

// BuildSegments looks for nodes around a node at most this many...
static TINT s_iSegmentMaxNodes = 200;
// ...this far around each of 17 points (the node, then two rings of 8).
static TFLOAT s_fSegmentRange = 30.0f;

void AAINetwork::BuildSegments()
{
    if ((TINT)m_pNodes->Size() <= 0)
        return;

    T2DList<SegmentEntry> oOpen;
    T2DList<SegmentEntry> oClosed;
    SegmentEntry *pEntry;

    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++) {
        pEntry = new SegmentEntry;
        AAINode *pNode = it;
        pEntry->m_pNode = pNode;
        pNode->SetSegmentID(0xFE);
        oOpen.PushBack(pEntry);
    }

    // The first node starts segment 0.
    pEntry = oOpen.PopBack();
    pEntry->m_pNode->SetSegmentID(0);
    oClosed.PushBack(pEntry);

    T2DList<SegmentEntry>::Iterator itClosed;
    T2DList<SegmentEntry>::Iterator itClosedEnd;
    T2DynamicVector<AAINode *> oUnused(&g_oGlobalAllocator, 0x40, 0x40);
    TINT iNumNodes = m_pNodes->Size();
    TINT iCount = 0;
    TUINT8 uiNextSegment = 1;
    ClosestNodes oNearNodes;

    while (!oOpen.IsEmpty()) {
        pEntry = oOpen.PopBack();
        TBOOL bFound = TFALSE;

        // The node, then 8 points at twice the range around it, then 8 at
        // four times.
        static TVector4 s_aOffsets[17] = {
            TVector4(0.0f, 0.0f, 0.0f, 1.0f),   TVector4(1.0f, 0.0f, 0.0f, 1.0f),
            TVector4(-1.0f, 0.0f, 0.0f, 1.0f),  TVector4(0.0f, 0.0f, 1.0f, 1.0f),
            TVector4(0.0f, 0.0f, -1.0f, 1.0f),  TVector4(1.0f, 0.0f, 1.0f, 1.0f),
            TVector4(-1.0f, 0.0f, 1.0f, 1.0f),  TVector4(1.0f, 0.0f, -1.0f, 1.0f),
            TVector4(-1.0f, 0.0f, -1.0f, 1.0f), TVector4(2.0f, 0.0f, 0.0f, 1.0f),
            TVector4(-2.0f, 0.0f, 0.0f, 1.0f),  TVector4(0.0f, 0.0f, 2.0f, 1.0f),
            TVector4(0.0f, 0.0f, -2.0f, 1.0f),  TVector4(2.0f, 0.0f, 2.0f, 1.0f),
            TVector4(-2.0f, 0.0f, 2.0f, 1.0f),  TVector4(2.0f, 0.0f, -2.0f, 1.0f),
            TVector4(-2.0f, 0.0f, -2.0f, 1.0f),
        };

        // Joins the segment of a nearby node it can reach...
        for (TINT i = 0; i <= 16; i++) {
            oNearNodes.Clear();
            AAINode *pNode = pEntry->m_pNode;
            const TVector4 &rPosition = pNode->m_vPosition;
            TVector4 vSearch = rPosition + s_aOffsets[i] * s_fSegmentRange * 2.0f;
            GetClosestNodes(vSearch, oNearNodes, s_iSegmentMaxNodes, s_fSegmentRange, 0xFF);

            for (TINT j = 0; j < oNearNodes.Size(); j++) {
                AAINode *pOther = oNearNodes.At(j).pNode;
                if (pOther->m_uiSegmentID != 0xFE &&
                    CanReach(pEntry->m_pNode, pOther, pOther->m_uiSegmentID)) {
                    pEntry->m_pNode->SetSegmentID(pOther->m_uiSegmentID);
                    bFound = TTRUE;
                    break;
                }
            }
            if (bFound)
                break;
        }

        // ...or of any node done so far, or else starts a new one.
        if (!bFound) {
            itClosed = oClosed.Begin();
            itClosedEnd = oClosed.End();
            for (; itClosed != itClosedEnd; ++itClosed) {
                AAINode *pOther = itClosed->m_pNode;
                if (CanReach(pEntry->m_pNode, pOther, pOther->m_uiSegmentID)) {
                    pEntry->m_pNode->SetSegmentID(pOther->m_uiSegmentID);
                    bFound = TTRUE;
                    break;
                }
            }
            if (!bFound)
                pEntry->m_pNode->SetSegmentID(uiNextSegment++);
        }

        oClosed.PushBack(pEntry);
        if (++iCount > 40)
            iCount = 0;
    }

    oClosed.DeleteAll();
    oOpen.DeleteAll();
}

void AAINetwork::DeleteNodeLinks(AAINode *a_pNode)
{
    T2DynamicVector<AAILink *> &rLinks = a_pNode->m_oLinks;
    // The original builds this iterator and doesn't use it.
    T2DynamicVector<AAILink *>::Iterator it = rLinks.Begin();

    while (!rLinks.IsEmpty()) {
        AAILink *pLink = rLinks.Back();
        rLinks.PopBack();
        DeleteLink(pLink);
    }
}

void AAINetwork::DeleteNodeAutoLinks(AAINode *a_pNode)
{
    T2DynamicVector<AAILink *> &rLinks = a_pNode->m_oLinks;

    if (!rLinks.IsEmpty()) {
        // The original builds these two iterators and doesn't use them.
        T2DynamicVector<AAILink *>::Iterator it = rLinks.Begin();
        T2DynamicVector<AAILink *>::Iterator itEnd;

        for (TINT i = 0; i < rLinks.Size(); i++) {
            AAILink *pLink = rLinks.At(i);
            if (pLink->IsFlagged(1)) {
                DeleteLink(pLink);
                i--;
            }
        }
    }
}

extern const TFLOAT g_fNearbyNodeRangeSq __asm__("g_fNearbyNodeRangeSq");

void AAINetwork::FindUnlinkedNearbyNodes(AAINode *a_pNode, NodeArray *a_pNearby)
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++) {
        AAINode *pNode = it;

        if (pNode == a_pNode || pNode->IsFlagged(0x10))
            continue;
        if (TVector4::DistanceSq(pNode->m_vPosition, a_pNode->m_vPosition) > g_fNearbyNodeRangeSq)
            continue;
        if (a_pNode->GetLinkTo(pNode) != TNULL)
            continue;

        a_pNearby->ppNodes[a_pNearby->iNumNodes++] = pNode;
    }
}

void AAINetwork::DeleteIsolatedNodes()
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator itNode = TNULL;

    while (it != T2SList<AAINode>::Iterator(m_pNodes->End())) {
        itNode = it;
        AAINode *pNode = it;
        it++;

        if (pNode->m_oLinks.IsEmpty()) {
            m_pNodes->Erase(itNode);
            if (pNode)
                delete pNode;
        }

        if (pNode->m_oLinks.Size() == 1) {
            AAILink *pLink = pNode->m_oLinks.Begin().Value();
            AAINode *pOther = (pNode == pLink->m_pNodeA) ? pLink->m_pNodeB : pLink->m_pNodeA;
            if (pOther->m_oLinks.Size() == 1)
                DeleteNode(pNode);
        }
    }
}

// PlaceNodeOnTriangle's limits: the shortest edge (squared) and the biggest area.
static TFLOAT s_fMinEdgeSq = 0.25f;
static TFLOAT s_fMaxArea = 4.0f;

// The distance within which a node stops PlaceNodeOnTriangle placing another (read
// from .sdata2).
extern const TFLOAT g_fPlaceNodeRange __asm__("g_fPlaceNodeRange");

static inline void SetPosition(AAINode *a_pNode, const TVector4 &a_rPosition) { a_pNode->m_vPosition = a_rPosition; }

void AAINetwork::PlaceNodeOnTriangle(TVector3 **a_ppVertices, const TMatrix44 &a_rcTransform, TBOOL a_bSplit)
{
    // Only floors.
    TPlane oPlane;
    oPlane.SetFromPoints(*a_ppVertices[0], *a_ppVertices[1], *a_ppVertices[2]);
    TVector4 vNormal;
    vNormal.AsVector3() = oPlane.m_Normal;
    TVector4 vWorldNormal;
    TMatrix44::RotateVector(vWorldNormal, a_rcTransform, vNormal);
    if (vWorldNormal.y > -g_fProbeGroundCos)
        return;

    if (TVector3::DistanceSq(*a_ppVertices[0], *a_ppVertices[1]) <= s_fMinEdgeSq)
        return;
    if (TVector3::DistanceSq(*a_ppVertices[1], *a_ppVertices[2]) <= s_fMinEdgeSq)
        return;
    if (TVector3::DistanceSq(*a_ppVertices[2], *a_ppVertices[0]) <= s_fMinEdgeSq)
        return;

    // Heron's formula.
    TFLOAT fA = TVector3::Distance(*a_ppVertices[0], *a_ppVertices[1]);
    TFLOAT fB = TVector3::Distance(*a_ppVertices[1], *a_ppVertices[2]);
    TFLOAT fC = TVector3::Distance(*a_ppVertices[2], *a_ppVertices[0]);
    TFLOAT fS = (fA + fB + fC) * 0.5f;
    TFLOAT fArea = sqrtf(fS * (fS - fA) * (fS - fB) * (fS - fC));

    const TFLOAT fThird = 1.0f / 3.0f;
    if (fArea > s_fMaxArea) {
        TVector3 vMiddle(0.0f, 0.0f, 0.0f);
        for (TINT i = 0; i < 3; i++)
            vMiddle += *a_ppVertices[i];
        vMiddle.x *= fThird;
        vMiddle.y *= fThird;
        vMiddle.z *= fThird;

        TVector3 *apPart[3];
        apPart[2] = &vMiddle;
        apPart[0] = a_ppVertices[0];
        apPart[1] = a_ppVertices[1];
        PlaceNodeOnTriangle(apPart, a_rcTransform, TTRUE);
        apPart[0] = a_ppVertices[1];
        apPart[1] = a_ppVertices[2];
        PlaceNodeOnTriangle(apPart, a_rcTransform, TTRUE);
        apPart[0] = a_ppVertices[2];
        apPart[1] = a_ppVertices[0];
        PlaceNodeOnTriangle(apPart, a_rcTransform, TTRUE);
    } else {
        TVector3 avWorld[3];
        TVector4 vMiddle(0.0f, 0.0f, 0.0f, 1.0f);
        for (TINT i = 0; i < 3; i++) {
            TMatrix44::RotateVector(avWorld[i], a_rcTransform, *a_ppVertices[i]);
            vMiddle.AsVector3() += avWorld[i];
        }
        vMiddle *= fThird;

        if (GetClosestNode(vMiddle, g_fPlaceNodeRange, TNULL, 0) == TNULL) {
            AAINode *pNode = CreateNode();
            SetPosition(pNode, vMiddle);
            pNode->SetFlag(2);
            AAINodeHash::GetSingleton()->Hash(pNode);
        }
    }
}

void AAINetwork::AutoPlaceNodes()
{
    // The nodes placed before.
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator itNode = TNULL;
    while (it != T2SList<AAINode>::Iterator(m_pNodes->End())) {
        itNode = it;
        AAINode *pNode = it;
        it++;

        if (pNode->IsFlagged(2)) {
            m_pNodes->Erase(itNode);
            if (pNode)
                delete pNode;
        }
    }

    // Not used.
    static TVector4 s_vDown(0.0f, -1.0f, 0.0f, 1.0f);

    T2SList<ATerrainSection>::Iterator itSection = ATerrainInterface::GetSingleton()->m_llSections.Begin();
    T2SList<ATerrainSection>::Iterator itEnd = ATerrainInterface::GetSingleton()->m_llSections.End();
    TINT iSection = 0;
    for (; itSection != itEnd; itSection++, iSection++) {
        if (g_cvNetworkBuildSegment.m_iValue != -1 && iSection != g_cvNetworkBuildSegment.m_iValue)
            continue;

        ACollisionModelInstance *pList = &itSection->m_oList28E4;
        if (pList->m_pSet == TNULL)
            continue;

        TINT iNumMeshes = pList->m_pSet->m_iNumMeshes;
        TVector3 *apVertices[3];
        // DEADLOCAL: nothing touches 0x24-0x4F and 0x80-0x8F of the original's
        // frame, before and after avUnused; these types and names are guesses.
        TVector4 vUnused1, vUnused2;
        TVector2 vUnused3;
        TVector4 avUnused[3];
        TVector4 vUnused4;
        avUnused[0].Set(0.0f, 0.0f, 0.0f, 1.0f);
        avUnused[1].Set(0.0f, 0.0f, 0.0f, 1.0f);
        avUnused[2].Set(0.0f, 0.0f, 0.0f, 1.0f);

        for (TINT i = 0; i < iNumMeshes; i++) {
            TModelCollisionData *pMesh = pList->GetCollisionData(i);
            TINT iNumTriangles = (TINT)pMesh->m_uiNumIndices / 3;
            TMatrix44 mTransform;
            pList->GetTransformForBone(pMesh->m_iBoneID, &mTransform);

            for (TINT j = 0; j < iNumTriangles; j++) {
                TINT iGroup = pMesh->GetGroupForTriangleImp(j);
                TModelCollisionData::CollGroup *pGroup = &pMesh->m_vecCollGroups.Data()[iGroup];
                if (pGroup->uiUnk3 & 9) {
                    pMesh->GetTriangleVertices(j, (void **)apVertices);
                    PlaceNodeOnTriangle(apVertices, mTransform, TFALSE);
                }
            }
        }
    }
}

void AAINetwork::LinkToNearbyNodes(AAINode *a_pNode, NodeArray *a_pNearby, ANTWorldEntity *a_pProbeEntity)
{
    a_pProbeEntity->m_iCollisionFlags = 0x41;
    AAIMoveProbe *pProbe = a_pProbeEntity->m_oComponents.m_pMoveProbe;
    TVector4 vToOther;
    TVector4 vToNode;

    for (TINT i = 0; i < a_pNearby->iNumNodes; i++) {
        AAINode *pOther = a_pNearby->ppNodes[i];
        const TVector4 &rOtherPosition = pOther->m_vPosition;
        vToOther = pOther->m_vPosition;
        const TVector4 &rNodePosition = a_pNode->m_vPosition;
        vToNode = rNodePosition;
        if (pProbe->CheckGroundMove(rNodePosition, vToOther, 2) == 5 &&
            pProbe->CheckGroundMove(rOtherPosition, vToNode, 2) == 5) {
            TFLOAT fRise1 = vToOther.y - rOtherPosition.y;
            TFLOAT fRise2 = vToNode.y - rOtherPosition.y;
            if (TMath::Abs(fRise1) > a_pProbeEntity->GetHalfSize()->y * 2.0f)
                continue;
            if (TMath::Abs(fRise2) > a_pProbeEntity->GetHalfSize()->y * 2.0f)
                continue;
            AAILink *pLink = CreateLink(a_pNode, pOther);
            pLink->SetFlag(7);
        } else if (pProbe->CheckJumpMove(a_pNode->m_vPosition, pOther->m_vPosition, 2) == 5 &&
                   pProbe->CheckJumpMove(pOther->m_vPosition, a_pNode->m_vPosition, 2) == 5) {
            AAILink *pLink = CreateLink(a_pNode, pOther);
            pLink->SetMoveType(AAILink::MOVETYPE_Jump);
            pLink->SetFlag(7);
        }
    }
}

// The original's last function constants (-100000, -1) belong to no function
// left in the file (a stripped one).
static TSTRIPPED TFLOAT AAINetwork_StrippedDefault(TBOOL a_bFar)
{
    return a_bFar ? -100000.0f : -1.0f;
}
