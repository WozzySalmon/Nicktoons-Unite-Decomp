// Unit 0x7F0D9524-0x7F0DADD4: AGhostBehaviour (the base of the ghost
// behaviours). The class registration is written out because the original
// has its constructor between the create functions and the class functions.
#include <new>
// This header's "[ERROR] %s is to long..." is in the original's .rodata,
// between "bad_alloc" and the constructor's floats.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AGhostBehaviour.h"
#include "game/AAIBehaviourTarget.h"
#include "game/AGndMotorComponent.h"
#include "game/AGhost.h"
#include "game/AGhostSchedule.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/ACollisionManager2.h"
#include "game/AAITargetRegistry.h"
#include "game/AAIEnemyNode.h"
#include "game/AEntityHash.h"
#include "game/ARandom.h"
#include "game/AEnemy.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"

#include "game/AExcludeEntityCallback.h"

TClass *AGhostBehaviour::GetClass() const { return &ms_oClass; }
TObject *AGhostBehaviour::CreateTObject() { return new AGhostBehaviour(); }
TObject *AGhostBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostBehaviour(); }

AGhostBehaviour::AGhostBehaviour()
{
    m_iPursuitState = 2;
    m_pPossessTarget = TNULL;
    m_fNearDistance = 4.0f;
    m_fThinkDelay = 0.0f;
}

extern AAITargetRegistry g_oAGhostBehaviourTasks;

void AGhostBehaviour::InitialiseClass() { g_oAGhostBehaviourTasks.CreatePool(); }
void AGhostBehaviour::DeinitialiseClass() { g_oAGhostBehaviourTasks.DestroyPool(); }

TClass AGhostBehaviour::ms_oClass("AGhostBehaviour", &AEnemyBehaviour::ms_oClass, AGhostBehaviour::CreateTObject,
                                  AGhostBehaviour::CreateTObjectInPlace, AGhostBehaviour::InitialiseClass,
                                  AGhostBehaviour::DeinitialiseClass, 0x10000, sizeof(AGhostBehaviour), 16);

AAITargetRegistry g_oAGhostBehaviourTasks;

AEnemy *AGhostBehaviour::GetGhostEnemy()
{
    // The behaviour sits at +0x20 of its owner component; the AEnemy part
    // of the entity starts 0x10 before that component (docs/prodg_notes.md).
    return (AEnemy *)((TUINT8 *)m_pOwner - 0x10);
}

void AGhostBehaviour::OnScheduleStarted(TINT a_iSchedule)
{
    switch (a_iSchedule) {
    case 0x30:
    case 0x31:
    case 0x33:
    case 0x34:
        AEnemyBehaviour::OnScheduleStarted(a_iSchedule);
        break;
    }
}

void AGhostBehaviour::OnScheduleFinished(TINT a_iSchedule, void *a_pFailed)
{
    if (a_iSchedule == 0x34 && a_pFailed != TNULL)
        static_cast<AGhost *>(GetGhostEnemy())->SetGhostState(3);
    if (a_iSchedule == 0x33 && a_pFailed != TNULL) {
        if (m_pPossessTarget != TNULL) {
            if (static_cast<TObject *>((ANTWorldEntity *)m_pPossessTarget)->IsA(&AZombieBase::ms_oClass))
                ((AZombieBase *)m_pPossessTarget)->Unreserve((ANTCharEntity *)m_pOwner);
        }
        {
            TRef<AModelInstance> oModel = GetGhostEnemy()->m_pAnimatable->GetModelRef();
            oModel->SetOpacity(1.0f);
        }
        static_cast<AGhost *>(GetGhostEnemy())->SetGhostState(3);
    }
    switch (a_iSchedule) {
    case 0x11:
    case 0x12:
        ResetTaskHistory();
        break;
    case 0x30:
        AEnemyBehaviour::OnScheduleFinished(0x30, a_pFailed);
        break;
    case 0x31:
        ((AGndMotorComponent *)GetOwner()->m_oComponents.m_pMotor)->m_iDashing = 0;
        AEnemyBehaviour::OnScheduleFinished(0x31, a_pFailed);
        break;
    case 0x33:
    case 0x34: {
        ANTCharEntity *pChar = GetOwner();
        AGhost *pGhost = GetGhost();
        pChar->m_oComponents.m_pMotor->SetMaxSpeed(pChar->m_fMoveSpeed * pChar->m_fSpeedBoost + pChar->m_fMoveSpeed);
        pChar->m_iMoveProbeFlags = pGhost->GetMoveProbeFlags() & ~4;
        break;
    }
    default:
        AAIBehaviour::OnScheduleFinished(a_iSchedule, a_pFailed);
        break;
    }
}

