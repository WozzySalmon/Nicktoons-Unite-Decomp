// Unit 0x7F1BDB3C-0x7F1BE4D0: AAIPath and the T2DList<AAIWaypoint> copy of
// InsertAfter. The class and the member names come from OpenToshi's AAIPath.
#include <new>

#include "game/AAIPath.h"

// Constants of functions the linker removed (TSTRIPPED): the original's
// .rodata has an empty string after "bad_alloc" and an unread 0.0f, 1.0f
// pair before the vtable.
static TSTRIPPED const TCHAR *AAIPath_StrippedEmpty() { return ""; }

TDEFINE_CLASS(AAIPath, ANTEntityComponent, 0x10000, 4);

AAIPath::AAIPath() : ANTEntityComponent(), m_Path() {}

AAIPath::~AAIPath()
{
    ClearPath();
}

void AAIPath::ClearPath()
{
    while (!((T2GenericDList &)m_Path).IsEmpty())
        AAIWaypoint::sm_FreeList.PushBack(static_cast<T2GenericDList &>(m_Path).PopBack());
}

TFLOAT AAIPath::Unk7F1BDC98(const TVector4 &a_rvPosition, AAIWaypoint *a_pWaypoint) const
{
    return TVector4::Distance(a_rvPosition, a_pWaypoint->m_vPosition);
}

void AAIPath::RemoveWaypoints(AAIWaypoint *a_pStart, AAIWaypoint *a_pEnd)
{
    AAIWaypoint *pEnd = a_pEnd;
    if (a_pStart == pEnd)
    {
        a_pStart->Remove();
        AAIWaypoint::sm_FreeList.PushBack(a_pStart);
        return;
    }
    do
    {
        AAIWaypoint *pItem = a_pStart;
        a_pStart = (AAIWaypoint *)a_pStart->m_pNext;
        pItem->Remove();
        AAIWaypoint::sm_FreeList.PushBack(pItem);
    } while (a_pStart != pEnd);
    pEnd->Remove();
    AAIWaypoint::sm_FreeList.PushBack(pEnd);
}

AAIWaypoint *AAIPath::ShortcutPath(AAIWaypoint *a_pStart, AAIWaypoint *a_pTarget, const TVector4 &a_rvPosition)
{
    if (a_pTarget->m_vPosition.IsEqual(a_rvPosition) != 1) {
        AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
        T2DList<AAIWaypoint> &rPath = m_Path;
        pWaypoint->m_vPosition = a_rvPosition;
        pWaypoint->m_fRadius = 0.01f;
        pWaypoint->m_pNode = TNULL;
        for (TINT i = 0; i >= 0; i--)
            (&pWaypoint->m_uiFlags)[i] = 0;
        rPath.InsertAfter(rPath.Unk7F1BD934(a_pTarget), pWaypoint);
        RemoveWaypoints(a_pStart, a_pTarget);
        return pWaypoint;
    }

    RemoveWaypoints(a_pStart, (AAIWaypoint *)a_pTarget->m_pPrev);
    return a_pTarget;
}

TBOOL AAIPath::LookAheadOptimise(const OptimiseParams &a_rcParams, AAIWaypoint *a_pWaypoint, AAIWaypoint *&a_pNewWaypoint)
{
    TINT iSteps = 0;
    ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pUnk0C;
    TFLOAT fDistanceLeft = a_rcParams.m_fLookAheadDistance - Unk7F1BDC98(pEntity->m_vTranslation, a_pWaypoint);
    if (fDistanceLeft < 0.1f)
        return TFALSE;
    return LookAheadOptimiseRecursive(a_pWaypoint, a_pWaypoint->m_vPosition, a_rcParams, TFALSE,
                                      fDistanceLeft, iSteps, a_pWaypoint, a_pNewWaypoint);
}

