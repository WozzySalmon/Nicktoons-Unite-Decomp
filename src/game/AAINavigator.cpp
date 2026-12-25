// Unit 0x7F1BC44C-0x7F1BDB3C (was game/AAINavigator.cpp): AAINavigator
// (include/game/AAINavigator.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AAINavigator.h"
#include "game/ANTWorldEntity.h"
#include "game/AAIBehaviour.h"
#include "game/AApplication.h"
#include "game/ACollisionManager2.h"
#include "toshi/TMath.h"

// Shared pathfinding epsilon used by CheckProgress.
extern TFLOAT g_fGoalReachedSq __asm__("g_fGoalReachedSq");
// How far the entity must move in a frame to reset the stuck time (squared).
extern TFLOAT g_fStuckDistanceSq __asm__("g_fStuckDistanceSq");
// The local search's range, squared (.sdata2, defined at the end of the
// file so that it is loaded rather than folded).
extern const TFLOAT g_fSkipWaypointRangeSq;
// 1/60 (the update interval), read from .sdata2 at 0x80197D78 (followed by
// two 0.3f words); the owner of that word is not known yet.
extern const TFLOAT g_fNavigatorTickInterval __asm__("g_fNavigatorTickInterval");


TDEFINE_CLASS(AAINavigator, ANavigatingComponent, 0x10000, 16);

AConsoleVar AAINavigator::cvShowWaypoints("ai_show_waypoints", false);
AConsoleVar AAINavigator::cvShowSteering("ai_show_steering", false);
AConsoleVar AAINavigator::cvOptimisePath("ai_optimise_path", true);
AConsoleVar AAINavigator::cvShowGoal("ai_show_goal", false);

AAINavigator::AAINavigator()
{
    m_eState = STATE_None;
    m_pCurrentWaypoint = TNULL;
    m_pCurrentLink = TNULL;
    m_eResult = RESULT_None;
    m_pPathFinder = TNULL;
    m_pPath = TNULL;
    m_pMotor = TNULL;
    m_fUnkA0 = 0.0f;
    m_fSteerEndTime = 0.0f;
    m_fTimeSincePathBuilt = 0.0f;
    m_uiFlags = 0;
    m_vLastPosition = TVector4::VEC_ZERO;
    m_fStuckTime = 0.0f;
}

AAINavigator::~AAINavigator() {}

void AAINavigator::OnReachedGoal()
{
    if (m_pCurrentWaypoint == m_pPath->m_Path.Back()) {
        m_eResult = RESULT_Reached;
        m_eState = STATE_Finished;
        m_fTickInterval = g_fNavigatorTickInterval;
        m_pMotor->StopImmediate();
        m_pCurrentWaypoint = TNULL;
        m_uiFlags &= ~1;
        m_pCurrentLink = TNULL;
        return;
    }

    SetGoalWaypoint(static_cast<AAIWaypoint *>(m_pCurrentWaypoint->m_pNext), TNULL);
    if ((m_uiFlags & 1) && !AAIWaypointIsFlagSet(m_pCurrentWaypoint->m_auiFlags, 3))
        m_uiFlags &= ~1;
}

TBOOL AAINavigator::AttemptSteer(TFLOAT a_fDeltaTime)
{
    if ((m_uiFlags & 1) == 0) {
        TFLOAT fNow = g_oTheApp.m_fTotalTime;
        m_fSteerEndTime = fNow + static_cast<ANTCharEntity *>(m_pOwner)->GetSteerTime();
        m_uiFlags |= 1;
        m_SteerGoal = m_CurrentGoal;
        static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pSteer->ResetComponent();
    } else if (m_fSteerEndTime < g_oTheApp.m_fTotalTime) {
        m_uiFlags &= ~1;
        m_fSteerEndTime = 0.0f;
        return TFALSE;
    }

    AAIWaypoint *pWaypoint =
        static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pSteer->AttemptSteer(a_fDeltaTime, m_SteerGoal);
    if (AAINavigator::cvShowSteering.GetBool())
        static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pSteer->RenderConstraints();

    if (pWaypoint != TNULL) {
        m_pPath->m_Path.InsertBefore(m_pPath->m_Path.IteratorAt(m_pCurrentWaypoint), pWaypoint);
        TVector4 vFacing = m_pCurrentWaypoint->m_vPosition - pWaypoint->m_vPosition;
        vFacing.NormaliseXZ();
        SetGoalWaypoint(pWaypoint, TNULL);
        return TTRUE;
    }
    return TFALSE;
}

