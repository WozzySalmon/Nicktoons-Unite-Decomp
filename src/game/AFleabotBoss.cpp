// Unit 0x7F0FEC20-0x7F102344: AFleabotBoss (include/game/AFleabotBoss.h).

#include <new>
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
// These headers supply strings in the original's .rodata that no function
// here uses.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/AApplication.h"
#include "game/AModelInstance.h"
#include "game/AMotorComponent.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTCharEntity.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAISchedule.h"
#include "game/AAISteer.h"
#include "game/AEnemySchedule.h"
#include "game/AFleabotBoss.h"
#include "game/AFleabotBossBehaviour.h"
#include "game/AFleabotBossSchedule.h"
#include "game/APlayerBehaviour.h"
#include "game/ADizzyStars.h"
#include "game/AFleabotBossBar.h"
#include "game/AEnemyManager.h"
#include "game/AProjectileFleabotBossBomb.h"
#include "game/ABossData.h"
#include "game/AModelManager.h"
#include "game/AProjectileManager.h"
#include "game/APlayerManager.h"
#include "game/APlayerEntity.h"
#include "game/APlayerSchedule.h"
#include "game/ACameraController.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/ARandom.h"
#include "toshi/TRandom.h"

// Pooled strings held in other units.


extern TPString8 g_strBreakpoint __asm__("g_strBreakpoint");
extern const TFLOAT g_fPi __asm__("g_fPi");
extern TPString8 g_strFleabotboss __asm__("g_strFleabotboss");
extern AModelManager *g_pModelManager __asm__("g_pModelManager");
extern TPString8 g_strFleabotbossDustJumpdown __asm__("g_strFleabotbossDustJumpdown");
extern TPString8 g_strFleabotbossDustJumpup __asm__("g_strFleabotbossDustJumpup");
extern TPString8 g_strFleabotbossRecharge __asm__("g_strFleabotbossRecharge");
extern const TPString8 g_strIdle1 __asm__("g_strIdle1");
extern const TPString8 g_strIdleLp __asm__("g_strIdleLp");
extern TPString8 g_strJumpDown __asm__("g_strJumpDown");
extern TPString8 g_strJumpEnd __asm__("g_strJumpEnd");
extern TPString8 g_strJumpStart __asm__("g_strJumpStart");
extern TPString8 g_strJumpUp __asm__("g_strJumpUp");
extern TPString8 g_strRecoil __asm__("g_strRecoil");
extern TPString8 g_strPooledShadow __asm__("g_strPooledShadow");
extern TPString8 g_strShoot __asm__("g_strShoot");
extern TPString8 g_strStartRecharge __asm__("g_strStartRecharge");
extern TPString8 g_strStartTurn __asm__("g_strStartTurn");
extern TPString8 g_strStopRecharge __asm__("g_strStopRecharge");
extern TPString8 g_strPooledSummon __asm__("g_strPooledSummon");
extern TPString8 g_strTurnLeft __asm__("g_strTurnLeft");
extern TPString8 g_strTurnRight __asm__("g_strTurnRight");
extern TPString8 g_strFleabotMissile __asm__("g_strFleabotMissile");

extern const TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");

static TPString8Static s_strFleaBotBoss = "FleaBotBoss";

TClass *AFleabotBoss::GetClass() const { return &ms_oClass; }
TObject *AFleabotBoss::CreateTObject() { return new AFleabotBoss(); }
TObject *AFleabotBoss::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AFleabotBoss(); }

TClass AFleabotBoss::ms_oClass("AFleabotBoss", &AEnemyBoss::ms_oClass,
                               AFleabotBoss::CreateTObject, AFleabotBoss::CreateTObjectInPlace,
                               AFleabotBoss::InitialiseClass, AFleabotBoss::DeinitialiseClass,
                               0x10000, sizeof(AFleabotBoss), 16);

void AFleabotBoss::InitialiseClass() {}
void AFleabotBoss::DeinitialiseClass() {}

