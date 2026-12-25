// Unit 0x7F1B73E4-0x7F1B9EFC: AAIBehaviour, the base of the game's AI
// behaviours. Its enemies, their pool and the timers are the ones of
// OpenToshi's AAIBehaviour; the pool is a T2ObjectPool<AAIBehaviourEnemy, 5>.
#include <new>
// Nothing here calls these, but the original's .rodata has their strings.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"

#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"
#include "game/AAINavigator.h"
#include "game/AAIMoveProbe.h"
#include "game/ARandom.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTCharEntity.h"
#include "game/AEnemyBoss.h"
#include "game/AAIEnemyNode.h"
#include "game/AGhostData.h"
#include "game/APlayerManager.h"
#include "game/AEntityHash.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitView.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/AEscortWaypointView.h"
#include "game/ACharacterSearchCallback.h"

extern const TFLOAT g_fFollowRadiusMin;

extern const TFLOAT g_fFollowRadiusMax;

extern const TINT g_iMaxInt;

TBOOL IsAttack(TINT a_iId) __asm__("IsAttack__Fi");

APlayerEntity *GetLeastFollowedPlayer(APlayerManager *a_pPlayers, TINT a_iUnk, TINT *a_piIndex, TINT a_iCandidate) __asm__("GetLeastFollowedPlayer__14APlayerManageriPii");

TINT GetClosestSlot(APlayerManager *a_pPlayers, TINT a_iIndex, TFLOAT *a_pPosition) __asm__("GetClosestSlot__14APlayerManageriRC8TVector4");

TFLOAT GetAngleDegrees(TVector4 &a_rvDirection) __asm__("GetAngleDegrees__FR8TVector4");

void GetDirectionFromAngle(TVector4 &a_rvOut, TFLOAT a_fUnk) __asm__("GetDirectionFromAngle__FR8TVector4f");

TBOOL HasLineOfSight(ANTWorldEntity *a_pOwner, const TVector4 &a_rvOut, ANTWorldEntity *a_pTarget, TFLOAT a_fUnk) __asm__("HasLineOfSight__FP14ANTWorldEntityRC8TVector4T0f");

ANTWorldEntity *GetClosestPlayer(APlayerManager *a_pPlayers, const TVector4 &a_rvPosition, TINT a_iUnk) __asm__("GetClosestPlayer__14APlayerManagerRC8TVector4i");

ACollisionRayHit *CollideRaySolidFast(void *a_pWorld, TVector4 *a_pOld, TVector4 *a_pDirection, TFLOAT *a_pMagnitude,
                                TINT a_iUnk, void *a_pCallback, TINT a_iFlags1, TINT a_iFlags2,
                                TINT a_iUnk9);

TDEFINE_CLASS(AAIBehaviour, ANTEntityComponent, 0x10000, 16);

// The class's inline functions. They are here, before the functions that use the
// enemy pool, because their copies come out ahead of the pool's (in the order
// the bodies are first compiled).
inline void AAIBehaviour::OnScheduleStarted(TINT a_iUnk) {}

inline void AAIBehaviour::SetPathNode(ANTWorldEntity *a_pEntity) { m_pNextEscortTarget = a_pEntity; }

inline ANTWorldEntity *AAIBehaviour::GetPathNode() { return m_pNextEscortTarget; }

inline TFLOAT AAIBehaviour::GetSightRange() { return 5.0f; }

inline TBOOL AAIBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2) { return TFALSE; }

inline TBOOL AAIBehaviour::HandleTaskEnd(TINT a_iSchedule, TINT a_iTask, TBOOL a_bFailed) { return TFALSE; }

inline TINT AAIBehaviour::Unk7F1B9C30(ANTWorldEntity *a_pEntity) { return 0; }

inline TFLOAT AAIBehaviour::GetThreatWeight(ANTWorldEntity *a_pEnemy) { return 1.0f; }

inline TFLOAT AAIBehaviour::GetCombatFollowDistance() { return 2.5f; }

inline TFLOAT AAIBehaviour::GetFollowDistance() { return 1.3f; }

inline void *AAIBehaviour::GetLOSCollisionFunctor() { return TNULL; }