void AAINavigator::CheckProgress()
{
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_pOwner);
    const TVector4 &rvPosition = pEntity->m_vTranslation;
    switch (m_CurrentGoal.m_eMoveType) {
    case 0: {
        const TVector4 &vGoal = m_CurrentGoal.GetGoal();
        TFLOAT fX = rvPosition.x - vGoal.x;
        TFLOAT fZ = rvPosition.z - vGoal.z;
        if (fX * fX + fZ * fZ <= m_CurrentGoal.m_fRadius)
            OnReachedGoal();
        break;
    }
    case 1: {
        const TVector4 &vGoal = m_CurrentGoal.GetGoal();
        const TVector4 &rvTranslation = static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation;
        TFLOAT fX = rvTranslation.x - vGoal.x;
        TFLOAT fZ = rvTranslation.z - vGoal.z;
        if (fX * fX + fZ * fZ <= TMath::Max(g_fGoalReachedSq, m_CurrentGoal.m_fRadius))
            OnReachedGoal();
        break;
    }
    case 2: {
        TFLOAT fDistanceSq = TVector4::DistanceSq(m_CurrentGoal.GetGoal(), rvPosition);
        if (fDistanceSq <= m_CurrentGoal.m_fRadius || fDistanceSq <= 0.3f)
            OnReachedGoal();
        break;
    }
    }
}

void AAINavigator::Tick(TFLOAT a_fDeltaTime)
{
    m_fTimeSincePathBuilt += a_fDeltaTime;
    if (m_eState == STATE_Moving) {
        m_fTickInterval = g_fNavigatorTickInterval;
        if (cvShowWaypoints.GetBool())
            DrawWaypoints();
        if (cvShowGoal.GetBool())
            Unk7F1BCC78();
        CheckProgress();
        if (m_eState != STATE_Moving)
            return;

        TINT eMoveResult = m_pMotor->MoveToGoal(m_CurrentGoal, a_fDeltaTime, m_CurrentGoal.m_eMoveType);
        m_fStuckTime += a_fDeltaTime;
        if (TVector4::DistanceSq(static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation,
                                   m_vLastPosition) > g_fStuckDistanceSq)
            m_fStuckTime = 0.0f;
        if (m_fStuckTime >= 5.0f) {
            m_eResult = RESULT_Failed;
            m_eState = STATE_Finished;
            m_pMotor->StopImmediate();
            m_fStuckTime = 0.0f;
            return;
        }

        switch (eMoveResult) {
        case 2:
            if (m_CurrentGoal.m_eMoveType != 1 &&
                !static_cast<ANTWorldEntity *>(m_pOwner)->FindComponent<AAIBehaviour>()->OnMoveBlocked(eMoveResult) &&
                AttemptSteer(a_fDeltaTime))
                break;
        case 0:
        case 1:
            if (m_pCurrentLink != TNULL)
                m_pCurrentLink->SetStale(4.0f);
            m_eResult = RESULT_Failed;
            m_eState = STATE_Finished;
            m_pMotor->StopImmediate();
            break;
        case 3:
            break;
        }
    } else {
        m_fTickInterval = g_fNavigatorTickInterval;
    }
    m_vLastPosition = static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation;
}

void AAINavigator::DrawWaypoints() {}
void AAINavigator::Unk7F1BCC78() {}

