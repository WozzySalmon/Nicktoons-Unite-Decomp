// AEnemy: the base of the enemies (include/game/AEnemy.h). Its code is the
// unit 0x7F0BC9B8-0x7F0C0AE4.

#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AEnemy.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AEnemyBoss.h"
#include "game/AEnemySchedule.h"
#include "game/AEntityHash.h"
#include "game/AModelInstance.h"
#include "game/APickup2.h"
#include "game/APlayerBehaviour.h"
#include "game/APickupSolid.h"
#include "game/APickupSubquestToken.h"
#include "game/APlayerEntity.h"
#include "game/APropPickupable.h"
#include "game/ARandom.h"
#include "game/AShield.h"
#include "game/ASoundManager.h"
#include "game/AEntityParams.h"
#include "game/AMotorComponentView.h"
#include "game/AHitAnimations.h"
#include "game/AToyPool.h"
#include "game/APropBreakable.h"
#include "game/ADoodleLure.h"
#include "game/ARewardPickups.h"
#include "game/ADizzyStars.h"
#include "game/AEnemyManager.h"
#include "game/APlayerManager.h"
#include "game/AGameplayData.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/ACollisionObject.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8Static.h"

// The attack-kind tests (game/ANTCharEntity.cpp and its neighbours).
TINT GetAttackPlayer(TINT a_iKind) __asm__("GetAttackPlayer__Fi");
TINT GetAttackKnockback(TINT a_iKind) __asm__("GetAttackKnockback__Fi");
TINT GetAttackDamage(TINT a_iKind) __asm__("GetAttackDamage__Fi");
TBOOL IsPlayerAttack(TINT a_iState) __asm__("IsPlayerAttack__Fi");
TBOOL IsEnemyAttack(TINT a_iState) __asm__("IsEnemyAttack__Fi");
TBOOL IsPropAttack(TINT a_iState) __asm__("IsPropAttack__Fi");
TBOOL IsPickupMessage(TINT a_iState) __asm__("IsPickupMessage__Fi");

// 1 when every hit counts (the cheat).
extern TINT g_iEveryHitCounts __asm__("g_iEveryHitCounts");
extern const TFLOAT g_fPi __asm__("g_fPi");

static TPString8Static s_strEnemyPersistant = "Persistant";
static TPString8Static s_strEnemyRecoil = "recoil";
static TPString8Static s_strEnemyDeath = "death";
static TPString8Static s_strEnemySpawn = "spawn";
static TPString8Static s_strEnemyIdleLoop = "idle_lp";
static TPString8Static s_strEnemyPooferPuff = "poofer_puff";

TDEFINE_CLASS_NORUNTIME(AEnemy, ANTCharEntity, 0x10000, 1);

// Finds the entities a sweep hits (slot 173): the AI's own targets, or, for
// an enemy on the player's side, the characters that are not.
class AEnemySweepCallback : public AEntityHashCallback {
public:
    AEnemySweepCallback(AEnemy *a_pEnemy, AAIBehaviour *a_pBehaviour) : m_pEnemy(a_pEnemy), m_pBehaviour(a_pBehaviour) {}
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);

    AEnemy *m_pEnemy;           // 0x4
    AAIBehaviour *m_pBehaviour; // 0x8
};

AEnemy::AEnemy(const TPString8 &a_rName)
    : ANTCharEntity(a_rName)
    , m_iKnockedDown(0)
    , m_fStunTimeLeft(0.0f)
    , m_fHideTime(-1.0f)
    , m_fGasHitDelay(-1.0f)
    , m_pDizzyStars(TNULL)
    , m_pToy(TNULL)
    , m_iFrozen(0)
    , m_iMinPickups(1)
    , m_iMaxPickups(1)
    , m_uiPickupKind(10)
    , m_pDoodleLure(TNULL)
    , m_fLureTime(0.0f)
    , m_fSleepDelay(0.0f)
    , m_pTrigger(TNULL)
    , m_fDamageFlashTime(0.0f)
    , m_iAsleep(0)
{
    m_pHitAnimations = new AHitAnimations(this);
    m_oEnemyFlags.Clear();
    m_oEnemyFlags.Set(1, TTRUE);
    m_oEnemyFlags.Set(2, TTRUE);
    m_oEnemyFlags2.Clear();
    m_oEntityFlags.Set(2, TFALSE);
    ANTCharEntity *pChar = this;
    pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
    pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0xA;
}

AEnemy::~AEnemy()
{
    delete m_pHitAnimations;
    m_pHitAnimations = TNULL;
}

void AEnemy::ProcessParams(AEntityParams *a_pProperties)
{
    TFLOAT fPersistant;
    if (a_pProperties->GetFloat(fPersistant, "Persistant")) {
        if (fPersistant > 0.0f) {
            m_oEnemyFlags.Set(0, TTRUE);
            m_oEnemyFlags2.Set(1, TTRUE);
        }
    }
    ANTWorldEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);
}