AFleabotBoss::AFleabotBoss()
    : AEnemyBoss(g_strFleabotboss), m_iStateAnimationPlaying(0), m_iRecharging(0), m_iHitsSinceLanding(0), m_iDamageLeft(0),
      m_iWaypoint(0), m_fPhaseTime(0.0f), m_fBombHoldTime(0.0f), m_fIdleDelay(0.0f), m_fShakeTime(-1.0f),
      m_fJumpTime(-1.0f), m_fHealTimer(-1.0f), m_fShakeStepTime(-1.0f)
{
    ANTWorldEntityAnimated::SetVisible(1);
    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();
    SetPlayerControlled(0);
    ANTCharEntity::SetHalfSize(TVector4(0.6f, 1.2f, 0.6f, 1.0f));
    {
        ANTCharEntity *pChar = this;
        pChar->m_fSpeed = 2.0f;
        pChar->m_fMoveSpeed = 2.0f;
        pChar->m_iMaxHealth = g_pBossData->m_piHealth[3];
        m_iHealth = pChar->m_iMaxHealth;
    }
    FindComponent<AMotorComponent>()->SetMaxSpeed(0.6f);
    ANTCharEntity *pChar = this;
    m_oEntityFlags.Set(2, TFALSE);
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iRightFootBone = oModel->GetBone(TString8("c_r_foot", TNULL));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iMainBone = oModel->GetBone(TString8("ch_main_locator", TNULL));
    }
    m_oGroundParticle.Init(g_pBossData->m_pTuning->m_fFleabotParticleColour, 0.0f, TVector4::VEC_ZERO);
    m_oGroundParticle.SetAlpha(1.0f);
    m_pDizzyStars = new ADizzyStars(pChar, -0.4f);
    m_pBomb = TNULL;
    SetPhase(0);
    m_iShakeStep = 0;

    m_oChargeUpEffect = g_pModelManager->CreateInstance(TString8("fx_fleabossbodychargeup", TNULL));
    m_oChargeUpEffect->SetBlendModeAlpha();
    m_oChargeUpEffect->SetVisible(0);
    m_oChargeUpEffect->SetUVWrap(0, 0);
    m_iChargeUpBone = m_oChargeUpEffect->GetBone(TString8("dummy01", TNULL));
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iOriginBone = oModel->GetBone(TString8("ch_origin", TNULL));
    }
    m_pImpactModel = g_pModelManager->CreateInstance(TString8("fx_fleabossgenimpact", TNULL));
    m_pImpactModel->SetBlendModeAlpha();
    m_pImpactModel->SetVisible(0);

    SetHudElement((AHarvesterWalkBar *)new AFleabotBossBar(pChar));
    FindWaypoints();
    Reset(0);
}