inline void AAIBehaviour::SetSelectedEnemy(AAIEnemyNode *a_pTarget) { m_pSelectedEnemy = a_pTarget; }

inline AAIEnemyNode *AAIBehaviour::ChooseEnemy() { return (AAIEnemyNode *)FindBestEnemy(); }

inline TBOOL AAIBehaviour::NeedsNewEnemy()
{
    TBOOL bResult = TFALSE;
    if ((m_pSelectedEnemy == TNULL || IsTargetValid(m_pSelectedEnemy->m_pEnemy) == 0) && !m_oEnemies.IsEmpty())
        bResult = TTRUE;
    return bResult;
}

// How the enemy list is really declared: its Push is T2SortedList's (a loop
// written out here doesn't match).
typedef T2SortedList<AAIEnemyNode, T2DList<AAIEnemyNode>, AAIBehaviourEnemy::SortResults> AAIBehaviourEnemyList;

AAIBehaviour::AAIBehaviour()
    : m_fThinkDelay(0.0f), m_fMemoryTime(0.0f), m_pSelectedEnemy(TNULL), m_pNextEscortTarget(TNULL), m_fNearDistance(2.0f), m_fFarDistance(6.0f),
      m_iFollowSlot(-1), m_fAttackedTimer(0.0f), m_fAlertTime(0.0f)
{
}

AAIBehaviour::~AAIBehaviour()
{
    while (m_oEnemies.IsEmpty() == 0) {
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)m_oEnemies.Back();
        pEnemy->Remove();
        m_oEnemyPool.Delete(pEnemy);
    }
}

void AAIBehaviour::MarkAttacked(TFLOAT a_fTime)
{
    m_oFlags20.Set(2, TTRUE);
    this->m_fAttackedTimer = TMath::Max(this->m_fAttackedTimer, a_fTime);
}

void AAIBehaviour::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fThinkDelay > 0.0f)
        m_fThinkDelay -= a_fDeltaTime;
    TFLOAT fTime = m_fMemoryTime + a_fDeltaTime;
    m_fMemoryTime = fTime;
    if (fTime >= 0.5f) {
        UpdateMemory(fTime);
        m_fMemoryTime = 0.0f;
    }
    if (m_oFlags20.IsSet(2)) {
        m_fAttackedTimer -= a_fDeltaTime;
        if (m_fAttackedTimer <= 0.0f)
            m_oFlags20.m_Values[0] &= ~4;
    }
    if (m_oFlags1C.IsSet(4)) {
        m_fAlertTime -= a_fDeltaTime;
        if (m_fAlertTime <= 0.0f)
            m_oFlags1C.m_Values[0] &= ~0x10;
    }
}

void AAIBehaviour::OnScheduleFinished(TINT a_iUnk, void *a_pUnk)
{
    if (a_pUnk != TNULL)
        m_fThinkDelay = 0.1f;
}

TBOOL AAIBehaviour::CheckLure() { return TFALSE; }

void AAIBehaviour::SelectSchedule()
{
    if (m_fThinkDelay <= 0.0f)
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(0);
}

TVector4 AAIBehaviour::GetWanderPosition(TFLOAT a_fDeltaTime)
{
    TVector4 vOut;
    ((ANTWorldEntity *)m_pOwner)->GetPosition(vOut);
    vOut.x += ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(-a_fDeltaTime, a_fDeltaTime);
    vOut.z += ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(-a_fDeltaTime, a_fDeltaTime);
    return vOut;
}

// Claims the slot a_iIndex around player a_iPlayer for a_pOwner, or a free
// one; a_rDirection gets its direction. Returns the slot, -1 when all are
// taken. (The name is a guess; written out, the call doesn't keep the
// direction's address in a register as the original does.)
static inline TINT ClaimSlot(APlayerManager *a_pPlayers, TINT a_iPlayer, TVector4 &a_rDirection, TINT a_iIndex,
                             void *a_pOwner, TFLOAT a_fTime)
{
    return a_pPlayers->m_aAttackSlots[a_iPlayer].TakeSlot(&a_rDirection, a_iIndex, a_pOwner, a_fTime);
}

