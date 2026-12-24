// Unit 0x7F1B4744-0x7F1B4D10: the AI network's node and link (AAINode.h),
// with the link vector's template instances. The "bad_alloc" block after
// this file's (0x80096E98) belongs to a file with no code.
#include <new>
#include "game/AAISteer.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"

// The global allocator (OpenToshi's GetGlobalAllocator()).
extern T2GlobalAllocator g_oGlobalAllocator;

// The constraint vector's template functions are in the solver's unit.
template <> void AAIMoveSolver::ConstraintList::Clear();

AAINode::AAINode(TUINT16 a_uiID, TUINT8 a_uiNumLinks)
    : m_vPosition(TVector4::VEC_ZERO), m_oLinks(&g_oGlobalAllocator, a_uiNumLinks, 4)
{
    m_uiID = a_uiID;
    m_uiSegmentID = 0;
    m_uiFlags = 8;
}

AAINode::~AAINode()
{
    AAINodeHash::ms_pSingleton->Release(this);
}

void AAINode::AddLink(AAILink *a_pLink)
{
    if (m_oLinks.Find(a_pLink) == m_oLinks.End())
        m_oLinks.PushBack(a_pLink);
}

void AAINode::RemoveLink(AAILink *a_pLink)
{
    T2DynamicVector<AAILink *>::Iterator it = m_oLinks.Find(a_pLink);
    if (it != m_oLinks.End())
        m_oLinks.Erase(it);
}

AAILink *AAINode::GetLinkTo(AAINode *a_pNode)
{
    T2DynamicVector<AAILink *>::Iterator it = m_oLinks.Begin();
    T2DynamicVector<AAILink *>::Iterator end = m_oLinks.End();
    for (; it != end; ++it) {
        AAILink *pLink = it.Value();
        if (a_pNode == pLink->GetOtherNode(this))
            return pLink;
    }
    return TNULL;
}

void AAILink::SetStale(TFLOAT a_fTime)
{
    m_uiFlags |= FLAG_Stale;
    m_fStaleTime = TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime + a_fTime;
}

TBOOL AAILink::IsStaleImp()
{
    if (IsFlagged(FLAG_Stale)) {
        if (TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime > m_fStaleTime) {
            ClearFlag(FLAG_Stale);
            return TFALSE;
        }
        return TTRUE;
    }
    return TFALSE;
}
