// Unit 0x7F0AFAF8-0x7F0B2868 (was game/Unk7F0AFAF8.cpp):
// APlayerBehaviour (include/game/APlayerBehaviour.h) and the target
// search object at +0x130 (include/game/ATeleportSearch.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ACollisionObject.h"
#include "game/APlayerBehaviourEnemyTable.h"
#include "game/AJackFenton.h"
#include "game/APlayerBehaviour.h"
#include "game/AAIBehaviour.h"
#include "game/ADoomsdayTrooper.h"
#include "game/AEnemy.h"
#include "game/AEnemyBoss.h"
#include "game/AGiantClam.h"
#include "game/AAIPathFinder.h"
#include "game/ATeleportBlockerFunctor.h"
#include "game/AAIBehaviour.h"
#include "game/AGndMotorComponent.h"
#include "game/AGhostGuard.h"
#include "game/APlayerSchedule.h"
#include "game/APlayerEntity.h"
#include "game/APlayerManager.h"

#include "game/AAITargetRegistry.h"
#include "game/AGhostData.h"
#include "game/AAIEnemyNode.h"

#include "game/APropDoor.h"
#include "game/APropSeesaw.h"
#include "game/APropTramp.h"
#include "game/ASyndicateGrunt.h"
#include "game/ATeleportBlocker.h"
#include "game/ARandom.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ACollisionManager2.h"
#include "game/ACameraController.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AAINetwork.h"
#include "game/AFreeCamera.h"
#include "game/AApplication.h"
#include "game/AGlowManagerView.h"
#include "game/AAINode.h"
#include "game/AKeyframedPair.h"
#include "toshi/T2DList.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include <string.h>


// FLT_MAX, in .sdata2 (another unit's constant).
extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");
// 0x7FFFFFFF, in .sdata2 (another unit's constant, next to FLT_MAX).
extern const TINT g_iMaxInt __asm__("g_iMaxInt");

// Functions of other units, named after their addresses.


TINT GetAttackDamage(TINT a_iId) __asm__("GetAttackDamage__Fi");
TBOOL IsEnemyAttack(TINT a_iId) __asm__("IsEnemyAttack__Fi");
TINT GetAttackKnockback(TINT a_iId) __asm__("GetAttackKnockback__Fi");
TINT GetHitEffectKind(TINT a_iId) __asm__("GetHitEffectKind__Fi");























TFLOAT DotProduct3(const TVector4 &a_rVec1, const TVector4 &a_rVec2) __asm__("DotProduct3__C8TVector4RC8TVector4");

// Globals read by this unit (sdata).
extern TINT *g_piPlayerAIParams __asm__("g_piPlayerAIParams");
extern TINT g_iAIAlwaysReady __asm__("g_iAIAlwaysReady");








extern TPString8 g_strFlashSparks __asm__("g_strFlashSparks");

// The 0x10-byte root of the player-target list, in this unit's .bss after
// ms_oClass (defined there, so it is constructed after the class).
extern AAITargetRegistry s_aAPlayerBehaviourList;

// The three enemy classes whose attributes modify the behaviour's speed,
// followed by the pointer to the matching values. The original's table has
// four words; only the first three are iterated over.
static const TFLOAT s_afAPlayerBehaviourValues[3] __asm__("s_afAPlayerBehaviourValues") = { 1.0f, 0.5f, 0.75f };
static const TAPlayerBehaviourEnemyTable s_oAPlayerBehaviourEnemyTable __asm__("s_oAPlayerBehaviourEnemyTable") = {
    { &AEnemyBoss::ms_oClass, &ASyndicateGrunt::ms_oClass, &AGhostGuard::ms_oClass },
    s_afAPlayerBehaviourValues,
};

TClass *APlayerBehaviour::GetClass() const { return &ms_oClass; }

