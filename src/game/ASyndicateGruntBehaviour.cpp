// Unit 0x7F0CB0C8-0x7F0CC254: ASyndicateGruntBehaviour.
// The syndicate grunt's AI behaviour: it picks the next schedule from the
// owner's state and the current target, and answers the grunt schedule's
// flee query with a point offset towards that target.
// ANTEntityComponent::m_pUnk0C points at the owner's ANTCharEntity base, 0x10
// into AEnemy; the owner adjust below is the only byte cast needed.

#include <new>
// The original's .rodata has this header's "[ERROR] %s is to long..."
// between "bad_alloc" and the constructor's floats (its "" hides in the
// padding), so the file includes it or a header that does.
#include "toshi/TRenderName.h"
#include "game/ASyndicateGruntBehaviour.h"
#include "game/AAIBehaviourTarget.h"
#include "game/AEnemyBehaviour.h"
#include "game/ARandom.h"
#include "game/ANTWorldEntity.h"
#include "game/ASyndicateGrunt.h"
#include "game/ASyndicateGruntSchedule.h"
#include "game/AAIEnemyNode.h"
#include "game/AAITargetRegistry.h"
#include "game/ACollisionManager2.h"
#include "game/ASyndicateGruntData.h"
#include "toshi/T2DList.h"


TClass *ASyndicateGruntBehaviour::GetClass() const { return &ms_oClass; }
TObject *ASyndicateGruntBehaviour::CreateTObject() { return new ASyndicateGruntBehaviour(); }
TObject *ASyndicateGruntBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ASyndicateGruntBehaviour(); }

ASyndicateGruntBehaviour::ASyndicateGruntBehaviour()
{
    m_fNearDistance = 4.0f;
    m_fThinkDelay = 0.0f;
    m_iTargetRequestState = 0;
}

ASyndicateGruntBehaviour::~ASyndicateGruntBehaviour() {}

void ASyndicateGruntBehaviour::InitialiseClass()
{
    g_oSyndicateGruntTargets.CreatePool();
}

void ASyndicateGruntBehaviour::DeinitialiseClass()
{
    g_oSyndicateGruntTargets.DestroyPool();
}

void ASyndicateGruntBehaviour::SelectSchedule()
{
    if (m_fThinkDelay > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->IsOnGround() == 0) {
        GetUnstuck();
        m_fThinkDelay = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pOwner)->GetState() == 0x83)
        return;
    if (static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pOwner - 0x10))->m_iWantsRetreat == 1) {
        ChooseRetreat();
        return;
    }

    TINT iSchedule = -1;
    UpdateEnvironment();
    if (GetSelectedEnemy() != 0 && CanSeeSelectedEnemy()) {
        TINT iResult = GetRangeZone(GetSelectedEnemyDistanceSq());
        if (RegisterAttacker((ANTCharEntity *)GetSelectedEnemy()) == 0) {
            switch (iResult) {
            case 7:
                iSchedule = 0x24;
                SetAttackState((ANTCharEntity *)GetSelectedEnemy(), 1);
                break;
            case 6:
                iSchedule = 0x25;
                break;
            }
        }
        if (iSchedule == -1) {
            iSchedule = 0xD;
            if (IsWithinAttackRange(1.0f, TNULL))
                iSchedule = 0xE;
        }
    } else {
        iSchedule = 0xF;
        if (ARandom::GetSingleton()->m_oRandom.GetInt(0x64) <= 0x3B)
            iSchedule = 1;
    }

    ((ANTWorldEntity *)m_pOwner)->FindComponent<ASyndicateGruntSchedule>()->StartSchedule(iSchedule);
}

void ASyndicateGruntBehaviour::ChooseRetreat()
{
    static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pOwner - 0x10))->m_iWantsRetreat = 0;
    if (((ANTWorldEntity *)m_pOwner)->FindComponent<ASyndicateGruntSchedule>()->StartSchedule(0x23) == 0) {
        TINT iResult = GetRangeZone(GetSelectedEnemyDistanceSq());
        TINT iSchedule;
        switch (iResult) {
        case 7:
            iSchedule = 0x24;
            break;
        case 6:
            iSchedule = 0x25;
            break;
        default:
            iSchedule = 1;
        }
        ((ANTWorldEntity *)m_pOwner)->FindComponent<ASyndicateGruntSchedule>()->StartSchedule(iSchedule);
    }
}

void ASyndicateGruntBehaviour::OnScheduleFinished(TINT a_iId, void *a_pFailed)
{
    if (a_iId != 0x24) {
        if (a_iId == 0x25)
            static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pOwner - 0x10))->ClearProjectile();
    } else {
        SetAttackState((ANTCharEntity *)GetSelectedEnemy(), 0);
    }
    AEnemyBehaviour::OnScheduleFinished(a_iId, a_pFailed);
}

