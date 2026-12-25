// Unit 0x7F0C0B18-0x7F0C3678: AEnemyBehaviour (include/game/AEnemyBehaviour.h),
// the parent of the enemy behaviours, and its line-of-sight collision
// callback.

#include <new>
#include "game/APatrick.h"
#include "toshi/TTextureFactory.h"
#include "game/AEnemyBehaviour.h"
#include "game/AEnemy.h"
#include "game/AEnemyBoss.h"
#include "game/AEnemySchedule.h"
#include "game/AFriendEntity.h"
#include "game/APlayerEntity.h"
#include "game/AAINavigator.h"
#include "game/AGndMotorComponent.h"
#include "game/ANTWorldEntity.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionFunctor.h"
#include "game/ACollisionManager2.h"
#include "game/AGameplayData.h"
#include "game/APlayerManager.h"
#include "game/AGlowManagerView.h"

// The player index an event id belongs to (GetAttackPlayer), and the hit kind
// the entity's slot 98 takes (GetAttackKnockback).
TINT GetAttackPlayer(TINT a_iId) __asm__("GetAttackPlayer__Fi");
TINT GetAttackKnockback(TINT a_iId) __asm__("GetAttackKnockback__Fi");
// Functions of the players object (APlayerManager::ms_pSingleton) not in APlayerManager.h.
TBOOL IsAnyInChains(APlayerManager *a_pPlayers) __asm__("IsAnyInChains__14APlayerManager");
TBOOL AreAllControlledDead(APlayerManager *a_pPlayers) __asm__("AreAllControlledDead__14APlayerManager");
TBOOL IsOnlyDannyPossessing(APlayerManager *a_pPlayers) __asm__("IsOnlyDannyPossessing__14APlayerManager");

extern TINT g_iFriendlyFireOff __asm__("g_iFriendlyFireOff");
extern TFLOAT g_fRecentAttackTime __asm__("g_fRecentAttackTime");
extern const TFLOAT g_fProbeSkin __asm__("g_fProbeSkin");
extern const TFLOAT g_fPi __asm__("g_fPi");

AEnemyLOSCollisionFunctor *AEnemyBehaviour::ms_pLOSCallback;

TClass *AEnemyBehaviour::GetClass() const { return &ms_oClass; }
TObject *AEnemyBehaviour::CreateTObject() { return new AEnemyBehaviour(); }
TObject *AEnemyBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AEnemyBehaviour(); }

void AEnemyBehaviour::InitialiseClass()
{
    ms_pLOSCallback = new AEnemyLOSCollisionFunctor();
}

void AEnemyBehaviour::DeinitialiseClass()
{
    if (ms_pLOSCallback != TNULL)
        delete ms_pLOSCallback;
}

AEnemyBehaviour::AEnemyBehaviour() : m_fReselectTime(0.0f), m_iNumTasks(0) {}

void AEnemyBehaviour::Tick(TFLOAT a_fDeltaTime)
{
    AAIBehaviour::Tick(a_fDeltaTime);
    m_fReselectTime -= a_fDeltaTime;
}

TINT AEnemyBehaviour::IsEnemy(ANTCharEntity *a_pEntity)
{
    // The original xors the loaded word with 1 (`!` of a bool): ANTCharEntity's
    // 0x2B4 is probably a bool (4 bytes with this compiler).
    if (a_pEntity->IsA(&AEnemy::ms_oClass))
        return !*(bool *)&static_cast<AEnemy *>(a_pEntity)->m_iPossessed;
    if (a_pEntity->IsA(&APlayerEntity::ms_oClass)) {
        if (IsAnyInChains(APlayerManager::ms_pSingleton)) {
            bool bUnk = static_cast<APlayerEntity *>(a_pEntity)->m_pChains;
            return !bUnk;
        }
        if (a_pEntity->IsPlayerControlled()) {
            if (GetOwner()->IsA(&AEnemyBoss::ms_oClass))
                return a_pEntity->IsDead();
            return a_pEntity->IsDead();
        }
        if (g_iFriendlyFireOff == 0) {
            if (!GetOwner()->IsA(&AEnemyBoss::ms_oClass)) {
                TBOOL bFlag = IsBehaviourFlagSet(4);
                if (bFlag)
                    return a_pEntity->IsDead();
                if ((a_pEntity->IsAttacking() == 0 || a_pEntity->m_fTimeSinceAttack > g_fRecentAttackTime) &&
                    a_pEntity->IsDead() == 0)
                    goto players;
                goto friends;
            }
        players:
            TBOOL bResult = TFALSE;
            if (!AreAllControlledDead(APlayerManager::ms_pSingleton))
                bResult = IsOnlyDannyPossessing(APlayerManager::ms_pSingleton) == 0;
            return bResult;
        }
        if (a_pEntity->IsDead() == 0)
            return 0;
    }
friends:
    if (a_pEntity->IsA(&AFriendEntity::ms_oClass))
        return static_cast<AFriendEntity *>(a_pEntity)->IsIgnoredByEnemies() == 0;
    return AAIBehaviour::IsEnemy(a_pEntity);
}