// Constants this unit owns. The .sdata ones are defined here, in address
// order (the unreferenced ones too) and after GetClass, which names the
// unit's _GLOBAL_ functions; the .rodata ones are written as literals
// in the functions that use them.
TFLOAT s_fAPlayerBehaviourSpeed = 2.0f;
TFLOAT s_fAPlayerBehaviourBound = 2.0f;
TFLOAT s_fAPlayerBehaviourAccel = 3.0f;
// The classes slot 27 tests the entity against.
TClass *g_apTargetClasses[1] = { &AEnemy::ms_oClass };
TFLOAT s_fAPlayerBehaviourCloseRange = 1.2f;
// The most candidate nodes of the target search.
TINT g_iReturnMaxNodes = 100;
TFLOAT lbl_80195A74 = 0.5f;
TFLOAT lbl_80195A78 = 1.0f;
ATeleportSearch *g_pTeleportSearch __asm__("g_pTeleportSearch") = TNULL;
TFLOAT s_fAPlayerBehaviourSearchRange = 5.0f;
TFLOAT lbl_80195A84 = 40.0f;
TINT s_iAPlayerBehaviourMaxNodes = 20;
TINT lbl_80195A8C = 0;
TObject *APlayerBehaviour::CreateTObject() { return new APlayerBehaviour(); }
TObject *APlayerBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APlayerBehaviour(); }

TFLOAT APlayerBehaviour::GetThreatWeight(ANTWorldEntity *a_pEnemy)
{
    TFLOAT fResult = 1.0f;
    TINT i = 0;
    do {
        const TClass *pClass = s_oAPlayerBehaviourEnemyTable.m_aClasses[i];
        if (a_pEnemy->GetClass()->IsA(pClass)) {
            fResult = s_oAPlayerBehaviourEnemyTable.m_pValues[i];
            break;
        }
        i++;
    } while (i < 3);
    if (m_pCommandedTarget == a_pEnemy)
        return 99.0f;
    return fResult;
}

void APlayerBehaviour::InitialiseClass()
{
    s_aAPlayerBehaviourList.CreatePool();
}

void APlayerBehaviour::DeinitialiseClass()
{
    s_aAPlayerBehaviourList.DestroyPool();
}

APlayerBehaviour::APlayerBehaviour()
    : m_iUnkF0(0), m_vScriptedStart(TVector4::VEC_ZERO), m_vScriptedTarget(TVector4::VEC_ZERO), m_fReturnDelay(0.0f), m_iFollowRequested(0),
      m_pFollowedPlayer(TNULL), m_pCommandedTarget(TNULL)
{
    m_fNearDistance = 2.0f;
    TFLOAT fSpeed = m_fNearDistance;
    m_fFarDistance = GetSightRange() + fSpeed;
    TUtil::MemClear(m_afHelpCallTime, 0x10);
}

APlayerBehaviour::~APlayerBehaviour()
{
}

void APlayerBehaviour::OnScheduleStarted(TINT a_iUnk)
{
    if (a_iUnk == 0x70)
        ((ANTCharEntity *)m_pOwner)->m_fSpeedBoost = 0.5f;
}

void APlayerBehaviour::OnScheduleFinished(TINT a_iUnk, void *a_pUnk)
{
    ((ANTCharEntity *)m_pOwner)->m_fSpeedBoost = 0.0f;
    AAIBehaviour::OnScheduleFinished(a_iUnk, a_pUnk);
}

TINT APlayerBehaviour::CheckOffScreen()
{
    if (m_iUnkF0 != 0)
        return 0;
    ATeleportBlockerFunctor oFilter;
    oFilter.m_bBlocked = TFALSE;
    oFilter.m_iAllowsIntoArea = 1;
    oFilter.m_iAllowsOutOfArea = 0;
    ACollisionManager2::ms_pSingleton->CollideAABB(((ANTWorldEntity *)m_pOwner)->GetCentre(),
                                             ((ANTWorldEntity *)m_pOwner)->GetHalfSize(),
                                             ((ANTWorldEntity *)m_pOwner)->m_pCollision, &oFilter, 2, -0xB1, 0x27);
    if (oFilter.m_bBlocked)
        return 0;
    if (((ANTWorldEntity *)m_pOwner)->TestEntityBits(0x10) || m_fReturnDelay > 0.0f)
        return 0;
    const TVector4 *pPlanes = ACameraController::ms_pSingleton->m_pCamera->m_aBoxes;
    TFLOAT fBest = 0.0f;
    for (TINT i = 0; i < 4; i++) {
        const TVector4 &rPlane = pPlanes[i];
        const TVector4 &rPos = ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
        TFLOAT fDist = (rPos.x * rPlane.x + rPos.y * rPlane.y + rPos.z * rPlane.z) - rPlane.w;
        fBest = TMath::Max(fDist, fBest);
    }
    if (fBest > s_fAPlayerBehaviourBound) {
        m_fReturnDelay = s_fAPlayerBehaviourSpeed;
        return StartReturnSearch() ? 1 : 2;
    }
    return 0;
}