TBOOL ASyndicateGruntBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x26:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x1F, -1.0f);
        break;
    case 0x28:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x1E, -1.0f);
        break;
    case 0x29:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x20, -1.0f);
        break;
    case 0x1A:
        ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);
        break;
    case 0x38:
    case 0x39:
        ((ANTWorldEntity *)m_pOwner)->SetState(0xE, -1.0f);
        break;
    case 0x3B:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x21, -1.0f);
        break;
    case 0x3C:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x22, -1.0f);
        break;
    case 0x3A:
        ((ANTWorldEntity *)m_pOwner)->SetState(2, -1.0f);
        break;
    default:
        return AEnemyBehaviour::HandleTaskStart(a_iArg1, a_iArg2);
    }
    return 1;
}

TINT ASyndicateGruntBehaviour::OnHitByAttack(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition)
{
    static_cast<ASyndicateGrunt *>(GetEnemy())->ClearProjectile();
    GetEnemy()->Stun(a_pSender, a_iAttack, a_pPosition, 0);
    return 0;
}

TINT ASyndicateGruntBehaviour::OnAttackedByPlayer(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition)
{
    AAIEnemyNode *pNode = (AAIEnemyNode *)FindPlayerNode(a_iAttack);
    if (pNode != TNULL) {
        if (CountAttackers((ANTCharEntity *)GetSelectedEnemy()) <= 1)
            static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pOwner - 0x10))->m_iWantsRetreat = 1;
        SetSelectedEnemy(pNode);
    }
    return 0;
}

TBOOL ASyndicateGruntBehaviour::GetRetreatPosition(TVector4 *a_pOut, TINT a_iUnk)
{
    ANTWorldEntity *pTarget = (ANTCharEntity *)GetSelectedEnemy();
    if (pTarget == TNULL)
        return 0;
    *a_pOut = ((ANTWorldEntity *)m_pOwner)->m_vTranslation - pTarget->m_vTranslation;
    a_pOut->y = 0.0f;
    a_pOut->NormaliseXZ();
    a_pOut->Multiply(g_pGruntData->m_pAttack->m_fUnk8);
    a_pOut->Add(((ANTWorldEntity *)m_pOwner)->m_vTranslation);
    return 1;
}

void ASyndicateGruntBehaviour::SetSelectedEnemy(AAIEnemyNode *a_pNode)
{
    if (a_pNode == TNULL || IsTargetValid(a_pNode->m_pEnemy) != 0) {
        if (m_pSelectedEnemy != a_pNode) {
            if (m_pSelectedEnemy != TNULL)
                g_oSyndicateGruntTargets.RemoveRef(m_pSelectedEnemy->m_pEnemy);
            if (a_pNode != TNULL)
                g_oSyndicateGruntTargets.AddRef(a_pNode->m_pEnemy);
        }
        m_pSelectedEnemy = a_pNode;
    }
}

AAIEnemyNode *ASyndicateGruntBehaviour::ChooseEnemy()
{
    for (T2DList<AAIEnemyNode>::Iterator it = m_oEnemies.Begin(); it != m_oEnemies.End(); it++) {
        if (g_oSyndicateGruntTargets.IsTaken(it->m_pEnemy) == 1) {
            TFLOAT fDistance = TVector4::DistanceSq(((ANTWorldEntity *)m_pOwner)->m_vTranslation,
                                                    it->m_pEnemy->m_vTranslation);
            if (g_oSyndicateGruntTargets.GetCount(it->m_pEnemy) <= 3) {
                TFLOAT fRadius = g_pGruntData->m_pMemory->m_fUnk0;
                if (fDistance < fRadius * fRadius)
                    return it;
            }
        }
    }
    return AEnemyBehaviour::ChooseEnemy();
}

TINT ASyndicateGruntBehaviour::CountAttackers(ANTCharEntity *a_pTarget)
{
    return g_oSyndicateGruntTargets.GetCount(a_pTarget);
}

TINT ASyndicateGruntBehaviour::RegisterAttacker(ANTCharEntity *a_pTarget)
{
    return g_oSyndicateGruntTargets.GetAttackState(a_pTarget);
}

void ASyndicateGruntBehaviour::SetAttackState(ANTCharEntity *a_pTarget, TINT a_iState)
{
    if (a_pTarget == TNULL)
        return;
    if (a_iState == 1)
        RegisterAttacker(a_pTarget);
    if (a_iState != 0 || m_iTargetRequestState != 0) {
        m_iTargetRequestState = a_iState;
        g_oSyndicateGruntTargets.SetAttackState(a_pTarget, a_iState);
    }
}