void AGhostBehaviour::SelectSchedule()
{
    if (m_fThinkDelay > 0.0f || ((ANTCharEntity *)m_pOwner)->GetState() == 0x83)
        return;
    if (GetGhost()->m_iGhostState == 1) {
        GetOwner()->FindComponent<AGhostSchedule>()->StartSchedule(0x17);
    } else {
        switch (GetGhost()->m_iGhostState) {
        case 0:
            SelectCombatSchedule();
            break;
        case 3:
            SelectPossessSchedule();
            break;
        default:
            GetGhost()->SetGhostState(0);
        }
    }
}

void AGhostBehaviour::SelectCombatSchedule()
{
    TINT iSchedule = 1;
    UpdateEnvironment();
    TFLOAT fDistance = GetSelectedEnemyDistanceSq();
    ANTCharEntity &rOwner = *GetOwner();
    AGhost &rGhost = static_cast<AGhost &>(rOwner);
    if (IsBehaviourFlagSet(4) && (GetSelectedEnemy() == TNULL || fDistance > 25.0f) && GetPathNode() != TNULL) {
        iSchedule = 0xF;
    } else {
        if (GetSelectedEnemy() != TNULL && CanSeeSelectedEnemy()) {
            switch (ChooseWeapon(fDistance)) {
            case 0xD: {
                iSchedule = 0x30;
                ANTCharEntity &rChar = *GetGhostEnemy();
                rChar.SetWeapon(0xD);
                break;
            }
            case 0xC: {
                iSchedule = 0x31;
                ANTCharEntity &rChar = *GetGhostEnemy();
                rChar.SetWeapon(0xC);
                break;
            }
            case 5:
                iSchedule = 0x12;
                break;
            default:
                iSchedule = 0xD;
                break;
            }
        } else if (rGhost.m_iUnk40C == 1 && ARandom::GetSingleton()->m_oRandom.GetInt(100) <= 0x1D) {
            iSchedule = 0xF;
        }
    }
    GetOwner()->FindComponent<AGhostSchedule>()->StartSchedule(iSchedule);
}

void AGhostBehaviour::SelectPossessSchedule()
{
    TINT iSchedule = 1;
    ANTCharEntity &rOwner = *GetOwner();
    AGhost &rGhost = static_cast<AGhost &>(rOwner);
    if (rGhost.m_iCanPossess == 1 && FindPossessTarget() == 0) {
        iSchedule = 0x33;
        rGhost.SetWeapon(0xE);
    }
    if (iSchedule != 1)
        GetOwner()->FindComponent<AGhostSchedule>()->StartSchedule(iSchedule);
    else
        SelectCombatSchedule();
}

TBOOL AGhostBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x26: ((ANTWorldEntity *)m_pOwner)->SetState(0x1F, -1.0f); break;
    case 0x28: ((ANTWorldEntity *)m_pOwner)->SetState(0x1E, -1.0f); break;
    case 0x29: ((ANTWorldEntity *)m_pOwner)->SetState(0x20, -1.0f); break;
    case 0x4C: ((ANTWorldEntity *)m_pOwner)->SetState(0x32, -1.0f); break;
    case 0x4F: ((ANTWorldEntity *)m_pOwner)->SetState(0x33, -1.0f); break;
    case 0x48: ((ANTWorldEntity *)m_pOwner)->SetState(0x34, -1.0f); break;
    case 0x53: ((ANTWorldEntity *)m_pOwner)->SetState(0x35, -1.0f); break;
    case 0x46: ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f); break;
    case 0x55: ((ANTWorldEntity *)m_pOwner)->SetState(0x37, -1.0f); break;
    default:
        return AEnemyBehaviour::HandleTaskStart(a_iArg1, a_iArg2);
    }
    return TTRUE;
}