void AAINavigator::Stop(TBOOL a_bStopMotor)
{
    m_CurrentGoal.Reset();
    m_eState = STATE_None;
    m_pCurrentWaypoint = TNULL;
    m_pCurrentLink = TNULL;
    m_eResult = RESULT_None;
    m_uiFlags &= ~1;
    m_fSteerEndTime = 0.0f;
    m_fStuckTime = 0.0f;
    if (a_bStopMotor)
        m_pMotor->StopImmediate();
}

void AAINavigator::SetGoalWaypoint(AAIWaypoint *a_pWaypoint, const TVector4 *a_pFacing)
{
    m_pCurrentLink = TNULL;
    m_pCurrentWaypoint = a_pWaypoint;

    if (a_pWaypoint != TNULL) {
        if (cvOptimisePath.GetBool() && static_cast<ANTWorldEntity *>(m_pOwner)->m_iLOD == 0) {
            TBOOL bOptimise = !AAIWaypointIsFlagSet(a_pWaypoint->m_auiFlags, 0);

            if (bOptimise) {
                // Not across a jump link.
                if (a_pWaypoint->m_pNode != TNULL && a_pWaypoint->m_pNext != TNULL) {
                    AAIWaypoint *pNext = static_cast<AAIWaypoint *>(a_pWaypoint->m_pNext);
                    if (pNext->m_pNode != TNULL) {
                        AAILink *pLink = a_pWaypoint->m_pNode->GetLinkTo(pNext->m_pNode);
                        if (pLink != TNULL && pLink->m_iMoveType == 1)
                            bOptimise = TFALSE;
                    }
                }

                if (bOptimise)
                    m_pCurrentWaypoint = m_pPath->OptimisePath(m_pCurrentWaypoint);
            }
        }

        m_CurrentGoal.m_vGoal = m_pCurrentWaypoint->m_vPosition;
        m_CurrentGoal.m_iUnk20 = 0;

        TBOOL bFromFlags = TTRUE;
        TBOOL bHasPrevious = TFALSE;

        if (m_pCurrentWaypoint->m_pNode != TNULL) {
            T2DList<AAIWaypoint>::Iterator oBegin = m_pPath->m_Path.Begin();
            if (m_pCurrentWaypoint != oBegin &&
                static_cast<AAIWaypoint *>(m_pCurrentWaypoint->m_pPrev)->m_pNode != TNULL)
                bHasPrevious = TTRUE;
        }

        if (bHasPrevious) {
            AAILink *pLink = m_pCurrentWaypoint->m_pNode->GetLinkTo(
                static_cast<AAIWaypoint *>(m_pCurrentWaypoint->m_pPrev)->m_pNode);
            if (pLink != TNULL) {
                m_CurrentGoal.m_eMoveType = pLink->m_iMoveType;
                m_pCurrentLink = pLink;
                bFromFlags = TFALSE;
            }
        }

        if (bFromFlags) {
            if (AAIWaypointIsFlagSet(m_pCurrentWaypoint, AAIWaypoint::FLAG_Jump))
                m_CurrentGoal.m_eMoveType = 1;
            else if (AAIWaypointIsFlagged(m_pCurrentWaypoint, AAIWaypoint::FLAG_Fly))
                m_CurrentGoal.m_eMoveType = 2;
            else
                m_CurrentGoal.m_eMoveType = 0;
        }

        if (m_CurrentGoal.m_eMoveType == 0 &&
            !static_cast<ANTWorldEntity *>(m_pOwner)->m_oEntityFlags.IsSet(4))
            m_CurrentGoal.m_eMoveType = 2;

        m_CurrentGoal.m_fRadius = m_pCurrentWaypoint->m_fRadius;
        if (a_pFacing != TNULL)
            m_CurrentGoal.m_vFacing = *a_pFacing;
    } else {
        m_CurrentGoal.Reset();
    }
}

