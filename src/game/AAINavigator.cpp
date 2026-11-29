// Unit 0x7F1BC44C-0x7F1BDB3C (was game/Unk7F1BC44C.cpp): AAINavigator
// (include/game/AAINavigator.h).

#include <new>
#include "game/AAINavigator.h"
#include "game/ANTWorldEntity.h"
#include "game/AAIBehaviour.h"
#include "game/AApplication.h"
#include "game/TUnk801958E8.h"
#include "toshi/TMath.h"

// Shared pathfinding epsilon used by CheckProgress.
extern TFLOAT lbl_80195CE8 __asm__("lbl_80195CE8");

// The OPCODE ray query used to put a goal on the ground.
void *Unk7F063D0C(void *a_pWorld, const TVector4 &a_rcStart, const TVector4 &a_rcDirection,
                  TFLOAT &a_rfDistance, void *a_pCollisionObject, void *a_pCallback,
                  TINT a_iFlags1, TINT a_iFlags2, TINT a_iFlags3)
    __asm__("fn_7F063D0C");

TDEFINE_CLASS(AAINavigator, ANavigatingComponent, 0x10000, 16);

AConsoleVar AAINavigator::cvShowWaypoints("ai_show_waypoints", TFALSE);
AConsoleVar AAINavigator::cvShowSteering("ai_show_steering", TFALSE);
AConsoleVar AAINavigator::cvOptimisePath("ai_optimise_path", TTRUE);
AConsoleVar AAINavigator::cvShowGoal("ai_show_goal", TFALSE);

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
    m_fUnkE4 = 0.0f;
    m_uiFlags = 0;
    m_vLastPosition = TVector4::VEC_ZERO;
    m_fStuckTime = 0.0f;
}

AAINavigator::~AAINavigator() {}

void AAINavigator::OnReachedGoal()
{
    if (m_pCurrentWaypoint == m_pPath->m_Path.Back()) {
        m_eState = STATE_Finished;
        m_eResult = RESULT_Reached;
        m_fUnk08 = 1.0f / 60.0f;
        m_pMotor->Unk26();
        m_pCurrentLink = TNULL;
        m_uiFlags &= ~1;
        m_pCurrentWaypoint = TNULL;
        return;
    }

    SetGoalWaypoint(static_cast<AAIWaypoint *>(m_pCurrentWaypoint->m_pNext), TNULL);
    if ((m_uiFlags & 1) && !(m_pCurrentWaypoint->m_uiFlags & 8))
        m_uiFlags &= ~1;
}

TBOOL AAINavigator::AttemptSteer(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(m_pUnk0C);
    if (!(m_uiFlags & 1)) {
        m_fSteerEndTime = g_oTheApp.m_fUnk84 + pEntity->Unk7F0803C0();
        m_uiFlags |= 1;
        m_SteerGoal = m_CurrentGoal;
        static_cast<AAISteer *>(pEntity->m_pUnkAC)->Unk8();
    } else if (m_fSteerEndTime < g_oTheApp.m_fUnk84) {
        m_fSteerEndTime = 0.0f;
        m_uiFlags &= ~1;
        return TFALSE;
    }

    AAISteer *pSteer = static_cast<AAISteer *>(pEntity->m_pUnkAC);
    AAIWaypoint *pWaypoint = pSteer->AttemptSteer(a_fDeltaTime, m_SteerGoal);
    if (AAINavigator::cvShowSteering.GetBool())
        pSteer->Unk8();

    if (pWaypoint != TNULL) {
        T2DList<AAIWaypoint>::Iterator oWhere(&m_pPath->m_Path, m_pCurrentWaypoint);
        pWaypoint->InsertBefore(oWhere);
        TVector4 vFacing(m_pCurrentWaypoint->m_vPosition.x - pWaypoint->m_vPosition.x,
                         m_pCurrentWaypoint->m_vPosition.y - pWaypoint->m_vPosition.y,
                         m_pCurrentWaypoint->m_vPosition.z - pWaypoint->m_vPosition.z,
                         m_pCurrentWaypoint->m_vPosition.w);
        vFacing.NormaliseXZ();
        SetGoalWaypoint(pWaypoint, TNULL);
        return TTRUE;
    }
    return TFALSE;
}

