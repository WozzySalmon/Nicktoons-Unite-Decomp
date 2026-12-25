// Unit 0x7F1BE4D0-0x7F1C01DC: AAIPathFinder, the component that finds a
// path for an AI character (OpenToshi's class of the same name).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"

#include "game/AAIPathFinder.h"
#include "toshi/TMath.h"
#include "game/APlayerBehaviour.h"
#include "game/AAINetwork.h"
#include "game/ANTEntityManager.h"
#include "game/AMotorComponent.h"
#include "game/ANTWorldEntity.h"
#include "toshi/T2GlobalAllocator.h"

extern T2GlobalAllocator g_oGlobalAllocator __asm__("g_oGlobalAllocator");

// The cache search's node range (4.0f in .sdata2, outside this unit's data:
// declared only, so that it is loaded rather than folded).
extern const TFLOAT g_fDestinationNodeRange;

TDEFINE_CLASS(AAIPathFinder, ANavigatingComponent, 0x10000, 16);


AAIPathFinder::AAIPathFinder()
    : ANTEntityComponent(), m_pProbe(TNULL), m_iMoveMask(0xFF), m_oNodes(&g_oGlobalAllocator, 0x10, 0x10)
{
}

AAIPathFinder::~AAIPathFinder()
{
}

TBOOL AAIPathFinder::AskToStepAside(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TObject *a_pObstruction)
{
    if (a_pObstruction->IsA(&ANTCharEntity::ms_oClass)) {
        // a_pObstruction is the entity's TObject part at +0x18, so the +0x88
        // read in the asm is the entity's m_pUnkA0 at +0xA0: its AAIBehaviour.
        APlayerBehaviour *pOther = EntityFromObject(*a_pObstruction)->m_oComponents.m_pBehaviour;
        if (pOther != TNULL) {
            TVector4 vDirection = a_rvGoal - a_rvStart;
            TVector4 vSide;
            vDirection.NormaliseXZ();
            vSide.CrossProduct(vDirection, TVector4::VEC_NEGY);

            // The larger of the bounding box's z and x extents.
            TFLOAT fSize = TMath::Max(((ANTCharEntity *)m_pOwner)->GetHalfSize()->z,
                                      ((ANTCharEntity *)m_pOwner)->GetHalfSize()->x);

            vSide.Multiply(fSize * 2.5f);
            TFLOAT fRadius = fSize * 1.1f;
            // Free on one side or the other.
            if (pOther->StepAside(vSide, fRadius) == 0) {
                vSide.Negate3(vSide);
                return pOther->StepAside(vSide, fRadius);
            }
            return TTRUE;
        }
    }
    return TFALSE;
}

TINT AAIPathFinder::PathFindLocal(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, AAIPath *a_pPath, TFLOAT a_fRadius)
{
    a_pPath->ClearPath();
    if (TVector4::DistanceSq(a_rvStart, a_rvGoal) < a_fRadius * a_fRadius)
        return 2;

    TUINT uiFlags = ((ANTCharEntity *)m_pOwner)->m_oEntityFlags.m_Values[0];
    TBOOL bWalk = 1;
    if ((uiFlags & 0x10) == 0)
        bWalk = 0;
    TBOOL bFly = 1;
    if ((uiFlags & 0x8) == 0)
        bFly = 0;
    TBOOL bJump = 1;
    if ((uiFlags & 0x4) == 0)
        bJump = 0;
    TBOOL bOnGround = ((ANTCharEntity *)m_pOwner)->m_oComponents.m_pMotor->IsOnGround();

    TINT iResult = -1;
    if (bWalk && bOnGround) {
        iResult = PathFindLocal_Imp(a_rvStart, a_rvGoal, a_pPath, a_fRadius, 0);
        if (iResult > 0)
            return iResult;
    }
    if (bJump && bOnGround && ((ANTCharEntity *)m_pOwner)->CanJumpBetween(a_rvStart, a_rvGoal) != 0) {
        iResult = PathFindLocal_Imp(a_rvStart, a_rvGoal, a_pPath, a_fRadius, 1);
        if (iResult > 0)
            return iResult;
    }
    if (bFly) {
        iResult = PathFindLocal_Imp(a_rvStart, a_rvGoal, a_pPath, a_fRadius, 2);
        if (iResult > 0)
            return iResult;
    }
    return iResult;
}