TVector4 AAIBehaviour::GetFollowPosition(APlayerEntity **a_ppPlayer, TFLOAT *a_pfDistance)
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    TINT iCandidate = g_iMaxInt;
    if (m_iFollowSlot != -1) {
        iCandidate = pPlayers->m_aAttackSlots[m_iFollowSlot].GetNumTaken();
        if (iCandidate <= 1)
            iCandidate = 0;
    }
    TINT iFound = 0;
    APlayerEntity *pPlayer = GetLeastFollowedPlayer(pPlayers, 1, &iFound, iCandidate);
    if (pPlayer == TNULL) {
        TINT iLast = m_iFollowSlot;
        if (iLast <= 3)
            pPlayer = pPlayers->m_apPlayers[iLast];
        iFound = iLast;
        if (!((ANTCharEntity *)pPlayer)->IsPlayerControlled())
            pPlayer = GetLeastFollowedPlayer(pPlayers, 1, &iFound, g_iMaxInt);
    }
    if (m_iFollowSlot != -1)
        pPlayers->m_aAttackSlots[m_iFollowSlot].ReleaseOwner(m_pOwner);

    if (pPlayer != TNULL) {
        TINT iRange = GetClosestSlot(pPlayers, iFound, &((ANTWorldEntity *)m_pOwner)->m_vTranslation.x);
        TFLOAT fRadius = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(g_fFollowRadiusMin, g_fFollowRadiusMax);
        TVector4 vDir;
        if (ClaimSlot(pPlayers, iFound, vDir, iRange, m_pOwner, fRadius) != -1) {
            m_iFollowSlot = iFound;
            if (a_ppPlayer != TNULL)
                *a_ppPlayer = pPlayers->GetPlayer(iFound);
            TMatrix44 oMatrix = ((ANTWorldEntity *)pPlayer)->GetTransform();
            TMatrix44::RotateVector(vDir, oMatrix, vDir);
            if (a_pfDistance != TNULL) {
                vDir.Normalise();
                vDir *= *a_pfDistance;
                return ((ANTWorldEntity *)pPlayer)->m_vTranslation + vDir;
            }
            if (m_oEnemies.IsEmpty() == 0)
                return ((ANTWorldEntity *)pPlayer)->GetTranslation() + vDir * GetCombatFollowDistance();
            return ((ANTWorldEntity *)pPlayer)->GetTranslation() + vDir * GetFollowDistance();
        }
    }
    if (a_ppPlayer != TNULL)
        *a_ppPlayer = TNULL;
    m_iFollowSlot = -1;
    return ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
}

TBOOL AAIBehaviour::GetPositionBesideEnemy(TVector4 *a_pOut)
{
    TVector4 vOffset;
    if (m_oEnemies.IsEmpty() != 0)
        return TFALSE;
    ANTWorldEntity *pTarget = (ANTWorldEntity *)GetSelectedEnemy();
    if (pTarget == TNULL)
        return TFALSE;
    TFLOAT fMin, fMax;
    GetAttackRange(&fMin, &fMax);
    TFLOAT fDistance = (fMax - fMin) * 0.15f + fMin;
    vOffset = pTarget->GetFacing();
    pTarget->GetPosition(*a_pOut);
    vOffset.NormaliseXZ();
    vOffset.Multiply(fDistance);
    vOffset.RotateY(ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(-g_fPi, g_fPi));
    *a_pOut -= vOffset;
    return TTRUE;
}

TBOOL AAIBehaviour::GetAttackRange(TFLOAT *a_pfMin, TFLOAT *a_pfMax)
{
    *a_pfMin = 0.7f;
    *a_pfMax = 1.0f;
    return TTRUE;
}

TBOOL AAIBehaviour::GetEnemyPosition(TVector4 *a_pOut)
{
    if (!m_oEnemies.IsEmpty() && GetSelectedEnemy() != TNULL) {
        *a_pOut = ((ANTWorldEntity *)GetSelectedEnemy())->m_vTranslation;
        return TTRUE;
    }
    return TFALSE;
}