AFleabotBoss::~AFleabotBoss()
{
    if (m_pDizzyStars != TNULL)
        delete m_pDizzyStars;

    if (m_oChargeUpEffect) {
        AModelInstance *pModel = m_oChargeUpEffect.Get();
        m_oChargeUpEffect = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    if (m_pImpactModel) {
        AModelInstance *pModel = m_pImpactModel.Get();
        m_pImpactModel = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
}

void AFleabotBoss::FindWaypoints()
{
    TString8 oName((T2Allocator *)TNULL);
    for (TINT i = 0; i <= 4; i++) {
        oName.Format("waypoint0%d", i + 1);
        TPString8 oPooled = TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL);
        m_apWaypoints[i] = ANTWorldEntity::FindEntity(oPooled);
    }
    TPString8 oPooled = TPString8::Create(TStringPools::GetTPString8Pool(), "recharge", (TBOOL *)TNULL);
    m_apHomeWaypoints[0] = ANTWorldEntity::FindEntity(oPooled);
}
TVector4 AFleabotBoss::GetWantedPosition()
{
    if (GetUnk410() == 3 || GetUnk410() == 4) {
        return m_apHomeWaypoints[0]->m_vTranslation;
    }
    if (GetUnk410() == 1) {
        return m_apWaypoints[0]->m_vTranslation;
    }
    if (GetUnk410() == 5) {
        return m_apWaypoints[1]->m_vTranslation;
    }
    if (GetUnk410() == 2) {
        TFLOAT fBest = 0.0f;
        TVector4 vBest = static_cast<ANTWorldEntity *>(this)->m_vTranslation;
        for (TINT i = 0; i <= 4; i++) {
            TVector4 v = m_apWaypoints[i]->m_vTranslation;
            TFLOAT f = GetNearestCharacterDistanceSq(v, 8.0f);
            if (f > fBest) {
                fBest = f;
                vBest = m_apWaypoints[i]->m_vTranslation;
            }
        }
        return vBest;
    }
    return m_apWaypoints[m_iWaypoint]->m_vTranslation;
}
TVector4 AFleabotBoss::GetWantedFacing()
{
    // The direction the boss should face, flat on the ground: towards the
    // behaviour's target, towards the prop trigger, or straight ahead.
    TVector4 vDirection;
    if (GetUnk410() == 1 || GetUnk410() == 2 || GetUnk410() == 6 || GetUnk410() == 5) {
        AEntityComponentList &rComponents = m_oComponents;
        ANTCharEntity *pChar = this;
        if (rComponents.GetBehaviour()->GetSelectedEnemy() != TNULL) {
            rComponents.GetBehaviour()->GetEnemyPosition(&vDirection);
            vDirection -= GetTranslation();
            vDirection.NormaliseXZ();
            return vDirection;
        }
        return pChar->GetFacing();
    }
    if (GetUnk410() == 3 || GetUnk410() == 4) {
        TString8 oName((T2Allocator *)TNULL);
        // DEADLOCAL: 16 bytes of the original's frame that no instruction
        // touches; the function matches only with an unused local here. Its
        // type and name are guesses.
        TVector4 vUnused;
        oName.Format("FleabBossPropTrigger");
        ANTWorldEntity *pTrigger = ANTWorldEntity::FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        vDirection = pTrigger->GetTranslation() - GetTranslation();
        vDirection.NormaliseXZ();
        return vDirection;
    }
    return GetFacing();
}
void AFleabotBoss::Tick(TFLOAT a_fDeltaTime)
{
    if (m_oGroundParticle.HasParticle())
        m_oGroundParticle.UpdateAt(m_vTranslation, a_fDeltaTime);

    if (IsDead() && GetState() != 0x83) {
        OnDeath();
        if (m_pDizzyStars->m_iShown != 0)
            m_pDizzyStars->Stop();
        FindComponent<AFleabotBossSchedule>()->StartSchedule(0x10);
    }

    if (m_iRecharging == 1) {
        TMatrix44 oTransform;
        m_oChargeUpEffect->GetBoneMatrix(m_iChargeUpBone, oTransform);
        m_pImpactModel->SetMatrix(oTransform);
    }

    for (TINT i = 0; i < 2; i++)
        m_aLegs[i].Update(a_fDeltaTime);
    AFleabotShockwave::UpdateScrollCurve(a_fDeltaTime);

    if (m_pBomb != TNULL) {
        // A bomb is held: drop it after 2.2 seconds or once the target is
        // more than 45 degrees off the boss's facing.
        m_fBombHoldTime += a_fDeltaTime;
        if (m_fBombHoldTime > 2.2f)
            RemoveLaser();
        AEntityComponentList &rComponents = m_oComponents;
        if (rComponents.GetBehaviour()->GetSelectedEnemy() != TNULL) {
            TVector4 vTarget;
            TVector4 vForward;
            rComponents.GetBehaviour()->GetEnemyPosition(&vTarget);
            vTarget -= GetTranslation();
            vTarget.NormaliseXZ();
            vForward = GetFacing();
            vForward.NormaliseXZ();
            if (vForward.GetAngleBetweenVector(vTarget) > g_fPi * 0.25f) {
                RemoveLaser();
                FindComponent<AFleabotBossSchedule>()->StartSchedule(0x66);
            }
        }
    }

    if (m_iPhase == 4) {
        if (m_fHealTimer > 0.0f)
            m_fHealTimer -= a_fDeltaTime;
        if (m_iRecharging != 0 && m_fPhaseTime > 0.0f)
            m_fPhaseTime -= a_fDeltaTime;
    } else if (m_fPhaseTime > 0.0f) {
        m_fPhaseTime -= a_fDeltaTime;
    }

    if (GetState() == 0x61) {
        // Jumping up: once above the tuning height, come down.
        if (m_vTranslation.y < -g_pBossData->m_pTuning->m_fFleabotParticleColour) {
            SetState(0x62, -1.0f);
            m_fJumpTime = g_pBossData->m_pTuning->m_fFleabotJumpTime;
        }
    } else if (GetState() == 0x62) {
        if (m_fJumpTime < 0.0f) {
            TVector4 vPosition = m_vTranslation;
            vPosition.y = -g_pBossData->m_pTuning->m_fFleabotParticleColour;
            SetPosition(vPosition);
        } else if (m_oComponents.GetMotor()->IsOnGround() || m_oComponents.GetMotor()->m_iMoveMode == 2) {
            // Landed: stomp.
            m_iHitsSinceLanding = 0;
            SetState(0x63, -1.0f);
            if (GetUnk410() != 4 && GetUnk410() != 3 && m_iShakeStep == 0) {
                ANTCharEntity *pChar = this;
                for (TINT i = 0; i <= 1; i++) {
                    AFleabotShockwave *pLeg = &m_aLegs[i];
                    if (!pLeg->HasModels()) {
                        pLeg->Start(m_vTranslation, pChar->m_pCollision, 0, pChar);
                        break;
                    }
                }
                AParticleManager::ms_pSingleton->StartEffect(g_strFleabotbossDustJumpdown, m_vTranslation, TVector4::VEC_NEGY, 1);
                ACameraController::ms_pSingleton->AddShake(2, 0.08f, 0.5f);
            }
        }
    }

    if (m_fShakeTime > 0.0f)
        m_fShakeTime -= a_fDeltaTime;
    if (m_fJumpTime > 0.0f)
        m_fJumpTime -= a_fDeltaTime;

    if (m_iHitsSinceLanding >= g_pBossData->m_pTuning->m_iFleabotHitLimit &&
        FindComponent<AFleabotBossSchedule>()->CanScheduleInterrupt(0x68)) {
        FindComponent<AFleabotBossSchedule>()->StartSchedule(0x68);
        return;
    }
    CheckPhase(a_fDeltaTime);
    UpdateLaserSweep(a_fDeltaTime);
    AEnemyBoss::Tick(a_fDeltaTime);
}
void AFleabotBoss::CheckPhase(TFLOAT a_fDeltaTime)
{
    if (m_iPhase == 2 && ((ANTCharEntity *)this)->m_iHealth < ((ANTCharEntity *)this)->m_iMaxHealth) {
        if (m_fPhaseTime < 0.0f ||
            (TFLOAT)m_iDamageLeft > ((ANTCharEntity *)this)->m_iMaxHealth * g_pBossData->m_pTuning->m_fFleabotStaggerDamage) {
            SetPhase(3);
        }
    } else if (m_iPhase == 4) {
        if (m_fPhaseTime < 0.0f || ((ANTCharEntity *)this)->m_iHealth >= ((ANTCharEntity *)this)->m_iMaxHealth) {
            if ((TFLOAT)((ANTCharEntity *)this)->m_iHealth < ((ANTCharEntity *)this)->m_iMaxHealth * g_pBossData->m_pTuning->m_fFleabotLowHealth) {
                SetPhase(6);
            } else {
                SetPhase(1);
            }
        } else if (m_fHealTimer < 0.0f && m_iRecharging != 0) {
            ((ANTCharEntity *)this)->AddLife(1);
            ABossTuning *pTuning = g_pBossData->m_pTuning;
            m_fHealTimer = pTuning->m_fFleabotRechargeTime / (pTuning->m_fFleabotRechargeFraction * (TFLOAT)((ANTCharEntity *)this)->m_iMaxHealth);
        }
    } else if (m_iPhase == 6 && m_iWaypoint > 4) {
        m_iWaypoint = 0;
        SetPhase(2);
    }
}
void AFleabotBoss::SetPhase(TINT a_iState)
{
    if (m_iPhase == a_iState)
        return;
    m_iPhase = a_iState;
    switch (a_iState) {
    case 2: {
        ABossTuning *pTuning = g_pBossData->m_pTuning;
        if ((TFLOAT)((ANTCharEntity *)this)->m_iHealth < ((ANTCharEntity *)this)->m_iMaxHealth * pTuning->m_fFleabotLowHealth)
            m_fPhaseTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(pTuning->m_fFleabotMinDelay2, pTuning->m_fFleabotMaxDelay2);
        else
            m_fPhaseTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(pTuning->m_fFleabotMinDelay1, pTuning->m_fFleabotMaxDelay1);
        m_iDamageLeft = 0;
        break;
    }
    case 4:
        m_fPhaseTime = g_pBossData->m_pTuning->m_fFleabotRechargeTime;
        m_iRecharging = 0;
        break;
    case 6:
        m_iWaypoint = 0;
        m_iDamageLeft = 0;
        break;
    }
}
void AFleabotBoss::UpdateLaserSweep(TFLOAT a_fDeltaTime)
{
    // Shakes the camera in phases (m_iUnk414, 1 to 7) while m_fUnk440 is
    // positive. Each phase waits for the tuning's start time (0x8C), then
    // swings the angle over the tuning's duration (0x88) and moves on.
    if (m_fShakeTime > 0.0f) {
        ABossTuning *pTuning = g_pBossData->m_pTuning;
        TFLOAT fTime = (m_fShakeStepTime - pTuning->m_fFleabotShakeStart) / pTuning->m_fFleabotShakePeriod;
        TFLOAT fAngle;
        switch (m_iShakeStep) {
        case 1:
            fAngle = 0.0f;
            if (m_fShakeStepTime >= pTuning->m_fFleabotShakeDelay) {
                m_fShakeStepTime = 0.0f;
                m_iShakeStep = 2;
            }
            break;
        case 2:
            if (m_fShakeStepTime < pTuning->m_fFleabotShakeStart) {
                fAngle = 0.0f;
            } else {
                fAngle = fTime * pTuning->m_fFleabotShake1;
                if (fTime > 1.0f) {
                    m_fShakeStepTime = 0.0f;
                    m_iShakeStep = 3;
                }
            }
            break;
        case 3:
            if (m_fShakeStepTime < pTuning->m_fFleabotShakeStart) {
                fAngle = pTuning->m_fFleabotShake1;
            } else {
                fAngle = fTime * -pTuning->m_fFleabotShake1 + pTuning->m_fFleabotShake1;
                if (fTime > 2.0f) {
                    m_fShakeStepTime = 0.0f;
                    m_iShakeStep = 4;
                }
            }
            break;
        case 4:
            if (m_fShakeStepTime < pTuning->m_fFleabotShakeStart) {
                fAngle = -pTuning->m_fFleabotShake1;
            } else {
                fAngle = fTime * (pTuning->m_fFleabotShake2 + pTuning->m_fFleabotShake1) * 0.5f - pTuning->m_fFleabotShake1;
                if (fTime > 2.0f) {
                    m_fShakeStepTime = 0.0f;
                    m_iShakeStep = 5;
                }
            }
            break;
        case 5:
            if (m_fShakeStepTime < pTuning->m_fFleabotShakeStart) {
                fAngle = pTuning->m_fFleabotShake2;
            } else {
                fAngle = fTime * -pTuning->m_fFleabotShake2 + pTuning->m_fFleabotShake2;
                if (fTime > 2.0f) {
                    m_iShakeStep = 6;
                    m_fShakeStepTime = 0.0f;
                    if (m_iPhase == 4) {
                        SetPhase(5);
                        m_oChargeUpEffect->SetVisible(0);
                        m_pImpactModel->SetVisible(0);
                        m_iRecharging = 0;
                    }
                    FindComponent<AFleabotBossSchedule>()->StartSchedule(0x68);
                }
            }
            break;
        case 6:
            if (m_fShakeStepTime < pTuning->m_fFleabotShakeStart) {
                fAngle = -pTuning->m_fFleabotShake2;
            } else {
                fAngle = fTime * (pTuning->m_fFleabotShake3 + pTuning->m_fFleabotShake2) * 0.5f - pTuning->m_fFleabotShake2;
                if (fTime > 2.0f) {
                    m_fShakeStepTime = 0.0f;
                    m_iShakeStep = 7;
                }
            }
            break;
        case 7:
            if (m_fShakeStepTime < pTuning->m_fFleabotShakeStart) {
                fAngle = pTuning->m_fFleabotShake3;
            } else {
                fAngle = fTime * -pTuning->m_fFleabotShake3 + pTuning->m_fFleabotShake3;
                if (fTime > 1.0f) {
                    m_iShakeStep = 0;
                    m_fShakeStepTime = 0.0f;
                    for (TINT i = 0; i <= 3; i++) {
                        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
                        if (pPlayer->IsPlayerControlled())
                            pPlayer->SetState(0xB, -1.0f);
                        else
                            pPlayer->FindComponent<APlayerSchedule>()->StartSchedule(6);
                    }
                }
            }
            break;
        default:
            fAngle = 0.0f;
            break;
        }
        TMatrix44 oShake = TMatrix44::IDENTITY;
        oShake.RotateX2(-TMath::Abs(fAngle) * g_pBossData->m_pTuning->m_fFleabotShakePitch);
        oShake.RotateY2(fAngle * g_pBossData->m_pTuning->m_fFleabotShakeYaw);
        oShake.RotateZ2(fAngle);
        ACameraController::ms_pSingleton->m_pCamera->SetShakeMatrix(oShake);
        m_fShakeStepTime += a_fDeltaTime;
    } else {
        m_iShakeStep = 0;
    }
}
void *AFleabotBoss::CreateBehaviour()
{
    ANTWorldEntity *pOwner = static_cast<AEnemy *>(this);
    AFleabotBossBehaviour *pBehaviour =
        (AFleabotBossBehaviour *)AFleabotBossBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(pOwner);
    pBehaviour->m_pOwner = pOwner;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    pOwner->m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}
void AFleabotBoss::CreateSchedule()
{
    ANTWorldEntity *pOwner = static_cast<AEnemy *>(this);
    AFleabotBossSchedule *pSchedule =
        (AFleabotBossSchedule *)AFleabotBossSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(pOwner);
    pSchedule->m_pOwner = pOwner;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    pOwner->m_oComponents.AddComponent(pSchedule);
}
void AFleabotBoss::HandleMessage(void *a_pUnk, TINT a_iState, TVector4 *a_pOut)
{
    if (m_iPhase != 4 && m_iStateAnimationPlaying == 0) {
        switch (a_iState) {
        case 4:
        case 5:
        case 6:
        case 7:
            break;
        default:
            AEnemyBoss::HandleMessage(a_pUnk, a_iState, a_pOut);
            break;
        }
    }
}
void AFleabotBoss::ApplyDamage(TINT a_iUnk, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition)
{
    m_iHitsSinceLanding++;
    m_iDamageLeft -= a_iUnk;
    AEnemy::ApplyDamage(a_iUnk, a_pAttacker, a_iKind, a_pPosition);
}
void AFleabotBoss::SpawnMinions()
{
    // Summons mini fleabots at the waypoint best placed for them until there
    // are as many as the tuning allows.
    TINT iBest = 0;
    for (TINT iCount = ((AFleabotBossBehaviour *)m_oComponents.m_pBehaviour)->CountMiniFleabots();
         iCount < g_pBossData->m_pTuning->m_iMaxMiniFleabots; iCount++) {
        TFLOAT fBest = 0.0f;
        for (TINT i = 0; i <= 4; i++) {
            TVector4 v = m_apWaypoints[i]->m_vTranslation;
            TFLOAT f = GetNearestCharacterDistanceSq(v, 8.0f);
            if (f > fBest) {
                fBest = f;
                iBest = i;
            }
        }
        AEnemyManager::ms_pSingleton->Unk7F0C4380Default(0x15, m_apWaypoints[iBest]->m_vTranslation,
                                                        g_oIdentityQuat, TNULL);
    }
}
void AFleabotBoss::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() != pClass)
        return;

    if (pFrame->m_strName.GetPtr() == g_strStartTurn.GetPtr()) {
        TurnTowardsSelectedEnemy();
    } else if (pFrame->m_strName.GetPtr() == g_strStartRecharge.GetPtr()) {
        // Grab: the held model follows the claw bone.
        TMatrix44 oTransform;
        m_oChargeUpEffect->SetMatrix(GetTransform());
        GetAnimatable()->GetModelRef()->GetBoneMatrix(m_iOriginBone, oTransform);
        m_oChargeUpEffect->SetPosition(oTransform.GetTranslation());
        m_oChargeUpEffect->GetBoneMatrix(m_iChargeUpBone, oTransform);
        m_pImpactModel->SetMatrix(oTransform);
        m_oChargeUpEffect->SetVisible(1);
        m_pImpactModel->SetVisible(1);
        m_iRecharging = 1;
    } else if (pFrame->m_strName.GetPtr() == g_strStopRecharge.GetPtr()) {
        m_oChargeUpEffect->SetVisible(0);
        m_pImpactModel->SetVisible(0);
        m_iRecharging = 0;
    } else if (pFrame->m_strName.GetPtr() == g_strShoot.GetPtr()) {
        // Fire: a bomb at the target (the held one, or a new one) and two
        // more turned left and right of it.
        ANTCharEntity *pChar = this;
        ANTWorldEntity *pTarget = (ANTWorldEntity *)pChar->m_oComponents.GetBehaviour()->GetSelectedEnemy();
        if (pTarget == TNULL) {
            RemoveLaser();
            return;
        }
        TVector4 vVelocity;
        // DEADLOCAL: the original's frame has a 16-byte slot here (0x18), as
        // AMiniFleabot's, that no instruction touches. The size is known; the
        // type and the name are guesses.
        TVector4 vUnused;
        TVector4 vGun;
        TMatrix44 oTransform;
        {
            TRef<AModelInstance> oModel(GetAnimatable()->GetModelRef());
            oModel->GetBoneMatrix(m_iMainBone, oTransform);
        }
        oTransform.GetTranslation(vGun);
        vVelocity = (pTarget->GetTranslation() + pTarget->GetEyePosition()) / 2.0f - vGun;
        TFLOAT fSpeed;
        if (vVelocity.Magnitude() > g_pBossData->m_pAttackRanges->m_fFleabotSpeed)
            fSpeed = vVelocity.Magnitude();
        else
            fSpeed = g_pBossData->m_pAttackRanges->m_fFleabotSpeed;
        vVelocity.Normalise();
        vVelocity *= fSpeed * 1.2f;
        vVelocity.y = -5.0f;
        if (m_pBomb == TNULL) {
            m_pBomb = (AProjectileFleabotBossBomb *)AProjectileManager::ms_pSingleton->Fire(0x19, vGun, vVelocity);
            if (m_pBomb != TNULL) {
                m_fBombHoldTime = 0.0f;
                m_pBomb->m_pHolder = this;
                m_pBomb->SetBone(m_iMainBone);
            }
        }
        if (m_pBomb != TNULL) {
            m_fBombHoldTime = 0.0f;
            m_pBomb->Launch(vVelocity);
            m_pBomb = TNULL;
        }
        for (TINT i = 0; i <= 1; i++) {
            TVector4 vSide = vVelocity;
            TFLOAT fAngle = g_pBossData->m_pTuning->m_fFleabotShakeDegrees * 0.017453294f;
            if (i == 1)
                fAngle = -fAngle;
            vSide.RotateY(fAngle);
            AProjectileFleabotBossBomb *pBomb =
                (AProjectileFleabotBossBomb *)AProjectileManager::ms_pSingleton->Fire(0x19, vGun, vSide);
            if (pBomb != TNULL) {
                pBomb->m_pHolder = this;
                pBomb->SetBone(m_iMainBone);
                pBomb->Launch(vSide);
            }
        }
    } else if (pFrame->m_strName.GetPtr() == g_strBreakpoint.GetPtr()) {
        SpawnMinions();
    }
}
void AFleabotBoss::PlayStateAnimation(TINT a_iUnk)
{
    RemoveLaser();
    switch (a_iUnk) {
    case 0x64: {
        // Turn towards the behaviour's target (or keep facing ahead): the
        // turn animation depends on the side the target is on.
        ANTCharEntity *pChar = this;
        AEntityComponentList &rComponents = pChar->m_oComponents;
        TVector4 vToTarget;
        TVector4 vTarget;
        TVector4 vForward;
        TVector4 vCross;
        if (rComponents.GetBehaviour()->GetSelectedEnemy() != TNULL) {
            rComponents.GetBehaviour()->GetEnemyPosition(&vTarget);
            vToTarget = vTarget - GetTranslation();
        } else {
            vToTarget = GetFacing();
        }
        vToTarget.NormaliseXZ();
        vForward = GetFacing();
        vForward.NormaliseXZ();
        TFLOAT fAngle = vForward.GetAngleBetweenVector(vToTarget);
        vToTarget.NormaliseXZ();
        vCross.CrossProduct(vToTarget, vForward);
        if (vCross.y >= 0.0f && !m_pAnimatable->IsPlayingAnimation(g_strTurnRight))
            m_pAnimatable->PlayAnimation(g_strTurnRight);
        else if (vCross.y < 0.0f && !m_pAnimatable->IsPlayingAnimation(g_strTurnLeft))
            m_pAnimatable->PlayAnimation(g_strTurnLeft);
        break;
    }
    case 0x65: {
        // Throw a bomb from the gun bone at the behaviour's target.
        if (!m_pAnimatable->IsPlayingAnimation(g_strFleabotMissile))
            m_pAnimatable->PlayAnimation(g_strFleabotMissile);
        TVector4 vGun;
        TVector4 vVelocity;
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(GetAnimatable()->GetModelRef());
            oModel->GetBoneMatrix(m_iMainBone, oMatrix);
        }
        oMatrix.GetTranslation(vGun);
        m_oComponents.GetBehaviour()->GetEnemyPosition(&vVelocity);
        vVelocity -= GetTranslation();
        vVelocity.NormaliseXZ();
        vVelocity.y = -2.0f;
        vVelocity.Multiply(3.5f);
        m_pBomb = (AProjectileFleabotBossBomb *)AProjectileManager::ms_pSingleton->Fire(0x19, vGun, vVelocity);
        if (m_pBomb != TNULL) {
            m_fBombHoldTime = 0.0f;
            m_pBomb->m_pHolder = this;
            m_pBomb->SetBone(m_iMainBone);
        }
        break;
    }
    case 0x60:
        if (!m_pAnimatable->IsPlayingAnimation(g_strJumpStart))
            m_pAnimatable->PlayAnimation(g_strJumpStart);
        m_iStateAnimationPlaying = 1;
        break;
    case 0x61: {
        if (!m_pAnimatable->IsPlayingAnimation(g_strJumpUp))
            m_pAnimatable->PlayAnimation(g_strJumpUp);
        if (m_iPhase != 5)
            AParticleManager::ms_pSingleton->StartEffect(g_strFleabotbossDustJumpup, m_vTranslation, TVector4::VEC_NEGY, 1);
        TVector4 vVelocity = TVector4::VEC_ZERO;
        vVelocity.w = 1.0f;
        vVelocity.y = -50.0f;
        m_oComponents.GetMotor()->Push(vVelocity, 1.0f, -50.0f);
        break;
    }
    case 0x62: {
        if (m_iPhase == 1) {
            SetPhase(2);
        } else if (m_iPhase == 3) {
            SetPhase(4);
        } else if (m_iPhase == 5) {
            if ((TFLOAT)m_iHealth < (TFLOAT)m_iMaxHealth * g_pBossData->m_pTuning->m_fFleabotLowHealth)
                SetPhase(6);
            else
                SetPhase(2);
        }
        ANTCharEntity *pChar = this;
        AEntityComponentList &rComponents = pChar->m_oComponents;
        TVector4 vPosition = GetWantedPosition();
        rComponents.GetMotor()->SetVelocity(TVector4::VEC_ZERO);
        vPosition.y = -g_pBossData->m_pTuning->m_fFleabotParticleColour;
        TVector4 vVelocity = TVector4::VEC_ZERO;
        vVelocity.w = 1.0f;
        vVelocity.y = 50.0f;
        SetPosition(vPosition);
        rComponents.GetMotor()->Push(vVelocity, 0.0f, vVelocity.y);
        rComponents.GetMotor()->SetFacing(GetWantedFacing());
        if (!m_pAnimatable->IsPlayingAnimation(g_strJumpDown))
            m_pAnimatable->PlayAnimation(g_strJumpDown);
        break;
    }
    case 0x63: {
        if (!m_pAnimatable->IsPlayingAnimation(g_strJumpEnd))
            m_pAnimatable->PlayAnimation(g_strJumpEnd);
        ANTCharEntity *pChar = this;
        m_oComponents.GetMotor()->SetVelocity(TVector4::VEC_ZERO);
        m_iLastAttack = -1;
        pChar->m_iKnockbackKind = 0;
        break;
    }
    case 0x66:
        if (!m_pAnimatable->IsPlayingAnimation(g_strFleabotbossRecharge))
            m_pAnimatable->PlayAnimation(g_strFleabotbossRecharge);
        break;
    case 0x4E:
        if (!m_pAnimatable->IsPlayingAnimation(g_strPooledSummon))
            m_pAnimatable->PlayAnimation(g_strPooledSummon);
        break;
    case 0x81:
    case 0x03:
    case 0x0B: {
        ANTCharEntity *pChar = this;
        if (!pChar->m_pAnimatable->IsPlayingAnimation(g_strRecoil)) {
            pChar->m_pAnimatable->PlayAnimation(g_strRecoil);
            SetStateTimeOut(pChar->m_pAnimatable->GetAnimationDuration(g_strRecoil));
        }
        break;
    }
    default:
        AEnemy::PlayStateAnimation(a_iUnk);
        break;
    }
}
void AFleabotBoss::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    if (GetState() == 2) {
        m_fIdleDelay -= a_fDeltaTime;
        if (m_fIdleDelay <= 0.0f && m_pAnimatable->IsPlayingAnimation(g_strIdle1) == 0) {
            m_pAnimatable->PlayAnimation(g_strIdle1);
            m_fIdleDelay = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(2.0f, 6.0f);
        } else if (m_pAnimatable->IsPlayingAnimation(g_strIdle1) == 0 && m_pAnimatable->IsPlayingAnimation(g_strIdleLp) == 0) {
            m_pAnimatable->PlayAnimation(g_strIdleLp);
        }
    }
    ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
}
void AFleabotBoss::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName == g_strJumpEnd) {
        m_iStateAnimationPlaying = 0;
        if (m_iPhase == 6)
            m_iWaypoint++;
        return;
    }
    if (pFrame->m_strName == g_strJumpStart) {
        SetState(0x61, -1.0f);
        return;
    }
    AEnemy::OnAnimationEnd(a_pBreakpoint, a_pEntry);
}
void AFleabotBoss::RemoveLaser()
{
    if (m_pBomb != TNULL) {
        m_fBombHoldTime = 0.0f;
        m_pBomb->Finish();
        m_pBomb = TNULL;
    }
}
void AFleabotBoss::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_fShakeTime < 0.0f) {
        m_iShakeStep = 1;
        m_fShakeTime = 6.0f;
        m_fShakeStepTime = 0.0f;
    }
}