TBOOL AAINavigator::BuildPathNetwork(AAINode *a_pStartNode, AAINode *a_pGoalNode, void *a_pUnk,
                                     TFLOAT a_fRadius, const TVector4 *a_pFacing)
{
    if (m_fTimeSincePathBuilt <= 0.1f)
        return TTRUE;

    m_fTimeSincePathBuilt = 0.0f;
    Stop(TFALSE);
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_pOwner);
    if (pEntity->m_oEntityFlags.IsSet(1)) {
        pEntity->SetPosition(a_pStartNode->m_vPosition);
        if (m_pPathFinder->PathFindNetwork(a_pStartNode, a_pGoalNode, m_pPath) == 1) {
            SetGoalWaypoint(m_pPath->m_Path.Begin(), a_pFacing);
            m_eState = STATE_Moving;
            return TFALSE;
        }
    }
    Stop(TTRUE);
    return TTRUE;
}

TBOOL AAINavigator::BuildPathLocal(AAINode *a_pGoalNode, void *a_pUnk, TFLOAT a_fRadius,
                                   const TVector4 *a_pFacing)
{
    if (m_fTimeSincePathBuilt <= 0.1f)
        return TTRUE;

    m_fTimeSincePathBuilt = 0.0f;
    Stop(TFALSE);
    TVector4 vStart;
    static_cast<ANTWorldEntity *>(m_pOwner)->GetPosition(vStart);
    TINT eResult;
    if (TVector4::DistanceSq(a_pGoalNode->m_vPosition, vStart) <= g_fSkipWaypointRangeSq) {
        eResult = m_pPathFinder->PathFindLocal(vStart, a_pGoalNode->m_vPosition, m_pPath, a_fRadius);
        if (eResult == 1) {
            SetGoalWaypoint(m_pPath->m_Path.Begin(), a_pFacing);
            m_eState = STATE_Moving;
            return TFALSE;
        }
        if (eResult == 2) {
            m_pMotor->StopImmediate();
            m_eState = STATE_Finished;
            m_eResult = RESULT_Reached;
            return TFALSE;
        }
    }
    if (static_cast<ANTWorldEntity *>(m_pOwner)->m_oEntityFlags.IsSet(1)) {
        static_cast<ANTWorldEntity *>(m_pOwner)->GetPosition(vStart);
        eResult = m_pPathFinder->PathFindNetwork(vStart, a_pGoalNode, m_pPath);
        if (eResult == 1) {
            SetGoalWaypoint(m_pPath->m_Path.Begin(), a_pFacing);
            m_eState = STATE_Moving;
            return TFALSE;
        }
    }
    Stop(TTRUE);
    return TTRUE;
}

TBOOL AAINavigator::BuildPath(const TVector4 &a_rvGoal, void *a_pUnk, TFLOAT a_fRadius,
                                const TVector4 *a_pFacing)
{
    if (!static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMotor->IsOnGround())
        return TTRUE;
    if (m_fTimeSincePathBuilt <= 0.1f)
        return TTRUE;

    TFLOAT fDistance = 3.5f;
    TVector4 vRayStart = a_rvGoal;
    vRayStart.y -= 0.5f;
    // The ray query that puts the goal on the ground.
    ACollisionObject *pGround = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(vRayStart,
                               TVector4::VEC_POSY, fDistance,
                               static_cast<ANTWorldEntity *>(m_pOwner)->m_pCollision,
                               TNULL, 0, -0xB1, 0x27);
    TVector4 vGoal = TVector4::VEC_ZERO;
    if (pGround == TNULL)
        return TTRUE;

    vGoal = vRayStart + TVector4::VEC_POSY * fDistance;
    m_fTimeSincePathBuilt = 0.0f;
    Stop(TFALSE);
    TVector4 vStart;
    static_cast<ANTWorldEntity *>(m_pOwner)->GetPosition(vStart);
    TINT eResult;
    if (TVector4::DistanceSq(vGoal, vStart) <= g_fSkipWaypointRangeSq) {
        eResult = m_pPathFinder->PathFindLocal(vStart, vGoal, m_pPath, a_fRadius);
        if (eResult == 1) {
            SetGoalWaypoint(m_pPath->m_Path.Begin(), a_pFacing);
            m_eState = STATE_Moving;
            return TFALSE;
        }
        if (eResult == 2) {
            m_pMotor->StopImmediate();
            m_eState = STATE_Finished;
            m_eResult = RESULT_Reached;
            return TFALSE;
        }
    }
    if (static_cast<ANTWorldEntity *>(m_pOwner)->m_oEntityFlags.IsSet(1)) {
        static_cast<ANTWorldEntity *>(m_pOwner)->GetPosition(vStart);
        eResult = m_pPathFinder->PathFindNetwork(vStart, vGoal, m_pPath);
        if (eResult == 1) {
            SetGoalWaypoint(m_pPath->m_Path.Begin(), a_pFacing);
            m_eState = STATE_Moving;
            return TFALSE;
        }
    }
    Stop(TTRUE);
    return TTRUE;
}

