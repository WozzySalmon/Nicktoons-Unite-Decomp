// Unit 0x7F0B2868-0x7F0B48CC (to become game/APlayerSchedule.cpp):
// APlayerSchedule (include/game/APlayerSchedule.h).
#include <new>
// The original's .rodata has TRenderName.h's "[ERROR] %s is to long..." string
// between "bad_alloc" and the schedule tables.
#include "toshi/TRenderName.h"
#include "game/APlayerSchedule.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerEntity.h"
#include "game/AAINavigator.h"
#include "game/AAIMoveProbe.h"
#include "game/ARandom.h"
#include "game/AWeaponManager.h"
#include "game/APlayerManager.h"
#include "game/ASeeSawPartnerList.h"
#include "game/TMathAABBVsAABB.h"
#include "game/ANTCharEntity.h"
#include "game/AConsoleVar.h"
#include "toshi/TMath.h"

extern const TFLOAT g_fPi;

// The game's square-in-a-box intersection test (toshi/TMath.cpp).
static const TINT s_aAPlayerScheduleInterruptIds[6] = {4, 5, 6, 9, 10, 11};

extern AAIScheduleTable<6> g_oAPlayerScheduleDefinitions;

// The two one-task tables are declared without a size here and defined
// below: the original reaches them with lis/addi although they sit in
// .sdata2.
extern const AAITask s_aAPlayerScheduleShieldTasks[];

extern const AAITask s_aAPlayerScheduleChainedStruggleTasks[];

static const TINT s_aAPlayerScheduleEndInterrupts[1] = {0x74};

static const TINT s_aAPlayerScheduleAttackInterrupts[1] = {2};

static const TINT s_aAPlayerScheduleDeathInterrupts[1] = {0x71};

TClass *APlayerSchedule::GetClass() const { return &ms_oClass; }

extern const AAITask s_aAPlayerScheduleAttackTasks[6];

const AAITask s_aAPlayerScheduleAttackTasks[6] = {
    {0x11, 0.0f}, {0x0F, 0.01f}, {0x12, 0.3f},
    {0x13, 0.1f}, {0x14, 0.1f}, {0x0F, 0.1f},
};

extern const AAITask s_aAPlayerScheduleSeeSawTasks[4];

const AAITask s_aAPlayerScheduleSeeSawTasks[4] = {
    {4, 0.0f}, {0xBD, 10.0f}, {0xBC, 0.0f}, {4, 0.0f},
};

extern const AAITask s_aAPlayerScheduleBoulderTasks[2];

const AAITask s_aAPlayerScheduleBoulderTasks[2] = {
    {0x16, 0.0f}, {4, 0.0f},
};

extern const AAITask s_aAPlayerSchedulePlayerDeathTasks[2];

const AAITask s_aAPlayerSchedulePlayerDeathTasks[2] = {
    {7, 0.0f}, {0x10, 8.0f},
};

const AAITask s_aAPlayerScheduleChainedStruggleTasks[1] = {{0x15, 1.5f}};

const AAITask s_aAPlayerScheduleShieldTasks[1] = {{0x17, 1.0f}};

template <class T, TINT N>
void ASeeSawPartnerList<T, N>::Add(const T &a_rItem)
{
    TINT iCount = ++m_iCount;
    if (iCount <= N)
        m_aItems[iCount] = a_rItem;
}

template <class T, TINT N>
TINT ASeeSawPartnerList<T, N>::Count() const { return m_iCount + 1; }

template <class T, TINT N>
T *ASeeSawPartnerList<T, N>::Get(TINT a_iIndex) { return &m_aItems[a_iIndex]; }

TClass APlayerSchedule::ms_oClass("APlayerSchedule", &AAISchedule::ms_oClass,
                                  APlayerSchedule::CreateTObject,
                                  APlayerSchedule::CreateTObjectInPlace,
                                  APlayerSchedule::InitialiseClass,
                                  APlayerSchedule::DeinitialiseClass,
                                  0x10000, sizeof(APlayerSchedule), 16);

AAIScheduleTable<6> g_oAPlayerScheduleDefinitions;


TObject *APlayerSchedule::CreateTObject() { return new APlayerSchedule(); }

