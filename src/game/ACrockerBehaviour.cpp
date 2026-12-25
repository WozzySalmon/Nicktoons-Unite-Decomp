// Unit 0x7F111658-0x7F1125A0 (was game/ACrockerBehaviour.cpp): ACrockerBehaviour
// (include/game/ACrockerBehaviour.h) and the waypoint table it allocates
// (include/game/ACrockerStages.h).

#include <new>
// The original's .rodata has this header's "[ERROR] %s is to long..." message
// between "bad_alloc" and the constructor's floats.
#include "toshi/TRenderName.h"
#include "game/ACrockerBehaviour.h"
#include "game/ACrockerStages.h"
#include "game/ACrockerSchedule.h"
#include "game/ACrocker.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTCharEntity.h"
#include "game/ARandom.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/ACameraController.h"
#include "game/ABossData.h"
#include "toshi/TStringManager.h"
#include "game/ACamera.h"

// Written out instead of TDEFINE_CLASS: the original has the constructor and
// destructor right after the initialise functions, before the TClass.
TClass *ACrockerBehaviour::GetClass() const { return &ms_oClass; }
TObject *ACrockerBehaviour::CreateTObject() { return new ACrockerBehaviour(); }
TObject *ACrockerBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACrockerBehaviour(); }
void ACrockerBehaviour::InitialiseClass() {}
void ACrockerBehaviour::DeinitialiseClass() {}

ACrockerBehaviour::ACrockerBehaviour()
{
    m_iStage = -1;
    m_iSearchState = 0;
    m_pStages = TNULL;
    m_vTargetPosition.Set(0.0f, 0.0f, 0.0f, 1.0f);
}

ACrockerBehaviour::~ACrockerBehaviour()
{
    if (m_pStages) {
        TFree(m_pStages);
        m_pStages = TNULL;
    }
}


TClass ACrockerBehaviour::ms_oClass("ACrockerBehaviour", &AEnemyBehaviour::ms_oClass,
                                    ACrockerBehaviour::CreateTObject,
                                    ACrockerBehaviour::CreateTObjectInPlace,
                                    ACrockerBehaviour::InitialiseClass,
                                    ACrockerBehaviour::DeinitialiseClass, 0x10000,
                                    sizeof(ACrockerBehaviour), 16);

void ACrockerBehaviour::SelectSchedule()
{
    TINT iSchedule = 1;
    TBOOL bLowHealth = TFALSE;
    TINT iState = m_iStage;
    ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pOwner;
    ACrocker *pBoss = (ACrocker *)((TUINT8 *)pEntity - 0x10);

    switch (iState) {
    case -1:
        iState = 0;
        pBoss->SetStageTime(GetStageTime(pBoss->m_iStage));
        break;
    case 0:
        if (pBoss->IsStageTimeUp()) {
            if (((ANTCharEntity *)pEntity)->m_iHealth + ((ANTCharEntity *)pEntity)->m_iPendingLife <
                ((ANTCharEntity *)pEntity)->m_iMaxHealth)
                bLowHealth = TTRUE;
            else
                iState = 2;
        }
        break;
    case 1:
        iState = 0;
        break;
    case 2:
        switch (pBoss->m_iStage) {
        case 0:
            iState = 0;
            break;
        case 1:
        case 2:
            iState = 1;
            break;
        }
        break;
    }

    if (bLowHealth == TTRUE) {
        iSchedule = 0x91;
    } else {
        if (iState != m_iStage) {
            m_iStage = iState;
            if (iState == 0) {
                pBoss->SetStageTime(GetStageTime(pBoss->m_iStage));
                m_iSearchState = iState;
            } else {
                m_iSearchState = 0;
            }
        }
        switch (m_iStage) {
        case 0: iSchedule = 0x94; break;
        case 1: iSchedule = 0x95; break;
        case 2: iSchedule = 0x96; break;
        }
        if (iSchedule == 0x96 && pBoss->m_iStage == 0)
            iSchedule = 0x93;
    }
    ((ANTWorldEntity *)m_pOwner)->FindComponent<ACrockerSchedule>()->StartSchedule(iSchedule);
}