void AEnemy::Reset(TINT a_iUnk)
{
    {
        TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
        ref->SetBlendModeOpaque();
    }
    m_fSleepDelay = 0.0f;
    m_oEnemyFlags2.Set(6, TFALSE);
    m_oEnemyFlags.SetBit(0, a_iUnk);
    m_iLastAttack = -1;
    m_fHideTime = 0.0f;
    ANTCharEntity *pChar = this;
    SetVisible(a_iUnk);
    SetStunEffect(0);
    m_iAsleep = 0;
    if (a_iUnk == 1) {
        m_iHealth = m_iMaxHealth;
        m_oEnemyFlags2.Set(2, TFALSE);
        m_oEnemyFlags2.Set(3, TFALSE);
        m_fStunTimeLeft = -1.0f;
        m_fTargetScale = 1.0f;
        m_fCurrentScale = 0.99f;
        m_iKnockedDown = 0;
        m_fStunTime = 0.0f;
        pChar->m_iPendingLife = 0;
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        SetEnemyOpacity(1.0f);
        pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
        pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0xA;
        m_oComponents.m_pMotor->SetFacing(pChar->GetFacing());
        pChar->ResetComponents();
        FindComponent<AAISchedule>()->StartSchedule(0x13);
        return;
    }
    TRef<AModelInstance> ref(pChar->m_pAnimatable->GetModelRef());
    ref->m_vHitColour = TVector4::VEC_ZERO;
}

void AEnemy::MarkForSleep()
{
    m_oEnemyFlags2.Set(6, TTRUE);
}

void AEnemy::GoToSleep()
{
    if (m_fStunTimeLeft > 0.0f || (m_pDizzyStars != TNULL && m_pDizzyStars->m_iShown != 0)) {
        m_fStunTimeLeft = 0.0f;
        EndStun();
    }
    if (m_iAsleep == 0) {
        m_iAsleep = 1;
        ResetComponents();
    }
}

void AEnemy::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iFrozen != 0)
        return;
    if (m_fDamageFlashTime > 0.0f) {
        m_fDamageFlashTime -= a_fDeltaTime;
        if (m_fDamageFlashTime <= 0.0f) {
            ANTCharEntity *pChar = this;
            {
                TRef<AModelInstance> ref(pChar->m_pAnimatable->GetModelRef());
                ref->m_vHitColour = TVector4::VEC_ZERO;
            }
            m_fDamageFlashTime = 0.0f;
        }
    }
    switch (GetState()) {
    case 0xB:
    case 0xC:
    case 0xD:
    case 0x81:
        if (!IsHitAnimationDone())
            SetState(2, -1.0f);
        break;
    }
    if (IsDead()) {
        if (m_pDizzyStars != TNULL && m_pDizzyStars->m_iShown != 0)
            SetStunEffect(0);
        if (GetState() != 0x83) {
            OnDeath();
            Die();
        }
    }
    if (m_iKnockedDown != 0 && m_fStunTime == 0.0f) {
        m_fStunTimeLeft -= a_fDeltaTime;
        if (m_fStunTimeLeft <= 0.0f)
            m_iKnockedDown = 0;
    }
    ANTCharEntity *pChar = this;
    if (pChar->m_iPendingLife != 0)
        UpdatePendingLife(a_fDeltaTime);
    if (m_pDoodleLure != TNULL) {
        m_fLureTime -= a_fDeltaTime;
        if (m_fLureTime <= 0.0f) {
            m_pDoodleLure = TNULL;
            SetLureStarted(0);
        }
    }
    if (m_pToy != TNULL) {
        if (m_pToy->IsDead()) {
            ReleaseFromPoofer();
            OnDeath();
            Die();
        } else if (m_fHideTime > 0.0f) {
            m_fHideTime -= a_fDeltaTime;
            SetPosition(m_pToy->m_vTranslation);
        } else if (!m_pToy->IsHeld() && !m_pToy->IsThrown()) {
            ReleaseFromPoofer();
        }
    }
    if (m_fGasHitDelay > 0.0f)
        m_fGasHitDelay -= a_fDeltaTime;
    m_pHitAnimations->Update(a_fDeltaTime);
    if (m_oEnemyFlags.IsSet(0) == TTRUE) {
        if (m_oEnemyFlags2.IsSet(7) == TTRUE) {
            if ((pChar->m_iLOD == 1 && m_fCameraDistanceSq > 225.0f) || pChar->m_iLOD == 2) {
                if (m_oEnemyFlags2.IsSet(6) == TFALSE) {
                    m_fSleepDelay += a_fDeltaTime;
                    if (m_fSleepDelay >= 15.0f) {
                        MarkForSleep();
                        m_fSleepDelay = 0.0f;
                    }
                }
                if (CanBePossessed()) {
                    GoToSleep();
                    return;
                }
            } else {
                if (m_oEnemyFlags2.IsSet(6) == TTRUE) {
                    m_fSleepDelay = 0.0f;
                    m_oEnemyFlags2.Set(6, TFALSE);
                }
                if (m_iAsleep == 1)
                    m_iAsleep = 0;
            }
        }
        m_oAttackSlots.UpdateSlots(a_fDeltaTime);
        ANTCharEntity::Tick(a_fDeltaTime);
    }
    if (m_pDizzyStars != TNULL)
        m_pDizzyStars->Update(a_fDeltaTime);
}

TINT AEnemy::CanBePossessed()
{
    TBOOL bResult = TFALSE;
    if (!IsDead()) {
        if (!IsA(&AEnemyBoss::ms_oClass) && GetPossessed() == 0)
            bResult = IsKnockedDown() == 0;
    }
    return bResult;
}