TBOOL ASyndicateGruntBehaviour::GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = ((ANTCharEntity *)m_pOwner)->m_iWeapon;
    switch (a_iUnk) {
    case 7:
        *a_pf1 = g_pGruntData->m_pRanges->m_fUnk0;
        *a_pf2 = g_pGruntData->m_pRanges->m_fUnk4;
        *a_pf3 = g_pGruntData->m_pRanges->m_fUnk8;
        return 1;
    case 6:
        *a_pf1 = g_pGruntData->m_pRanges->m_fUnk14;
        *a_pf2 = g_pGruntData->m_pRanges->m_fUnk18;
        *a_pf3 = g_pGruntData->m_pRanges->m_fUnk1C;
        return 1;
    }
    return AEnemyBehaviour::GetPreferredRange(a_pf1, a_pf2, a_pf3, -1);
}

TFLOAT ASyndicateGruntBehaviour::GetSightRange()
{
    ASyndicateGrunt *pGrunt = static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pOwner - 0x10));
    return pGrunt->GetAttackMemoryTime();
}

TINT ASyndicateGruntBehaviour::GetRangeZone(TFLOAT a_fDistance)
{
    TFLOAT fOuter;
    TFLOAT fInner;
    TINT iMode = static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pOwner - 0x10))->m_iGruntType;
    switch (iMode) {
    case 2:
        fInner = g_pGruntData->m_pRanges->m_fUnk38;
        fOuter = g_pGruntData->m_pRanges->m_fUnk48;
        break;
    case 1:
        fInner = g_pGruntData->m_pRanges->m_fUnk60;
        fOuter = g_pGruntData->m_pRanges->m_fUnk70;
        break;
    default:
        fInner = g_pGruntData->m_pRanges->m_fUnk10;
        fOuter = g_pGruntData->m_pRanges->m_fUnk20;
    }
    if (a_fDistance < 0.0f)
        return -1;
    TINT iResult;
    if (a_fDistance <= fInner * fInner) {
        if (a_fDistance >= fOuter * fOuter) {
            iResult = 6;
            if (ARandom::GetSingleton()->m_oRandom.GetInt(0x64) <= 0x3B)
                iResult = 7;
        } else {
            iResult = 7;
        }
    } else {
        iResult = 6;
    }
    ((ANTCharEntity *)m_pOwner)->SetWeapon(iResult);
    return iResult;
}

extern const TFLOAT g_fTwoPi;

void ASyndicateGruntBehaviour::GetUnstuck()
{
    AMotorComponent *pMotor = ((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor;
    if (pMotor->IsOnGround())
        return;

    TVector4 oVelocity;
    pMotor->GetVelocity(oVelocity);
    if (pMotor->GetPushTime() > 0.0f || oVelocity.y >= 0.0f || oVelocity.x != 0.0f || oVelocity.z != 0.0f)
        return;

    TVector4 oDir = ((ANTWorldEntity *)m_pOwner)->GetFacing();
    TINT iNumTries = 4;
    TFLOAT fTime = 0.5f;
    TFLOAT fRange = 1.0f;
    for (TINT i = 0; i < iNumTries; i++) {
        oDir.NormaliseXZ();
        TFLOAT fDistance = fRange;
        ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pOwner;
        if (ACollisionManager2::ms_pSingleton->CollideRaySolidFast(pEntity->m_vTranslation, oDir, fDistance,
                                                     pEntity->m_pCollision, TNULL, 0, -0xB1, 0x27) == 0) {
            pMotor->SetFacing(oDir);
            pMotor->Push(oDir * (fDistance / fTime), fTime, -15.0f);
            return;
        }
        oDir.RotateY(g_fTwoPi / iNumTries);
    }
}

TFLOAT ASyndicateGruntBehaviour::UnkStripped() { return -1.0f; }

AAITargetRegistry g_oSyndicateGruntTargets;

TClass ASyndicateGruntBehaviour::ms_oClass("ASyndicateGruntBehaviour", &AEnemyBehaviour::ms_oClass,
                                          ASyndicateGruntBehaviour::CreateTObject,
                                          ASyndicateGruntBehaviour::CreateTObjectInPlace,
                                          ASyndicateGruntBehaviour::InitialiseClass,
                                          ASyndicateGruntBehaviour::DeinitialiseClass, 0x10000,
                                          sizeof(ASyndicateGruntBehaviour), 16);

inline TFLOAT ASyndicateGruntBehaviour::GetPersonalSpaceFactor() { return 1.4f; }