void ACrockerBehaviour::HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition)
{
    if (((ANTCharEntity *)m_pOwner)->m_iHealth == 0) {
        ((ANTWorldEntity *)m_pOwner)->FindComponent<ACrockerSchedule>()->StartSchedule(0x90);
        m_iSearchState = 0;
        ((ACrocker *)((TUINT8 *)m_pOwner - 0x10))->SetStageTime(0.0f);
    } else {
        ((ANTWorldEntity *)m_pOwner)->FindComponent<ACrockerSchedule>()->StartSchedule(0x97);
        m_iSearchState = 1;
    }
}

void ACrockerBehaviour::PickNextWaypoint(TVector4 *a_pUnk)
{
    TBOOL bFound = TFALSE;
    TINT iWaypoint = 0;
    TINT iTry = 0;
    while (TTRUE) {
        iWaypoint = m_pStages->PickNeighbour();
        ACrockerStageWaypoint *pWaypoint = m_pStages->GetWaypoint(iWaypoint);
        if (TVector4::DistanceSq(ACameraController::ms_pSingleton->m_vTranslation, pWaypoint->m_vecPosition) > 100.0f) {
            if (ACameraController::ms_pSingleton->m_pCamera->IsPointInsideFrustum(pWaypoint->m_vecPosition) == 1)
                bFound = TTRUE;
        }
        iTry++;
        if (bFound)
            break;
        if (iTry > 0x13)
            break;
    }
    if (bFound) {
        m_pStages->SetCurrentWaypoint(iWaypoint);
        m_vTargetPosition = *a_pUnk;
        if (m_iSearchState > 0) {
            m_iSearchState--;
            m_vTargetPosition.y -= 1.0f;
        }
    }
}

void ACrockerBehaviour::GoToNearestWaypoint(TVector4 *a_pUnk)
{
    ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pOwner;
    m_pStages->SetCurrentWaypoint(m_pStages->FindNearestWaypoint(pEntity->m_vTranslation));
    m_vTargetPosition = *a_pUnk;
}

void ACrockerBehaviour::GetWaypointPosition(TVector4 &a_rOut)
{
    ACrockerStageWaypoint *pWaypoint = m_pStages->GetWaypoint(m_pStages->GetCurrentWaypoint());
    TVector4 vResult = pWaypoint->m_vecPosition + m_vTargetPosition;
    a_rOut = vResult;
}

// Moves to stage a_iStage: forgets the current attack and waypoint and
// restarts the schedule.
void ACrockerBehaviour::SetStage(TINT a_iStage)
{
    m_iStage = -1;
    m_iSearchState = 0;
    m_pStages->SetStage(a_iStage);
    m_pStages->SetCurrentWaypoint(0);
    ((ANTWorldEntity *)m_pOwner)->FindComponent<ACrockerSchedule>()->FailCurrentTask();
}

TBOOL ACrockerBehaviour::IsAtWaypoint()
{
    // Within 0.1 units: the square folds to 0.010000001f, not 0.01f.
    const TFLOAT fLimit = 0.1f * 0.1f;
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pOwner;
    TVector4 vTarget;
    GetWaypointPosition(vTarget);
    TVector4 vDelta = vTarget - pOwner->m_vTranslation;
    vDelta.y = 0.0f;
    return vDelta.MagnitudeSq() < fLimit;
}

void ACrockerBehaviour::CreateWaypoints()
{
    m_pStages = new ACrockerStages;
    m_pStages->LoadStages();
    m_pStages->SetStage(0);
}

TFLOAT ACrockerBehaviour::GetStageTime(TINT a_iStage)
{
    switch (a_iStage) {
    case 0: return ABossData::ms_pSingleton->m_pTuning->m_fCrockerStageTime0;
    case 1: return ABossData::ms_pSingleton->m_pTuning->m_fCrockerStageTime1;
    case 2: return ABossData::ms_pSingleton->m_pTuning->m_fCrockerStageTime2;
    default: return 10.0f;
    }
}

ACrockerStages::ACrockerStages()
    : m_iLoaded(0)
{
}

