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

TFLOAT AAINetwork::AStarHeuristic(AStarNode *a_pNode, AAINode *a_pGoal)
{
    return TVector4::Distance(a_pNode->node->m_vPosition, a_pGoal->m_vPosition);
}

TFLOAT AAINetwork::MoveCost(AAINode *a_pFrom, AAINode *a_pTo, ANTWorldEntity *a_pEntity, TUINT8 a_uiStaleFlags)
{
    TFLOAT fCost = TVector4::Distance(a_pFrom->m_vPosition, a_pTo->m_vPosition);
    AAILink *pLink = a_pFrom->GetLinkTo(a_pTo);

    if (a_pEntity && pLink->m_uiMoveType == 1) {
        if (!HasPathFlag(a_pEntity, 4))
            fCost += 10000.0f;
        else
            fCost *= s_fJumpCostFactor;
    }

    if (pLink->IsFlagged(0x10) || !(pLink->m_uiFlags & a_uiStaleFlags) || pLink->IsStaleImp())
        fCost += 10000.0f;

    return fCost;
}
