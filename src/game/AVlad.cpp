// Unit 0x7F0EE484-0x7F0F16A4 (was game/AVlad.cpp): AVlad
// (include/game/AVlad.h), the vampire boss.
#include <new>
// The original's .rodata has this header's "[ERROR] ..." string and two ""
// strings between "bad_alloc" and this unit's own strings.
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "toshi/T2SList.h"
#include "toshi/TStringManager.h"
#include "game/AVlad.h"
#include "game/AVladBehaviour.h"
#include "game/AVladSchedule.h"
#include "game/AShieldVlad.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ANTWorldEntity.h"
#include "game/ARandom.h"
#include "game/AEntityComponentList.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACamera.h"
#include "game/AEnemyManager.h"
#include "game/ABossData.h"
#include "game/AProjectileManager.h"
#include "game/APlayerManager.h"
#include "game/APlayerEntity.h"
#include "game/AShadowManager.h"
#include "game/AVoiceData.h"
#include "game/AEntityParams.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AAIBehaviour.h"
#include "toshi/TMemory.h"
#include "game/AKeyframedPair.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/AProjectileVlad.h"
#include "game/AVladWalkBar.h"
#include "game/APlayerBehaviour.h"
#include "game/AActorComponent.h"

// Pooled strings (game/APooledStrings.cpp).
extern TPString8 g_strVlad; // "vlad"
extern TPString8 g_strVladFistFire; // "vlad_fist_fire"
extern TPString8 g_strVladFistChargeup; // "vlad_fist_chargeup"
extern TPString8 g_strVladCluster; // "vlad_cluster"
extern TPString8 g_strPooledSummon; // "summon"
extern TPString8 g_strVladMissile; // "vlad_missile"
extern TPString8 g_strVladShield; // "vlad_shield"
extern TPString8 g_strStunnedFlinch; // "stunned_flinch"
extern TPString8 g_strRecoil; // "recoil"
extern TPString8 g_strPhasein; // "phasein"
extern TPString8 g_strPhaseout; // "phaseout"
extern TPString8 g_strStunnedLp; // "stunned_lp"
extern TPString8 g_strBreakpoint; // "Breakpoint"
extern TPString8 g_strMode; // "Mode"
extern TPString8 g_strShoot; // "shoot"

extern TQuaternion g_oIdentityQuat;

// The three pooled strings built in this unit's static initialiser.
static TPString8Static s_strVladCapeLp("cape_lp");

static TPString8Static s_strVladFastMissileFire("FastMissileFire");

static TPString8Static s_strVladFastMissileStopFiring("FastMissileStopFiring");


// Helpers from other units.

// The damage of a hit of type a_iType (from the tuning values at
// AGameplayData::ms_pSingleton).
TINT GetAttackDamage(TINT a_iType);

// Whether a hit type is one of the attacks (1 to 0x38).
TBOOL IsPlayerAttack(TINT a_iType);

TDEFINE_CLASS(AVlad, AEnemyBoss, 0x10000, 16);

// Adds the reference while the model is used, as TRef does.
static inline TRef<AModelInstance> GetModel(ANTCharEntity *a_pChar)
{
    return a_pChar->m_pAnimatable->GetModelRef();
}

