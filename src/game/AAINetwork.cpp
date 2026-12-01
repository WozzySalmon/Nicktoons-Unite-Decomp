// Unit 0x7F1ADB7C-0x7F1B1768: the level's AI network (OpenToshi's
// PathFinding/AAINetwork.cpp; include/game/AAINetwork.h). This version
// keeps its nodes and links in lists, so the network editor
// (game/AAINetworkCreationState.cpp) can add and remove them, and builds
// links itself by probing the world between nearby nodes.
#include <new>
#include "game/AAINetwork.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk80196104.h"
#include "game/Unk7F28E5DC.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"

extern TUnk80196104 *lbl_80196104;

// The global allocator (OpenToshi's GetGlobalAllocator()).
extern T2GlobalAllocator lbl_80197624;

// Tests the entity's path finding flags (4: it can jump).
static inline TBOOL HasPathFlag(ANTWorldEntity *a_pEntity, TINT a_iFlag)
{
    return (a_pEntity->m_iUnk84 & a_iFlag) != 0;
}

// The cost factor of a jump link for an entity that can jump.
static TFLOAT s_fJumpCostFactor = 1.414f;

AAINetwork::AAINetwork()
    : m_uiNextNodeID(0), m_pNodeHash(TNULL), m_oNodePool(&lbl_80197624, 1), m_oLinkPool(&lbl_80197624, 1),
      m_oShow("network_show", 0), m_oShowNodeSegment("network_show_node_segment", 1)
{
    for (TINT i = 256; i != 0; i--)
        m_oAStarPool.PushBack(new AStarNode);

    m_pLinks = new T2SList<TUnk7F15A3D4>;
    m_pNodes = new T2SList<TUnk7F1B4744>;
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
            TUnk7F15A3D4 *pLink = (TUnk7F15A3D4 *)m_pLinks->PopBack();
            if (pLink)
                delete pLink;
        }

        while (m_pNodes->Begin() != m_pNodes->End()) {
            TUnk7F1B4744 *pNode = (TUnk7F1B4744 *)m_pNodes->PopBack();
            if (pNode)
                delete pNode;
        }
    }

    m_uiNextNodeID = 0;
}

TUnk7F1B4744 *AAINetwork::CreateNode()
{
    TUnk7F1B4744 *pNode = new TUnk7F1B4744(++m_uiNextNodeID, 4);
    m_pNodes->PushBack(pNode);
    return pNode;
}

void AAINetwork::DeleteNode(TUnk7F1B4744 *a_pNode)
{
    T2SList<TUnk7F1B4744>::Iterator it = m_pNodes->Begin();
    T2SList<TUnk7F1B4744>::Iterator end = m_pNodes->End();
    for (; it != end; it++) {
        if (it == a_pNode) {
            m_pNodes->Erase(it);
            break;
        }
    }

    TUnk7F15A3D4 *pLink;
    while ((pLink = FindLink(a_pNode)) != TNULL)
        DeleteLink(pLink);

    if (a_pNode)
        delete a_pNode;
}

TUnk7F1B4744 *AAINetwork::GetClosestNode(const TVector4 &a_rvPosition, TFLOAT a_fRange, TUnk7F1B4744 **a_ppIgnore,
                                         TINT a_iNumIgnore)
{
    TUnk7F1B4744 *pClosest = TNULL;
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

AAINetwork::ClosestNodes &AAINetwork::GetClosestNodes2(const TVector4 &a_rvPosition, TINT a_iMaxNodes, TFLOAT a_fRange,
                                                       TUINT8 a_uiNodeMaskFlags)
{
    m_oClosestNodes.Clear();
    GetClosestNodes(a_rvPosition, m_oClosestNodes, a_iMaxNodes, a_fRange, a_uiNodeMaskFlags);
    return m_oClosestNodes;
}

TUnk7F15A3D4 *AAINetwork::CreateLink(TUnk7F1B4744 *a_pNodeA, TUnk7F1B4744 *a_pNodeB)
{
    TUnk7F15A3D4 *pLink = FindLink(a_pNodeA, a_pNodeB);
    if (pLink)
        return pLink;

    pLink = new TUnk7F15A3D4(a_pNodeA, a_pNodeB);
    m_pLinks->PushBack(pLink);
    a_pNodeA->AddLink(pLink);
    a_pNodeB->AddLink(pLink);
    return pLink;
}

void AAINetwork::DeleteLink(TUnk7F15A3D4 *a_pLink)
{
    T2SList<TUnk7F15A3D4>::Iterator it = m_pLinks->Begin();
    T2SList<TUnk7F15A3D4>::Iterator end = m_pLinks->End();
    for (; it != end; it++) {
        if (it == a_pLink) {
            a_pLink->m_pUnk4->RemoveLink(a_pLink);
            a_pLink->m_pUnk8->RemoveLink(a_pLink);
            m_pLinks->Erase(it);
            break;
        }
    }

    if (a_pLink)
        delete a_pLink;
}

TUnk7F15A3D4 *AAINetwork::FindLink(TUnk7F1B4744 *a_pNodeA, TUnk7F1B4744 *a_pNodeB)
{
    T2SList<TUnk7F15A3D4>::Iterator it = m_pLinks->Begin();
    T2SList<TUnk7F15A3D4>::Iterator end = m_pLinks->End();
    for (; it != end; it++) {
        if ((it->m_pUnk4 == a_pNodeA && it->m_pUnk8 == a_pNodeB) || (it->m_pUnk4 == a_pNodeB && it->m_pUnk8 == a_pNodeA))
            return it;
    }
    return TNULL;
}

TUnk7F15A3D4 *AAINetwork::FindLink(TUnk7F1B4744 *a_pNode)
{
    T2SList<TUnk7F15A3D4>::Iterator it = m_pLinks->Begin();
    T2SList<TUnk7F15A3D4>::Iterator end = m_pLinks->End();
    for (; it != end; it++) {
        if (it->m_pUnk4 == a_pNode || it->m_pUnk8 == a_pNode)
            return it;
    }
    return TNULL;
}

AStarNode *AAINetwork::FindNodeInList(TUnk7F1B4744 *a_pNode, T2SList<AStarNode> &a_rList)
{
    T2SList<AStarNode>::Iterator end = a_rList.End();
    T2SList<AStarNode>::Iterator it = a_rList.Begin();
    for (; it != end; it++) {
        if (it->node == a_pNode)
            return it;
    }
    return TNULL;
}

TFLOAT AAINetwork::AStarHeuristic(AStarNode *a_pNode, TUnk7F1B4744 *a_pGoal)
{
    return TVector4::Distance(a_pNode->node->m_vUnk10, a_pGoal->m_vUnk10);
}

TFLOAT AAINetwork::MoveCost(TUnk7F1B4744 *a_pFrom, TUnk7F1B4744 *a_pTo, ANTWorldEntity *a_pEntity, TUINT8 a_uiStaleFlags)
{
    TFLOAT fCost = TVector4::Distance(a_pFrom->m_vUnk10, a_pTo->m_vUnk10);
    TUnk7F15A3D4 *pLink = a_pFrom->GetLinkTo(a_pTo);

    if (a_pEntity && pLink->m_uiMoveType == 1) {
        if (!HasPathFlag(a_pEntity, 4))
            fCost += 10000.0f;
        else
            fCost *= s_fJumpCostFactor;
    }

    if (pLink->IsFlagged(0x10) || !(pLink->m_uFlags0C & a_uiStaleFlags) || pLink->IsStaleImp())
        fCost += 10000.0f;

    return fCost;
}