// Gives the search callback its owner (the original passes the callback's
// address around: a constructor or a setter; the name is a guess).
inline TBOOL ACharacterSearchCallback::Accept(ANTWorldEntity *a_pEntity)
{
    if (m_pOwner == (void *)a_pEntity || !a_pEntity->IsCharacter())
        return TFALSE;
    return TTRUE;
}

static inline void SetOwner(ACharacterSearchCallback &a_rCallback, void *a_pOwner)
{
    a_rCallback.m_pOwner = a_pOwner;
}

void AAIBehaviour::UpdateEnvironment()
{
    ANTWorldEntity *pNear = GetClosestPlayer(APlayerManager::ms_pSingleton, ((ANTWorldEntity *)m_pOwner)->m_vTranslation, 1);
    if (pNear != TNULL) {
        TFLOAT fDistSq = TVector4::DistanceSq(pNear->m_vTranslation, ((ANTWorldEntity *)m_pOwner)->m_vTranslation);
        m_oFlags1C.SetBit(0, fDistSq <= m_fNearDistance * m_fNearDistance);
        m_oFlags1C.SetBit(1, fDistSq > m_fFarDistance * m_fFarDistance);
    } else {
        m_oFlags1C.SetBit(0, TFALSE);
        m_oFlags1C.SetBit(1, TFALSE);
    }
    ACharacterSearchCallback oCallback;
    ::SetOwner(oCallback, m_pOwner);
    TUINT32 uiCount;
    const TVector4 &rPosition = ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
    AEntityHash *pHash = AEntityHash::ms_pSingleton;
    TFLOAT fRange = GetSightRange();
    AEntityHashResult *pResults = pHash->FindInRadius(&rPosition, fRange, &uiCount, &oCallback, 0, 0x1F4, 0);
    TFLOAT fRangeSq = GetSightRange();
    fRangeSq *= fRangeSq;
    for (TUINT32 i = 0; i < uiCount; i++) {
        const TVector4 &rOwnPosition = ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
        if (TVector4::DistanceSqXZ(pResults[i].m_pEntity->m_vTranslation, rOwnPosition) > fRangeSq)
            continue;
        if (pResults[i].m_pEntity->IsA(&AEnemyBoss::ms_oClass) &&
            pResults[i].m_pEntity->IsDead() == 0) {
            m_oFlags1C.Set(4, TTRUE);
            m_fAlertTime = 5.0f;
        }
        if (pResults[i].m_pEntity->IsVisible() != 0) {
            if (Unk7F1B9C30(pResults[i].m_pEntity) != 0)
                break;
            if (IsEnemy((ANTCharEntity *)pResults[i].m_pEntity) == 0 &&
                IsTargetValid((ANTCharEntity *)pResults[i].m_pEntity) != 0 &&
                IsInEnemyList(pResults[i].m_pEntity) == 0)
                AddEnemy(pResults[i].m_pEntity);
        }
    }
    UpdateMemory(m_fMemoryTime);
    m_fMemoryTime = 0.0f;
}

void AAIBehaviour::StartAlert()
{
    m_oFlags1C.Set(4, TTRUE);
    this->m_fAlertTime = 10.0f;
}

TINT AAIBehaviour::IsTargetValid(ANTCharEntity *a_pEntity) { return 0; }

TBOOL AAIBehaviour::IsInEnemyList(ANTWorldEntity *a_pEntity)
{
    T2DList<AAIEnemyNode>::Iterator it = m_oEnemies.Begin();
    T2DList<AAIEnemyNode>::Iterator itEnd = m_oEnemies.End();
    for (; it != itEnd; ++it) {
        if (((AAIBehaviourEnemy *)(AAIEnemyNode *)it)->m_pEnemy == a_pEntity)
            return TTRUE;
    }
    return TFALSE;
}

void AAIBehaviour::AddEnemy(ANTWorldEntity *a_pEntity)
{
    AAIBehaviourEnemy *pEnemy = TNULL;
    if (m_oEnemies.Size() == 5) {
        pEnemy = (AAIBehaviourEnemy *)m_oEnemies.Back();
        pEnemy->Remove();
    } else {
        pEnemy = m_oEnemyPool.New<AAIBehaviourEnemy>();
    }
    pEnemy->m_pEnemy = a_pEntity;
    pEnemy->m_fLostTime = 0.0f;
    pEnemy->m_fDistanceSq = TVector4::DistanceSq(((ANTWorldEntity *)m_pOwner)->m_vTranslation, a_pEntity->m_vTranslation);
    pEnemy->m_fThreatRating = 0.0f;

    ((AAIBehaviourEnemyList &)m_oEnemies).Push((AAIEnemyNode *)pEnemy);
}