AVlad::AVlad()
    : AEnemyBoss(g_strVlad)
    , m_iPhaseActive(0)
    , m_iHasFired(0)
    , m_iUnk41C(-1)
    , m_iRightHandBone(-1)
    , m_iLeftHandBone(-1)
    , m_iVolleyShot(1)
    , m_iStunDamage(0)
    , m_iNextTarget(0)
    , m_fPhaseDelay(0.0f)
    , m_fStunRecovery(-1.0f)
    , m_fInvisibleTime(0.0f)
    , m_oVec480(&g_oGlobalAllocator, 4, 4)
    , m_oFistEffect(&g_strVladFistFire, &g_strVladFistChargeup)
    , m_oFistAttack(static_cast<ANTCharEntity *>(this))
{
    // The first steps go through a pointer to the ANTCharEntity base; the
    // later ones convert this again (the original computes this + 0x10 a
    // second time after the model call).
    {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        pChar->ANTWorldEntityAnimated::SetVisible(1);
        pChar->CreateBaseComponents();
        pChar->CreateAIComponents();
        pChar->ResetComponents();
        pChar->SetPlayerControlled(0);
        pChar->ANTCharEntity::SetHalfSize(TVector4(0.5f, 1.2f, 0.5f, 1.0f));

        TINT iHealth = *ABossData::ms_pSingleton->m_piHealth;
        pChar->m_iMaxHealth = iHealth;
        m_iHealth = iHealth;
        m_pShield410 = new AShieldVlad((TINT)pChar, 2.0f);
        m_iAttackState = 0;
        pChar->m_oEntityFlags.Set(2, TFALSE);
        GetModel(pChar)->SetPhase1();
    }
    ANTCharEntity::ShowPhased(0);
    AShadowManager::ms_pSingleton->AddShadow(static_cast<ANTCharEntity *>(this), 1.5f);
    m_iRightHandBone = GetModel(this)->GetBone(TString8("c_r_hand"));
    m_iLeftHandBone = GetModel(this)->GetBone(TString8("c_l_hand"));
    m_pStunStars = new ADizzyStars(this, -1.2f);
    SetHudElement((AHarvesterWalkBar *)new AVladWalkBar(static_cast<ANTCharEntity *>(this)));
    FindPoints();
    if (AEnemyManager::ms_pSingleton->GetNumWaiting(0xF) <= 3)
        AEnemyManager::ms_pSingleton->CreateEnemies(0xF, 4);
    CreateVoice();
    SetBossIdleCue(0x265);
    SetIdleSound(AVoiceData::ms_pSingleton->m_pVlad->m_iIdleChance, AVoiceData::ms_pSingleton->m_pVlad->m_fMinIdleDelay,
                AVoiceData::ms_pSingleton->m_pVlad->m_fMaxIdleDelay);
}

AVlad::~AVlad()
{
    if (m_pShield410->IsUp() != 0)
        m_pShield410->Lower();
    if (m_pShield410)
        delete m_pShield410;
    if (m_pStunStars)
        delete m_pStunStars;
}

void AVlad::FindPoints()
{
    TString8 oName;
    for (TINT i = 0; i < 4; i++) {
        oName.Format("Vlad_0%d", i);
        ANTWorldEntity *pEntity = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), oName));
        m_apTeleportPoints[i] = pEntity;
    }
    m_apSummonPoints[0] = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), "Summon_00"));
    m_apSummonPoints[1] = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), "Summon_01"));
    m_apSummonPoints[2] = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), "Summon_03"));
    m_apSummonPoints[3] = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), "Summon_04"));
}

void AVlad::Tick(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AEntityComponentList *pComponents = &m_oComponents;
    if (pComponents->m_pActorComponent->m_iEnabled != 0) {
        pChar->ANTCharEntity::Tick(a_fDeltaTime);
        return;
    }

    T2DynamicVector<ANTCharEntity *> *pNearby = &m_oVec480;
    AVladFistAttack *pFists = &m_oFistAttack;
    void *pTarget = static_cast<AAIBehaviour *>((void *)pComponents->m_pBehaviour)->GetSelectedEnemy();
    if (IsDead() != 0 && GetState() != 0x83) {
        OnDeath();
        if (m_pStunStars->m_iShown != 0)
            m_pStunStars->Stop();
        FindComponent<AVladSchedule>()->StartSchedule(0x10);
    }
    if (pTarget && m_iHasFired == 0)
        TurnTowardsSelectedEnemy();

    if (m_fPhaseDelay > 0.0f)
        m_fPhaseDelay -= a_fDeltaTime;
    if (m_fStunRecovery > 0.0f)
        m_fStunRecovery -= a_fDeltaTime;
    if (!IsKnockedDown() && m_iStunDamage > 0 && m_iStunDamage < ABossData::ms_pSingleton->m_pTuning->m_iVladStunDamage &&
        m_fStunRecovery < 0.0f) {
        m_iStunDamage--;
        m_fStunRecovery = ABossData::ms_pSingleton->m_pTuning->m_fVladStunRecovery;
    }

    m_pStunStars->Update(a_fDeltaTime);
    m_pShield410->Tick(a_fDeltaTime);
    UpdateHandEffect(a_fDeltaTime);
    UpdatePhase();
    AEnemyBoss::Tick(a_fDeltaTime);

    if (m_iAttackState == 6) {
        TVector4 vPosition = m_vStartPosition;
        TFLOAT fDrop;
        if (m_fInvisibleTime > 0.0f) {
            m_fInvisibleTime -= a_fDeltaTime;
            fDrop = (1.5f - m_fInvisibleTime) * 2.0f * 0.6666667f;
        } else {
            fDrop = 2.0f;
        }
        vPosition.y -= fDrop;
        SetPosition(vPosition);
    } else if (m_iAttackState == 7) {
        TVector4 vPosition = m_vStartPosition;
        TFLOAT fDrop;
        if (m_fInvisibleTime > 0.0f) {
            m_fInvisibleTime -= a_fDeltaTime;
            fDrop = m_fInvisibleTime * 2.0f * 0.6666667f;
        } else {
            fDrop = 0.0f;
        }
        vPosition.y -= fDrop;
        SetPosition(vPosition);
    }

    // The nearby players: start again when one has gone, then add the
    // missing ones.
    for (TINT i = 0; i < pNearby->Size(); i++) {
        if (static_cast<ANTCharEntity *>(pNearby->At(i))->IsPlayerControlled() == 0) {
            pNearby->Clear();
            break;
        }
    }
    if (pNearby->Size() < (TINT)APlayerManager::ms_pSingleton->GetNumControlled()) {
        for (TINT i = 0; i < 4; i++) {
            if (APlayerManager::ms_pSingleton->FindByCharacter(i) &&
                APlayerManager::ms_pSingleton->FindByCharacter(i)->IsPlayerControlled()) {
                ANTCharEntity *pPlayer = APlayerManager::ms_pSingleton->FindByCharacter(i);
                pNearby->PushBack(pPlayer);
            }
        }
    }
    pFists->Update(a_fDeltaTime);
}