TObject *APlayerSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APlayerSchedule(); }

void APlayerSchedule::InitialiseClass()
{
    const TINT *pInts = s_aAPlayerScheduleInterruptIds;
    g_oAPlayerScheduleDefinitions.m_iFirstId = 0x70;
    g_oAPlayerScheduleDefinitions.Get(0x70)->SetSchedule(0x70, s_aAPlayerScheduleAttackTasks, 6, pInts, 6,
                                         "PlayerSchedule_AttackSequence");
    g_oAPlayerScheduleDefinitions.Get(0x71)->SetSchedule(0x71, s_aAPlayerScheduleSeeSawTasks, 4, TNULL, 0,
                                         "PlayerSchedule_SeeSawAssist");
    g_oAPlayerScheduleDefinitions.Get(0x72)->SetSchedule(0x72, s_aAPlayerScheduleBoulderTasks, 2, TNULL, 0,
                                         "PlayerSchedule_BoulderRun");
    g_oAPlayerScheduleDefinitions.Get(0x73)->SetSchedule(0x73, s_aAPlayerScheduleShieldTasks, 1, TNULL, 0,
                                         "PlayerSchedule_Shield");
    g_oAPlayerScheduleDefinitions.Get(0x74)->SetSchedule(0x74, s_aAPlayerScheduleChainedStruggleTasks, 1, pInts, 6,
                                         "PlayerSchedule_ChainedStruggle");
    g_oAPlayerScheduleDefinitions.Get(0x75)->SetSchedule(0x75, s_aAPlayerSchedulePlayerDeathTasks, 2, TNULL, 0,
                                         "PlayerSchedule_PlayerDeath");
}

void APlayerSchedule::DeinitialiseClass() {}

APlayerSchedule::APlayerSchedule()
{
    m_pSteerNode = TNULL;
    AppendCustomInterruptToSchedule(1, s_aAPlayerScheduleAttackInterrupts, 1);
    AppendCustomInterruptToSchedule(0x70, s_aAPlayerScheduleAttackInterrupts, 1);
    AppendCustomInterruptToSchedule(1, s_aAPlayerScheduleDeathInterrupts, 1);
    AppendCustomInterruptToSchedule(0x70, s_aAPlayerScheduleDeathInterrupts, 1);
    AppendCustomInterruptToSchedule(2, s_aAPlayerScheduleDeathInterrupts, 1);
    AppendCustomInterruptToSchedule(1, s_aAPlayerScheduleEndInterrupts, 1);
}

void APlayerSchedule::OnTaskFailed(TINT a_iTask)
{
    // A local, not a literal: the original compares >= 0x11 (cmpwi 0x11;
    // blt), which GCC would fold into > 0x10 for a literal.
    TINT iFirst = 0x11;
    if (a_iTask <= 0x15) {
        if (a_iTask >= iFirst)
            (static_cast<ANTWorldEntity *>(m_pOwner))->SetState(2, -1.0f);
    }
    AAISchedule::OnTaskFailed(a_iTask);
}

void APlayerSchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bStartNext)
{
    switch (a_iTask) {
    case 0x12:
    case 0x13:
        break;
    case 0x14:
    case 0x15:
        (static_cast<ANTWorldEntity *>(m_pOwner))->SetState(2, -1.0f);
        break;
    case 6:
        (static_cast<ANTCharEntity *>(m_pOwner))->m_fSpeedBoost = 0.0f;
        break;
    case 0x17:
        (static_cast<APlayerEntity *>(m_pOwner))->OnShieldButton(1, 0);
        break;
    }
    AAISchedule::OnTaskFinished(a_iTask, a_bStartNext);
}

TBOOL APlayerSchedule::IsEnemyInRange()
{
    if ((static_cast<AAIBehaviour *>(m_pBehaviour))->GetSelectedEnemy() == TNULL)
        return 0;
    TVector4 vec;
    (static_cast<AAIBehaviour *>(m_pBehaviour))->GetEnemyPosition(&vec);
    TFLOAT fDist = TVector4::Distance((static_cast<ANTWorldEntity *>(m_pOwner))->m_vTranslation, vec);
    TFLOAT f1, f2;
    (static_cast<AAIBehaviour *>(m_pBehaviour))->GetAttackRange(&f1, &f2);
    TBOOL bResult = 0;
    if (fDist + 1.44f >= f1 * f1)
        bResult = fDist - 1.44f <= f2 * f2;
    return bResult;
}