void AEnemy::UpdateVisibility(void *a_pUnk, TINT a_iCount)
{
    // CONSTLOCAL: the original loads the 0 for SetEntityLOD into r29 before the
    // base call; the function matches only with it in a local. The name is a
    // guess.
    TINT iZero = 0;
    ANTWorldEntityAnimated::UpdateVisibility(a_pUnk, a_iCount);
    TBOOL bUnk = TTRUE;
    if (!(m_oComponents.m_pBehaviour->m_oFlags1C.m_Values[0] & 0x10))
        bUnk = TFALSE;
    if (bUnk)
        SetEntityLOD(iZero);
}

void AEnemy::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_pToy != TNULL || GetState() == 0x83 || m_oEnemyFlags2.IsSet(3))
        return;
    switch (a_iUnk) {
    case 0x59:
    case 0x68:
        if (GetPossessed() != 0) {
            APlayerEntity *pPlayer = (APlayerEntity *)(void *)m_pPossessor;
            pPlayer->EndPossession();
            pPlayer->HandleMessage(a_pUnk, a_iUnk, a_pOut);
        }
        OnDeath();
        Die();
        return;
    case 0x10:
    case 0x5D:
        if (GetPossessed() == 0)
            PutInPoofer();
        return;
    case 5:
        if (CanBeShrunk() && IsKnockedDown() && IsResized() == 0) {
            m_iKnockedDown = 0;
            m_fStunTimeLeft = -1.0f;
            m_fShrunkTime = AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkTime2;
            SetScale(AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkScale);
        }
        return;
    case 4:
        if (CanBeShrunk() && IsKnockedDown() && IsResized() == 0) {
            m_iKnockedDown = 0;
            m_fStunTimeLeft = -1.0f;
            m_fShrunkTime = AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkTime;
            SetScale(AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkScale);
        }
        return;
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
        if (m_iLastAttack == a_iUnk && IsInHitCooldown(a_iUnk))
            return;
        break;
    case 1:
    case 2:
        if (m_fGasHitDelay >= 0.0f)
            return;
        m_fGasHitDelay = 0.7f;
        break;
    }
    if (TakesDamageFrom(a_iUnk)) {
        {
            ANTCharEntity *pChar = this;
            TRef<AModelInstance> ref(pChar->m_pAnimatable->GetModelRef());
            ref->SetUnk50(GetHitFlashColour());
        }
        m_fDamageFlashTime = 0.2f;
        if (g_iEveryHitCounts == 1 || (g_iEveryHitCounts == 0 && !IsInHitCooldown(a_iUnk))) {
            TakeDamage(a_pUnk, a_iUnk, a_pOut);
            if (GetPossessed() == 0) {
                TINT iPlayer = GetAttackPlayer(a_iUnk);
                m_oEnemyFlags2.Set(0, TTRUE);
                if (IsDead() == 1 && iPlayer != 5)
                    APlayerManager::ms_pSingleton->GetPlayer(iPlayer)->OnKilledEnemy();
            } else {
                KnockBackFrom(a_pUnk, a_iUnk, a_pOut);
            }
        }
    }
    ANTCharEntity *pChar = this;
    if ((TUINT)(a_iUnk - 0x1A) <= 2) {
        m_iLastAttack = -1;
        pChar->m_iKnockbackKind = 0;
    } else {
        m_iLastAttack = a_iUnk;
    }
    if (IsPickupMessage(a_iUnk) && GetPossessed() != 0)
        reinterpret_cast<ANTWorldEntity *>(pChar->m_pPossessor)->HandleMessage(a_pUnk, a_iUnk, a_pOut);
    ANTCharEntity::HandleMessage(a_pUnk, a_iUnk, a_pOut);
}

void AEnemy::KnockBackFrom(void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition)
{
    if (!IsKnockedBack()) {
        m_oEnemyFlags2.Set(0, TTRUE);
        if (a_pPosition != TNULL) {
            StartKnockback(GetAttackKnockback(a_iKind), &(GetTranslation() - *a_pPosition));
            return;
        }
        if (a_pAttacker != TNULL)
            StartKnockback(GetAttackKnockback(a_iKind),
                        &(GetTranslation() - static_cast<ANTWorldEntity *>((TObject *)a_pAttacker)->GetTranslation()));
    }
}

void AEnemy::PlayHitSound(TINT a_iSound)
{
    ASoundManager::ms_pSingleton->PlayCue3D(0x72, m_vTranslation.AsVector3(), -1.0f);
    if ((TUINT)a_iSound <= 0x292)
        ASoundManager::ms_pSingleton->PlayCue3D(a_iSound, m_vTranslation.AsVector3(), -1.0f);
}

TBOOL AEnemy::TakesDamageFrom(TINT a_iKind)
{
    if (GetPossessed() == 0 && GetState() != 0x1B) {
        TBOOL bResult = TFALSE;
        if (IsPlayerAttack(a_iKind) || IsPropAttack(a_iKind) || a_iKind == 0x41)
            bResult = TTRUE;
        return bResult;
    }
    return IsEnemyAttack(a_iKind);
}