void AVlad::UpdatePhase()
{
    if (GetState() == 0x83 && m_pShield410->IsUp() != 0) {
        m_pShield410->Lower();
    } else if (m_iAttackState == 0) {
        m_vStartPosition = m_vTranslation;
        SetPhase(2);
        if (m_pShield410->IsUp() == 0)
            m_pShield410->Raise();
    } else if (m_iPhaseActive != 1 && m_fPhaseDelay < 0.0f) {
        switch (m_iAttackState) {
        case 2:
        case 8:
            SetPhase(3);
            break;
        case 4:
            if ((TFLOAT)m_iHealth > (TFLOAT)m_iMaxHealth * 0.5f)
                SetPhase(1);
            else
                SetPhase(5);
            break;
        case 6:
            SetPhase(7);
            FindComponent<AVladSchedule>()->StartSchedule(0x50);
            break;
        }
    }
}

void AVlad::SetPhase(TINT a_iState)
{
    if (a_iState == 2)
        SetHalfSize(TVector4(1.2f, 1.2f, 1.2f, 1.0f));
    else
        SetHalfSize(TVector4(0.5f, 1.2f, 0.5f, 1.0f));

    switch (a_iState) {
    case 2: {
        ABossTuning *pValues = ABossData::ms_pSingleton->m_pTuning;
        m_fPhaseDelay = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(pValues->m_fVladMinDelay1, pValues->m_fVladMaxDelay1);
        if (m_pShield410->IsUp() == 0)
            m_pShield410->Raise();
        if (m_iStunDamage >= ABossData::ms_pSingleton->m_pTuning->m_iVladStunDamage)
            m_iStunDamage = 0;
        break;
    }
    case 4: {
        ABossTuning *pValues = ABossData::ms_pSingleton->m_pTuning;
        m_fPhaseDelay = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(pValues->m_fVladMinDelay2, pValues->m_fVladMaxDelay2);
        break;
    }
    case 6: {
        ABossTuning *pValues = ABossData::ms_pSingleton->m_pTuning;
        m_fPhaseDelay = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(pValues->m_fVladMinDelay3, pValues->m_fVladMaxDelay3);
    }
    case 7:
        m_fInvisibleTime = 1.5f;
        break;
    case 8:
        m_fPhaseDelay = ABossData::ms_pSingleton->m_pTuning->m_fVladDelay4;
        if (m_pShield410->IsUp() != 0)
            m_pShield410->Lower();
        if (m_pStunStars->m_iShown == 0)
            m_pStunStars->Start();
        break;
    case 1:
    case 3:
    case 5:
        if (m_pStunStars->m_iShown != 0)
            m_pStunStars->Stop();
        m_iPhaseActive = 1;
        break;
    }
    m_iAttackState = a_iState;
}