TBOOL APlayerSchedule::StartTask(TINT a_iTask)
{
    APlayerBehaviour *pBehaviour = static_cast<APlayerBehaviour *>(m_pBehaviour);
    switch (a_iTask) {
    case 0x11: {
        TVector4 vTarget;
        TBOOL bResult = pBehaviour->GetPositionNearEnemy(&vTarget);
        if (!m_pBehaviour->GetSelectedEnemy())
            bResult = TFALSE;
        if (bResult) {
            TVector4 vFacing = static_cast<ANTWorldEntity *>(m_pBehaviour->GetSelectedEnemy())->m_vTranslation -
                               static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation;
            vFacing.NormaliseXZ();
            if (TVector4::DistanceSqXZ(static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation, vTarget) < 0.05f) {
                static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMotor->SetFacing(vFacing);
                OnTaskFinished(0x11, 0);
            } else if (!m_pNavigator->BuildPath(vTarget, TNULL, 0.1f, TNULL)) {
                static_cast<ANTWorldEntity *>(m_pOwner)->SetState(1, -1.0f);
            } else {
                bResult = TFALSE;
            }
        }
        return bResult;
    }
    case 0x12: {
        m_pNavigator->Stop(1);
        TVector4 vFacing;
        TVector4 vTarget;
        if (!m_pBehaviour->GetEnemyPosition(&vTarget))
            break;
        vFacing = vTarget - static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation;
        vFacing.NormaliseXZ();
        m_pNavigator->FaceDirection(vFacing);
        static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pMotor->SetFacing(vFacing);
        return TTRUE;
    }
    case 0x14:
        pBehaviour->SetSelectedEnemy(TNULL);
        return TTRUE;
    case 0x13: {
        static_cast<ANTWorldEntity *>(m_pOwner)->SetState(2, -1.0f);
        if (!IsEnemyInRange())
            break;
        APlayerEntity *pPlayer = static_cast<APlayerEntity *>(m_pOwner);
        if (pPlayer->m_iWeapon != 0) {
            pPlayer->SetWeapon(0);
            AWeaponManager::ms_pSingleton->SelectFirst(pPlayer->m_iPlayerIndex);
        }
        pPlayer->TryAttack(0, static_cast<ANTWorldEntity *>(m_pBehaviour->GetSelectedEnemy()));
        return TTRUE;
    }
    case 0x15:
        static_cast<ANTWorldEntity *>(m_pOwner)->SetState(0x11, -1.0f);
        return TTRUE;
    case 0x10:
        static_cast<ANTWorldEntity *>(m_pOwner)->SetState(0x83, -1.0f);
        return TTRUE;
    case 6: {
        static_cast<ANTCharEntity *>(m_pOwner)->m_fSpeedBoost = g_cvAIFollowspeedBoost.m_fValue;
        if (pBehaviour->CheckOffScreen() == 2)
            break;
        TVector4 vGoal = m_pBehaviour->GetFollowPosition(TNULL, TNULL);
        if (TVector4::DistanceSq(static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation, vGoal) <= 0.0225f) {
            OnTaskFinished(6, 1);
            return TTRUE;
        }
        TBOOL bFound;
        if (m_pNavigator->BuildPath(vGoal, TNULL, 0.01f, TNULL)) {
            TFLOAT fDistance = 1.0f;
            vGoal = m_pBehaviour->GetFollowPosition(TNULL, &fDistance);
            bFound = !m_pNavigator->BuildPath(vGoal, TNULL, 0.01f, TNULL);
        } else {
            bFound = TTRUE;
        }
        if (bFound) {
            TVector4 vEnd;
            if (!m_pNavigator->GetEndGoal(vEnd))
                return TFALSE;
            if (TVector4::DistanceSq(static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation, vEnd) <= 0.0225f) {
                OnTaskFinished(a_iTask, 1);
                return TTRUE;
            }
            if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iTask))
                static_cast<ANTWorldEntity *>(m_pOwner)->SetState(GetMoveState(), -1.0f);
        }
        return bFound;
    }
    case 0xBC: {
        T2DynamicVector<AAILink *>::Iterator oBegin = m_pSteerNode->m_oLinks.Begin();
        AAILink *pLink = oBegin.Value();
        AAINode *pWanted;
        if (m_pSteerNode == pLink->m_pNodeA)
            pWanted = pLink->m_pNodeB;
        else
            pWanted = pLink->m_pNodeA;
        if (!m_pNavigator->BuildPathNetwork(m_pSteerNode, pWanted, TNULL, 0.01f, TNULL)) {
            static_cast<ANTWorldEntity *>(m_pOwner)->SetState(1, -1.0f);
            return TTRUE;
        }
        m_pSteerNode = TNULL;
        break;
    }
    case 0xBD:
        static_cast<ANTWorldEntity *>(m_pOwner)->SetState(2, -1.0f);
        m_fStartX = static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation.x;
        m_fStartZ = static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation.z;
        return TTRUE;
    case 0x16:
        if (m_pNavigator->BuildPath(pBehaviour->m_vScriptedTarget, TNULL, 0.5f, TNULL))
            break;
        if (m_pNavigator->GetStateUnk18() == 2)
            OnTaskFinished(0x16, 1);
        return TTRUE;
    case 1:
        for (TINT i = 0; i < 8; i++) {
            const TFLOAT fStartRadius = 2.5f;
            TVector4 vDirection;
            vDirection = TVector4::VEC_POSZ;
            vDirection.RotateY(ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-g_fPi, g_fPi));
            TFLOAT fRadius = fStartRadius;
            if (FindFreeDistance(vDirection, &fRadius, 0.5f)) {
                AAINavigator *pNav = m_pNavigator;
                ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(m_pOwner);
                return !pNav->BuildPath(pOwner->GetTranslation() + vDirection * fRadius, TNULL, 0.01f, TNULL);
            }
        }
        break;
    case 0x17: {
        APlayerEntity *pPlayer = static_cast<APlayerEntity *>(m_pOwner);
        pPlayer->m_oComponents.m_pMotor->StopImmediate();
        if (!pPlayer->OnShieldButton(0, 0))
            return TFALSE;
        return TTRUE;
    }
    default:
        return AAISchedule::StartTask(a_iTask);
    }
    return TFALSE;
}

void APlayerSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 0x12:
    case 0x14:
    case 0x15:
        if (m_pManager->GetTaskTimeLimit() <= 0.0f)
            return;
        if (m_pManager->GetTaskTime() <= m_pManager->GetTaskTimeLimit())
            return;
        OnTaskFinished(a_iTask, 0);
        return;
    case 0x17:
        if (m_pManager->GetTaskTimeLimit() <= 0.0f)
            return;
        if (m_pManager->GetTaskTime() <= m_pManager->GetTaskTimeLimit())
            return;
        OnTaskFinished(a_iTask, 0);
        return;
    case 6: {
        TBOOL bTimeUp = TFALSE;
        if (m_pManager->GetTaskTimeLimit() > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit())
            bTimeUp = TTRUE;
        TBOOL bNear = m_pNavigator->IsNearEndGoal(0.5f);
        APlayerBehaviour *pBehaviour = static_cast<APlayerBehaviour *>(m_pBehaviour);
        TBOOL bCanAct = pBehaviour->ShouldFollow(1);
        if (pBehaviour->CheckOffScreen() == 2) {
            OnTaskFailed(m_pManager->GetCurrentTask());
            return;
        }
        if (bCanAct && (bTimeUp || bNear)) {
            if (!StartTask(m_pManager->GetCurrentTask())) {
                OnTaskFailed(m_pManager->GetCurrentTask());
                return;
            }
        }
        ANTCharEntity *pOwner = static_cast<ANTCharEntity *>(m_pOwner);
        pOwner->m_fSpeedBoost = (pOwner->m_ucEntityBits & 0x10) ? g_cvAIFollowspeedBoost.m_fValue : 1.0f;
        UpdateMoveTask(a_fDeltaTime);
        return;
    }
    case 0x13:
        if (m_pManager->GetTaskTime() <= m_pManager->GetTaskTimeLimit())
            return;
        if (static_cast<APlayerEntity *>(m_pOwner)->IsAttacking())
            return;
        OnTaskFinished(a_iTask, 0);
        return;
    case 0x11:
        UpdateMoveTask(a_fDeltaTime);
        return;
    case 0xBD: {
        if (m_pManager->GetTaskTimeLimit() > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit()) {
            OnTaskFinished(m_pManager->GetCurrentTask(), 0);
            return;
        }
        ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(m_pOwner);
        TVector4 vPosition = pOwner->m_vTranslation;
        vPosition.x = m_fStartX;
        vPosition.z = m_fStartZ;
        pOwner->SetPosition(vPosition);
        return;
    }
    case 0x16:
    case 0xBC:
        OnTaskFinished(m_pManager->GetCurrentTask(), 0);
        return;
    case 0xF:
        if (m_pManager->GetSchedule() == 1) {
            ANTWorldEntity *pTarget = TNULL;
            TVector4 vTarget;
            if (FindBlockingPlayer(&vTarget, &pTarget)) {
                OnTaskFinished(0xF, 1);
                TVector4 vGoal;
                if (!GetSideStep(vTarget, pTarget, &vGoal))
                    return;
                TVector4 vFacing = pTarget->m_vTranslation - vGoal;
                vFacing.NormaliseXZ();
                if (!static_cast<ANTWorldEntity *>(m_pOwner)->m_oComponents.m_pNavigator->BuildPath(vGoal, TNULL, 0.01f, &vFacing))
                    StartSchedule(3);
                return;
            }
            if (m_pBehaviour->m_oFlags1C.IsSet(5)) {
                OnTaskFinished(0xF, 1);
                return;
            }
        }
        AAISchedule::UpdateTask(a_iTask, a_fDeltaTime);
        return;
    case 0x10:
        return;
    default:
        AAISchedule::UpdateTask(a_iTask, a_fDeltaTime);
        return;
    }
}