void APlayerBehaviour::SelectSchedule()
{
    if (m_iUnkF0 == 0)
        ;
    else if (m_iUnkF0 == 1) {
        StartUsePodSchedule();
        return;
    }
    ChooseSchedule();
}

void APlayerBehaviour::Tick(TFLOAT a_fDeltaTime)
{
    AAIBehaviour::Tick(a_fDeltaTime);
    for (TINT i = 0; i < 4; i++)
        m_afHelpCallTime[i] -= a_fDeltaTime;
    if (((ANTWorldEntity *)m_pOwner)->m_ucEntityBits & 0x10)
        m_fReturnDelay = s_fAPlayerBehaviourSpeed;
    else
        m_fReturnDelay -= a_fDeltaTime;
}

void APlayerBehaviour::UpdateEnvironment()
{
    TBOOL bFound = TFALSE;
    APlayerEntity **ppPlayer = APlayerManager::ms_pSingleton->m_apPlayers.GetArray();
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = *ppPlayer++;
        if (pPlayer != TNULL && pPlayer->IsPlayerControlled() && pPlayer->m_pAttackTarget != TNULL &&
            IsTargetValid((ANTCharEntity *)pPlayer->m_pAttackTarget) &&
            (pPlayer->IsAttacking() || pPlayer->m_fTimeSinceAttack <= 4.0f) && pPlayer->IsCallingForHelp()) {
            bFound = TTRUE;
            m_afHelpCallTime[i] = s_fAPlayerBehaviourAccel;
        } else if (m_afHelpCallTime[i] > 0.0f && pPlayer->IsCallingForHelp()) {
            bFound = TTRUE;
        }
    }
    m_oFlags1C.SetBit(3, bFound);
    AAIBehaviour::UpdateEnvironment();
    m_fNearDistance = (m_oFlags1C.IsSet(4) == TTRUE) ? GetSightRange() : 2.0f;
    m_fFarDistance = GetSightRange() + 2.0f;
    if (m_pCommandedTarget != TNULL && ((ANTWorldEntity *)m_pCommandedTarget)->IsDead())
        m_pCommandedTarget = TNULL;
}

TINT APlayerBehaviour::IsEnemy(ANTCharEntity *a_pEntity)
{
    if (!(a_pEntity->m_ucEntityBits & 0x10))
        return 1;
    if (a_pEntity->IsA(&ADoomsdayTrooper::ms_oClass)) {
        if (static_cast<ADoomsdayTrooper *>(a_pEntity)->HasShield() == 1)
            return 1;
    } else if (a_pEntity->IsA(&AEnemyBoss::ms_oClass)) {
        ANTCharEntity &rEntity = *a_pEntity;
        AEnemyBoss &rBoss = static_cast<AEnemyBoss &>(rEntity);
        return rBoss.IsKnockedDown() ^ 1;
    } else {
        if (a_pEntity->IsExactly(&AGiantClam::ms_oClass) || a_pEntity->IsExactly(&AJackFenton::ms_oClass))
            return 1;
        if (a_pEntity->IsA(&AEnemy::ms_oClass)) {
            ANTCharEntity &rEntity = *a_pEntity;
            AEnemy &rEnemy = static_cast<AEnemy &>(rEntity);
            if (rEnemy.HasLureStarted() == 1 || rEnemy.HasLureEnded() == 1)
                return 1;
        }
    }
    return AAIBehaviour::IsEnemy(a_pEntity);
}

TINT APlayerBehaviour::IsTargetValid(ANTCharEntity *a_pEntity)
{
    if (a_pEntity->IsA(&ANTCharEntity::ms_oClass) && a_pEntity->m_iPossessed != 0)
        return 0;
    if (a_pEntity->IsA(&AGiantClam::ms_oClass) || a_pEntity->IsA(&AJackFenton::ms_oClass))
        return 0;
    for (TINT i = 0; i < 1; i++) {
        if (a_pEntity->IsA(g_apTargetClasses[i]))
            return 1;
    }
    return 0;
}

TBOOL APlayerBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    if (a_iArg1 == 0x70 && a_iArg2 == 4) {
        ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);
        return TTRUE;
    }
    return TFALSE;
}

