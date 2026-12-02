// Unit 0x7F1ADB7C-0x7F1B1768: the level's AI network (OpenToshi's
// PathFinding/AAINetwork.cpp; include/game/AAINetwork.h). This version
// keeps its nodes and links in lists, so the network editor
// (game/AAINetworkCreationState.cpp) can add and remove them, and builds
// links itself by probing the world between nearby nodes.
#include <new>
#include "game/AAINetwork.h"
#include "game/AAIMoveProbe.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk80196104.h"
#include "game/Unk7F28E5DC.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "toshi/TUtil.h"

extern TUnk80196104 *lbl_80196104;

// The global allocator (OpenToshi's GetGlobalAllocator()).
extern T2GlobalAllocator lbl_80197624;

// Tests the entity's path finding flags (4: it can jump).
static inline TBOOL HasPathFlag(ANTWorldEntity *a_pEntity, TINT a_iFlag)
{
    return (a_pEntity->m_iUnk84 & a_iFlag) != 0;
}

// The highest cost Unk7F1AE83C goes on from.
static TFLOAT s_fMaxReachCost = 10000.0f;

// FindPath gives up on paths that cost more than this times the straight
// distance.
static TFLOAT s_fMaxPathCostFactor = 2.0f;

// The cost factor of a jump link for an entity that can jump.
static TFLOAT s_fJumpCostFactor = 1.414f;

AAINetwork::AAINetwork()
    : m_uiNextNodeID(0), m_pNodeHash(TNULL), m_oNodePool(&lbl_80197624, 1), m_oLinkPool(&lbl_80197624, 1),
      m_oShow("network_show", 0), m_oShowNodeSegment("network_show_node_segment", 1)
{
    FillAStarPool();

    m_pLinks = new T2SList<AAILink>;
    m_pNodes = new T2SList<AAINode>;
    m_iUnk0C = 0;
}

AAINetwork::~AAINetwork()
{
    m_oAStarPool.DeleteAll();

    Clear();

    if (m_pNodeHash)
        delete m_pNodeHash;

    if (m_iUnk0C == 0) {
        if (m_pLinks)
            delete m_pLinks;
        if (m_pNodes)
            delete m_pNodes;
    }
}