TBOOL APlayerSchedule::FindFreeDistance(const TVector4 &a_rDirection, TFLOAT *a_pfRadius,
                                   TFLOAT a_fLimit)
{
    ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(m_pOwner);
    AAIMoveProbe *pProbe = pOwner->m_oComponents.m_pMoveProbe;
    const TVector4 &rPosition = pOwner->m_vTranslation;
    TVector4 vGoal = rPosition + a_rDirection * *a_pfRadius;
    switch (pProbe->CheckGroundMove(rPosition, vGoal, 1)) {
    case 3:
    case 4:
        break;
    case 0:
    case 1:
    case 2:
        if (TVector4::DistanceSq(rPosition, vGoal) < a_fLimit * a_fLimit)
            return TFALSE;
    case 5:
        *a_pfRadius = TVector4::Distance(rPosition, vGoal);
        return TTRUE;
    }
    vGoal = rPosition + a_rDirection * *a_pfRadius;
    return pProbe->CheckJumpMove(rPosition, vGoal, 1) == 5;
}

TBOOL APlayerSchedule::GetSideStep(const TVector4 &a_rFrom, ANTWorldEntity *a_pTarget,
                                   TVector4 *a_pOut)
{
    TVector4 vSide;
    vSide.CrossProduct(a_rFrom, TVector4::VEC_POSY);
    TVector4 vCross;
    TVector4 vToOwner;
    // NonMatching: the original loads the target's y and z before the first
    // store of this subtraction (19 instructions scheduled differently).
    vToOwner = static_cast<ANTWorldEntity *>(m_pOwner)->GetTranslation() - a_pTarget->GetTranslation();
    vCross.CrossProduct(vToOwner, a_rFrom);
    if (vCross.y < 0.0f)
        vSide.Negate3();
    ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(m_pOwner);
    const TVector4 &rPosition = pOwner->m_vTranslation;
    AAIMoveProbe *pProbe = pOwner->m_oComponents.m_pMoveProbe;
    TVector4 vGoal = rPosition + vSide;
    TFLOAT fRadius = TMath::Max(a_pTarget->GetHalfSize()->x, a_pTarget->GetHalfSize()->z);
    switch (pProbe->CheckGroundMove(rPosition, vGoal, 1)) {
    case 3:
    case 4:
        break;
    case 0:
    case 1:
    case 2:
        if (TVector4::DistanceSq(rPosition, vGoal) < fRadius * fRadius)
            break;
    case 5:
        *a_pOut = vGoal;
        return TTRUE;
    }
    vGoal = rPosition - vSide;
    switch (pProbe->CheckGroundMove(static_cast<ANTWorldEntity *>(m_pOwner)->m_vTranslation, vGoal, 1)) {
    case 3:
    case 4:
        break;
    case 0:
    case 1:
    case 2:
        if (TVector4::DistanceSq(rPosition, vGoal) < fRadius * fRadius)
            break;
    case 5:
        *a_pOut = vGoal;
        return TTRUE;
    }
    return TFALSE;
}