TBOOL AEnemy::IsInHitCooldown(TINT a_iUnk)
{
    return m_fHitCooldown > 0.0f;
}

void AEnemy::TakeDamage(void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition)
{
    ANTCharEntity *pChar = this;
    if (pChar->GetPossessed() == 0) {
        TINT iPlayer = GetAttackPlayer(a_iKind);
        if (IsInvulnerable() == 0) {
            TINT iHealth = -GetAttackDamage(a_iKind);
            if (iPlayer != 5) {
                if (APlayerManager::ms_pSingleton->GetPlayer(iPlayer)->m_iDamageBoost == 1)
                    iHealth *= 2;
                APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
                APlayerEntity *pPlayer = pPlayers->GetPlayer(GetAttackPlayer(a_iKind));
                if (pPlayer != TNULL && !pPlayer->IsPlayerControlled()) {
                    TINT iScale = *AGameplayData::ms_pSingleton->m_piAttackDamage;
                    iHealth = (TFLOAT)iHealth * ((TFLOAT)iScale / 100.0f);
                }
            }
            ApplyDamage(iHealth, a_pAttacker, a_iKind, a_pPosition);
        }
    } else {
        TINT iHealth = -GetAttackDamage(a_iKind);
        ((APlayerEntity *)(void *)pChar->m_pPossessor)->AddEnergy(iHealth);
    }
}

void AEnemy::ApplyDamage(TINT a_iUnk, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition)
{
    ANTCharEntity *pChar = this;
    if (IsResized() && GetAttackDamage(a_iKind) > 0) {
        pChar->ANTCharEntity::AddLife(-pChar->m_iHealth);
        return;
    }
    ANTCharEntity::AddLife(a_iUnk);
}

void AEnemy::SetStunEffect(TINT a_iUnk)
{
    if (m_pDizzyStars != TNULL) {
        if (a_iUnk) {
            if (m_pDizzyStars->m_iShown == 0)
                m_pDizzyStars->Start();
        } else if (m_pDizzyStars->m_iShown == 1) {
            m_pDizzyStars->Stop();
        }
    }
}

void AEnemy::OnDeath()
{
    {
        TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
        ref->SetBlendModeAlpha();
    }
    SetStunEffect(0);
    {
        // The motor's state picks the flags; both branches set both fields
        // (GCC merges the common stores).
        ANTCharEntity *pChar = this;
        if (m_oComponents.m_pMotor->m_iMoveMode == 2) {
            pChar->m_iCollisionFlags = -0xB1;
            pChar->m_pCollision->m_iFlags = 0;
        } else {
            pChar->m_iCollisionFlags = 0x40;
            pChar->m_pCollision->m_iFlags = 0;
        }
    }
    if (IsResized())
        SetScale(1.0f);
    ANTCharEntity *pChar = this;
    if (pChar->m_iHealth > 0)
        m_iHealth = 0;
    DropPickups();
}

void AEnemy::StopHitAnimation()
{
    m_pHitAnimations->Stop();
}

TBOOL AEnemy::IsHitAnimationDone()
{
    return m_pHitAnimations->IsDone();
}

void AEnemy::Die()
{
    FindComponent<AEnemySchedule>()->StartSchedule(0x10);
    SetState(0x83, -1.0f);
}

void AEnemy::UpdateDeathFade(TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    if (a_fUnk1 <= a_fUnk2 && a_fUnk2 > 0.0f)
        SetEnemyOpacity(1.0f - a_fUnk1 / a_fUnk2);
}

void AEnemy::DropPickups()
{
    if (m_iMaxPickups > 0 && m_oEnemyFlags2.IsSet(2) == TFALSE) {
        m_oEnemyFlags2.Set(2, TTRUE);
        TINT iMin = m_iMinPickups;
        TINT iCount;
        if (iMin == m_iMaxPickups)
            iCount = iMin;
        else
            iCount = ARandom::GetSingleton()->m_oRandom.GetInt(m_iMaxPickups - iMin) + iMin;
        TFLOAT fX = (iCount == 1) ? 0.0f : 1.0f;
        TVector4 vOffset(fX, -7.0f, 0.0f, 1.0f);
        TFLOAT fAngle = (2.0f * g_fPi) / iCount;
        for (TINT i = 0; i < iCount; i++) {
            if (m_uiPickupKind > 8)
                m_uiPickupKind = 2;
            if (!(ARandom::GetSingleton()->m_oRandom.GetFloatRange(0.0f, 100.0f) >
                  AGameplayData::ms_pSingleton->m_pPickups->m_fDropChance) &&
                m_uiPickupKind != 5) {
                TINT iPlayer = GetAttackPlayer(m_iLastAttack);
                APlayerEntity *pPlayer = TNULL;
                if (iPlayer != 5) {
                    APlayerEntity *pFound = APlayerManager::ms_pSingleton->GetPlayer(iPlayer);
                    pPlayer = pFound;
                }
                if (pPlayer != TNULL) {
                    if (pPlayer->m_iHealth <= pPlayer->m_iEnergy)
                        m_uiPickupKind = 1;
                    else
                        m_uiPickupKind = 0;
                }
            }
            APickup2 *pPickup = (APickup2 *)ARewardPickups::ms_pSingleton->TakePickup(m_uiPickupKind);
            if (pPickup != TNULL) {
                if (GetFirstTarget() != TNULL)
                    pPickup->AddTarget(GetFirstTarget());
                pPickup->SetMatrix(GetTransform());
                pPickup->SetPosition(m_vTranslation);
                vOffset.RotateY(fAngle);
                pPickup->Throw(static_cast<ANTWorldEntity *>(this), vOffset);
                if (pPickup->IsA(&APickupSolid::ms_oClass)) {
                    if (!pPickup->IsA(&APickupSubquestToken::ms_oClass))
                        ((APickupSolid *)pPickup)->StartBlink();
                }
            }
        }
    }
    if (m_iMaxPickups == 0 && GetFirstTarget() != TNULL && m_oEnemyFlags2.IsSet(2) == TFALSE) {
        m_oEnemyFlags2.Set(2, TTRUE);
        GetFirstTarget()->OnTriggered(this, TNULL);
    }
}