void ACrockerStages::LoadStages()
{
    m_iNumWaypoints = 0;
    m_iNumNeighbours = 0;
    for (TINT i = 0; i <= 2; i++)
        LoadStage(i);
    m_iStage = 0xCCCCCCCC;
    m_iNumWaypoints = 0xDDDDDDDD;
    m_iNumNeighbours = 0xDDDDDDDD;
    m_iLoaded = 1;
}

void ACrockerStages::LoadStage(TINT a_iStage)
{
    ACrockerStage *pStage = &m_aStages[a_iStage];
    pStage->m_iNumWaypoints = 0;
    pStage->m_pWaypoints = &m_aWaypoints[m_iNumWaypoints];
    TString8 sName((T2Allocator *)TNULL);

    for (TINT iWaypoint = 0;; iWaypoint++) {
        sName.Format("Stage%dwaypoint_%.2d", a_iStage + 1, iWaypoint + 1);
        TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), sName);
        ANTWorldEntity *pEntity = TNULL;
        if (oName.GetString8().Length() != 0) {
            ANTWorldEntity *pFound = ANTWorldEntity::FindEntity(oName);
            if (pFound != TNULL)
                pEntity = pFound;
        }
        if (pEntity == TNULL)
            break;
        m_iNumWaypoints++;
        ACrockerStageWaypoint *pWaypoint = &pStage->m_pWaypoints[pStage->m_iNumWaypoints++];
        pWaypoint->m_vecPosition = pEntity->m_vTranslation;
    }

    for (TINT i = 0; i < pStage->m_iNumWaypoints; i++) {
        ACrockerStageWaypoint *pCurrent = &pStage->m_pWaypoints[i];
        pCurrent->m_iNumNeighbours = 0;
        pCurrent->m_piNeighbours = &m_aiNeighbours[m_iNumNeighbours];
        for (TINT iOffset = -2; iOffset <= 2; iOffset++) {
            TINT iIndex = i + iOffset;
            if (iIndex != i && iIndex >= 0 && iIndex < pStage->m_iNumWaypoints) {
                m_iNumNeighbours++;
                TINT *piSlot = &pCurrent->m_piNeighbours[pCurrent->m_iNumNeighbours++];
                *piSlot = iIndex;
            }
        }
    }
}

void ACrockerStages::SetStage(TINT a_iStage)
{
    m_iStage = a_iStage;
    m_iWaypoint = 0;
}

TINT ACrockerStages::PickNeighbour()
{
    ACrockerStage *pStage = &m_aStages[m_iStage];
    ACrockerStageWaypoint *pWaypoint = &pStage->m_pWaypoints[m_iWaypoint];
    return pWaypoint->m_piNeighbours[ARandom::GetSingleton()->m_oRandom.GetInt(pWaypoint->m_iNumNeighbours)];
}

TINT ACrockerStages::FindNearestWaypoint(const TVector4 &a_rcPosition)
{
    ACrockerStage *pStage = &m_aStages[m_iStage];
    TINT iBest = -1;
    TFLOAT fBest = 0.0f;
    for (TINT i = 0; i < pStage->m_iNumWaypoints; i++) {
        ACrockerStageWaypoint *pWaypoint = &pStage->m_pWaypoints[i];
        TVector4 vDelta = pWaypoint->m_vecPosition - a_rcPosition;
        TFLOAT fDistance = vDelta.Magnitude();
        if (fDistance < fBest || iBest == -1) {
            fBest = fDistance;
            iBest = i;
        }
    }
    return iBest;
}

// Stand-ins for a stripped function's constants (-1.0f, then 0.0f), which
// follow FindNearestWaypoint's in the original's .rodata.
static TSTRIPPED TFLOAT StrippedNegOne() { return -1.0f; }
static TSTRIPPED TFLOAT StrippedZero() { return 0.0f; }

void ACrockerStages::SetCurrentWaypoint(TINT a_iIndex)
{
    m_iWaypoint = a_iIndex;
}

ACrockerStageWaypoint *ACrockerStages::GetWaypoint(TINT a_iIndex)
{
    ACrockerStage *pStage = &m_aStages[m_iStage];
    return &pStage->m_pWaypoints[a_iIndex];
}

TINT ACrockerStages::GetCurrentWaypoint()
{
    return m_iWaypoint;
}