TBOOL AAIBehaviour::StepAside(const TVector4 &a_rDirection, TFLOAT a_fRadius)
{
    if (m_iEnabled == 0 || m_oFlags20.IsSet(1))
        return TFALSE;
    AAISchedule *pSchedule = ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>();
    if (pSchedule->m_iRunning != 0 && !pSchedule->CanScheduleInterrupt(3))
        return TFALSE;
    m_oFlags20.Set(1, TTRUE);
    AAINavigator *pNavigator = ((ANTWorldEntity *)m_pOwner)->FindComponent<AAINavigator>();
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pOwner;
    AAIMoveProbe *pProbe = pOwner->m_oComponents.m_pMoveProbe;
    TVector4 vTarget;
    TVector4 vGoal = pOwner->m_vTranslation + a_rDirection;
    bool bFound = false;
    switch (pProbe->CheckGroundMove(pOwner->m_vTranslation, vGoal, 1)) {
    case 0:
    case 1:
    case 2:
        if (TVector4::DistanceSq(pOwner->m_vTranslation, vGoal) < a_fRadius * a_fRadius)
            break;
    case 5:
        vTarget = vGoal;
        bFound = true;
        break;
    case 3:
    case 4:
        break;
    }
    if (bFound && pNavigator->BuildPath(vTarget, TNULL, 0.01f, 0) == 0) {
        bool bStarted = pSchedule->StartSchedule(3);
        bFound = bStarted & 1;
    } else
        bFound = false;
    m_oFlags20.SetBit(1, TFALSE);
    return bFound;
}

TBOOL AAIBehaviour::Unk7F1B889C() { return TTRUE; }

TBOOL AAIBehaviour::OnMoveBlocked(TINT a_iMoveResult) { return TFALSE; }