// Sets up a new waypoint (inline: the original copies a local position
// straight from the frame).
static inline void InitWaypoint(AAIWaypoint *a_pWaypoint, const TVector4 &a_rvPosition, TFLOAT a_fRadius)
{
    a_pWaypoint->m_vPosition = a_rvPosition;
    a_pWaypoint->m_fRadius = a_fRadius;
    a_pWaypoint->m_pNode = TNULL;
    AAIWaypointClearFlags(a_pWaypoint->m_auiFlags);
}

TINT AAIPathFinder::PathFindLocal_Imp(const TVector4 &a_rvStart, const TVector4 &a_rvGoal,
                                      AAIPath *a_pPath, TFLOAT a_fRadius, TINT a_eMoveKind)
{
    a_pPath->ClearPath();
    TINT iResult = 3;
    TVector4 vStart = a_rvStart;
    TVector4 vGoal = a_rvGoal;

    switch (a_eMoveKind) {
    case 0:
        iResult = m_pProbe->CheckGroundMove(vStart, vGoal, ((ANTCharEntity *)m_pOwner)->GetMoveProbeFlags());
        if (!IsBlocked(iResult)) {
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            InitWaypoint(pWaypoint, vGoal, a_fRadius);
            static_cast<T2GenericDList &>(a_pPath->m_Path).PushBack(pWaypoint);
            return 1;
        }
        break;
    case 1:
        iResult = m_pProbe->CheckJumpMove(vStart, vGoal, ((ANTCharEntity *)m_pOwner)->GetMoveProbeFlags());
        if (!IsBlocked(iResult)) {
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            InitWaypoint(pWaypoint, vGoal, a_fRadius);
            AAIWaypointSetFlag(pWaypoint->m_auiFlags, 1);
            static_cast<T2GenericDList &>(a_pPath->m_Path).PushBack(pWaypoint);
            return 1;
        }
        break;
    case 2:
        iResult = m_pProbe->CheckFlyMove(vStart, vGoal, ((ANTCharEntity *)m_pOwner)->GetMoveProbeFlags());
        if (!IsBlocked(iResult)) {
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            InitWaypoint(pWaypoint, a_rvGoal, a_fRadius);
            AAIWaypointSetFlag(pWaypoint->m_auiFlags, 2);
            static_cast<T2GenericDList &>(a_pPath->m_Path).PushBack(pWaypoint);
            return 1;
        }
        break;
    }

    if (IsBlocked(iResult) && a_eMoveKind == 0 && m_pProbe->m_oObstruction.m_pObject != TNULL &&
        m_pProbe->m_oObstruction.m_pObject->m_iOwnerKind == 2) {
        ANTCharEntity *pObstruction = static_cast<ANTCharEntity *>(m_pProbe->m_oObstruction.m_pObject->m_pOwner);
        AMotorComponent *pTheirMotor = pObstruction->m_oComponents.m_pMotor;
        if (pTheirMotor != TNULL) {
            // Through a reference: the original reads vStart.z through the
            // start's address register here.
            const TVector4 &rvStart = vStart;
            TFLOAT fDistSq = (vGoal.x - rvStart.x) * (vGoal.x - rvStart.x) + (vGoal.z - rvStart.z) * (vGoal.z - rvStart.z);
            AMotorComponent *pOurMotor = ((ANTCharEntity *)m_pOwner)->FindComponent<AMotorComponent>();
            if (fDistSq > 4.0f) {
                iResult = m_pProbe->CheckGroundMove(vStart, vGoal, 2);
            } else if (pTheirMotor->GetMoveDirection().DotProduct3(pOurMotor->GetMoveDirection()) > 0.0f &&
                       pOurMotor->GetCurrentSpeed() > 0.1f &&
                       (TMath::Abs(pOurMotor->GetCurrentSpeed() - pTheirMotor->GetCurrentSpeed()) < 0.2f ||
                        pTheirMotor->GetCurrentSpeed() > pOurMotor->GetCurrentSpeed())) {
                vGoal = a_rvGoal;
                iResult = m_pProbe->CheckGroundMove(vStart, vGoal, 2);
            } else if (AskToStepAside(a_rvStart, a_rvGoal, m_pProbe->m_oObstruction.m_pObject->m_pOwner)) {
                vGoal = a_rvGoal;
                iResult = m_pProbe->CheckGroundMove(vStart, vGoal, 2);
            }
            if (!IsBlocked(iResult)) {
                AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
                InitWaypoint(pWaypoint, vGoal, a_fRadius);
                static_cast<T2GenericDList &>(a_pPath->m_Path).PushBack(pWaypoint);
                return 1;
            }
        }
    }
    // The success return is last: every return 1 jumps to the original's one
    // `li r3,1` at the end, so the PushBack calls before them stay separate.
    if (IsBlocked(iResult)) {
        if (((ANTCharEntity *)m_pOwner)->m_oEntityFlags.IsSet(0)) {
            TVector4 vApex;
            TVector4 vDelta = vGoal - a_rvStart;
            if (Triangulate(a_rvStart, a_rvGoal, vApex, vDelta.Magnitude(), a_eMoveKind)) {
                AAIWaypoint *pGoal = AAIWaypoint::GetFreeWaypoint();
                AAIWaypoint *pApex = AAIWaypoint::GetFreeWaypoint();
                InitWaypoint(pGoal, a_rvGoal, 0.01f);
                InitWaypoint(pApex, vApex, 0.01f);
                static_cast<T2GenericDList &>(a_pPath->m_Path).PushBack(pApex);
                static_cast<T2GenericDList &>(a_pPath->m_Path).PushBack(pGoal);
                return 1;
            }
        }
        if (m_pProbe->m_oObstruction.m_pObject != TNULL) {
            ((ANTCharEntity *)m_pOwner)->OnPathObstructed(m_pProbe->m_oObstruction.m_pObject);
            TUINT uiType = m_pProbe->m_oObstruction.m_pObject->m_iOwnerKind;
            if ((uiType - 1) <= 1)
                return -2;
            if (uiType == 0)
                return -1;
        }
        return -1;
    }
    return 1;
}