TFLOAT AVlad::GetBossHealthFraction()
{
    ABossTuning *p = ABossData::ms_pSingleton->m_pTuning;
    if (m_iStunDamage < p->m_iVladStunDamage)
        return (TFLOAT)(p->m_iVladStunDamage - m_iStunDamage) / (TFLOAT)p->m_iVladStunDamage;
    return 0.0f;
}

void AVlad::UpdateHandEffect(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    if (GetState() == 0x4F) {
        TMatrix44 oHand;
        TVector4 vHand;
        {
            TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_iRightHandBone, oHand);
        }
        oHand.GetTranslation(vHand);
        m_oFistEffect.SetPosition(vHand);
    } else {
        m_oFistEffect.Stop();
    }
}

void AVlad::FireAtTarget()
{
    if (GetState() != 0x4F && m_oComponents.m_pActorComponent->m_iEnabled == 0)
        return;

    TVector4 vHand;
    TVector4 vDirection;
    TVector4 vTarget;
    TMatrix44 oHand;
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    pChar->m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iRightHandBone, oHand);
    vHand = oHand.GetTranslation();
    if (m_iVolleyShot > 5)
        m_iVolleyShot = 1;
    // The five shots of a volley spread from 35 degrees left to 35 right.
    TFLOAT fAngle = (TFLOAT)(5 - m_iVolleyShot) * 17.5f - 35.0f;
    fAngle *= 0.017453294f;

    if (m_iVolleyShot == 1) {
        // The first shot picks the point the volley aims at.
        if (static_cast<AAIBehaviour *>(m_pEnemyBehaviour)->GetSelectedEnemy() &&
            static_cast<ANTWorldEntity *>(static_cast<AAIBehaviour *>(m_pEnemyBehaviour)->GetSelectedEnemy())
                ->IsA(&ANTCharEntity::ms_oClass)) {
            ANTWorldEntity *pTarget =
                static_cast<ANTWorldEntity *>(static_cast<AAIBehaviour *>(m_pEnemyBehaviour)->GetSelectedEnemy());
            pTarget->GetPosition(vTarget);
            vTarget.y -= pTarget->GetHalfSize()->y;
            m_vVolleyTarget = vTarget;
            TVector4 vToTarget = vTarget - GetTranslation();
            vToTarget.NormaliseXZ();
            TFLOAT fTurn = vToTarget.GetAngleBetweenVector(GetFacing());
            if (fTurn > g_fHalfPi * 0.8f)
                m_vVolleyTarget = GetTranslation() + GetFacing() * 5.0f;
        } else {
            m_vVolleyTarget = GetTranslation() + GetFacing() * 5.0f;
        }
        if (TVector4::DistanceXZ(m_vVolleyTarget, GetTranslation()) < 2.0f) {
            TVector4 vAway = m_vVolleyTarget - GetTranslation();
            vAway.y = 0.0f;
            m_vVolleyTarget = GetTranslation() + vAway * 2.0f;
            m_vVolleyTarget.y = GetTranslation().y;
        }
        m_iHasFired = 1;
    } else if (m_iVolleyShot == 5) {
        m_iHasFired = 0;
    }

    vDirection = m_vVolleyTarget - vHand;
    vDirection.RotateY(fAngle);
    vDirection.Normalise();
    vDirection.Multiply(ABossData::ms_pSingleton->m_pEffects->m_fVladShotSpeed);
    AProjectileVlad *pProjectile =
        (AProjectileVlad *)AProjectileManager::ms_pSingleton->Fire(0x13, vHand, vDirection);
    if (pProjectile)
        pProjectile->SetActor((AActor *)static_cast<ANTCharEntity *>(this));
    m_iVolleyShot++;
}

AVladBehaviour *AVlad::CreateBehaviour()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AVladBehaviour *pBehaviour = (AVladBehaviour *)AVladBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(pChar);
    pBehaviour->m_pOwner = pChar;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void AVlad::CreateSchedule()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AVladSchedule *pSchedule = (AVladSchedule *)AVladSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(pChar);
    pSchedule->m_pOwner = pChar;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.AddComponent(pSchedule);
}