void AAIBehaviour::HandleMessage(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)
{
    if (IsAttack(a_iId) && a_iId != 4 && a_iId != 5) {
        if (((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->CanScheduleInterrupt(4))
            ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(4);
    }
}

void AAIBehaviour::UpdateMemory(TFLOAT a_fDeltaTime)
{
    T2DList<AAIEnemyNode>::Iterator it = m_oEnemies.Begin();
    ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;
    TVector4 vEye = ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
    vEye.y -= ((ANTWorldEntity *)m_pOwner)->GetHalfSize()->y;
    ACollisionObject *pIgnore = ((ANTWorldEntity *)m_pOwner)->m_pCollision;
    TVector4 vDir;
    TVector4 vTarget;
    AAIEnemyList oSorted;

    while (it != m_oEnemies.End()) {
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)(AAIEnemyNode *)it;
        ++it;
        if (pEnemy->m_pEnemy->IsDead() != 0 || pEnemy->m_pEnemy->IsVisible() == 0 ||
            IsEnemy((ANTCharEntity *)pEnemy->m_pEnemy) != 0) {
            pEnemy->Remove();
            m_oEnemyPool.Delete(pEnemy);
            if (m_pSelectedEnemy == (AAIEnemyNode *)pEnemy)
                SetSelectedEnemy(TNULL);
            continue;
        }
        vTarget = pEnemy->m_pEnemy->m_vTranslation;
        vTarget.y -= pEnemy->m_pEnemy->GetHalfSize()->y;
        vDir = vTarget - vEye;
        TFLOAT fRange = vDir.Magnitude();
        vDir.Divide(fRange);
        ACollisionObject *pHit = pWorld->CollideRaySolidFast(vEye, vDir, fRange, pIgnore, GetLOSCollisionFunctor(), 0, -0xB1, 0x27);
        if (fRange > GetSightRange() || (pHit != TNULL && pHit->m_pOwner != pEnemy->m_pEnemy)) {
            pEnemy->m_fLostTime += a_fDeltaTime;
            if (pEnemy->m_fLostTime > 10.0f) {
                pEnemy->Remove();
                m_oEnemyPool.Delete(pEnemy);
                if (m_pSelectedEnemy == (AAIEnemyNode *)pEnemy)
                    SetSelectedEnemy(TNULL);
                continue;
            }
        } else {
            pEnemy->m_fLostTime = 0.0f;
        }
        pEnemy->Remove();
        ((AAIBehaviourEnemyList &)oSorted).Push((AAIEnemyNode *)pEnemy);
    }

    T2DList<AAIEnemyNode>::Iterator itEnemy = oSorted.Begin();
    T2DList<AAIEnemyNode>::Iterator itEnd = oSorted.End();
    TFLOAT fMax = 0.0f;
    for (; itEnemy != itEnd; ++itEnemy) {
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)(AAIEnemyNode *)itEnemy;
        pEnemy->m_fDistanceSq = TVector4::DistanceSq(((ANTWorldEntity *)m_pOwner)->m_vTranslation,
                                                     pEnemy->m_pEnemy->m_vTranslation);
        if (((AAIBehaviourEnemy *)(AAIEnemyNode *)itEnemy)->m_fDistanceSq > fMax)
            fMax = ((AAIBehaviourEnemy *)(AAIEnemyNode *)itEnemy)->m_fDistanceSq;
    }
    itEnemy = oSorted.Begin();
    itEnd = oSorted.End();
    TFLOAT fScale = 1.0f / fMax;
    for (; itEnemy != itEnd; ++itEnemy) {
        ((AAIBehaviourEnemy *)(AAIEnemyNode *)itEnemy)->m_fThreatRating =
            TMath::Max(0.0f, 1.0f - ((AAIBehaviourEnemy *)(AAIEnemyNode *)itEnemy)->m_fDistanceSq * fScale);
        TFLOAT fWeight = GetThreatWeight(((AAIBehaviourEnemy *)(AAIEnemyNode *)itEnemy)->m_pEnemy);
        ((AAIBehaviourEnemy *)(AAIEnemyNode *)itEnemy)->m_fThreatRating *= fWeight;
    }

    while (!oSorted.IsEmpty())
        ((AAIBehaviourEnemyList &)m_oEnemies).Push(oSorted.PopBack());

    m_oFlags20.SetBit(0, TFALSE);
    for (it = m_oEnemies.Begin(); it != m_oEnemies.End(); ++it) {
        if (((AAIBehaviourEnemy *)(AAIEnemyNode *)it)->m_fLostTime <= 20.0f)
            m_oFlags20.Set(0, TTRUE);
    }
    m_oFlags1C.SetBit(5, !m_oEnemies.IsEmpty());
    if (NeedsNewEnemy())
        SetSelectedEnemy(ChooseEnemy());
}

TINT AAIBehaviour::IsEnemy(ANTCharEntity *a_pEntity)
{
    ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
    if (a_pEntity->GetPhasedOut() == (void *)1 && pOwner->GetPhasedOut() == 0) {
        if (!m_oFlags1C.IsSet(4))
            return 1;
    }
    return 0;
}

T2GenericDList::Node *AAIBehaviour::FindBestEnemy()
{
    TFLOAT fMin = g_fMaxFloat;
    AAIEnemyNode *pBest = TNULL;
    T2DList<AAIEnemyNode>::Iterator it = m_oEnemies.Begin();
    T2DList<AAIEnemyNode>::Iterator itEnd = m_oEnemies.End();
    for (; it != itEnd; ++it) {
        TFLOAT fDist = TVector4::DistanceSq(((ANTWorldEntity *)m_pOwner)->m_vTranslation,
                                            ((AAIBehaviourEnemy *)(AAIEnemyNode *)it)->m_pEnemy->m_vTranslation);
        if (fDist < fMin) {
            pBest = it;
            fMin = fDist;
        }
    }
    return pBest;
}

void *AAIBehaviour::GetSelectedEnemy()
{
    if (m_pSelectedEnemy != TNULL)
        return m_pSelectedEnemy->m_pEnemy;
    return TNULL;
}