AAIEnemyNode *AEnemyBehaviour::ChooseEnemy()
{
    AAIEnemyNode *pFriend = TNULL;
    AAIEnemyNode *pPlayer = TNULL;
    TFLOAT fPlayerDist = -1.0f;
    TFLOAT fFriendDist = fPlayerDist;
    TVector4 vPos = GetOwner()->m_vTranslation;
    void *pOwnerUnk = GetOwner()->GetPhasedOut();
    AAIEnemyList::Iterator it = m_oEnemies.Begin();
    for (; it != m_oEnemies.End(); it++) {
        ANTCharEntity *pChar = it->m_pEnemy;
        TObject &rObject = *pChar;
        void *pUnk = pChar->GetPhasedOut();
        if (pChar->IsDead() != 0)
            continue;
        if (pUnk != TNULL && pOwnerUnk == TNULL)
            continue;
        if (it->m_fTimeSinceSeen != 0.0f)
            continue;
        if (pChar->IsPlayerControlled() || rObject.IsA(&AFriendEntity::ms_oClass)) {
            TFLOAT fDist = TVector4::DistanceSq(vPos, it->m_pEnemy->m_vTranslation);
            if (fFriendDist == -1.0f || fDist < fFriendDist) {
                fFriendDist = fDist;
                pFriend = it;
            }
        } else {
            TFLOAT fDist = TVector4::DistanceSq(vPos, it->m_pEnemy->m_vTranslation);
            if (fPlayerDist == -1.0f || fDist < fPlayerDist) {
                pPlayer = it;
                fPlayerDist = fDist;
            }
        }
    }
    ResetReselectTime();
    TBOOL bFlag = IsBehaviourFlagSet(4);
    if (bFlag) {
        if (pPlayer != TNULL)
            return pPlayer;
        if (pFriend != TNULL)
            return pFriend;
    } else {
        if (pFriend != TNULL)
            return pFriend;
        if (pPlayer != TNULL)
            return pPlayer;
    }
    return TNULL;
}

TINT AEnemyBehaviour::IsTargetValid(ANTCharEntity *a_pEntity)
{
    if (a_pEntity->IsExactly(&APatrick::ms_oClass))
        return 0;
    if (a_pEntity->IsA(&APlayerEntity::ms_oClass) ||
        a_pEntity->IsA(&AFriendEntity::ms_oClass))
        return 1;
    if (a_pEntity->IsA(&AEnemy::ms_oClass))
        return static_cast<AEnemy *>(a_pEntity)->m_iPossessed;
    return 0;
}

AAIEnemyNode *AEnemyBehaviour::FindPlayerNode(TINT a_iId)
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    APlayerEntity *pPlayer = pPlayers->GetPlayer(GetAttackPlayer(a_iId));
    AAIEnemyList::Iterator it = m_oEnemies.Begin();
    AAIEnemyList::Iterator end = m_oEnemies.End();
    for (; it != end; ++it) {
        if (it->m_pEnemy == (ANTCharEntity *)pPlayer)
            return it;
    }
    return TNULL;
}