TINT APlayerBehaviour::GetHealChance()
{
    TINT iValue = ((ANTCharEntity *)m_pOwner)->m_iHealth;
    if (iValue > 0x59)
        return g_piPlayerAIParams[0];
    if (iValue > 0x4F)
        return g_piPlayerAIParams[1];
    if (iValue > 0x45)
        return g_piPlayerAIParams[2];
    if (iValue > 0x3B)
        return g_piPlayerAIParams[3];
    if (iValue > 0x31)
        return g_piPlayerAIParams[4];
    if (iValue > 0x27)
        return g_piPlayerAIParams[5];
    if (iValue > 0x1D)
        return g_piPlayerAIParams[6];
    if (iValue > 0x13)
        return g_piPlayerAIParams[7];
    if (iValue > 9)
        return g_piPlayerAIParams[8];
    return g_piPlayerAIParams[9];
}

TBOOL APlayerBehaviour::ShouldSeekHealth()
{
    TINT iThreshold = GetHealChance();
    return ARandom::GetSingleton()->m_oRandom.GetInt(100) < iThreshold;
}

void APlayerBehaviour::HandleMessage(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)
{
    if (m_iUnkF0 != 0)
        return;
    if (IsEnemyAttack(a_iId) == 0)
        return;
    if (((ANTWorldEntity *)m_pOwner)->IsDead())
        return;
    if (IsEnemyAttack(a_iId) == 1 && a_pSender->IsA(&ANTCharEntity::ms_oClass))
        MarkAttacked(5.0f);
    TBOOL bAvoid = ShouldSeekHealth();
    if (a_iId == 0x4A || a_iId == 0x42 || a_iId == 0x52)
        bAvoid = TFALSE;
    if (bAvoid && ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->CanScheduleInterrupt(0x73)) {
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(0x73);
        return;
    }
    if (!((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->CanScheduleInterrupt(4))
        return;
    ANTCharEntity *pChar = (ANTCharEntity *)m_pOwner;
    // The class test below goes through this reference: the original makes
    // the TObject address here, with no null test.
    TObject &rObject = *pChar;
    if (pChar->m_fHitCooldown > 0.0f)
        return;
    pChar->StartHitFlash();
    TVector4 vDir = a_rcUnk - pChar->m_vTranslation;
    vDir.NormaliseXZ();
    AParticleManager::ms_pSingleton->StartEffect(g_strFlashSparks, pChar->GetCentre(), vDir, TTRUE);
    AGlowManagerView::ms_pSingleton->StartStunRing(pChar);
    if (!((ANTCharEntity *)m_pOwner)->IsInvulnerable()) {
        switch (GetHitEffectKind(a_iId)) {
        case 0:
            break;
        case 1:
            pChar->AddLife(-GetAttackDamage(a_iId));
            break;
        case 2:
            if (rObject.IsA(&APlayerEntity::ms_oClass))
                ((APlayerEntity *)pChar)->AddEnergy(-GetAttackDamage(a_iId));
            break;
        }
    }
    if (pChar->IsKnockedBack())
        return;
    if (&a_rcUnk != TNULL) {
        pChar->StartKnockback(GetAttackKnockback(a_iId), &(pChar->m_vTranslation - a_rcUnk));
    } else {
        ANTWorldEntity *pSender = (ANTWorldEntity *)((TUINT8 *)a_pSender - 0x18);
        if (pSender != TNULL)
            pChar->StartKnockback(GetAttackKnockback(a_iId), &(pChar->m_vTranslation - pSender->GetTranslation()));
    }
}

void APlayerBehaviour::SetSelectedEnemy(AAIEnemyNode *a_pTarget)
{
    AAIEnemyNode *pOld = m_pSelectedEnemy;
    if (pOld != a_pTarget) {
        if (pOld != TNULL)
            s_aAPlayerBehaviourList.RemoveRef(pOld->m_pEnemy);
        if (a_pTarget != TNULL)
            s_aAPlayerBehaviourList.AddRef(a_pTarget->m_pEnemy);
    }
    m_pSelectedEnemy = a_pTarget;
}

AAIEnemyNode *APlayerBehaviour::ChooseEnemy()
{
    if (m_iUnkF0 == 0) {
        T2DList<AAIEnemyNode>::Iterator it = m_oEnemies.Begin();
        while (it != m_oEnemies.End()) {
            AAIEnemyNode *pItem = it;
            ++it;
            if (pItem == TNULL)
                break;
            if (s_aAPlayerBehaviourList.IsTaken(pItem->m_pEnemy) == 0 ||
                pItem->m_pEnemy == (ANTCharEntity *)m_pCommandedTarget)
                return pItem;
        }
    }
    return TNULL;
}

TFLOAT APlayerBehaviour::GetCombatFollowDistance()
{
    TINT iUnk = 1;
    if (!(m_oFlags1C.m_Values[0] & 0x10))
        iUnk = 0;
    if (iUnk != 0)
        return 6.0f;
    return 2.5f;
}

TBOOL APlayerBehaviour::OnFollowCommand(ANTWorldEntity *a_pCaller)
{
    if (m_iUnkF0 != 0)
        return TFALSE;
    AAISchedule *pSchedule = ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>();
    if (pSchedule->CanScheduleInterrupt(2))
        return pSchedule->StartSchedule(2);
    return TFALSE;
}

TFLOAT APlayerBehaviour::GetSightRange()
{
    TINT iUnk = 1;
    if (!(m_oFlags1C.m_Values[0] & 0x10))
        iUnk = 0;
    if (iUnk == 1)
        return 25.0f;
    return 6.0f;
}

// Slot 48: sends the owner's schedule to the end of a_pSeesaw farther from a_pEntity.
TBOOL APlayerBehaviour::OnSeesawCommand(ANTWorldEntity *a_pEntity, APropSeesaw *a_pSeesaw)
{
    if (m_iUnkF0 != 0)
        return TFALSE;
    AAINode *pA;
    AAINode *pB;
    a_pSeesaw->GetEndNodes(&pA, &pB);
    const TVector4 &rPosition = a_pEntity->m_vTranslation;
    TFLOAT fDistA = TVector4::DistanceSq(rPosition, pA->m_vPosition);
    AAINode *pNode;
    if (fDistA > TVector4::DistanceSq(rPosition, pB->m_vPosition))
        pNode = pA;
    else
        pNode = pB;
    return ((ANTWorldEntity *)m_pOwner)->FindComponent<APlayerSchedule>()->StartMoveToNode(pNode);
}

TBOOL APlayerBehaviour::OnAttackCommand(TINT a_iUnk, void *a_pEntity)
{
    m_pCommandedTarget = a_pEntity;
    return TTRUE;
}

TINT APlayerBehaviour::ShouldFollow(TBOOL a_bUnk)
{
    if (a_bUnk != 0)
        UpdateEnvironment();
    if (m_oFlags1C.IsSet(4) && m_oEnemies.IsEmpty())
        return 1;
    TBOOL bFree = TFALSE;
    if (!m_oFlags1C.IsSet(0) && (!m_oFlags1C.IsSet(5) || !m_oFlags1C.IsSet(3)))
        bFree = TTRUE;
    TBOOL bResult = TFALSE;
    if (bFree || m_oFlags1C.IsSet(1) || IsFarFromPlayers() == 0) {
        if (APlayerManager::ms_pSingleton->GetClosestPlayer(((ANTWorldEntity *)m_pOwner)->m_vTranslation, 1) != 0)
            bResult = TTRUE;
    }
    return bResult;
}

TBOOL APlayerBehaviour::IsStandingOnProp()
{
    AGndMotorComponent *pMotor = (AGndMotorComponent *)((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor;
    if (pMotor != TNULL && pMotor->IsExactly(&AGndMotorComponent::ms_oClass) && pMotor->m_pGroundEntity != TNULL &&
        (pMotor->m_pGroundEntity->IsA(&APropSeesaw::ms_oClass) || pMotor->m_pGroundEntity->IsA(&APropTramp::ms_oClass) ||
         pMotor->m_pGroundEntity->IsA(&AAbilityPod::ms_oClass)))
        return TTRUE;
    return TFALSE;
}

void APlayerBehaviour::ChooseSchedule()
{
    if (m_fThinkDelay > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pOwner)->GetState() == 0x83)
        return;
    if (((APlayerEntity *)m_pOwner)->HasChains()) {
        if (((ANTWorldEntity *)m_pOwner)->GetState() == 2)
            ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(0x74);
        else
            ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(1);
        return;
    }
    ATeleportSearch *pSearch = &m_oTeleportSearch;
    if (pSearch->m_bSearching) {
        if (pSearch->UpdateSearch()) {
            ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(1);
            return;
        }
        if (!pSearch->m_bFound) {
            m_fThinkDelay = 1.0f;
            return;
        }
        APlayerEntity *pPlayer = (APlayerEntity *)m_pOwner;
        pPlayer->ResetPlayerState();
        pPlayer->SetPosition(pSearch->m_vPosition);
    }
    UpdateEnvironment();
    if (CheckOffScreen() == 1)
        return;
    if (!(((ANTWorldEntity *)m_pOwner)->m_ucEntityBits & 0x10)) {
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(2);
        return;
    }
    TBOOL bReady = TFALSE;
    TINT iSchedule;
    if (m_oFlags20.IsSet(2) == TTRUE || m_oFlags1C.IsSet(4) == TTRUE || m_oFlags1C.IsSet(3) == TTRUE ||
        g_iAIAlwaysReady == 1)
        bReady = TTRUE;
    if (m_oFlags20.IsSet(0) == TTRUE && !m_oFlags1C.IsSet(1) && GetSelectedEnemy() && bReady) {
        m_oFlags20.SetBit(2, TFALSE);
        iSchedule = 0x70;
    } else if (IsStandingOnProp()) {
        iSchedule = 0;
    } else if (ShouldFollow(0)) {
        iSchedule = 2;
    } else if (APlayerManager::ms_pSingleton->GetNumControlled()) {
        iSchedule = ChooseNearbySchedule();
    } else {
        iSchedule = 0;
    }
    ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(iSchedule);
}

TBOOL APlayerBehaviour::IsFarFromPlayers()
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = pPlayers->m_apPlayers[i];
        if (pPlayer != TNULL && (APlayerEntity *)m_pOwner != pPlayer &&
            TVector4::Distance(pPlayer->m_vTranslation, ((ANTWorldEntity *)m_pOwner)->m_vTranslation) < s_fAPlayerBehaviourCloseRange)
            return TFALSE;
    }
    return TTRUE;
}

TINT APlayerBehaviour::ChooseNearbySchedule()
{
    TBOOL bUnk = TTRUE;
    if (!(m_oFlags1C.m_Values[0] & 0x10))
        bUnk = TFALSE;
    if (bUnk == TTRUE && m_oEnemies.IsEmpty() == 0)
        return 1;
    if (m_iFollowRequested != 0) {
        m_iFollowRequested = 0;
        return 2;
    }
    if (IsFarFromPlayers() == 0) {
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
        for (TINT i = 0; i < 4; i++) {
            APlayerEntity *pPlayer = pPlayers->m_apPlayers[i];
            if (pPlayer != TNULL && (APlayerEntity *)m_pOwner != pPlayer &&
                pPlayer->IsPlayerControlled() == 0)
                pPlayer->m_oComponents.m_pBehaviour->AskToFollow();
        }
        return 2;
    }
    return 1;
}

void APlayerBehaviour::AskToFollow() { m_iFollowRequested = 1; }

void APlayerBehaviour::StartUsePodSchedule()
{
    ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(0x72);
}

void APlayerBehaviour::StartScriptedMove(const TVector4 &a_rStart, const TVector4 &a_rTarget)
{
    APlayerEntity *pPlayer = (APlayerEntity *)m_pOwner;
    pPlayer->SetPosition(a_rStart);
    pPlayer->ResetPlayerState();
    m_iUnkF0 = 1;
    m_vScriptedStart = a_rStart;
    m_vScriptedTarget = a_rTarget;
}

void APlayerBehaviour::EndScriptedMove()
{
    ((APlayerEntity *)m_pOwner)->ResetPlayerState();
    m_iUnkF0 = 0;
    m_vScriptedStart = TVector4::VEC_ZERO;
    m_vScriptedTarget = TVector4::VEC_ZERO;
}

TINT APlayerBehaviour::StartReturnSearch()
{
    if (m_iUnkF0 == 0 && AAINetwork::IsSingletonCreated()) {
        m_fReturnDelay = s_fAPlayerBehaviourSpeed;
        ANTWorldEntity *pTarget = (ANTWorldEntity *)m_pFollowedPlayer;
        if (pTarget == TNULL)
            return 0;
        // DEADLOCAL: 16 bytes of the original's frame that no instruction
        // touches; the function matches only with an unused local here. Its
        // type and name are guesses.
        TVector4 vUnused;
        ATeleportSearch *pSearch = &m_oTeleportSearch;
        const TVector4 *pPosition = ACameraController::ms_pSingleton->GetLookAt();
        TFLOAT fRange = ACameraController::ms_pSingleton->GetViewRadius();
        pSearch->StartSearch(pPosition, g_iReturnMaxNodes, pTarget, fRange, m_pOwner);
    }
    return 0;
}

TVector4 APlayerBehaviour::GetFollowPosition(APlayerEntity **a_ppPlayer, TFLOAT *a_pfDistance)
{
    APlayerEntity *pBest = TNULL;
    TINT iBest = g_iMaxInt;
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = pPlayers->m_apPlayers[i];
        if (pPlayer != TNULL && pPlayer->IsPlayerControlled() != 0 && pPlayer->GetNumFollowers() < iBest) {
            iBest = pPlayer->GetNumFollowers();
            pBest = pPlayer;
        }
    }
    if (pBest != (APlayerEntity *)m_pFollowedPlayer) {
        if (m_pFollowedPlayer != TNULL)
            ((APlayerEntity *)m_pFollowedPlayer)->RemoveFollower((ANTWorldEntity *)m_pOwner);
        m_pFollowedPlayer = pBest;
        if (m_pFollowedPlayer != TNULL)
            ((APlayerEntity *)m_pFollowedPlayer)->AddFollower((ANTCharEntity *)m_pOwner);
    }
    if (m_pFollowedPlayer != TNULL)
        return *(TVector4 *)((APlayerEntity *)m_pFollowedPlayer)->GetFollowerPosition((ANTCharEntity *)m_pOwner);
    return ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
}