TINT AEnemy::Stun(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4)
{
    AStunTuning *pTimes = AGameplayData::ms_pSingleton->m_pStunTimes;
    m_fStunTime = 0.0f;
    TBOOL bStunned = TFALSE;
    if (a_iUnk4 != 0)
        bStunned = TTRUE;
    if (!bStunned) {
        if (m_oEnemyFlags.IsSet(1) == TTRUE) {
            switch (a_iUnk2) {
            case 0x28:
            case 0x29:
            case 0x2A:
            case 0x2B:
                m_fStunTime = pTimes->m_fUnk04;
                bStunned = TTRUE;
                break;
            case 0x1B:
                m_fStunTime = pTimes->m_fUnk10;
                bStunned = TTRUE;
                break;
            case 0x27:
                m_fStunTime = pTimes->m_fUnk18;
                bStunned = TTRUE;
                break;
            case 3:
                m_fStunTime = pTimes->m_fUnk20;
                bStunned = TTRUE;
                break;
            case 6:
                m_fStunTime = pTimes->m_fUnk24;
                bStunned = TTRUE;
                break;
            case 12:
                m_fStunTime = pTimes->m_fUnk2C;
                bStunned = TTRUE;
                break;
            case 13:
                m_fStunTime = pTimes->m_fUnk30;
                bStunned = TTRUE;
                break;
            }
        }
        if (!bStunned && m_oEnemyFlags.IsSet(2) == TTRUE) {
            switch (a_iUnk2) {
            case 0x1C:
                m_fStunTime = pTimes->m_fUnk10;
                bStunned = TTRUE;
                break;
            case 13:
                m_fStunTime = pTimes->m_fUnk30;
                bStunned = TTRUE;
                break;
            case 7:
                m_fStunTime = pTimes->m_fUnk28;
                bStunned = TTRUE;
                break;
            case 0x21:
                m_fStunTime = pTimes->m_fUnk1C;
                bStunned = TTRUE;
                break;
            default:
                return 0;
            }
        }
        if (!bStunned && !IsKnockedDown())
            return 0;
    }
    ChooseKnockbackState(GetAttackKnockback(a_iUnk2), 1, (const TVector4 *)a_iUnk3);
    if (a_iUnk3 == 0)
        return 0;
    KnockDown();
    return 1;
}

void AEnemy::JumpAwayFrom(const TVector4 &a_rcFrom)
{
    TVector4 vOffset = GetTranslation() - a_rcFrom;
    TVector4 vDirection = vOffset;
    vDirection.y = 0.0f;
    vDirection.Normalise();
    vDirection.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind1 /
                        AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind1);
    m_oComponents.m_pMotor->Push(vDirection, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind1, -15.0f);
    m_oComponents.m_pMotor->SetSteeringEnabled(1);
}

void AEnemy::KnockDown()
{
    m_iKnockedDown = 1;
    TVector4 vForward;
    TMatrix44 mTransform;
    {
        TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
        ref->GetMatrix(mTransform);
    }
    vForward = mTransform.AsBasisVector4(BASISVECTOR_FORWARD);
    vForward.Multiply(-1.0f);
    m_vKnockDirection = vForward;
    FindComponent<AEnemySchedule>()->StartSchedule(0x17);
}

void AEnemy::EndStun()
{
    SetStunEffect(0);
    m_oComponents.m_pMotor->SetSteeringEnabled(1);
}

void AEnemy::StartKnockback1()
{
    if (IsKnockedDown()) {
        FindComponent<AEnemySchedule>()->StartSchedule(0x17);
        return;
    }
    ANTCharEntity::StartKnockback1();
}

void AEnemy::StartKnockback2(const TVector4 &a_rcDirection)
{
    m_vKnockDirection = a_rcDirection;
    ANTCharEntity::StartKnockback2(a_rcDirection);
}

void AEnemy::StartKnockback3(const TVector4 &a_rcDirection)
{
    m_vKnockDirection = a_rcDirection;
    ANTCharEntity::StartKnockback3(a_rcDirection);
}

void AEnemy::StartKnockbackFall(TINT a_iState, const TVector4 &a_rcTarget)
{
    if (IsKnockedDown()) {
        m_vKnockback = a_rcTarget;
        m_iKnockbackKind = a_iState;
        FindComponent<AEnemySchedule>()->StartSchedule(0x17);
        return;
    }
    m_vKnockDirection = a_rcTarget;
    ANTCharEntity::StartKnockbackFall(a_iState, a_rcTarget);
}