void AAINavigator::CheckProgress()
{
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_pUnk0C);
    TBOOL bFar;
    switch (m_CurrentGoal.m_eMoveType) {
    case 0: {
        const TVector4 &vGoal = m_CurrentGoal.GetGoal();
        TFLOAT fX = pEntity->m_vTranslation.x - vGoal.x;
        TFLOAT fZ = pEntity->m_vTranslation.z - vGoal.z;
        TFLOAT fDistanceSq = fX * fX + fZ * fZ;
        if (fDistanceSq > m_CurrentGoal.m_fRadius)
            bFar = TTRUE;
        else
            bFar = TFALSE;
        break;
    }
    case 1: {
        const TVector4 &vGoal = m_CurrentGoal.GetGoal();
        TFLOAT fX = pEntity->m_vTranslation.x - vGoal.x;
        TFLOAT fZ = pEntity->m_vTranslation.z - vGoal.z;
        TFLOAT fDistanceSq = fX * fX + fZ * fZ;
        TFLOAT fRadius = m_CurrentGoal.m_fRadius;
        TFLOAT fMinRadius = lbl_80195CE8;
        if (fMinRadius > fRadius)
            fRadius = fMinRadius;
        if (fDistanceSq > fRadius)
            bFar = TTRUE;
        else
            bFar = TFALSE;
        break;
    }
    case 2: {
        const TVector4 &vGoal = m_CurrentGoal.GetGoal();
        TFLOAT fDistanceSq = TVector4::DistanceSq(vGoal, pEntity->m_vTranslation);
        if (m_CurrentGoal.m_fRadius < fDistanceSq) {
            if (fDistanceSq > 0.3f)
                bFar = TTRUE;
            else
                bFar = TFALSE;
        } else {
            bFar = TFALSE;
        }
        break;
    }
    default:
        return;
    }
    if (!bFar)
        OnReachedGoal();
}

void AAINavigator::Unk9(TFLOAT a_fDeltaTime)
{
    m_fUnkE4 += a_fDeltaTime;
    if (m_eState == STATE_Moving) {
        m_fUnk08 = 1.0f / 60.0f;
        if (cvShowWaypoints.GetBool())
            Unk7F1BCC74();
        if (cvShowGoal.GetBool())
            Unk7F1BCC78();
        CheckProgress();
        if (m_eState == STATE_Moving) {
            TINT eMoveResult = m_pMotor->Unk27(m_CurrentGoal, a_fDeltaTime,
                                               m_CurrentGoal.m_eMoveType);
            m_fStuckTime += a_fDeltaTime;
            ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_pUnk0C);
            if (TVector4::DistanceSq(pEntity->m_vTranslation, m_vLastPosition) > 0.00001f)
                m_fStuckTime = 0.0f;
            if (m_fStuckTime >= 5.0f) {
                m_eResult = RESULT_Failed;
                m_eState = STATE_Finished;
                m_pMotor->Unk26();
                m_fStuckTime = 0.0f;
                return;
            }

            TBOOL bFailed = TFALSE;
            switch (eMoveResult) {
            case 0:
            case 1:
                bFailed = TTRUE;
                break;
            case 2:
                if (m_CurrentGoal.m_eMoveType != 1) {
                    AAIBehaviour *pBehaviour =
                        static_cast<ANTWorldEntity *>(m_pUnk0C)->FindComponent<AAIBehaviour>();
                    bFailed = pBehaviour->Unk7F1B9C5C() == 0 ||
                              !AttemptSteer(a_fDeltaTime);
                }
                break;
            case 3:
                break;
            }

            if (bFailed) {
                if (m_pCurrentLink != TNULL)
                    m_pCurrentLink->Unk7F1B4A4C(4.0f);
                m_eResult = RESULT_Failed;
                m_eState = STATE_Finished;
                m_pMotor->Unk26();
            }
        }
    }
    m_vLastPosition = static_cast<ANTWorldEntity *>(m_pUnk0C)->m_vTranslation;
}