TFLOAT APlayerBehaviour::GetFollowDistance()
{
    if (m_iFollowSlot == -1)
        return 1.5f;
    TVector4 vSize = *APlayerManager::ms_pSingleton->GetPlayer(m_iFollowSlot)->GetHalfSize();
    TFLOAT fSize = TMath::Max(vSize.x, vSize.z);
    if (fSize > 0.15f)
        return fSize + 3.0f;
    return 1.5f;
}

void APlayerBehaviour::ResetComponent()
{
    if (m_pFollowedPlayer != TNULL) {
        ((APlayerEntity *)m_pFollowedPlayer)->RemoveFollower((ANTWorldEntity *)m_pOwner);
        m_pFollowedPlayer = TNULL;
    }
    ATeleportSearch *pUnk = &m_oTeleportSearch;
    if (pUnk->m_bSearching != 0)
        pUnk->EndSearch();
    AAIBehaviour::ResetComponent();
}

void APlayerBehaviour::SetEnabled(TINT a_iUnk)
{
    m_iEnabled = a_iUnk;
    if (a_iUnk == 0 && m_pFollowedPlayer != TNULL) {
        ((APlayerEntity *)m_pFollowedPlayer)->RemoveFollower((ANTWorldEntity *)m_pOwner);
        m_pFollowedPlayer = (void *)a_iUnk;
    }
}