void AVlad::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (GetState() == 0x83)
        return;

    if (m_iAttackState == 2) {
        m_pShield410->HandleMessage(a_pUnk, a_iUnk, a_pOut);
        if (a_iUnk >= 0x1D && a_iUnk <= 0x1F && m_iStunDamage < ABossData::ms_pSingleton->m_pTuning->m_iVladStunDamage) {
            m_iStunDamage += GetAttackDamage(a_iUnk);
            if (m_iStunDamage >= ABossData::ms_pSingleton->m_pTuning->m_iVladStunDamage) {
                SetPhase(8);
                return;
            }
        }
    } else if (m_iAttackState != 4 && m_iAttackState != 8) {
        return;
    }

    if (IsPlayerAttack(a_iUnk) && a_iUnk != 4 && a_iUnk != 5 && m_pShield410->IsUp() == 0) {
        if (GetPhasedOut()) {
            m_iPhaseActive = 1;
            if (m_iAttackState != 1)
                SetPhase(1);
        }
        if (m_iAttackState == 4) {
            m_iPhaseActive = 1;
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
            ShowPhased(1);
            pChar->m_pCollision->m_iFlags = 0x10;
            pChar->m_iCollisionFlags = 0x50;
            SetPhasedOut(1);
            FindComponent<AVladSchedule>()->StartSchedule(4);
        } else {
            AEnemyBoss::HandleMessage(a_pUnk, a_iUnk, a_pOut);
        }
    }
}

ANTCharEntity *AVlad::GetCurrentTarget()
{
    if (m_iNextTarget >= m_oVec480.Size())
        m_iNextTarget = 0;
    ANTCharEntity *pTarget = static_cast<ANTCharEntity *>(m_oVec480.At(m_iNextTarget));
    if (pTarget == TNULL)
        pTarget = static_cast<ANTCharEntity *>(static_cast<AAIBehaviour *>(m_pEnemyBehaviour)->GetSelectedEnemy());
    return pTarget;
}

void AVlad::OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent)
{
    if (a_pEvent->m_strName == g_strVladCluster) {
        m_iPhaseActive = 1;
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        ShowPhased(1);
        pChar->m_pCollision->m_iFlags = 0x10;
        pChar->m_iCollisionFlags = 0x50;
        SetPhasedOut(1);
    } else {
        AEnemy::OnAnimationEnd(a_pObject, a_pEvent);
    }
}

void AVlad::OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pBreakpoint);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() != pClass)
        return;

    if (pFrame->m_strName == g_strBreakpoint) {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        if (GetState() == 0x52) {
            m_iPhaseActive = 0;
            if (m_iAttackState == 5) {
                SetPhase(6);
                return;
            }
            ShowPhased(0);
            SetPhasedOut(0);
            pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
            pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0xA;
            if (m_iAttackState == 1)
                SetPhase(2);
            else if (m_iAttackState == 3)
                SetPhase(4);
        } else if (GetState() == 0x51) {
            if (m_pShield410->IsUp() != 0)
                m_pShield410->Lower();
        } else if (GetState() == 0x4E) {
            SummonMinions();
        } else if (GetState() == 0x53) {
            ShowPhased(0);
            SetPhasedOut(0);
            pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
            pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0xA;
            TVector4 vDestination = m_vStartPosition;
            if (GetNearestCharacterDistanceSq(vDestination, 8.0f) > 0.2f)
                SetPhase(2);
            else
                SetPhase(3);
        }
    } else if (pFrame->m_strName == g_strMode) {
        if (GetState() == 0x52) {
            SetVisible(1);
            ShowPhased(1);
        } else if (GetState() == 0x51) {
            SetVisible(0);
            ShowPhased(0);
        }
    } else if (pFrame->m_strName == g_strShoot) {
        FireAtTarget();
    } else if (pFrame->m_strName == s_strVladFastMissileFire.m_oString) {
        m_oFistAttack.Start();
    } else if (pFrame->m_strName == s_strVladFastMissileStopFiring.m_oString) {
        m_oFistAttack.Stop();
    }
}