void AAINavigator::Unk7F1BCC74() {}
void AAINavigator::Unk7F1BCC78() {}

void AAINavigator::Unk7F1BCC7C(TBOOL a_bStopMotor)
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
        m_pMotor->Unk26();
}

void AAINavigator::SetGoalWaypoint(AAIWaypoint *a_pWaypoint, const TVector4 *a_pFacing)
{
    m_pCurrentLink = TNULL;
    m_pCurrentWaypoint = a_pWaypoint;
    if (a_pWaypoint == TNULL) {
        m_CurrentGoal.Reset();
        return;
    }

    if (cvOptimisePath.GetBool() &&
        static_cast<ANTWorldEntity *>(m_pUnk0C)->m_pUnkCC == TNULL &&
        !(m_pCurrentWaypoint->m_uiFlags & 1)) {
        AAIWaypoint *pCurrent = m_pCurrentWaypoint;
        TBOOL bCanOptimise = TTRUE;
        if (pCurrent->m_pNode != TNULL && pCurrent->m_pNext != TNULL) {
            AAIWaypoint *pNext = static_cast<AAIWaypoint *>(pCurrent->m_pNext);
            if (pNext->m_pNode != TNULL) {
                TUnk7F1B498C *pLink = TUnk7F1B498C::Unk7F1B498C(
                    pCurrent->m_pNode, pNext->m_pNode);
                if (pLink != TNULL && pLink->m_ucUnk0D == 1)
                    bCanOptimise = TFALSE;
            }
        }
        if (bCanOptimise)
            m_pCurrentWaypoint = m_pPath->OptimisePath(m_pCurrentWaypoint);
    }

    m_CurrentGoal.m_vGoal = m_pCurrentWaypoint->m_vPosition;
    m_CurrentGoal.m_iUnk20 = 0;
    TBOOL bLinkMoveType = TFALSE;
    if (m_pCurrentWaypoint->m_pNode != TNULL) {
        T2DList<AAIWaypoint>::Iterator oBegin(&m_pPath->m_Path);
        if (m_pCurrentWaypoint != oBegin) {
            AAIWaypoint *pPrevious = static_cast<AAIWaypoint *>(m_pCurrentWaypoint->m_pPrev);
            if (pPrevious->m_pNode != TNULL) {
                TUnk7F1B498C *pLink = TUnk7F1B498C::Unk7F1B498C(
                    m_pCurrentWaypoint->m_pNode, pPrevious->m_pNode);
                if (pLink != TNULL) {
                    m_CurrentGoal.m_eMoveType = static_cast<TINT8>(pLink->m_ucUnk0D);
                    m_pCurrentLink = pLink;
                    bLinkMoveType = TTRUE;
                }
            }
        }
    }

    if (!bLinkMoveType) {
        TUINT8 uiFlags = m_pCurrentWaypoint->m_uiFlags;
        if (uiFlags & 2)
            m_CurrentGoal.m_eMoveType = 1;
        else if (uiFlags & 4)
            m_CurrentGoal.m_eMoveType = 2;
        else
            m_CurrentGoal.m_eMoveType = 0;
    }

    if (m_CurrentGoal.m_eMoveType == 0 &&
        !(static_cast<ANTWorldEntity *>(m_pUnk0C)->m_iUnk84 & 0x10))
        m_CurrentGoal.m_eMoveType = 2;

    m_CurrentGoal.m_fRadius = m_pCurrentWaypoint->m_fRadius;
    if (a_pFacing != TNULL)
        m_CurrentGoal.m_vFacing = *a_pFacing;
}