void AEnemy::PutInPoofer()
{
    m_pToy = AToyPool::ms_pSingleton->TakeToy();
    if (m_pToy != TNULL) {
        SetVisible(0);
        m_fHideTime = AGameplayData::ms_pSingleton->m_pGeneral->m_fEnemyHideTime;
        m_pToy->SetPosition(m_vTranslation);
        m_pToy->SetVisible(1);
        m_pToy->SetInHash(1);
        m_pToy->m_pCollision->m_iFlags = g_uiSolidCollisionFlags;
        m_pToy->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 8;
        FindComponent<AEnemySchedule>()->SetEnabled(0);
        ANTCharEntity *pChar = this;
        pChar->m_pCollision->m_iFlags = 0;
        pChar->m_iCollisionFlags = 0x40;
        ASoundManager::ms_pSingleton->PlayCue3D(0x56, m_vTranslation.AsVector3(), -1.0f);
        SetStunEffect(0);
        ResetComponents();
    }
}

void AEnemy::ReleaseFromPoofer()
{
    if (m_pToy != TNULL) {
        SetVisible(1);
        SetPosition(m_pToy->m_vTranslation);
        AParticleManager *pParticles = AParticleManager::ms_pSingleton;
        pParticles->StartEffect(s_strEnemyPooferPuff.m_oString, GetCentre(), TVector4::VEC_NEGY, TTRUE);
        m_pToy->SetVisible(0);
        m_pToy->SetInHash(0);
        m_pToy->m_pCollision->m_iFlags = 0;
        m_pToy->m_iCollisionFlags = 0;
        FindComponent<AAISchedule>()->SetEnabled(1);
        ANTCharEntity *pChar = this;
        pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
        pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0xA;
        AToyPool::ms_pSingleton->ReturnToy(m_pToy);
        m_pToy = TNULL;
    }
}

void AEnemy::SetControlled(TINT a_iUnk, TObject *a_pOther)
{
    ANTCharEntity::SetControlled(a_iUnk, a_pOther);
    if (a_iUnk == 0) {
        m_fStunTime = AGameplayData::ms_pSingleton->m_pStunTimes->m_fUnk00;
        KnockDown();
        SetStunEffect(1);
        return;
    }
    m_iKnockedDown = 0;
    m_fStunTime = 0.0f;
    m_fStunTimeLeft = -1.0f;
    SetStunEffect(0);
}

TINT AEnemy::CanBeFrozen()
{
    TBOOL bResult = TFALSE;
    if (!IsDead() && m_pToy == TNULL && GetPossessed() == 0 &&
        (m_oComponents.m_pMotor->IsOnGround() || m_oComponents.m_pMotor->m_iMoveMode == 2))
        bResult = TTRUE;
    return bResult;
}

void AEnemy::OnFrozen(TINT a_iUnk)
{
    m_oEnemyFlags2.SetBit(3, a_iUnk);
    SetStunEffect(0);
    if (a_iUnk == 1) {
        ANTCharEntity *pChar = this;
        pChar->m_iCollisionFlags = 0x240;
        pChar->m_pCollision->m_iFlags = 0;
        FindComponent<AEnemySchedule>()->StartSchedule(0x16);
        return;
    }
    ANTCharEntity *pChar = this;
    pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 2;
    pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags | 2;
}

void AEnemy::OnIceCubeBroken()
{
    if (m_oEnemyFlags2.IsSet(3) == TTRUE) {
        OnDeath();
        Die();
    }
}

void AEnemy::PlayStateAnimation(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x1B:
        PlayLoopingAnimation(s_strEnemySpawn.m_oString);
        return;
    case 0x83:
        PlayLoopingAnimation(s_strEnemyDeath.m_oString);
        return;
    case 0xB:
    case 0xC:
    case 0xD:
    case 0x81:
        if (GetPossessed() != 0)
            ANTCharEntity::PlayStateAnimation(a_iUnk);
        return;
    }
    ANTCharEntity::PlayStateAnimation(a_iUnk);
}

void AEnemy::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName.GetPtr() == s_strEnemyRecoil.m_oString.GetPtr()) {
        m_iLastAttack = -1;
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        if (GetPossessed() != 0 && !IsDead())
            SetState(2, -1.0f);
    }
    if (m_pHitAnimations != TNULL)
        m_pHitAnimations->OnAnimationEnded(pFrame->m_strName);
}

TBOOL AEnemy::PlayLoopingAnimation(const TPString8 &a_rName)
{
    if (!m_pAnimatable->IsPlayingAnimation(a_rName)) {
        m_pAnimatable->PlayAnimation(a_rName);
        return TFALSE;
    }
    return TTRUE;
}

void AEnemy::SetFrozen(TINT a_iUnk)
{
    if (GetPossessed() == 0) {
        FindComponent<AAISchedule>()->SetEnabled(a_iUnk ^ 1);
        FindComponent<AAIBehaviour>()->SetEnabled(a_iUnk ^ 1);
        m_iFrozen = a_iUnk;
    }
}