TBOOL AAIPath::LookAheadOptimiseRecursive(AAIWaypoint *a_pWaypoint, const TVector4 &a_rvPosition,
                                          const OptimiseParams &a_rcParams, TBOOL a_bCanShortcut,
                                          TFLOAT &a_rfDistanceLeft, TINT &a_riSteps,
                                          AAIWaypoint *a_pStartWaypoint, AAIWaypoint *&a_pNewWaypoint)
{
    if (!(a_rfDistanceLeft <= 0.0f) && a_riSteps++ < a_rcParams.m_iMaxSteps) {
        AAIWaypoint *pNext = static_cast<AAIWaypoint *>(a_pWaypoint->m_pNext);

        // Never across a jump link.
        if (a_pWaypoint->m_pNode != TNULL && pNext->m_pNode != TNULL) {
            AAILink *pLink = a_pWaypoint->m_pNode->GetLinkTo(pNext->m_pNode);
            if (pLink != TNULL && pLink->m_iMoveType == 1)
                return TFALSE;
        }

        if (AAIWaypointIsFlagSet(a_pWaypoint->m_auiFlags, 1) || AAIWaypointIsFlagSet(pNext->m_auiFlags, 1))
            return TFALSE;

        TFLOAT fDistance = Unk7F1BDC98(a_rvPosition, pNext);
        TVector4 vPosition;
        AAIWaypoint *pWaypoint;

        if (!(fDistance >= a_rcParams.m_fStep * 1.1f)) {
            // The next waypoint is within a step.
            pWaypoint = pNext;
            vPosition = pNext->m_vPosition;
            a_rfDistanceLeft -= fDistance;
            if (pWaypoint == m_Path.Back()) {
                if (a_bCanShortcut && Unk7F1BE2C4(pWaypoint) && CanShortcut(vPosition)) {
                    a_pNewWaypoint = ShortcutPath(a_pStartWaypoint, pWaypoint, vPosition);
                    return TTRUE;
                }
                return TFALSE;
            }
        } else {
            const TVector4 &rvFrom = a_pWaypoint->m_vPosition;
            TVector4 vDirection = pNext->m_vPosition - rvFrom;
            vDirection.Normalise();
            pWaypoint = a_pWaypoint;
            vPosition = a_rvPosition + vDirection * a_rcParams.m_fStep;
            a_rfDistanceLeft -= a_rcParams.m_fStep;
        }

        if (LookAheadOptimiseRecursive(pWaypoint, vPosition, a_rcParams,
                                       TVector4::Distance(static_cast<ANTWorldEntity *>(m_pUnk0C)->m_vTranslation,
                                                          vPosition) <= a_rcParams.m_fShortcutDistance,
                                       a_rfDistanceLeft, a_riSteps, a_pStartWaypoint, a_pNewWaypoint))
            return TTRUE;
    }

    if (a_bCanShortcut && Unk7F1BE2C4(a_pWaypoint) && CanShortcut(a_rvPosition)) {
        a_pNewWaypoint = ShortcutPath(a_pStartWaypoint, a_pWaypoint, a_rvPosition);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AAIPath::CanShortcut(const TVector4 &a_rvPosition) const
{
    ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pUnk0C;
    AAIMoveProbe *pProbe = pEntity->m_oComponents.m_pMoveProbe;
    TVector4 vGoal = a_rvPosition;
    return pProbe->CheckGroundMove(pEntity->m_vTranslation, vGoal, 2) == 5;
}

TBOOL AAIPath::Unk7F1BE2C4(AAIWaypoint *a_pWaypoint) const
{
    TBOOL bFlag = 1;
    if ((a_pWaypoint->m_uiFlags & 1) == 0)
        bFlag = 0;
    return !bFlag;
}

AAIWaypoint *AAIPath::OptimisePath(AAIWaypoint *a_pStartWaypoint)
{
    if (a_pStartWaypoint == m_Path.Back())
        return a_pStartWaypoint;

    AAIWaypoint *pNewWaypoint = TNULL;
    if (LookAheadOptimise(ms_oOptimiseParams, a_pStartWaypoint, pNewWaypoint))
        return pNewWaypoint;

    AAIWaypoint *pNext = (AAIWaypoint *)a_pStartWaypoint->m_pNext;
    if (Unk7F1BE2C4(a_pStartWaypoint) && CanShortcut(pNext->m_vPosition))
    {
        pNewWaypoint = ShortcutPath(a_pStartWaypoint, pNext, pNext->m_vPosition);
        return pNewWaypoint;
    }
    return a_pStartWaypoint;
}

AAIPath::OptimiseParams AAIPath::ms_oOptimiseParams = { 16.0f, 32.0f, 1.0f, 64 };

static TSTRIPPED TFLOAT AAIPath_StrippedConstants(TBOOL a_bUnk)
{
    return a_bUnk ? 0.0f : 1.0f;
}