TBOOL AAINavigator::BuildPathNetwork(BuildPathState &a_rState,
                                     TUnk7F1B498C *a_pStartNode,
                                     TUnk7F1B498C *a_pGoalNode,
                                     const TVector4 *a_pFacing)
{
    if (m_fUnkE4 < 0.1f)
        return TTRUE;

    m_fUnkE4 = 0.0f;
    Unk7F1BCC7C(TFALSE);
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_pUnk0C);
    if (pEntity->m_iUnk84 & 2) {
        pEntity->m_pMotor->Unk18(a_pStartNode->m_vPosition);
        if (m_pPathFinder->PathFindNetwork(a_pStartNode, a_pGoalNode, m_pPath) == 1) {
            SetGoalWaypoint(m_pPath->m_Path.Begin(), a_pFacing);
            m_eState = STATE_Moving;
            return TFALSE;
        }
    }
    Unk7F1BCC7C(TTRUE);
    return TTRUE;
}

TBOOL AAINavigator::BuildPathLocal(BuildPathState &a_rState,
                                   TUnk7F1B498C *a_pGoalNode, void *a_pUnk,
                                   const TVector4 *a_pFacing, TFLOAT a_fRadius)
{
    if (m_fUnkE4 < 0.1f)
        return TTRUE;

    m_fUnkE4 = 0.0f;
    Unk7F1BCC7C(TFALSE);
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_pUnk0C);
    pEntity->Unk7F0840F0(a_rState.m_vStart);
    TINT eResult;
    if (TVector4::DistanceSq(a_pGoalNode->m_vPosition, a_rState.m_vStart) <= 16.0f) {
        eResult = m_pPathFinder->PathFindLocal(a_rState.m_vStart,
                                               a_pGoalNode->m_vPosition,
                                               m_pPath, a_fRadius);
        if (eResult == 1) {
            SetGoalWaypoint(m_pPath->m_Path.Begin(), a_pFacing);
            m_eState = STATE_Moving;
            return TFALSE;
        }
        if (eResult == 2) {
            m_pMotor->Unk26();
            m_eState = STATE_Finished;
            m_eResult = RESULT_Reached;
            return TFALSE;
        }
    }
    if (pEntity->m_iUnk84 & 2) {
        eResult = m_pPathFinder->PathFindNetwork(a_rState.m_vStart, a_pGoalNode, m_pPath);
        if (eResult == 1) {
            SetGoalWaypoint(m_pPath->m_Path.Begin(), a_pFacing);
            m_eState = STATE_Moving;
            return TFALSE;
        }
    }
    Unk7F1BCC7C(TTRUE);
    return TTRUE;
}