ATeleportSearch::ATeleportSearch()
    : m_pClosestNode(TNULL), m_pFollower(TNULL), m_pPlayer(TNULL), m_bSearching(0), m_bFound(0), m_pBestNode(TNULL),
      m_fBestCost(g_fMaxFloat)
{
}

ATeleportSearch::~ATeleportSearch()
{
    if (g_pTeleportSearch == this)
        g_pTeleportSearch = TNULL;
}

void ATeleportSearch::StartSearch(const TVector4 *a_pPosition, TINT a_iMaxNodes, ANTWorldEntity *a_pOwner, TFLOAT a_fRange, void *a_pBehaviour)
{
    m_oNodes.Clear();
    AAINetwork::GetSingleton()->GetClosestNodes(*a_pPosition, m_oNodes, a_iMaxNodes, a_fRange, 0x80);
    m_pClosestNode = AAINetwork::GetSingleton()->GetClosestNode(a_pOwner->m_vTranslation, s_fAPlayerBehaviourSearchRange, TNULL, 0);
    if (m_pClosestNode != TNULL) {
        if (!ACameraManager::ms_pSingleton->GetCurrentCamera()->IsPointInsideFrustum(m_pClosestNode->m_vPosition))
            m_pClosestNode = TNULL;
        else if (m_pClosestNode->IsFlagged(0x100))
            m_pClosestNode = TNULL;
    }
    m_pPlayer = a_pBehaviour;
    m_pFollower = a_pOwner;
    m_fBestCost = g_fMaxFloat;
    m_pBestNode = TNULL;
    m_bFound = 0;
    m_bSearching = 1;
    m_itCandidate = m_oNodes.Begin();
}