// TTRUE when the squared distance a_fDistSq lies within slot 25's range
// (with a 0.5 margin). The int argument is not read here.
TBOOL AAIBehaviour::IsInAttackRange(TINT a_iUnk, TFLOAT a_fDistSq)
{
    TFLOAT fMin, fMax;
    GetAttackRange(&fMin, &fMax);
    TBOOL bInRange = TFALSE;
    if (a_fDistSq - 0.5f <= fMax * fMax)
        bInRange = a_fDistSq + 0.5f >= fMin * fMin;
    return bInRange;
}

TVector4 AAIBehaviour::GetPathNodePosition()
{
    if (m_pNextEscortTarget == TNULL)
        return TVector4::VEC_ZERO;
    return m_pNextEscortTarget->m_vTranslation;
}

void AAIBehaviour::AdvancePathNode()
{
    if (m_pNextEscortTarget != TNULL)
        m_pNextEscortTarget = static_cast<AEscortWaypointView *>(m_pNextEscortTarget)->m_pNextWaypoint;
}

void AAIBehaviour::ResetComponent()
{
    while (m_oEnemies.IsEmpty() == 0) {
        AAIBehaviourEnemy *pEnemy = (AAIBehaviourEnemy *)m_oEnemies.Back();
        pEnemy->Remove();
        m_oEnemyPool.Delete(pEnemy);
    }
    m_oFlags20.Clear();
    m_oFlags1C.Clear();
    SetSelectedEnemy(TNULL);
    m_fThinkDelay = 0.3f;
}

void AAIBehaviour::GetApproachPosition(const TVector4 &a_rvTarget, TVector4 &a_rOut, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TFLOAT fMin, fMax;
    GetAttackRange(&fMin, &fMax);
    fMin += a_fUnk2;
    fMax += a_fUnk2;
    TVector4 vDir;
    GetDirectionFromAngle(vDir, a_fUnk1);
    TVector4 vStart;
    if (fMin > 0.0f)
        vStart = a_rvTarget + vDir * fMin;
    else
        vStart = a_rvTarget;
    TFLOAT fAlong = TMath::DistanceAlongSegment(((ANTWorldEntity *)m_pOwner)->m_vTranslation, vStart,
                                                a_rvTarget + vDir * fMax);
    a_rOut = vStart + vDir * fAlong;
}

TBOOL AAIBehaviour::GetPositionNearEnemy(TVector4 *a_pOut)
{
    if (m_oEnemies.IsEmpty() == TFALSE) {
        ANTWorldEntity *pTarget = (ANTWorldEntity *)GetSelectedEnemy();
        if (pTarget != TNULL) {
            TVector4 *pSize = pTarget->GetHalfSize();
            TFLOAT fDistance = TMath::Max(pSize->x, pSize->z) * 1.05f;
            TVector4 vDir = ((ANTWorldEntity *)m_pOwner)->m_vTranslation - pTarget->m_vTranslation;
            vDir.NormaliseXZ();
            GetApproachPosition(pTarget->m_vTranslation, *a_pOut, GetAngleDegrees(vDir), fDistance);
            a_pOut->y -= ((ANTWorldEntity *)m_pOwner)->GetEyeHeight();
            if (HasLineOfSight((ANTWorldEntity *)m_pOwner, *a_pOut, pTarget, 0.1f))
                return TTRUE;

            vDir.NormaliseXZ();
            TFLOAT fAngle = GetAngleDegrees(vDir);
            fAngle += ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(-60.0f, 60.0f);
            if (fAngle < 0.0f)
                fAngle += 360.0f;
            if (fAngle > 360.0f)
                fAngle -= 360.0f;
            GetApproachPosition(pTarget->m_vTranslation, *a_pOut, fAngle, fDistance);
            a_pOut->y -= ((ANTWorldEntity *)m_pOwner)->GetEyeHeight();
            if (HasLineOfSight((ANTWorldEntity *)m_pOwner, *a_pOut, pTarget, 0.1f))
                return TTRUE;
        }
    }
    return TFALSE;
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AAIBehaviour_StrippedConstant()
{
    return -1.0f;
}