TBOOL AAINavigator::Unk7F1BD1FC(const TVector4 &a_rvGoal, void *a_pUnk,
                                const TVector4 *a_pFacing, TFLOAT a_fDeltaTime)
{
    if (!m_pMotor->Unk15(0.03f))
        return TTRUE;
    BuildPathState oState;
    oState.m_vStart = TVector4::VEC_ZERO;
    oState.m_vGoal = TVector4::VEC_ZERO;
    if (m_fUnkE4 < 0.1f)
        return TTRUE;

    TFLOAT fDistance = 3.5f;
    TVector4 vStart = a_rvGoal;
    vStart.y -= 0.5f;
    void *pGround = Unk7F063D0C(TUnk801958E8::ms_pSingleton, vStart,
                               TVector4::VEC_POSY, fDistance,
                               static_cast<ANTWorldEntity *>(m_pUnk0C)->m_pUnk20,
                               TNULL, 0, 0x27, -0xB1);
    oState.m_vGoal = TVector4::VEC_ZERO;
    if (pGround == TNULL)
        return TTRUE;

    TVector4 vUp;
    vUp.Multiply(TVector4::VEC_POSY, fDistance);
    oState.m_vGoal = TVector4(vUp.x + a_rvGoal.x,
                              vUp.y + vStart.y,
                              vUp.z + a_rvGoal.z,
                              a_rvGoal.w);
    m_fUnkE4 = 0.0f;
    Unk7F1BCC7C(TFALSE);
    static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F0840F0(oState.m_vStart);
    TINT eResult;
    if (TVector4::DistanceSq(oState.m_vGoal, oState.m_vStart) <= 16.0f) {
        eResult = m_pPathFinder->PathFindLocal(oState.m_vStart, oState.m_vGoal,
                                               m_pPath, a_fDeltaTime);
        if (eResult == 1) {
            SetGoalWaypoint(m_pPath->m_Path.Begin(), a_pFacing);
            m_eState = STATE_Moving;
            return TFALSE;
        }
        if (eResult == 2) {
            m_pMotor->Unk26();
            m_eState = STATE_Finished;
            m_eResult = RESULT_Reached;
            return TFALSE;
        }
    }
    if (static_cast<ANTWorldEntity *>(m_pUnk0C)->m_iUnk84 & 2) {
        static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F0840F0(oState.m_vStart);
        eResult = m_pPathFinder->PathFindNetwork(oState.m_vStart,
                                                 oState.m_vGoal, m_pPath);
        if (eResult == 1) {
            SetGoalWaypoint(m_pPath->m_Path.Begin(), a_pFacing);
            m_eState = STATE_Moving;
            return TFALSE;
        }
    }
    Unk7F1BCC7C(TTRUE);
    return TTRUE;
}

void AAINavigator::Unk8()
{
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_pUnk0C);
    m_pPathFinder = pEntity->FindComponent<AAIPathFinder>();
    m_pPath = pEntity->FindComponent<AAIPath>();
    m_pMotor = pEntity->FindComponent<AGndMotorComponent>();
    Unk7F1BCC7C(TTRUE);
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
    m_pMotor->Unk25(a_rvFacing);
    return TFALSE;
}

TBOOL AAINavigator::IsNearEndGoal(TFLOAT a_fDistance)
{
    if (m_eState != STATE_Moving)
        return TTRUE;
    if (m_pPath->m_Path.Size() <= 0)
        return TFALSE;
    TFLOAT fDistanceSq = TVector4::DistanceSq(
        m_pPath->m_Path.Back()->m_vPosition,
        static_cast<ANTWorldEntity *>(m_pUnk0C)->m_vTranslation);
    return fDistanceSq <= a_fDistance * a_fDistance;
}

TBOOL AAINavigator::DestinationValid(const TVector4 &a_rvGoal, TVector4 *a_pOutNodePosition)
{
    return m_pPathFinder->DestinationValid(a_rvGoal, a_pOutNodePosition);
}

TBOOL AAINavigator::GetEndGoal(TVector4 &a_rvOutGoal)
{
    if (static_cast<TUINT>(m_eState - 1) > 1)
        return TFALSE;
    if (static_cast<T2GenericDList &>(m_pPath->m_Path).IsEmpty())
        return TFALSE;
    AAIWaypoint *pWaypoint = m_pPath->m_Path.Back();
    a_rvOutGoal = pWaypoint->m_vPosition;
    return TTRUE;
}

// Explicit copies of the path-list templates used above.
template T2DList<AAIWaypoint>::Iterator::Iterator(
    const T2DList<AAIWaypoint> *, AAIWaypoint *);
template T2DList<AAIWaypoint>::Iterator::Iterator(const T2DList<AAIWaypoint> *);
template AAIWaypoint *T2DList<AAIWaypoint>::Back() const;
template T2DList<AAIWaypoint>::Iterator T2DList<AAIWaypoint>::InsertBefore(
    T2DList<AAIWaypoint>::Iterator, AAIWaypoint *);
template TUINT T2DList<AAIWaypoint>::Size() const;