void ATeleportSearch::EndSearch()
{
    m_bSearching = 0;
    if (g_pTeleportSearch == this)
        g_pTeleportSearch = TNULL;
}
TBOOL ATeleportSearch::UpdateSearch()
{
    if (g_pTeleportSearch == TNULL)
        g_pTeleportSearch = this;
    else if (this != g_pTeleportSearch)
        return TFALSE;
    if (m_pClosestNode == TNULL) {
        m_bFound = 0;
        EndSearch();
        return TFALSE;
    }
    AAINetwork::ClosestNodes::Iterator itEnd = m_oNodes.End();
    AFreeCamera *pCamera = ACameraManager::ms_pSingleton->GetCurrentCamera();
    TVector4 vCameraUnk40 = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    TVector4 vCameraPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    T2DynamicVector<AAINode *> oPath(&g_oGlobalAllocator, 0x20, 0x20);
    TINT iStaleFlags = ((ANTWorldEntity *)m_pPlayer)->FindComponent<AAIPathFinder>()->m_iMoveMask;
    TVector4 vDir = ((ANTCharEntity *)m_pFollower)->m_apTrails[0]->m_vLastStep;
    vDir.NormaliseXZ();
    TINT iCount = 0;
    TVector4 vDelta;
    ACollisionManager2 *pCollision = ACollisionManager2::ms_pSingleton;
    ATeleportBlockerFunctor oFilter;
    for (; m_itCandidate != itEnd; ++m_itCandidate, iCount++) {
        if (iCount >= s_iAPlayerBehaviourMaxNodes)
            return TTRUE;
        AAINode *pCandidate = m_itCandidate.Value().pNode;
        if (pCandidate->m_uiSegmentID != m_pClosestNode->m_uiSegmentID || pCandidate->IsFlagged(0x100))
            continue;
        vDelta = ((ANTWorldEntity *)m_pFollower)->m_vTranslation - pCandidate->m_vPosition;
        vDelta.NormaliseXZ();
        if (TVector4::DotProduct3(vDelta, vDir) < -0.3f)
            continue;
        if (pCamera->IsPointInsideFrustum(pCandidate->m_vPosition))
            continue;
        TFLOAT fCost;
        if (!AAINetwork::GetSingleton()->FindPath(pCandidate, m_pClosestNode, &oPath, (ANTWorldEntity *)m_pPlayer, iStaleFlags, 0, &fCost))
            continue;
        if (fCost >= m_fBestCost)
            continue;
        oFilter.m_bBlocked = TFALSE;
        oFilter.m_iAllowsIntoArea = 0;
        oFilter.m_iAllowsOutOfArea = 1;
        ACollisionObject *pHit = pCollision->CollideAABB(pCandidate->m_vPosition,
                                                ((ANTWorldEntity *)m_pPlayer)->GetHalfSize(),
                                                ((ANTWorldEntity *)m_pPlayer)->m_pCollision, &oFilter, 2, -0xB1, 0x27);
        if (!oFilter.m_bBlocked && pHit == TNULL) {
            m_pBestNode = pCandidate;
            m_fBestCost = fCost;
            break;
        }
    }
    if (m_pBestNode != TNULL) {
        m_vPosition = m_pBestNode->m_vPosition;
        m_bFound = 1;
    }
    EndSearch();
    return TFALSE;
}