void AVlad::PlayStateAnimation(TINT a_iState)
{
    if (a_iState != 0x50)
        StopHelperEffect();

    switch (a_iState) {
    case 0x53:
        if (m_pAnimatable->IsPlayingAnimation(g_strVladShield) == 0)
            m_pAnimatable->PlayAnimation(g_strVladShield);
        break;
    case 0x4E:
        if (m_pAnimatable->IsPlayingAnimation(g_strPooledSummon) == 0)
            m_pAnimatable->PlayAnimation(g_strPooledSummon);
        break;
    case 0x4F: {
        if (m_pAnimatable->IsPlayingAnimation(g_strVladMissile) == 0)
            m_pAnimatable->PlayAnimation(g_strVladMissile);
        TMatrix44 oHand;
        TVector4 vHand;
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_iRightHandBone, oHand);
        }
        oHand.GetTranslation(vHand);
        m_oFistEffect.Start(vHand);
        break;
    }
    case 0x50: {
        if (m_pAnimatable->IsPlayingAnimation(g_strVladCluster) == 0)
            m_pAnimatable->PlayAnimation(g_strVladCluster);
        m_iHasFired = 0;
        AAnimatableObject *pAnim = m_pAnimatable;
        pAnim->SetAnimationSpeed(g_strVladCluster, GetAttackDelay());
        break;
    }
    case 0x52:
        ChoosePosition();
        if (m_pAnimatable->IsPlayingAnimation(g_strPhasein) == 0)
            m_pAnimatable->PlayAnimation(g_strPhasein);
        break;
    case 0x51: {
        if (m_pAnimatable->IsPlayingAnimation(g_strPhaseout) == 0)
            m_pAnimatable->PlayAnimation(g_strPhaseout);
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        ShowPhased(1);
        pChar->m_pCollision->m_iFlags = 0x10;
        pChar->m_iCollisionFlags = 0x50;
        SetPhasedOut(1);
        break;
    }
    case 3:
    case 0xB:
    case 0x81:
        if (IsKnockedDown()) {
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
            if (pChar->m_pAnimatable->IsPlayingAnimation(g_strStunnedFlinch) == 0) {
                pChar->m_pAnimatable->PlayAnimation(g_strStunnedFlinch);
                SetStateTimeOut(pChar->m_pAnimatable->GetAnimationDuration(g_strStunnedFlinch));
            }
        } else {
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
            if (pChar->m_pAnimatable->IsPlayingAnimation(g_strRecoil) == 0) {
                pChar->m_pAnimatable->PlayAnimation(g_strRecoil);
                SetStateTimeOut(pChar->m_pAnimatable->GetAnimationDuration(g_strRecoil));
            }
        }
        break;
    default:
        AEnemy::PlayStateAnimation(a_iState);
        break;
    }

    if (a_iState >= 0x4F && a_iState <= 0x50)
        m_iNextTarget = m_iNextTarget < m_oVec480.Size() - 1 ? m_iNextTarget + 1 : 0;
}

void AVlad::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    if (m_pAnimatable->IsPlayingAnimation(s_strVladCapeLp.m_oString) == 0)
        m_pAnimatable->PlayAnimation(s_strVladCapeLp.m_oString);
    if (m_iAttackState == 8 && GetState() != 3) {
        if (m_pAnimatable->IsPlayingAnimation(g_strStunnedLp) == 0)
            m_pAnimatable->PlayAnimation(g_strStunnedLp);
    } else {
        ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
    }
}

void AVlad::OnDeath()
{
    if (m_pShield410->IsUp() != 0)
        m_pShield410->Lower();
}

void AVlad::Reset(TINT a_iUnk)
{
    AEnemyBoss::Reset(a_iUnk);
    AVladSchedule *pSchedule = static_cast<ANTWorldEntity *>(static_cast<ANTCharEntity *>(this))->FindComponent<AVladSchedule>();
    pSchedule->StartSchedule(1);
}

void AVlad::SummonMinions()
{
    TINT iBest = 0;
    for (TINT i = ((AVladBehaviour *)m_oComponents.m_pBehaviour)->CountEnemiesNear();
         i < 4; i++) {
        // The summon point farthest from the players.
        TFLOAT fMax = 0.0f;
        for (TINT j = 0; j < 4; j++) {
            TVector4 vPoint = m_apSummonPoints[j]->m_vTranslation;
            TFLOAT fDistance = GetNearestCharacterDistanceSq(vPoint, 8.0f);
            if (fDistance > fMax) {
                fMax = fDistance;
                iBest = j;
            }
        }
        // CONSTLOCAL: The name is a guess.
        TINT iOne = 1;
        ANTWorldEntity *pJack = ANTWorldEntity::FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), TString8("Jack04")));
        AEnemy *pSummoned = AEnemyManager::ms_pSingleton->SpawnEnemyDefault(
            0xF, m_apSummonPoints[iBest]->m_vTranslation, g_oIdentityQuat, pJack, iOne);
        pSummoned->m_oComponents.m_pBehaviour->StartAlert();
    }
    SayMaybe(0x266, AVoiceData::ms_pSingleton->m_pVlad->m_iSayChance1);
}