TINT AAIPathFinder::PathFindNetwork(const TVector4 &a_rvStart, AAINode *a_pEndNode, AAIPath *a_pPath)
{
    TINT iMoveKind;
    AAINode *pStartNode = GetClosestReachableNode(a_rvStart, m_oStartCache, iMoveKind, 0, 1);
    if (pStartNode == TNULL)
        return -1;
    if (PathFindLocal(a_rvStart, pStartNode->m_vPosition, a_pPath, 0.01f) <= 0)
        return -1;
    if (a_pEndNode == TNULL || a_pEndNode->m_uiSegmentID != pStartNode->m_uiSegmentID)
        return -1;
    if (PathFindNetwork(pStartNode, a_pEndNode, a_pPath) > 0) {
        switch (iMoveKind) {
        case 2:
            AAIWaypointSetFlag(a_pPath->m_Path.Front()->m_auiFlags, 2);
            break;
        case 1:
            AAIWaypointSetFlag(a_pPath->m_Path.Front()->m_auiFlags, 1);
            break;
        }
        return 1;
    }
    return -1;
}

TINT AAIPathFinder::PathFindNetwork(AAINode *a_pStartNode, AAINode *a_pEndNode, AAIPath *a_pPath)
{
    m_oNodes.Clear();
    if (AAINetwork::GetSingleton()->FindPath(a_pStartNode, a_pEndNode, &m_oNodes,
                                             (ANTCharEntity *)m_pOwner, m_iMoveMask, 0, TNULL)) {
        a_pPath->ClearPath();
        T2DynamicVector<AAINode *>::Iterator it = m_oNodes.End();
        AAIWaypoint *pPrevious = TNULL;
        T2DynamicVector<AAINode *>::Iterator begin = m_oNodes.Begin();
        do {
            --it;
            AAINode *pNode = it.Value();
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            pWaypoint->m_vPosition = pNode->m_vPosition;
            pWaypoint->m_fRadius = 0.01f;
            pWaypoint->m_pNode = pNode;
            AAIWaypointClearFlags(pWaypoint->m_auiFlags);
            static_cast<T2GenericDList &>(a_pPath->m_Path).PushBack(pWaypoint);
            // Network links always exist between consecutive path nodes.
            if (pPrevious != TNULL && pPrevious->m_pNode->GetLinkTo(pNode)->m_iMoveType == 1) {
                pPrevious->m_fRadius = 0.05f;
                pWaypoint->m_fRadius = 0.05f;
            }
            pPrevious = pWaypoint;
        } while (it != begin);
        return 1;
    }
    return -1;
}