void AAINetwork::Clear()
{
    if (m_iUnk0C == 0) {
        while (m_pLinks->Begin() != m_pLinks->End()) {
            TUnk7F28E5DC::ms_pInstance->Unk7F28E61C();
            lbl_80196104->Unk7F2AF7D0(1);
            AAILink *pLink = (AAILink *)m_pLinks->PopBack();
            if (pLink)
                delete pLink;
        }

        while (m_pNodes->Begin() != m_pNodes->End()) {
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

    for (TUINT i = 0; i < uiNumNodes; i++) {
        TBOOL bIgnored = TFALSE;

        if (a_iNumIgnore > 0) {
            for (TINT j = 0; j < a_iNumIgnore; j++) {
                if (pRefs[i].pNode == a_ppIgnore[j]) {
                    bIgnored = TTRUE;
                    break;
                }
            }
        }

        if (!bIgnored && !(pRefs[i].fDistSq >= fClosestSq)) {
            pClosest = pRefs[i].pNode;
            fClosestSq = pRefs[i].fDistSq;
        }
    }

    return pClosest;
}

void AAINetwork::GetClosestNodes(const TVector4 &a_rvPosition, ClosestNodes &a_rNodes, TINT a_iMaxNodes, TFLOAT a_fRange,
                                 TUINT8 a_uiNodeMaskFlags)
{
    TUINT uiNumNodes = 0;
    TFLOAT fRangeSq = a_fRange * a_fRange;
    SortedNodeRef *pNodes = m_pNodeHash->VicinityHashCompare(a_rvPosition, a_fRange, uiNumNodes, MAX_NODES, a_uiNodeMaskFlags);

    for (TUINT i = 0; i < uiNumNodes; i++) {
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

AAINetwork::ClosestNodes &AAINetwork::GetClosestNodes2(const TVector4 &a_rvPosition, TINT a_iMaxNodes, TFLOAT a_fRange,
                                                       TUINT8 a_uiNodeMaskFlags)
{
    m_oClosestNodes.Clear();
    GetClosestNodes(a_rvPosition, m_oClosestNodes, a_iMaxNodes, a_fRange, a_uiNodeMaskFlags);
    return m_oClosestNodes;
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

TBOOL AAINetwork::Unk7F1AE83C(AAINode *a_pStart, AAINode *a_pGoal, TINT a_iSegment)
{
    T2SList<AStarNode> oClosedList;
    AStarSortedList oOpenList;

    if (m_oAStarPool.IsEmpty())
        FillAStarPool();

    AStarNode *pStartNode = (AStarNode *)m_oAStarPool.PopBack();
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
        AStarNode *pCurNode = (AStarNode *)oOpenList.PopFront();
        pCurNode->node->ClearFlag(AAINode::FLAG_InOpenList);

        if (pCurNode->node->m_oLinks.Size() != 0) {
            if (pCurNode->node == a_pGoal) {
                for (AStarNode *pNode = pCurNode; pNode != TNULL; pNode = pNode->pParent) {
                    pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                    pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                }

                m_oAStarPool.PushBack(pCurNode);
                pCurNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                pCurNode->node->ClearFlag(AAINode::FLAG_InClosedList);

                while (!oClosedList.IsEmpty()) {
                    AStarNode *pNode = (AStarNode *)oClosedList.PopBack();
                    pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                    pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
                    m_oAStarPool.PushBack(pNode);
                }

                while (!oOpenList.IsEmpty()) {
                    AStarNode *pNode = (AStarNode *)oOpenList.PopBack();
                    pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                    pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
                    m_oAStarPool.PushBack(pNode);
                }

                return TTRUE;
            }

            T2DynamicVector<AAILink *>::Iterator itEnd = pCurNode->node->m_oLinks.End();
            T2DynamicVector<AAILink *>::Iterator it = pCurNode->node->m_oLinks.Begin();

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

                AStarNode *pOpenNode = TNULL;
                if (pOtherNode->IsFlagged(AAINode::FLAG_InOpenList)) {
                    pOpenNode = FindNodeInList(pOtherNode, oOpenList);
                    if (pOpenNode && pOpenNode->fCost <= fCost)
                        continue;
                }

                AStarNode *pClosedNode = TNULL;
                if (pOtherNode->IsFlagged(AAINode::FLAG_InClosedList)) {
                    pClosedNode = FindNodeInList(pOtherNode, oClosedList);
                    if (pClosedNode && pClosedNode->fCost <= fCost)
                        continue;
                }

                AStarNode *pComparisonNode;

                if (pOpenNode) {
                    pComparisonNode = pOpenNode;
                    pComparisonNode->pParent = pCurNode;
                } else if (pClosedNode) {
                    // Reopened
                    pComparisonNode = pClosedNode;
                    pComparisonNode->pParent = pCurNode;
                    oClosedList.Erase(FindInList(pComparisonNode, oClosedList));
                    pComparisonNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                } else {
                    if (m_oAStarPool.IsEmpty())
                        FillAStarPool();

                    pComparisonNode = (AStarNode *)m_oAStarPool.PopBack();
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
        }

        oClosedList.PushBack(pCurNode);
        pCurNode->node->SetFlag(AAINode::FLAG_InClosedList);
    }

    while (!oClosedList.IsEmpty()) {
        AStarNode *pNode = (AStarNode *)oClosedList.PopBack();
        pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
        pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
        m_oAStarPool.PushBack(pNode);
    }

    while (!oOpenList.IsEmpty()) {
        AStarNode *pNode = (AStarNode *)oOpenList.PopBack();
        pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
        pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
        m_oAStarPool.PushBack(pNode);
    }

    return bReached;
}

TBOOL AAINetwork::FindPath(AAINode *a_pStart, AAINode *a_pGoal, T2DynamicVector<AAINode *> *a_pPath,
                          ANTWorldEntity *a_pEntity, TUINT8 a_uiStaleFlags, TINT a_iUnk, TFLOAT *a_pCost)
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

    if (m_oAStarPool.IsEmpty())
        FillAStarPool();

    AStarNode *pStartNode = (AStarNode *)m_oAStarPool.PopBack();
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
        AStarNode *pCurNode = (AStarNode *)oOpenList.PopFront();
        pCurNode->node->ClearFlag(AAINode::FLAG_InOpenList);

        if (pCurNode->node->m_oLinks.Size() != 0) {
            if (pCurNode->node == a_pGoal) {
                if (a_pCost) {
                    *a_pCost = pCurNode->pParent->fTotal;
                    *a_pCost += MoveCost(pCurNode->pParent->node, pCurNode->node, a_pEntity, a_uiStaleFlags);
                    *a_pCost += AStarHeuristic(pCurNode->pParent, pCurNode->node);
                }

                for (AStarNode *pNode = pCurNode; pNode != TNULL; pNode = pNode->pParent) {
                    pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                    pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                    a_pPath->PushBack(pNode->node);
                }

                m_oAStarPool.PushBack(pCurNode);
                pCurNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                pCurNode->node->ClearFlag(AAINode::FLAG_InClosedList);

                while (!oClosedList.IsEmpty()) {
                    AStarNode *pNode = (AStarNode *)oClosedList.PopBack();
                    pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                    pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
                    m_oAStarPool.PushBack(pNode);
                }

                while (!oOpenList.IsEmpty()) {
                    AStarNode *pNode = (AStarNode *)oOpenList.PopBack();
                    pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                    pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
                    m_oAStarPool.PushBack(pNode);
                }

                return TTRUE;
            }

            itEnd = pCurNode->node->m_oLinks.End();
            it = pCurNode->node->m_oLinks.Begin();

            for (; it != itEnd; ++it) {
                AAILink *pLink = it.Value();
                AAINode *pOtherNode = (pCurNode->node == pLink->m_pNodeA) ? pLink->m_pNodeB : pLink->m_pNodeA;

                TFLOAT fCost = pCurNode->fCost + MoveCost(pCurNode->node, pOtherNode, a_pEntity, a_uiStaleFlags);
                if (fCost > fMaxCost)
                    continue;

                AStarNode *pOpenNode = TNULL;
                if (pOtherNode->IsFlagged(AAINode::FLAG_InOpenList)) {
                    pOpenNode = FindNodeInList(pOtherNode, oOpenList);
                    if (pOpenNode && pOpenNode->fCost <= fCost)
                        continue;
                }

                AStarNode *pClosedNode = TNULL;
                if (pOtherNode->IsFlagged(AAINode::FLAG_InClosedList)) {
                    pClosedNode = FindNodeInList(pOtherNode, oClosedList);
                    if (pClosedNode && pClosedNode->fCost <= fCost)
                        continue;
                }

                AStarNode *pComparisonNode;

                if (pOpenNode) {
                    pComparisonNode = pOpenNode;
                    pComparisonNode->pParent = pCurNode;
                } else if (pClosedNode) {
                    // Reopened
                    pComparisonNode = pClosedNode;
                    pComparisonNode->pParent = pCurNode;
                    oClosedList.Erase(FindInList(pComparisonNode, oClosedList));
                    pComparisonNode->node->ClearFlag(AAINode::FLAG_InClosedList);
                } else {
                    if (m_oAStarPool.IsEmpty())
                        FillAStarPool();

                    pComparisonNode = (AStarNode *)m_oAStarPool.PopBack();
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
        }

        oClosedList.PushBack(pCurNode);
        pCurNode->node->SetFlag(AAINode::FLAG_InClosedList);
    }

    while (!oClosedList.IsEmpty()) {
        AStarNode *pNode = (AStarNode *)oClosedList.PopBack();
        pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
        pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
        m_oAStarPool.PushBack(pNode);
    }

    while (!oOpenList.IsEmpty()) {
        AStarNode *pNode = (AStarNode *)oOpenList.PopBack();
        pNode->node->ClearFlag(AAINode::FLAG_InClosedList);
        pNode->node->ClearFlag(AAINode::FLAG_InOpenList);
        m_oAStarPool.PushBack(pNode);
    }

    return TFALSE;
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

TFLOAT AAINetwork::AStarHeuristic(AStarNode *a_pNode, AAINode *a_pGoal)
{
    return TVector4::Distance(a_pNode->node->m_vPosition, a_pGoal->m_vPosition);
}

TFLOAT AAINetwork::MoveCost(AAINode *a_pFrom, AAINode *a_pTo, ANTWorldEntity *a_pEntity, TUINT8 a_uiStaleFlags)
{
    TFLOAT fCost = TVector4::Distance(a_pFrom->m_vPosition, a_pTo->m_vPosition);
    AAILink *pLink = a_pFrom->GetLinkTo(a_pTo);

    if (a_pEntity && pLink->m_iMoveType == 1) {
        if (!HasPathFlag(a_pEntity, 4))
            fCost += 10000.0f;
        else
            fCost *= s_fJumpCostFactor;
    }

    if (pLink->IsFlagged(0x10) || !(pLink->m_uiFlags & a_uiStaleFlags) || pLink->IsStaleImp())
        fCost += 10000.0f;

    return fCost;
}

TBOOL AAINetwork::Load(const TString8 &a_rFileName)
{
    TUnk7F28E5DC::ms_pInstance->Unk7F28E61C();
    lbl_80196104->Unk7F2AF7D0(1);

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
        TUnk7F28E5DC::ms_pInstance->Unk7F28E61C();
        lbl_80196104->Unk7F2AF7D0(1);

        LoadLinks(pHeader->pLinks, pHeader->iLinkCount, ppNodes, MAX_FILE_NODES, uiVersion);
        TUnk7F28E5DC::ms_pInstance->Unk7F28E61C();
        lbl_80196104->Unk7F2AF7D0(1);

        if (ppNodes)
            delete[] ppNodes;
    } else {
        bLoaded = TFALSE;
    }

    TUnk7F28E5DC::ms_pInstance->Unk7F28E61C();
    lbl_80196104->Unk7F2AF7D0(1);

    if (bLoaded) {
        TFLOAT fMin = -2000.0f;
        TFLOAT fMax = 2000.0f;
        m_pNodeHash = new AAINodeHash(fMin, fMin, fMax, fMax, 32, 32);

        for (T2SList<AAINode>::Iterator it = m_pNodes->Begin(); it != T2SList<AAINode>::Iterator(m_pNodes->End()); it++) {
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
            TUnk7F28E5DC::ms_pInstance->Unk7F28E61C();
            lbl_80196104->Unk7F2AF7D0(1);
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

void AAINetwork::Unk7F1AFBBC()
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++)
        Unk7F1B0608(it);
}

void AAINetwork::Unk7F1AFC2C()
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    while (it != T2SList<AAINode>::Iterator(m_pNodes->End())) {
        AAINode *pNode = it;
        it++;
        if (pNode->IsFlagged(2))
            DeleteNode(pNode);
    }
}

void AAINetwork::Unk7F1AFCB4()
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++)
        Unk7F1B059C(it);
}

void AAINetwork::Unk7F1B059C(AAINode *a_pNode)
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

void AAINetwork::Unk7F1B0608(AAINode *a_pNode)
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

void AAINetwork::Unk7F1B06A8(AAINode *a_pNode, NodeArray *a_pNearby)
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++) {
        AAINode *pNode = it;

        if (pNode == a_pNode || pNode->IsFlagged(0x10))
            continue;
        // The original reads 16.0f from .sdata2 (lbl_801981C0); this
        // compile puts the literal in .rodata, the only difference.
        if (TVector4::DistanceSq(pNode->m_vPosition, a_pNode->m_vPosition) > 16.0f)
            continue;
        if (a_pNode->GetLinkTo(pNode) != TNULL)
            continue;

        a_pNearby->ppNodes[a_pNearby->iNumNodes++] = pNode;
    }
}

void AAINetwork::Unk7F1B0780()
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

void AAINetwork::Unk7F1B0ED0(AAINode *a_pNode, NodeArray *a_pNearby, ANTWorldEntity *a_pProbeEntity)
{
    a_pProbeEntity->m_iUnk24 = 0x41;
    AAIMoveProbe *pProbe = a_pProbeEntity->m_oComponents.m_pMoveProbe;
    TVector4 vToOther;
    TVector4 vToNode;

    for (TINT i = 0; i < a_pNearby->iNumNodes; i++) {
        AAINode *pOther = a_pNearby->ppNodes[i];
        vToOther = pOther->m_vPosition;
        vToNode = a_pNode->m_vPosition;
        if (pProbe->CheckGroundMove(a_pNode->m_vPosition, vToOther, 2) == 5 &&
            pProbe->CheckGroundMove(pOther->m_vPosition, vToNode, 2) == 5) {
            TFLOAT fRise1 = vToOther.y - pOther->m_vPosition.y;
            TFLOAT fRise2 = vToNode.y - pOther->m_vPosition.y;

            if (TMath::Abs(fRise1) > a_pProbeEntity->Unk7F084640()->y * 2.0f)
                continue;
            if (TMath::Abs(fRise2) > a_pProbeEntity->Unk7F084640()->y * 2.0f)
                continue;

            AAILink *pLink = CreateLink(a_pNode, pOther);
            pLink->SetFlag(7);
        } else if (pProbe->CheckJumpMove(a_pNode->m_vPosition, pOther->m_vPosition, 2) == 5 &&
                   pProbe->CheckJumpMove(pOther->m_vPosition, a_pNode->m_vPosition, 2) == 5) {
            AAILink *pLink = CreateLink(a_pNode, pOther);
            pLink->m_iMoveType = AAILink::MOVETYPE_Jump;
            pLink->SetFlag(7);
        }
    }
}