ANTCharEntity *AEnemyBehaviour::FindPlayerEntity(TINT a_iId)
{
    AAIEnemyNode *pNode = FindPlayerNode(a_iId);
    if (pNode != TNULL)
        return pNode->m_pEnemy;
    return TNULL;
}

// Whether the target (0xC4) is gone or no longer valid while the character
// list at 0x24 still has entries. Written as an inline function: with a
// local flag in NeedsNewEnemy instead, the two flags' registers are swapped.
inline TBOOL AEnemyBehaviour::NeedsNewTarget()
{
    TBOOL bResult = TFALSE;
    if ((m_pSelectedEnemy == TNULL || IsTargetValid(m_pSelectedEnemy->m_pEnemy) == 0) && !m_oEnemies.IsEmpty())
        bResult = TTRUE;
    return bResult;
}

TBOOL AEnemyBehaviour::NeedsNewEnemy()
{
    TBOOL bResult = TFALSE;
    if ((!m_oEnemies.IsEmpty() && GetSelectedEnemy() != TNULL && m_fReselectTime <= 0.0f) || NeedsNewTarget())
        bResult = TTRUE;
    return bResult;
}

TBOOL AEnemyBehaviour::FaceTarget(ANTWorldEntity *a_pTarget, TINT a_iUnk)
{
    if (a_pTarget == TNULL)
        return TFALSE;
    TVector4 vDir = a_pTarget->m_vTranslation - GetOwner()->m_vTranslation;
    vDir.NormaliseXZ();
    if (a_iUnk != 0) {
        GetOwner()->m_oComponents.m_pMotor->SetFacing(vDir);
        return TTRUE;
    }
    return GetOwner()->m_oComponents.m_pNavigator->FaceDirection(vDir) == 0;
}

TBOOL AEnemyBehaviour::FaceSelectedEnemy(TINT a_iUnk)
{
    return FaceTarget((ANTWorldEntity *)GetSelectedEnemy(), a_iUnk);
}

void AEnemyBehaviour::OnScheduleStarted(TINT a_iUnk)
{
    if (m_iNumTasks < m_aTasks.GetCapacity()) {
        m_aTasks[m_iNumTasks].m_iId = a_iUnk;
        m_aTasks[m_iNumTasks].m_iState = 0;
        m_iNumTasks++;
        return;
    }
    for (TINT i = 0; i < 4; i++) {
        m_aTasks[i].m_iId = m_aTasks[i + 1].m_iId;
        m_aTasks[i].m_iState = m_aTasks[i + 1].m_iState;
    }
    m_aTasks[m_iNumTasks - 1].m_iId = a_iUnk;
    m_aTasks[m_iNumTasks - 1].m_iState = 0;
}

void AEnemyBehaviour::OnScheduleFinished(TINT a_iUnk, void *a_pUnk)
{
    if (m_aTasks[m_iNumTasks - 1].m_iId == a_iUnk)
        m_aTasks[m_iNumTasks - 1].m_iState = (a_pUnk == TNULL) ? 1 : 2;
    AAIBehaviour::OnScheduleFinished(a_iUnk, a_pUnk);
}

void AEnemyBehaviour::ResetTaskHistory()
{
    if (((ANTWorldEntity *)m_pOwner)->FindComponent<AEnemySchedule>()->m_iRunning == 0) {
        for (TINT i = 0; i < 4; i++)
            m_aTasks[i].Reset();
        m_iNumTasks = 0;
    }
}

TINT AEnemyBehaviour::CountFinishedTasks(TINT a_iId, TINT *a_piOut)
{
    TINT iCount = 0;
    // Written through a_piOut; nothing changes it from -1.
    TINT iIndex = -1;
    for (TINT i = m_iNumTasks - 1; i >= 0; i--) {
        if (m_aTasks[i].m_iId == a_iId) {
            if (m_aTasks[i].m_iState == 1) {
                if (a_piOut != TNULL)
                    *a_piOut = iIndex;
                return iCount;
            }
            iCount++;
        }
    }
    if (a_piOut != TNULL)
        *a_piOut = iIndex;
    return iCount;
}

TFLOAT AEnemyBehaviour::GetBestEnemyDistanceSq()
{
    if (FindBestEnemy() != TNULL)
        return GetDistanceSqTo(((AAIEnemyNode *)FindBestEnemy())->m_pEnemy);
    return -1.0f;
}