TINT AAIPathFinder::PathFindNetwork(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, AAIPath *a_pPath)
{
    TINT iStartMoveKind;
    AAINode *pStartNode = GetClosestReachableNode(a_rvStart, m_oStartCache, iStartMoveKind, 0, 1);
    if (pStartNode != TNULL && PathFindLocal(a_rvStart, pStartNode->m_vPosition, a_pPath, 0.01f) > 0) {
        TINT iEndMoveKind;
        AAINode *pEndNode = GetClosestReachableNode(a_rvGoal, m_oEndCache, iEndMoveKind, 1, 1);
        if (pEndNode != TNULL && pEndNode->m_uiSegmentID == pStartNode->m_uiSegmentID &&
            PathFindLocal(pEndNode->m_vPosition, a_rvGoal, a_pPath, 0.01f) > 0 &&
            PathFindNetwork(pStartNode, pEndNode, a_pPath) > 0) {
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            pWaypoint->m_vPosition = a_rvGoal;
            pWaypoint->m_fRadius = 0.01f;
            pWaypoint->m_pNode = TNULL;
            AAIWaypointClearFlags(pWaypoint->m_auiFlags);
            static_cast<T2GenericDList &>(a_pPath->m_Path).PushBack(pWaypoint);
            // The start node's move kind marks the last waypoint and the end node's
            // the first (the other way round from what the names suggest).
            switch (iStartMoveKind) {
            case 2:
                AAIWaypointSetFlag(pWaypoint->m_auiFlags, 2);
                break;
            case 1:
                AAIWaypointSetFlag(pWaypoint->m_auiFlags, 1);
                break;
            }
            switch (iEndMoveKind) {
            case 2:
                AAIWaypointSetFlag(a_pPath->m_Path.Front()->m_auiFlags, 2);
                break;
            case 1:
                AAIWaypointSetFlag(a_pPath->m_Path.Front()->m_auiFlags, 1);
                break;
            }
            return 1;
        }
    }
    return -1;
}

TBOOL AAIPathFinder::DestinationValid(const TVector4 &a_rvGoal, TVector4 *a_pOutPosition)
{
    TINT iMoveKind;
    AAINode *pNode = GetClosestReachableNode(a_rvGoal, m_oEndCache, iMoveKind, 1, 2);
    if (pNode != TNULL) {
        if (a_pOutPosition != TNULL)
            *a_pOutPosition = pNode->m_vPosition;
        return TTRUE;
    }
    return TFALSE;
}

AAINode *AAIPathFinder::GetClosestReachableNode(const TVector4 &a_rvPosition, AAIPathNodeCache &a_rCache,
                                                TINT &a_rMoveKind, TBOOL a_bFromNode, TUINT a_uiProbeFlags)
{
    if (a_rCache.m_iFilledSize == 0 ||
        TVector4::DistanceSq(a_rCache.m_vPosition, a_rvPosition) > 0.04f * 1.0000001f) {
        AAINetwork::ClosestNodes &rNodes = AAINetwork::GetSingleton()->GetClosestNodes2(a_rvPosition, 4, g_fDestinationNodeRange, 0xFF);
        for (TINT i = 0; i < rNodes.Size(); i++)
            a_rCache.m_apNodes[i] = rNodes.At(i).pNode;
        a_rCache.m_iFilledSize = rNodes.Size();
        a_rCache.m_vPosition = a_rvPosition;
    }

    AAIMoveProbe *pProbe = ((ANTCharEntity *)m_pOwner)->m_oComponents.m_pMoveProbe;
    // Built from the bounding box and never read (a stripped debug use).
    TVector4 vOffset(0.0f, -((ANTCharEntity *)m_pOwner)->GetHalfSize()->y, 0.0f, 1.0f);
    TINT iNumNodes = a_rCache.m_iFilledSize;
    TVector4 vGoal = a_rvPosition;
    TVector4 vStart = a_rvPosition;
    // DEADLOCAL: 16 bytes of the original's frame that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses.
    TVector4 vUnused;
    TBOOL bJump = ((ANTCharEntity *)m_pOwner)->m_oEntityFlags.IsSet(2);
    TBOOL bGround = ((ANTCharEntity *)m_pOwner)->m_oEntityFlags.IsSet(4);
    TBOOL bFly = ((ANTCharEntity *)m_pOwner)->m_oEntityFlags.IsSet(3);

    if (bGround) {
        for (TINT i = 0; i < iNumNodes; i++) {
            if (!a_rCache.m_apNodes[i]->IsFlagged(8))
                continue;
            if (a_bFromNode) {
                vStart = a_rCache.m_apNodes[i]->m_vPosition;
                vGoal = a_rvPosition;
            } else {
                vGoal = a_rCache.m_apNodes[i]->m_vPosition;
            }
            if (pProbe->CheckGroundMove(vStart, vGoal, a_uiProbeFlags) == 5) {
                a_rMoveKind = 0;
                return a_rCache.m_apNodes[i];
            }
        }
    }
    if (bJump) {
        vStart = vGoal = a_rvPosition;
        for (TINT i = 0; i < iNumNodes; i++) {
            if (!a_rCache.m_apNodes[i]->IsFlagged(8))
                continue;
            if (a_bFromNode)
                vStart = a_rCache.m_apNodes[i]->m_vPosition;
            else
                vGoal = a_rCache.m_apNodes[i]->m_vPosition;
            if (((ANTCharEntity *)m_pOwner)->CanJumpBetween(vStart, vGoal) != 0 &&
                pProbe->CheckJumpMove(vStart, vGoal, a_uiProbeFlags) == 5) {
                a_rMoveKind = 1;
                return a_rCache.m_apNodes[i];
            }
        }
    }
    if (bFly) {
        vStart = vGoal = a_rvPosition;
        for (TINT i = 0; i < iNumNodes; i++) {
            if (!a_rCache.m_apNodes[i]->IsFlagged(8))
                continue;
            if (a_bFromNode)
                vStart = a_rCache.m_apNodes[i]->m_vPosition;
            else
                vGoal = a_rCache.m_apNodes[i]->m_vPosition;
            if (pProbe->CheckFlyMove(vStart, vGoal, a_uiProbeFlags) == 5) {
                a_rMoveKind = 2;
                return a_rCache.m_apNodes[i];
            }
        }
    }
    return TNULL;
}