void AAINavigator::ResetComponent()
{
    m_pPathFinder = static_cast<ANTWorldEntity *>(m_pOwner)->FindComponent<AAIPathFinder>();
    m_pPath = static_cast<ANTWorldEntity *>(m_pOwner)->FindComponent<AAIPath>();
    m_pMotor = static_cast<AGndMotorComponent *>(
        static_cast<ANTWorldEntity *>(m_pOwner)->FindComponent<AMotorComponent>());
    Stop(TTRUE);
}

TINT AAINavigator::GetNumWaypointsLeft() const
{
    if (m_pCurrentWaypoint == TNULL)
        return 0;
    AAIWaypoint *pWaypoint = m_pCurrentWaypoint;
    AAIWaypoint *pLast = m_pPath->m_Path.Back();
    TINT iNum = 1;
    while (pWaypoint != pLast) {
        pWaypoint = static_cast<AAIWaypoint *>(pWaypoint->m_pNext);
        iNum++;
    }
    return iNum;
}

TBOOL AAINavigator::FaceDirection(const TVector4 &a_rvFacing)
{
    if (m_eState == STATE_Moving)
        return TTRUE;
    m_pMotor->SetFacing(a_rvFacing);
    return TFALSE;
}

TBOOL AAINavigator::IsNearEndGoal(TFLOAT a_fDistance)
{
    if (m_eState == STATE_Moving) {
        TINT iSize = m_pPath->m_Path.Size();
        if (iSize > 0)
            return TVector4::DistanceSq(m_pPath->m_Path.Back()->m_vPosition,
                                        static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation) <=
                   a_fDistance * a_fDistance;
        return TFALSE;
    }
    return TTRUE;
}

TBOOL AAINavigator::DestinationValid(const TVector4 &a_rvGoal, TVector4 *a_pOutNodePosition)
{
    return m_pPathFinder->DestinationValid(a_rvGoal, a_pOutNodePosition);
}

TBOOL AAINavigator::GetEndGoal(TVector4 &a_rvOutGoal)
{
    if ((m_eState != STATE_Moving && m_eState != STATE_Finished) ||
        static_cast<T2GenericDList &>(m_pPath->m_Path).IsEmpty())
        return TFALSE;
    a_rvOutGoal = m_pPath->m_Path.Back()->m_vPosition;
    return TTRUE;
}

// Explicit copies of the path-list templates used above.
template T2DList<AAIWaypoint>::Iterator T2DList<AAIWaypoint>::IteratorAt(AAIWaypoint *) const;
template T2DList<AAIWaypoint>::Iterator T2DList<AAIWaypoint>::Begin() const;
template AAIWaypoint *T2DList<AAIWaypoint>::Back() const;
template T2DList<AAIWaypoint>::Iterator T2DList<AAIWaypoint>::InsertBefore(
    const T2DList<AAIWaypoint>::Iterator &, AAIWaypoint *);
template TUINT T2DList<AAIWaypoint>::Size() const;

const TFLOAT g_fSkipWaypointRangeSq = 16.0f;

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AAINavigator_StrippedConstant()
{
    return -1.0f;
}