TFLOAT AEnemyBehaviour::GetDistanceSqTo(ANTWorldEntity *a_pEntity)
{
    if (a_pEntity == TNULL)
        return -1.0f;
    TVector4 vPos = a_pEntity->m_vTranslation;
    return TVector4::DistanceSq(GetOwner()->m_vTranslation, a_pEntity->m_vTranslation);
}

TBOOL AEnemyBehaviour::IsWithinAttackRange(TFLOAT a_fUnk, ANTWorldEntity *a_pEntity)
{
    TFLOAT fDist;
    if (a_pEntity != TNULL)
        fDist = TVector4::DistanceSq(GetOwner()->m_vTranslation, a_pEntity->m_vTranslation);
    else
        fDist = GetSelectedEnemyDistanceSq();
    TFLOAT fMin, fMax;
    GetAttackRange(&fMin, &fMax);
    fMax *= a_fUnk;
    TBOOL bResult = TFALSE;
    if (fDist <= fMax * fMax)
        bResult = fDist >= fMin * fMin;
    return bResult;
}

void AEnemyBehaviour::HandleMessage(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)
{
    if (!GetEnemy()->TakesDamageFrom(a_iId))
        return;
    AEnemy *pEnemy = GetEnemy();
    if (TurnsToAttacker()) {
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
        APlayerEntity *pPlayer = pPlayers->GetPlayer(GetAttackPlayer(a_iId));
        if (pPlayer != TNULL) {
            TVector4 vDir = pPlayer->m_vTranslation - GetOwner()->m_vTranslation;
            vDir.y = 0.0f;
            vDir.NormaliseXZ();
            GetOwner()->m_oComponents.m_pNavigator->FaceDirection(vDir);
        }
    }
    AGlowManagerView::ms_pSingleton->StartStunRing(static_cast<ANTCharEntity *>(pEnemy));
    if (pEnemy->IsDead() == 1) {
        if (pEnemy->GetState() == 0x83)
            return;
        pEnemy->OnDeath();
        pEnemy->Die();
        if (OnHitFromPosition((TINT)a_pSender, a_iId, &a_rcUnk) != 1)
            SetSelectedEnemy(TNULL);
        return;
    }
    if (OnHitByAttack((TINT)a_pSender, a_iId, (TINT)&a_rcUnk) == 1)
        return;
    Unk7F0C3608((TINT)a_pSender, a_iId, (TINT)&a_rcUnk);
    if (&a_rcUnk != TNULL) {
        pEnemy->StartKnockback(GetAttackKnockback(a_iId), &(pEnemy->GetTranslation() - a_rcUnk));
    } else {
        ANTWorldEntity *pSender = (ANTWorldEntity *)((TUINT8 *)a_pSender - 0x18);
        if (pSender != TNULL)
            pEnemy->StartKnockback(GetAttackKnockback(a_iId), &(pEnemy->GetTranslation() - pSender->GetTranslation()));
    }
    if (g_iFriendlyFireOff == 1)
        SetSelectedEnemy(FindPlayerNode(a_iId));
    if ((TUINT)(a_iId - 8) > 5)
        OnAttackedByPlayer((TINT)a_pSender, a_iId, (TINT)&a_rcUnk);
}

TINT AEnemyBehaviour::OnHitByAttack(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    return GetEnemy()->Stun(a_iUnk1, a_iUnk2, a_iUnk3, 0);
}

TBOOL AEnemyBehaviour::OnHitFromPosition(TINT a_iUnk1, TINT a_iUnk2, const TVector4 *a_pUnk3)
{
    TVector4 vFrom(a_pUnk3->x, 0.0f, a_pUnk3->z, 1.0f);
    TVector4 vDir = GetOwner()->m_vTranslation - vFrom;
    vDir.Normalise();
    vDir.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind1 / AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind1);
    GetOwner()->m_oComponents.m_pMotor->Push(vDir, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind1, -15.0f);
    GetOwner()->m_oComponents.m_pMotor->SetSteeringEnabled(0);
    ((ANTWorldEntity *)m_pOwner)->FindComponent<AEnemySchedule>()->StartSchedule(0x10);
    return TTRUE;
}