TBOOL AGhostBehaviour::HandleTaskEnd(TINT a_iSchedule, TINT a_iTask, TBOOL a_bFailed) { return TFALSE; }

TINT AGhostBehaviour::OnHitByAttack(void *a_iArg1, TINT a_iArg2, const TVector4 *a_iArg3)
{
    if ((TUINT)((AGhost *)GetGhostEnemy())->m_iGhostState > 1 && a_iArg2 != 0x11)
        static_cast<AGhost *>(GetGhostEnemy())->SetGhostState(0);
    return AEnemyBehaviour::OnHitByAttack(a_iArg1, a_iArg2, a_iArg3);
}

TINT AGhostBehaviour::OnAttackedByPlayer(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition)
{
    AAIEnemyNode *p = FindPlayerNode(a_iAttack);
    if (p != TNULL && !g_oAGhostBehaviourTasks.IsTaken(p->m_pEnemy)) {
        SetSelectedEnemy(p);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AGhostBehaviour::OnHitFromPosition(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition)
{
    AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pOwner - 0x10); // the enemy owner starts 0x10 before its behaviour component
    pEnemy->Die();
    return TTRUE;
}

void AGhostBehaviour::OnPossessedHit(void *a_pAttacker, TINT a_iAttack, const TVector4 *a_pPosition) { CancelPossession(); }

void AGhostBehaviour::SetSelectedEnemy(AAIEnemyNode *a_pTarget)
{
    AAIEnemyNode *pOld = m_pSelectedEnemy;
    if (pOld != TNULL)
        g_oAGhostBehaviourTasks.RemoveRef(pOld->m_pEnemy);
    if (a_pTarget != TNULL)
        g_oAGhostBehaviourTasks.AddRef(a_pTarget->m_pEnemy);
    m_pSelectedEnemy = a_pTarget;
}

void AGhostBehaviour::ReleaseTarget()
{
    if (GetSelectedEnemy() != TNULL) {
        if (g_oAGhostBehaviourTasks.IsTaken((ANTCharEntity *)GetSelectedEnemy()))
            g_oAGhostBehaviourTasks.RemoveRef((ANTCharEntity *)GetSelectedEnemy());
    }
}

TBOOL AGhostBehaviour::GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = ((ANTCharEntity *)m_pOwner)->m_iWeapon;
    AGhostTuning *pOffsets = AGhostData::ms_pSingleton->m_pAttackRanges;
    switch (a_iUnk) {
    case 0xD:
        *a_pf1 = pOffsets->m_fUnk0;
        *a_pf2 = pOffsets->m_fUnk4;
        *a_pf3 = pOffsets->m_fUnk8;
        return TTRUE;
    case 0xC:
        *a_pf1 = pOffsets->m_fUnk14;
        *a_pf2 = pOffsets->m_fUnk18;
        *a_pf3 = pOffsets->m_fUnk1C;
        return TTRUE;
    case 0xE: {
        ANTCharEntity &rOwner = *GetOwner();
        TFLOAT fBase = static_cast<AGhost &>(rOwner).m_fPossessRange;
        // The target's larger x or z extent (slot 28's vector) is added.
        TFLOAT fOffset = 0.0f;
        if (m_pPossessTarget != TNULL) {
            TVector4 v = *((ANTWorldEntity *)m_pPossessTarget)->GetHalfSize();
            fOffset = v.z;
            if (v.z < v.x)
                fOffset = v.x;
        }
        TFLOAT f = fBase + fOffset;
        *a_pf1 = f;
        *a_pf2 = f + 1.0f;
        *a_pf3 = 0.4f;
        return TTRUE;
    }
    default:
        return AEnemyBehaviour::GetPreferredRange(a_pf1, a_pf2, a_pf3, -1);
    }
}