TClass APlayerBehaviour::ms_oClass("APlayerBehaviour", &AAIBehaviour::ms_oClass, APlayerBehaviour::CreateTObject, APlayerBehaviour::CreateTObjectInPlace,
                                   APlayerBehaviour::InitialiseClass, APlayerBehaviour::DeinitialiseClass, 0x10000,
                                   sizeof(APlayerBehaviour), 16);
AAITargetRegistry s_aAPlayerBehaviourList;

// Inline (only the vtable needs it), so GCC writes it after the static
// initialiser, as in the original unit.
inline TBOOL ATeleportBlockerFunctor::HitNonSolidObject(ACollisionObject *a_pHit)
{
    if (a_pHit->m_pOwner->IsExactly(&ATeleportBlocker::ms_oClass)) {
        ATeleportBlocker *pBlocker = static_cast<ATeleportBlocker *>(
            static_cast<ANTWorldEntity *>(a_pHit->m_pOwner));
        if ((pBlocker->m_iPreventTeleportIntoArea != 0 && m_iAllowsIntoArea == 0) ||
            (pBlocker->m_iPreventTeleportOutOfArea != 0 && m_iAllowsOutOfArea == 0)) {
            m_bBlocked = 1;
            return TTRUE;
        }
    }
    return TFALSE;
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT APlayerBehaviour_StrippedConstant()
{
    return -1.0f;
}