TBOOL AEnemyBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0xF:
    case 0x1C:
    case 0x1F:
    case 0x20:
    case 0x21:
        GetOwner()->SetState(2, -1.0f);
        break;
    case 0x1A:
    case 0x1B:
    case 0x1D:
        GetOwner()->SetState(1, -1.0f);
        break;
    case 0x2A:
        GetOwner()->SetState(0, -1.0f);
        break;
    case 0x1E:
        GetOwner()->SetState(0x1B, -1.0f);
        break;
    case 0x10:
        GetOwner()->SetState(0x83, -1.0f);
        break;
    case 0x25:
        GetOwner()->SetState(0x1C, -1.0f);
        break;
    case 0x26:
        GetOwner()->SetState(0x1F, -1.0f);
        break;
    case 0x28:
        GetOwner()->SetState(0x1E, -1.0f);
        break;
    case 0x29:
        GetOwner()->SetState(0x20, -1.0f);
        break;
    default:
        return TFALSE;
    }
    return TTRUE;
}

TBOOL AEnemyBehaviour::GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2)
{
    ANTCharEntity *pOwner = GetOwner();
    TFLOAT fUnk;
    TINT iKind = pOwner->IsA(&AEnemy::ms_oClass) ? pOwner->m_iWeapon : -1;
    return GetPreferredRange(a_pf1, a_pf2, &fUnk, iKind);
}

TBOOL AEnemyBehaviour::GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk)
{
    *a_pf1 = 0.0f;
    *a_pf3 = 0.15f;
    return TFALSE;
}

TVector4 AEnemyBehaviour::GetPersonalSpace()
{
    TVector4 vResult = *GetOwner()->GetHalfSize();
    vResult.x *= GetPersonalSpaceFactor();
    vResult.z *= GetPersonalSpaceFactor();
    return vResult;
}

static inline TINT GetSideOffset(TINT a_iIndex)
{
    if (a_iIndex % 2 == 1)
        return (a_iIndex + 1) / 2;
    return -(a_iIndex / 2);
}

TBOOL AEnemyBehaviour::FindPointAroundTarget(TVector4 *a_pOut, TFLOAT a_fUnk, TINT a_iIndex, ANTWorldEntity *a_pTarget,
                                   TBOOL a_bUnk1, TBOOL a_bUnk2, TBOOL a_bUnk3)
{
    ANTWorldEntity *pTarget = (a_pTarget != TNULL) ? a_pTarget : (ANTWorldEntity *)GetSelectedEnemy();
    if (pTarget == TNULL)
        return TFALSE;
    TINT iCount = GetNumPointsAroundTarget();
    TFLOAT fDist;
    if (IsAtPreferredRange(pTarget, &fDist, a_fUnk)) {
        *a_pOut = GetOwner()->m_vTranslation;
        return TTRUE;
    }
    *a_pOut = GetGroundPosition(pTarget);
    TVector4 vDir = GetOwner()->m_vTranslation - *a_pOut;
    TVector4 vHit;
    TVector4 vTry;
    TVector4 vPoint;
    vDir.NormaliseXZ();
    vDir.Multiply(fDist);
    TFLOAT fAngle = g_fPi / ((TFLOAT)iCount * 0.5f);
    if (a_iIndex != -1)
        vDir.RotateY((TFLOAT)GetSideOffset(a_iIndex) * fAngle);
    TFLOAT fRayDist = 0.05f;
    TVector4 vUnk = GetPersonalSpace();
    AAINavigator *pNavigator = GetOwner()->m_oComponents.m_pNavigator;
    for (TINT i = 0; i < iCount; i++) {
        vTry = vDir;
        vTry.RotateY((TFLOAT)GetSideOffset(i) * fAngle);
        vPoint = *a_pOut + vTry;
        if (a_bUnk2 && !IsPointUsable(pTarget, &vPoint, &vUnk))
            continue;
        ACollisionObject *pHit;
        TINT iHit;
        if (a_bUnk3)
            pHit = (ACollisionObject *)ACollisionManager2::ms_pSingleton->CollideSweptAABB(
                vPoint, vUnk, TVector4::VEC_NEGY, &fRayDist, &vHit, 0.0f, &iHit, GetOwner()->m_pCollision, TNULL, 0,
                -0x93, 0x27);
        else
            pHit = TNULL;
        if (pHit == TNULL || (pHit->m_pOwner->IsA(&ANTWorldEntity::ms_oClass) && pHit->m_pOwner == pTarget)) {
            if (!a_bUnk1) {
                Unk7F0C2D54(a_pOut, &vPoint, 1, 0);
                *a_pOut = vPoint;
                return TTRUE;
            }
            if (pNavigator->BuildPath(vPoint, TNULL, 0.01f, TNULL) == 0) {
                Unk7F0C2D54(a_pOut, &vPoint, 1, 0);
                ResetReselectTime();
                *a_pOut = vPoint;
                return TTRUE;
            }
            Unk7F0C2D54(a_pOut, &vPoint, 0, 2);
            return TFALSE;
        }
        Unk7F0C2D54(a_pOut, &vPoint, 0, 0);
    }
    return TFALSE;
}