void AEnemy::SetLure(ADoodleLure *a_pUnk)
{
    m_pDoodleLure = a_pUnk;
    SetLureStarted(1);
    m_fLureTime = AGameplayData::ms_pSingleton->m_pGeneral->m_fLuredTime;
}

void AEnemy::ClearLure()
{
    if (m_pDoodleLure != TNULL)
        SetLureEnded(1);
}

TBOOL AEnemy::GetLurePosition(TVector4 *a_pOut)
{
    TBOOL bResult = TFALSE;
    if (m_pDoodleLure != TNULL) {
        *a_pOut = m_pDoodleLure->GetDoodlePosition();
        bResult = TTRUE;
    }
    return bResult;
}

void AEnemy::TurnTowardsSelectedEnemy()
{
    ANTCharEntity *pChar = this;
    if (m_oComponents.GetBehaviour()->GetSelectedEnemy())
        m_pAttackTarget = (ANTWorldEntity *)m_oComponents.GetBehaviour()->GetSelectedEnemy();
    pChar->TurnTowardsTarget();
}

TBOOL AEnemy::OnFellOutOfWorld()
{
    NotifyRemoved();
    return TTRUE;
}

TBOOL AEnemy::CanAttackTarget(ANTCharEntity *a_pTarget)
{
    TBOOL bResult = TFALSE;
    if (!a_pTarget->IsA(&AShield::ms_oClass)) {
        if (m_oComponents.m_pBehaviour->IsTargetValid(a_pTarget))
            bResult = a_pTarget->IsDead() == 0;
    }
    return bResult;
}

// Stand-ins for twelve functions the original linker removed: each left a
// -2.0f, -5.0f and 1.0f in .rodata (0x8005C758-0x8005C7E7, after
// Unk7F0BF9E4's constant), and no retained code reads them.
#define AENEMY_STRIPPED_OFFSET(N)                                       \
    TSTRIPPED static void AEnemyStrippedOffset##N(TVector4 &a_rOut)     \
    {                                                                   \
        a_rOut.x = -2.0f;                                               \
        a_rOut.y = -5.0f;                                               \
        a_rOut.z = 1.0f;                                                \
    }
AENEMY_STRIPPED_OFFSET(0)
AENEMY_STRIPPED_OFFSET(1)
AENEMY_STRIPPED_OFFSET(2)
AENEMY_STRIPPED_OFFSET(3)
AENEMY_STRIPPED_OFFSET(4)
AENEMY_STRIPPED_OFFSET(5)
AENEMY_STRIPPED_OFFSET(6)
AENEMY_STRIPPED_OFFSET(7)
AENEMY_STRIPPED_OFFSET(8)
AENEMY_STRIPPED_OFFSET(9)
AENEMY_STRIPPED_OFFSET(10)
AENEMY_STRIPPED_OFFSET(11)
#undef AENEMY_STRIPPED_OFFSET

void AEnemy::SetState(TINT a_iState, TFLOAT a_fTime)
{
    ANTCharEntity::SetState(a_iState, a_fTime);
    switch (a_iState) {
    case 0xB: {
        const TVector4 &rcDir = m_oComponents.m_pMotor->GetFacing();
        TFLOAT fSide = m_vKnockDirection.DotProduct3(rcDir);
        m_pHitAnimations->Start(2, fSide >= 0.0f);
        break;
    }
    case 0x81: {
        const TVector4 &rcDir = m_oComponents.m_pMotor->GetFacing();
        TFLOAT fSide = m_vKnockDirection.DotProduct3(rcDir);
        m_pHitAnimations->Start(1, fSide >= 0.0f);
        break;
    }
    case 0xC:
    case 0xD: {
        const TVector4 &rcDir = m_oComponents.m_pMotor->GetFacing();
        TBOOL bSide = m_vKnockDirection.DotProduct3(rcDir) >= 0.0f;
        TINT iKind = -1;
        switch (m_iKnockbackKind) {
        case 4:
        case 5:
        case 6:
            iKind = 1;
            break;
        case 7:
        case 8:
        case 9:
            iKind = 2;
            break;
        }
        if (iKind != -1)
            m_pHitAnimations->Start(iKind, bSide);
        break;
    }
    case 0x1F:
        if (m_fStunTime > 0.0f) {
            m_fStunTimeLeft = m_fStunTime;
            m_fStunTime = 0.0f;
        }
        SetStunEffect(1);
        break;
    }
}