void AVlad::ChoosePosition()
{
    switch (m_iAttackState) {
    case 1: {
        TVector4 vDestination = m_vStartPosition;
        if (GetNearestCharacterDistanceSq(vDestination, 8.0f) > 0.2f)
            SetPosition(m_vStartPosition);
        else
            m_iAttackState = 3;
        break;
    }
    case 5:
        SetPosition(m_vStartPosition);
        break;
    case 3:
    case 4: {
        // Teleports to the minion farthest from the players.
        TFLOAT fMax = 0.0f;
        TINT iBest = 0;
        for (TINT i = 0; i < 4; i++) {
            TVector4 vPosition = m_apTeleportPoints[i]->m_vTranslation;
            TFLOAT fDistance = GetNearestCharacterDistanceSq(vPosition, 8.0f);
            if (fDistance > fMax) {
                fMax = fDistance;
                iBest = i;
            }
        }
        SetPosition(m_apTeleportPoints[iBest]->m_vTranslation);
        break;
    }
    }
}

void AVlad::UpdateVisibility(void *a_pUnk, TINT a_iCount)
{
    AEnemyBoss::UpdateVisibility(a_pUnk, a_iCount);
    if (m_pShield410 != TNULL) {
        if (m_pShield410->IsUp() != 0)
            m_pShield410->PreRenderUpdate();
    }
    m_oFistAttack.UpdateBillboards();
}

void AVlad::StopHelperEffect()
{
    AVladFistAttack *pHelper = &m_oFistAttack;
    if (pHelper->m_iRunning != 0)
        pHelper->Cancel();
}

TFLOAT AVlad::GetAttackDelay()
{
    if (m_iHealth >= m_iMaxHealth)
        return ABossData::ms_pSingleton->m_pTuning->m_fVladBarSpeed;
    TFLOAT fCurrent = (TFLOAT)m_iHealth;
    TFLOAT fMax = (TFLOAT)m_iMaxHealth;
    if (fCurrent < fMax * 0.1f)
        return ABossData::ms_pSingleton->m_pTuning->m_fVladBarSpeedHigh;
    TFLOAT fLow = ABossData::ms_pSingleton->m_pTuning->m_fVladBarSpeed;
    TFLOAT fHigh = ABossData::ms_pSingleton->m_pTuning->m_fVladBarSpeedHigh;
    return (fHigh - fLow) * (1.0f - (fCurrent - 0.1f) / fMax + 0.1f) + fLow;
}

TBOOL AVlad::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    if (a_iStart != 0) {
        if (m_pShield410->IsUp() != 0)
            m_pShield410->Lower();
    } else if (m_pShield410->IsUp() == 0) {
        m_pShield410->Raise();
    }
    return ANTCharEntity::SetInSequence(a_iStart, a_pSeq, a_iActor);
}

void AVlad::SetFrozen(TINT a_iUnk)
{
    static_cast<ANTWorldEntity *>(this)->SetVisible(a_iUnk ^ 1);
    if (m_pShield410->IsUp() != 0)
        m_pShield410->Lower();
    ADizzyStars *pEffect = m_pStunStars;
    if (pEffect->m_iShown != 0)
        pEffect->Stop();
    AEnemy::SetFrozen(a_iUnk);
}

inline TINT AVlad::GetEnemyType() { return 0x11; }

inline TINT AVlad::IsKnockedDown() { return (m_iAttackState ^ 8) == 0; }

// The original's last function constants, -1.0f and 0.0f, are read by no
// code: constants of functions the linker removed (TSTRIPPED). These
// stand-ins give them.
static TSTRIPPED TFLOAT AVlad_StrippedConstant1()
{
    return -1.0f;
}

static TSTRIPPED TFLOAT AVlad_StrippedConstant2()
{
    return 0.0f;
}