TBOOL AAIPathFinder::Triangulate(const TVector4 &a_rvStart, const TVector4 &a_rvGoal,
                                 TVector4 &a_rvOutApex, TFLOAT a_fDistance, TINT a_eMoveKind)
{
    if (a_eMoveKind != 0)
        return TFALSE;

    TINT iResult = 3;
    TVector4 vDirection = a_rvGoal - a_rvStart;
    vDirection.NormaliseXZ();
    TVector4 vSide;
    vSide.CrossProduct(vDirection, TVector4::VEC_NEGY);
    TVector4 vEnd;
    TVector4 vGoal;
    vEnd = a_rvStart + vDirection * a_fDistance;

    TFLOAT fStep = ((ANTCharEntity *)m_pOwner)->GetHalfSize()->x * 4.0f;
    TVector4 avApexes[2];
    TINT iNumApexes = 0;
    TINT iApex = -1;
    TVector4 vApex = vEnd - vSide * fStep * 1.0f;
    do {
        if (iApex != 0)
            avApexes[iNumApexes++] = vApex;
        iApex++;
        vApex += vSide * fStep;
    } while (iApex <= 1);

    for (TINT i = 0; i < iNumApexes; i++) {
        a_rvOutApex = avApexes[i];
        switch (a_eMoveKind) {
        case 0:
            iResult = m_pProbe->CheckGroundMove(a_rvStart, a_rvOutApex, 2);
            break;
        }
        if (!IsBlocked(iResult)) {
            vGoal = a_rvGoal;
            switch (a_eMoveKind) {
            case 0:
                iResult = m_pProbe->CheckGroundMove(a_rvOutApex, vGoal, 2);
                break;
            }
            if (!IsBlocked(iResult))
                return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AAIPathFinder::IsBlocked(TINT a_eProbeResult)
{
    switch (a_eProbeResult) {
    case 0:
    case AAIMoveProbe::PROBERESULT_PushableObject:
    case AAIMoveProbe::PROBERESULT_Object:
    case AAIMoveProbe::PROBERESULT_Wall:
    case AAIMoveProbe::PROBERESULT_NoGround:
        return TTRUE;
    case AAIMoveProbe::PROBERESULT_Clear:
        return TFALSE;
    default:
        return TTRUE;
    }
}

void AAIPathFinder::ResetComponent()
{
    ANTCharEntity *pEntity = (ANTCharEntity *)m_pOwner;
    m_pProbe = pEntity->FindComponent<AAIMoveProbe>();
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AAIPathFinder_StrippedConstant()
{
    return -1.0f;
}