void AFleabotBoss::OnDeath()
{
    AGroundParticle *pEffect = &m_oGroundParticle;
    TBOOL bActive = 1;
    if (pEffect->m_pParticle == 0)
        bActive = 0;
    if (bActive != 0)
        pEffect->ReleaseParticle();
}

void AFleabotBoss::NotifyRemoved()
{
    AEnemyManager::ms_pSingleton->ReturnEnemy(this);
}


void AFleabotBoss::Reset(TINT a_iUnk)
{
    AEnemyBoss::Reset(a_iUnk);
    if (a_iUnk != 0) {
        if (ANTWorldEntity::FindEntity(s_strFleaBotBoss.m_oString) == TNULL) {
            ANTWorldEntity *pEntity = this;
            ANTWorldEntity::ms_oNameMap.Insert(s_strFleaBotBoss.m_oString, pEntity);
        }
        SetPhase(2);
        AFleabotBossSchedule *pSchedule = ((ANTWorldEntity *)this)->FindComponent<AFleabotBossSchedule>();
        pSchedule->StartSchedule(0x13);
        if (!m_oGroundParticle.HasParticle()) {
            AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(
                g_strPooledShadow, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
            AParticle *pParticle = pSystem->GetEmitter(g_strPooledShadow)->EmitOne();
            if (pParticle != TNULL) {
                pParticle->m_fSize = 5.0f;
                m_oGroundParticle.SetParticle(pParticle);
            }
        }
    }
}

// The original emits these two virtual functions after the static
// initialiser, so they are defined inline here.
inline TINT AFleabotBoss::GetEnemyType() { return 0x16; }
inline void AFleabotBoss::StartKnockback(TINT /*a_iUnk*/, const TVector4 * /*a_pUnk*/)
{
    // The original calls slot 99 of the character part (AEnemyBoss's
    // StartKnockback1), after stepping over AEnemy's 0x10-byte first base.
    StartKnockback1();
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AFleabotBoss_StrippedConstant()
{
    return -1.0f;
}
