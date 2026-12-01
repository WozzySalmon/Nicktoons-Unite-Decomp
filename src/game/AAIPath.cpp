// Unit 0x7F1BDB3C-0x7F1BE4D0: AAIPath and the T2DList<AAIWaypoint> copy of
// InsertAfter. The class and the member names come from OpenToshi's AAIPath.
#include <new>

#include "game/AAIPath.h"

TDEFINE_CLASS(AAIPath, ANTEntityComponent, 0x10000, 4);

AAIPath::AAIPath() : ANTEntityComponent(), m_Path() {}

AAIPath::~AAIPath()
{
    ClearPath();
}

void AAIPath::ClearPath()
{
    while (!((T2GenericDList &)m_Path).IsEmpty())
        AAIWaypoint::sm_FreeList.PushBack(m_Path.PopBack());
}

TFLOAT AAIPath::Unk7F1BDC98(const TVector4 &a_rvPosition, AAIWaypoint *a_pWaypoint) const
{
    return TVector4::Distance(a_rvPosition, a_pWaypoint->m_vPosition);
}

void AAIPath::RemoveWaypoints(AAIWaypoint *a_pStart, AAIWaypoint *a_pEnd)
{
    AAIWaypoint *pWaypoint = a_pStart;
    AAIWaypoint *pEnd = a_pEnd;
    if (pWaypoint == pEnd)
    {
        pWaypoint->Remove();
        AAIWaypoint::sm_FreeList.PushBack(pWaypoint);
        return;
    }
    do
    {
        AAIWaypoint *pItem = pWaypoint;
        pWaypoint = (AAIWaypoint *)pWaypoint->m_pNext;
        pItem->Remove();
        AAIWaypoint::sm_FreeList.PushBack(pItem);
    } while (pWaypoint != pEnd);
    pEnd->Remove();
    AAIWaypoint::sm_FreeList.PushBack(pEnd);
}

AAIWaypoint *AAIPath::ShortcutPath(AAIWaypoint *a_pStart, AAIWaypoint *a_pTarget, const TVector4 &a_rvPosition)
{
    if (a_pTarget->m_vPosition.IsEqual(a_rvPosition) == 1)
    {
        RemoveWaypoints(a_pStart, (AAIWaypoint *)a_pTarget->m_pPrev);
        return a_pTarget;
    }

    AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
    pWaypoint->m_fRadius = 0.01f;
    pWaypoint->m_vPosition = a_rvPosition;
    pWaypoint->m_pNode = 0;
    TUINT8 *pFlag = &pWaypoint->m_uiFlags;
    TINT i = 0;
    do { *pFlag-- = 0; } while (--i >= 0);

    m_Path.InsertAfter(Unk7F1BD934(&m_Path, a_pTarget), pWaypoint);
    RemoveWaypoints(a_pStart, a_pTarget);
    return pWaypoint;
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
    if (!(a_rfDistanceLeft <= 0.0f) && a_riSteps++ < a_rcParams.m_iMaxSteps)
    {
        AAIWaypoint *pNext = (AAIWaypoint *)a_pWaypoint->m_pNext;

        if (a_pWaypoint->m_pNode != TNULL && pNext->m_pNode != TNULL)
        {
            TUnk7F1B498C *pLink = TUnk7F1B498C::Unk7F1B498C(a_pWaypoint->m_pNode, pNext->m_pNode);
            if (pLink != TNULL && pLink->m_ucUnk0D == 1)
                return TFALSE;
        }

        TBOOL bJump = 1;
        if ((a_pWaypoint->m_uiFlags & 2) == 0)
            bJump = 0;
        TBOOL bNextJump = 1;
        if ((pNext->m_uiFlags & 2) == 0)
            bNextJump = 0;
        if (bJump || bNextJump)
            return TFALSE;

        TFLOAT fDistance = Unk7F1BDC98(a_rvPosition, pNext);
        TVector4 vPosition;
        AAIWaypoint *pWaypoint;

        if (a_rcParams.m_fStep * 1.1f <= fDistance)
        {
            TVector4 vDirection = pNext->m_vPosition - a_pWaypoint->m_vPosition;
            vDirection.Normalise();
            TVector4 vStep;
            vStep.Multiply(vDirection, a_rcParams.m_fStep);
            vPosition = TVector4(vStep.x + a_rvPosition.x, a_rvPosition.y + vStep.y,
                                 a_rvPosition.z + vStep.z, a_rvPosition.w);
            a_rfDistanceLeft -= a_rcParams.m_fStep;
            pWaypoint = a_pWaypoint;
        }
        else
        {
            vPosition = pNext->m_vPosition;
            a_rfDistanceLeft -= fDistance;
            pWaypoint = pNext;
            if (pNext == Back(&m_Path))
            {
                if (!a_bCanShortcut || (pNext->m_uiFlags & 2) || !CanShortcut(vPosition))
                    return TFALSE;
                a_pNewWaypoint = ShortcutPath(a_pStartWaypoint, pNext, vPosition);
                return TTRUE;
            }
        }

        ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pUnk0C;
        TFLOAT fDistanceToEntity = TVector4::Distance(pEntity->m_vTranslation, vPosition);
        if (LookAheadOptimiseRecursive(pWaypoint, vPosition, a_rcParams,
                                       a_rcParams.m_fShortcutDistance >= fDistanceToEntity,
                                       a_rfDistanceLeft, a_riSteps, a_pStartWaypoint, a_pNewWaypoint))
            return TTRUE;
    }

    if (!a_bCanShortcut || (a_pWaypoint->m_uiFlags & 2) || !CanShortcut(a_rvPosition))
        return TFALSE;
    a_pNewWaypoint = ShortcutPath(a_pStartWaypoint, a_pWaypoint, a_rvPosition);
    return TTRUE;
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
    if (a_pStartWaypoint == Back(&m_Path))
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