TBOOL AEnemy::MeleeAttack(const TVector4 &a_rDirection, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk1,
                          TINT a_iUnk2, TVector4 a_vVector)
{
    AEnemySweepCallback oCallback(this, (GetPossessed() != 0)
                                     ? reinterpret_cast<ANTWorldEntity *>(GetPossessor())->FindComponent<AAIBehaviour>()
                                     : m_oComponents.m_pBehaviour);
    TUINT32 uiCount = 0;
    TINT iHits = 0;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, a_fUnk1, &uiCount,
                                                                          &oCallback, 0, 0x1F4, 0);
    TINT iMask;
    if (GetPhasedOut() != TNULL)
        iMask = 0x10;
    else if (GetPossessed() != 0)
        iMask = 0xC1;
    else
        iMask = -0x93;
    for (TUINT32 i = 0; i < uiCount; i++) {
        ANTWorldEntity *pEntity = pResults[i].m_pEntity;
        if (pEntity->m_pCollision != TNULL && pEntity->m_pCollision->HasCollisionFlags(iMask)) {
            if (TVector4::Distance(m_vTranslation, pEntity->m_vTranslation) - pEntity->m_fEntityRadius < a_fUnk1) {
                TVector4 vDirection = pEntity->m_vTranslation - m_vTranslation;
                vDirection.Normalise();
                if (a_rDirection.DotProduct3(vDirection) > a_fUnk2) {
                    TVector4 vHit = pEntity->GetCentre() - vDirection * pEntity->m_fEntityRadius;
                    if (a_iUnk2 == 0 && pEntity->IsA(&APlayerEntity::ms_oClass) &&
                        ((APlayerEntity *)pEntity)->IsShieldUp()) {
                        ((APlayerEntity *)pEntity)->GetShield()->Lower();
                        ((APlayerEntity *)pEntity)->SetShielding(0);
                    }
                    if (pEntity->IsA(&APlayerEntity::ms_oClass)) {
                        if (((APlayerEntity *)pEntity)->IsShieldUp()) {
                            if (a_iUnk2 != 0) {
                                ((APlayerEntity *)pEntity)->GetShield()->HandleMessage(static_cast<TObject *>(this),
                                                                                     a_iUnk1, &vHit);
                            } else {
                                ((APlayerEntity *)pEntity)->GetShield()->Lower();
                                ((APlayerEntity *)pEntity)->SetShielding(0);
                                pEntity->HandleMessage(static_cast<TObject *>(this), a_iUnk1, &vHit);
                            }
                        } else {
                            pEntity->HandleMessage(static_cast<TObject *>(this), a_iUnk1, &vHit);
                        }
                    } else {
                        pEntity->HandleMessage(static_cast<TObject *>(this), a_iUnk1, &vHit);
                    }

                    if ((a_vVector == TVector4::VEC_ZERO) != TTRUE) {
                        pEntity->m_oComponents.m_pMotor->Push(a_vVector, 0.5f, -15.0f);
                        pEntity->SetState(3, -1.0f);
                    }
                    iHits++;
                    OnHitBy(pEntity, a_iUnk1);
                }
            }
        }
    }
    return iHits;
}

void AEnemy::StartKnockback(TINT a_iUnk, const TVector4 *a_pUnk)
{
    if (!IsHitAnimationDone())
        ANTCharEntity::StartKnockback(a_iUnk, a_pUnk);
}

// Stand-in for a function the original linker removed: its -1.0f
// (0x8005C7F8) follows MeleeAttack's constants.
TSTRIPPED static TFLOAT AEnemyStrippedNegOne() { return -1.0f; }

// The inline virtual functions, in the original's order.
inline void AEnemy::NotifyRemoved() { AEnemyManager::ms_pSingleton->ReturnEnemy(this); }
inline TBOOL AEnemy::IsSpawned() { return m_oEnemyFlags.IsSet(0) == TTRUE; }
inline void AEnemy::UpdateGetUp() {}
inline TINT AEnemy::CanBeControlled() { return 1; }
inline TBOOL AEnemy::IsPlayerControlled() { return GetPossessed(); }
inline TBOOL AEnemy::IsHostile() { return TTRUE; }
inline void AEnemy::OnPlayerAttack(ANTWorldEntity *a_pEntity, TINT a_iUnk) {}
inline TINT AEnemy::CanBeShrunk() { return 1; }
inline TINT AEnemy::IsKnockedDown() { return m_iKnockedDown; }
inline TBOOL AEnemy::HasLureStarted() { return m_oEnemyFlags2.IsSet(4) == TTRUE; }
inline void AEnemy::SetLureStarted(TBOOL a_bOn) { m_oEnemyFlags2.SetBit(4, a_bOn); }
inline TBOOL AEnemy::HasLureEnded() { return m_oEnemyFlags2.IsSet(5) == TTRUE; }
inline void AEnemy::SetLureEnded(TBOOL a_bOn) { m_oEnemyFlags2.SetBit(5, a_bOn); }
inline TBOOL AEnemy::CanBeKnockedDown() { return TFALSE; }
inline TBOOL AEnemy::CanBeLaunched() { return TFALSE; }
inline TVector4 AEnemy::GetHitFlashColour() { return TVector4(1.0f, -1.0f, -1.0f, 1.0f); }
inline void AEnemy::OnHitBy(ANTWorldEntity *a_pEntity, TINT a_iUnk) {}
inline void *AEnemy::GetLifeStep() { return *(void **)&AGameplayData::ms_pSingleton->m_pHud->m_fEnemyLifeStep; }
inline void AEnemy::SetEnemyOpacity(TFLOAT a_fUnk)
{
    TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
    ref->SetOpacity(a_fUnk);
}

// The sweep's filter, emitted after the inline functions of AEnemy.
inline TBOOL AEnemySweepCallback::Accept(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult = TFALSE;
    if (m_pBehaviour->IsTargetValid((ANTCharEntity *)a_pEntity) ||
        (m_pEnemy->GetPossessed() != 0 && a_pEntity->IsAttackableProp() && !a_pEntity->IsDead()))
        bResult = TTRUE;
    return bResult;
}