TINT AGhostBehaviour::GetNumPointsAroundTarget()
{
    switch (((ANTCharEntity *)m_pOwner)->m_iWeapon) {
    case 0xD:
        return ((TINT *)AGhostData::ms_pSingleton->m_pAttack)[4];
    case 0xC:
        return ((TINT *)AGhostData::ms_pSingleton->m_pAttack)[5];
    case 0xE:
        return ((TINT *)AGhostData::ms_pSingleton->m_pAttack)[6];
    default:
        return 6;
    }
}

TVector4 AGhostBehaviour::FindDashPosition()
{
    TVector4 vFacing = GetGhostEnemy()->GetFacing();
    vFacing.NormaliseXZ();
    TVector4 vHit;
    TVector4 vDirection;
    TVector4 vStep = TVector4::GetPerpendicular(vFacing);
    TFLOAT fDistance = AGhostData::ms_pSingleton->m_pTuning->m_fUnk10;
    vDirection = vStep;
    TINT iOut;
    vDirection.NormaliseXZ();
    vStep.Multiply(fDistance);
    for (TINT i = 0; i <= 1; i++) {
        ACollisionManager2 *pCollision = ACollisionManager2::ms_pSingleton;
        void *pHit = pCollision->CollideSweptAABB(GetGhostEnemy()->m_vTranslation + vStep, *GetGhostEnemy()->GetHalfSize(),
                                             vDirection, &fDistance, &vHit, 0.0f, &iOut,
                                             ((ANTWorldEntity *)m_pOwner)->m_pCollision, TNULL, 0, -0x93, 0x27);
        if (pHit == TNULL)
            return GetGhostEnemy()->m_vTranslation + vStep;
        vStep.Multiply(-1.0f);
    }
    return TVector4::VEC_ZERO;
}

TINT AGhostBehaviour::ChooseWeapon(TFLOAT a_fDistance)
{
    if (a_fDistance < 0.0f || GetSelectedEnemy() == TNULL)
        return -1;
    ANTCharEntity &rOwner = *GetOwner();
    if (static_cast<AGhost &>(rOwner).m_iGhostState == 0 &&
        ((ANTCharEntity *)GetSelectedEnemy())->GetPhasedOut() == 0)
        return 0xC;
    if (((ANTCharEntity *)GetSelectedEnemy())->GetPhasedOut() != 0)
        return 0xD;
    // 0xC beyond the first range, 0xD inside the second (and 75% of the
    // time between them). When slot 48 gives more than 1 for id 0x31, 0xC
    // becomes 0xD, or 5 in 60% of cases.
    TINT i;
    AGhostTuning *pRanges = AGhostData::ms_pSingleton->m_pAttackRanges;
    if (a_fDistance <= pRanges->m_fUnk10 * pRanges->m_fUnk10) {
        if (a_fDistance <= pRanges->m_fUnk20 * pRanges->m_fUnk20)
            i = 0xD;
        else
            i = ARandom::GetSingleton()->m_oRandom.GetInt(100) <= 0x4A ? 0xD : 0xC;
    } else
        i = 0xC;
    TINT iId = i == 0xC ? 0x31 : 0x30;
    if (CountFinishedTasks(iId, TNULL) > 1 && i == 0xC) {
        i = 0xD;
        if (ARandom::GetSingleton()->m_oRandom.GetInt(100) <= 0x3B)
            i = 5;
    }
    return i;
}