TBOOL AEnemyBehaviour::IsPointUsable(ANTWorldEntity *a_pTarget, TVector4 *a_pPoint, const TVector4 *a_pUnk)
{
    TFLOAT fDist = a_pUnk->y * 4.0f + (g_fProbeSkin + g_fProbeSkin);
    TFLOAT fDown = a_pUnk->y + a_pUnk->y;
    TVector4 vStart = *a_pPoint;
    vStart.y -= fDown;
    ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(vStart, TVector4::VEC_POSY, fDist,
                                                                  GetOwner()->m_pCollision, TNULL, 0, -0xB1, 0x27);
    if (pHit == TNULL || pHit->m_iOwnerKind != 0)
        return TFALSE;
    a_pPoint->y = vStart.y + fDist;
    TVector4 vFrom = *a_pPoint;
    vFrom.y -= GetOwner()->GetHalfSize()->y;
    TVector4 vTo = a_pTarget->GetTranslation();
    vTo.y -= a_pTarget->GetHalfSize()->y;
    TVector4 vDir = vTo - vFrom;
    TFLOAT fLength = vDir.Magnitude();
    vDir.Normalise();
    void *pFilter = GetOwner()->m_pCollision;
    ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;
    return pWorld->CollideRaySolidFast(vFrom, vDir, fLength, pFilter, GetLOSCollisionFunctor(), 0, -0xB1, 0x27) == TNULL;
}

TBOOL AEnemyBehaviour::IsAtPreferredRange(ANTWorldEntity *a_pTarget, TFLOAT *a_pfOut, TFLOAT a_fUnk)
{
    if (a_fUnk == -1.0f) {
        TFLOAT fMin, fMax, fT;
        if (GetPreferredRange(&fMin, &fMax, &fT, -1)) {
            if (IsWithinAttackRange(1.0f, a_pTarget))
                return TTRUE;
            *a_pfOut = (fMax - fMin) * fT + fMin;
        }
    } else {
        *a_pfOut = a_fUnk;
        m_fPreferredDistance = a_fUnk;
        if (GetDistanceSqTo(a_pTarget) < a_fUnk * a_fUnk)
            return TTRUE;
    }
    return TFALSE;
}

TVector4 AEnemyBehaviour::GetGroundPosition(ANTWorldEntity *a_pTarget)
{
    TVector4 vPos = a_pTarget->m_vTranslation;
    AMotorComponentView *pMotor = a_pTarget->m_oComponents.m_pMotor;
    TBOOL bOnGround = pMotor->IsOnGround();
    if (pMotor->IsA(&AGndMotorComponent::ms_oClass) && !bOnGround)
        bOnGround = a_pTarget->m_oComponents.m_pMotor->m_iMoveMode == 2;
    if (!bOnGround) {
        TFLOAT fDist = 6.0f;
        ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(vPos, TVector4::VEC_POSY, fDist,
                                                                      GetOwner()->m_pCollision, TNULL, 1, -0xB1, 0x27);
        if (pHit != TNULL && pHit->m_iOwnerKind == 0)
            vPos.y += fDist;
    }
    return vPos;
}