TBOOL APlayerSchedule::FindBlockingPlayer(TVector4 *a_pOut, ANTWorldEntity **a_ppTarget)
{
    const TFLOAT fMaxDistance = 1.0f;
    const TFLOAT fStep = 0.1f;
    TVector4 vForward;
    TVector4 vTest;
    TBOOL bFound = TFALSE;
    ASeeSawPartnerList<ANTWorldEntity *, 4> oItems;
    APlayerManager *pGame = APlayerManager::ms_pSingleton;
    oItems.m_iCount = -1;
    for (TINT iPlayer = 0; iPlayer < 4; iPlayer++) {
        APlayerEntity *pPlayer = pGame->m_apPlayers[iPlayer];
        if (pPlayer != TNULL && pPlayer->IsPlayerControlled()) {
            if (pPlayer->m_pPossessedCharacter != TNULL) {
                ANTWorldEntity *pPossessed = pPlayer->m_pPossessedCharacter;
                oItems.Add(pPossessed);
            }
            oItems.Add(pPlayer);
        }
    }
    for (TINT i = 0; i < oItems.Count(); i++) {
        ANTWorldEntity *pEntity = *oItems.Get(i);
        pEntity->m_oComponents.m_pMotor->GetVelocity(vForward);
        TFLOAT fDistance = 0.0f;
        TVector4 vPosition = pEntity->GetCentre();
        TVector4 vExtents = *pEntity->GetHalfSize();
        vExtents *= 1.1f;
        do {
            fDistance += fStep;
            vTest = vPosition + vForward * fDistance;
            ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(m_pOwner);
            bFound = TMath::AABBVsAABB(vTest, vExtents, pOwner->GetCentre(),
                                       *static_cast<ANTWorldEntity *>(m_pOwner)->GetHalfSize(), TNULL);
            if (bFound) {
                *a_pOut = vForward;
                a_pOut->Normalise();
                *a_ppTarget = pEntity;
                break;
            }
        } while (fDistance < fMaxDistance);
        if (bFound)
            break;
    }
    return bFound;
}

TBOOL APlayerSchedule::StartMoveToNode(AAINode *a_pSteerNode)
{
    if (CanScheduleInterrupt(0x71)) {
        TBOOL bResult = 0;
        m_pSteerNode = TNULL;
        if ((static_cast<AAINavigator *>(m_pNavigator))->BuildPathLocal(a_pSteerNode, TNULL, 0.01f, TNULL) == 0) {
            bResult = StartSchedule(0x71);
            if (bResult != 0)
                m_pSteerNode = a_pSteerNode;
        }
        return bResult;
    }
    return 0;
}

void *APlayerSchedule::GetScheduleData(TINT a_iSchedule)
{
    TINT iBase = g_oAPlayerScheduleDefinitions.m_iFirstId;
    TBOOL bInRange = 0;
    if (a_iSchedule >= iBase)
        bInRange = a_iSchedule < iBase + 6;
    if (bInRange != 0)
        return g_oAPlayerScheduleDefinitions.Get(a_iSchedule);
    return AAISchedule::GetScheduleData(a_iSchedule);
}


// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT APlayerSchedule_StrippedConstant()
{
    return -1.0f;
}