TINT AGhostBehaviour::FindPossessTarget()
{
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pOwner;
    AExcludeEntityCallback oCallback(pOwner);
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&pOwner->m_vTranslation, 5.0f, &uiCount,
                                                                          &oCallback, 0, 0x1F4, 0);
    TINT iBest = -1;
    TVector4 vPosition = ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
    TVector4 vDir;
    TVector4 vTarget;
    TVector4 vOrigin = vPosition;
    TFLOAT fBest = -1.0f;
    vOrigin.y -= ((ANTWorldEntity *)m_pOwner)->GetHalfSize()->y;
    ACollisionObject *pIgnored = ((ANTWorldEntity *)m_pOwner)->m_pCollision;
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (CanPossess(pResults[i].m_pEntity) == TTRUE) {
            TFLOAT fDistSq = TVector4::DistanceSq(vPosition, pResults[i].m_pEntity->m_vTranslation);
            vTarget = pResults[i].m_pEntity->m_vTranslation;
            vTarget.y -= pResults[i].m_pEntity->GetHalfSize()->y;
            vDir = vTarget - vOrigin;
            TFLOAT fLength = vDir.Magnitude();
            vDir.Divide(fLength);
            ACollisionManager2 *pCollision = ACollisionManager2::ms_pSingleton;
            if (pCollision->CollideRaySolidFast(vOrigin, vDir, fLength, pIgnored, GetLOSCollisionFunctor(), 0, -0xB1, 0x27) ==
                TNULL) {
                if (fDistSq <= fBest || fBest == -1.0f) {
                    fBest = fDistSq;
                    iBest = i;
                }
            }
        }
    }
    if (iBest != -1) {
        ANTWorldEntity *pBest = pResults[iBest].m_pEntity;
        m_pPossessTarget = pBest;
        if (pBest->IsA(&AZombieBase::ms_oClass)) {
            m_iPursuitState = 0;
            return 0;
        }
    }
    m_iPursuitState = 2;
    return 2;
}

void AGhostBehaviour::CancelPossession()
{
    if (m_iPursuitState == 0) {
        ((AZombieBase *)m_pPossessTarget)->Unreserve((ANTCharEntity *)m_pOwner);
        static_cast<AGhost *>(GetGhostEnemy())->m_pPossessed = m_pPossessTarget;
        ((ANTWorldEntity *)m_pPossessTarget)->m_oComponents.m_pMotor->SetMovementLocked(0);
    }
    m_pPossessTarget = TNULL;
    m_iPursuitState = 2;
}

TBOOL AGhostBehaviour::SetPossessTarget(void *a_pEntity)
{
    m_pPossessTarget = a_pEntity;
    ANTWorldEntity *pEntity = (ANTWorldEntity *)a_pEntity;
    if (pEntity->IsA(&AZombieBase::ms_oClass)) {
        m_iPursuitState = 0;
        ((AZombieBase *)pEntity)->SetGhost((ANTCharEntity *)m_pOwner);
        return TTRUE;
    }
    return TFALSE;
}

// Whether the zombie is free for this ghost: not while its 0x2EC timer is
// positive, its spawn type is set (not -1) or it has a ghost, and only if
// Reserve accepts this owner.
TFLOAT AGhostBehaviour::StrippedZero() { return 0.0f; }

TFLOAT AGhostBehaviour::StrippedThreeAndAHalf() { return 3.5f; }

TBOOL AGhostBehaviour::CanPossess(void *a_pEntity)
{
    AZombieBase *pZombie = (AZombieBase *)a_pEntity;
    if (pZombie->IsA(&AZombieBase::ms_oClass)) {
        TBOOL bResult = TFALSE;
        if (pZombie->m_fPossessDelay <= 0.0f) {
            TBOOL bBusy = TFALSE;
            if (pZombie->m_oSpawn.m_iType != -1 || pZombie->m_pGhost != TNULL)
                bBusy = TTRUE;
            if (!bBusy && pZombie->Reserve((ANTCharEntity *)m_pOwner))
                bResult = TTRUE;
        }
        return bResult;
    }
    return TFALSE;
}

TFLOAT AGhostBehaviour::StrippedNegOne() { return -1.0f; }