void AEnemyBehaviour::Unk7F0C2D54(TVector4 *a_pOut, const TVector4 *a_pPoint, TINT a_iUnk1, TINT a_iUnk2) {}

TBOOL AEnemyBehaviour::FindRetreatPoint(TVector4 *a_pOut, ANTWorldEntity *a_pTarget, TFLOAT a_fDist)
{
    if (a_pTarget == TNULL && (a_pTarget = (ANTWorldEntity *)GetSelectedEnemy()) == TNULL)
        return TFALSE;
    TVector4 vAway = GetOwner()->m_vTranslation - a_pTarget->m_vTranslation;
    vAway.NormaliseXZ();
    TVector4 vBack = vAway;
    vBack.Negate3(vBack); // the one-argument Negate3 schedules the copy differently
    vBack.NormaliseXZ();
    vAway.Multiply(a_fDist);
    TVector4 vGoal = GetOwner()->m_vTranslation + vAway;
    if (GetOwner()->m_oComponents.m_pNavigator->BuildPath(vGoal, TNULL, 0.01f, &vBack) == 0) {
        if (a_pOut != TNULL)
            *a_pOut = vGoal;
        return TTRUE;
    }
    return TFALSE;
}

void AEnemyBehaviour::OnLureStarted()
{
    ANTCharEntity *pOwner = GetOwner();
    GetEnemy()->SetLureStarted(TFALSE);
    if (pOwner->FindComponent<AEnemySchedule>()->StartSchedule(0x14) == 0)
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AEnemySchedule>()->StartSchedule(1);
}

void AEnemyBehaviour::OnLureEnded()
{
    GetEnemy()->SetLureEnded(TFALSE);
    if (((ANTWorldEntity *)m_pOwner)->FindComponent<AEnemySchedule>()->StartSchedule(0x15) == 0)
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AEnemySchedule>()->StartSchedule(1);
}

TBOOL AEnemyBehaviour::CheckLure()
{
    if (!GetOwner()->IsA(&AEnemy::ms_oClass))
        return TFALSE;
    if (GetEnemy()->HasLureStarted() == 1) {
        OnLureStarted();
        return TTRUE;
    }
    if (GetEnemy()->HasLureEnded() == 1) {
        OnLureEnded();
        return TTRUE;
    }
    return TFALSE;
}

TClass AEnemyBehaviour::ms_oClass("AEnemyBehaviour", &AAIBehaviour::ms_oClass, AEnemyBehaviour::CreateTObject,
                                  AEnemyBehaviour::CreateTObjectInPlace, AEnemyBehaviour::InitialiseClass,
                                  AEnemyBehaviour::DeinitialiseClass, 0x10000, sizeof(AEnemyBehaviour), 16);

inline TFLOAT AEnemyBehaviour::GetSelectedEnemyDistanceSq() { return GetDistanceSqTo((ANTWorldEntity *)GetSelectedEnemy()); }
inline TFLOAT AEnemyBehaviour::GetWantedDistanceSq() { return m_fPreferredDistance * m_fPreferredDistance; }
inline void AEnemyBehaviour::ResetReselectTime() { m_fReselectTime = 12.0f; }
inline TBOOL AEnemyBehaviour::TurnsToAttacker() { return TTRUE; }
inline TINT AEnemyBehaviour::GetNumPointsAroundTarget() { return 6; }
inline TFLOAT AEnemyBehaviour::GetPersonalSpaceFactor() { return 1.75f; }
inline void *AEnemyBehaviour::GetLOSCollisionFunctor() { return ms_pLOSCallback; }
inline TINT AEnemyBehaviour::Unk7F0C3608(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) { return 0; }
inline TINT AEnemyBehaviour::OnAttackedByPlayer(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) { return 0; }
inline void AEnemyBehaviour::SetSelectedEnemy(AAIEnemyNode *a_pTarget) { m_pSelectedEnemy = a_pTarget; }

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AEnemyBehaviour_StrippedConstant()
{
    return -1.0f;
}
