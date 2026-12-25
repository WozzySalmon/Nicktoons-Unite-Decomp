// Unit 0x7F095BE0-0x7F09A928: AJimmy (include/game/AJimmy.h). The four-entry
// holder before it is game/AAttackSlots.cpp.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TObject.h"
#include "toshi/TPString8.h"
#include "game/AJimmy.h"
#include "game/AAnimatableObject.h"
#include "game/AToshiAnimationRef.h"
#include "game/AConsoleVar.h"
#include "game/ASoundManager.h"
#include "game/AGameplayData.h"
#include "game/AWeaponQuarterBackGear.h"
#include "game/AWeapon.h"
#include "game/AShield.h"
#include "game/ADizzyStars.h"
#include "game/AMissileEffect.h"
#include "toshi/TPString8Static.h"
#include "game/AWeaponAirBlaster.h"
#include "game/AWeaponShrinkGun.h"
#include "game/AWeaponFlareGun.h"
#include "game/AShieldJimmy.h"
#include "game/AJimmyBehaviour.h"
#include "game/AJimmySchedule.h"
#include "game/AModelInstance.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/APlayerInputComponent.h"
#include "game/AAnimatableObject.h"
#include "game/AWeaponManager.h"
#include "game/AShadowManagerView.h"
#include "game/AMotorComponentView.h"
#include "game/AActorComponent.h"
#include "game/ASSeqController.h"
#include "game/AVoiceData.h"
#include "game/AToshiAnimationRef.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/AShadowManager.h"
#include "game/TModelSceneObjectView.h"

extern TINT g_iUseCutsceneModels __asm__("g_iUseCutsceneModels");
extern TPString8 g_strBlasterAttach __asm__("g_strBlasterAttach"); // "BlasterAttach"
extern TPString8 g_strBlasterDetach __asm__("g_strBlasterDetach"); // "BlasterDetach"
extern TPString8 g_strFireBlaster __asm__("g_strFireBlaster"); // "FireBlaster"
extern TPString8 g_strJimmy __asm__("g_strJimmy");
extern TPString8 g_strJimmycs __asm__("g_strJimmycs");
extern TPString8 g_strJumpSlam __asm__("g_strJumpSlam");
extern TPString8 g_strDustRing __asm__("g_strDustRing");
extern TPString8 g_strJumpDown __asm__("g_strJumpDown"); // "jumpDown"
extern TPString8 g_strJumpDownSTATIC __asm__("g_strJumpDownSTATIC"); // "jumpDown_STATIC"
extern TPString8 g_strJumpEnd __asm__("g_strJumpEnd"); // "jumpEnd"
extern TPString8 g_strJumpEndSTATIC __asm__("g_strJumpEndSTATIC"); // "jumpEnd_STATIC"
extern TPString8 g_strJumpStart __asm__("g_strJumpStart"); // "jumpStart"
extern TPString8 g_strJumpStartSTATIC __asm__("g_strJumpStartSTATIC"); // "jumpStart_STATIC"
extern TPString8 g_strJumpUp __asm__("g_strJumpUp"); // "jumpUp"
extern TPString8 g_strJumpUpSTATIC __asm__("g_strJumpUpSTATIC"); // "jumpUp_STATIC"
TBOOL IsMoveState(TINT a_iIndex);

TDEFINE_CLASS(AJimmy, APlayerEntity, 0x10000, 16);

TPString8Static g_strAirBlastCharging = "airBlast_CHARGING";
TPString8Static g_strAirBlastCharged = "airBlast_CHARGED";
TPString8Static g_strAirBlastFireCharged = "airBlast_FIRE_CHARGED";
TPString8Static g_strAirBlastFire = "airBlast_FIRE";
TPString8Static g_strQBackFire01 = "qBack_FIRE01";
TPString8Static g_strQBackFire02 = "qBack_FIRE02";
TPString8Static g_strQBackCharging = "qBack_CHARGING";
TPString8Static g_strAllowSmash = "allowSmash";
TPString8Static g_strShrinkerOverload = "shrinker_OVERLOAD";
TPString8Static g_strShrinkerCharging = "shrinker_CHARGING";
TPString8Static g_strShrinkerCharged = "shrinker_CHARGED";
TPString8Static g_strShrinkerFire = "shrinker_FIRE";
TPString8Static g_strShrinkerFireLp = "shrinker_FIRE_lp";
TPString8Static g_strJumpAttackApexJimmy = "jumpAttack_Apex";
TPString8Static g_strJumpAttackDownJimmy = "jumpAttack_Down";
TPString8Static g_strJumpAttackEndJimmy = "jumpAttack_End";
TPString8Static g_strFlareGunCharged = "flareGun_CHARGED";
TPString8Static g_strFlareGunCharging = "flareGun_CHARGING";
TPString8Static g_strFlareGunFire = "flareGun_FIRE";
TPString8Static g_strFlareFire = "FlareFire";
TPString8Static g_strEndAirBlower = "EndAirBlower";
TPString8Static g_strBlasterRun = "Blaster_Run";
TPString8Static g_strBlasterWalk = "Blaster_Walk";
TPString8Static g_strBlasterIdle = "Blaster_Idle";
TPString8Static g_strBlasterStatJumpUp = "Blaster_Stat_Jump_Up";
TPString8Static g_strBlasterStatJumpDown = "Blaster_Stat_Jump_Down";
TPString8Static g_strBlasterStatJumpLand = "Blaster_Stat_Jump_Land";
TPString8Static g_strBlasterRunJumpUp = "Blaster_Run_Jump_Up";
TPString8Static g_strBlasterRunJumpDown = "Blaster_Run_Jump_Down";
TPString8Static g_strBlasterRunJumpLand = "Blaster_Run_Jump_Land";
TPString8Static g_strBlasterSkid = "Blaster_Skid";
TPString8Static g_strBlasterSkidTurn = "Blaster_Skid_Turn";
TPString8Static g_strFlareGunRun = "FlareGun_Run";
TPString8Static g_strFlareGunWalk = "FlareGun_Walk";
TPString8Static g_strFlareGunIdle = "FlareGun_Idle";
TPString8Static g_strFlareGunRunJumpUp = "FlareGun_Run_Jump_Up";
TPString8Static g_strFlareGunStatJumpUp = "FlareGun_Stat_Jump_Up";
TPString8Static g_strFlareGunStatJumpDown = "FlareGun_Stat_Jump_Down";
TPString8Static g_strFlareGunStatJumpLand = "FlareGun_Stat_Jump_Land";
TPString8Static g_strFlareGunRunJumpDown = "FlareGun_Run_Jump_Down";
TPString8Static g_strFlareGunRunJumpLand = "FlareGun_Run_Jump_Land";
TPString8Static g_strFlareGunSkid = "FlareGun_Skid";
TPString8Static g_strFlareGunSkidTurn = "FlareGun_Skid_Turn";
TPString8Static g_strAmusingAb01 = "amusing_AB01";
TPString8Static g_strAmusingFg01 = "amusing_FG01";
TPString8Static g_strSkid = "skid";


// ---------------------------------------------------------------------------
// AJimmy
// ---------------------------------------------------------------------------

static inline TMatrix44 Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight)
{
    TMatrix44 oResult;
    oResult.Multiply(a_rcLeft, a_rcRight);
    return oResult;
}

AConsoleVar cvJimmyRunspeed("jimmy_runspeed", 3.0f) __asm__("lbl_801273A4");

// The gear's charged colour (Jimmy's own colour table entry).
struct TJimmyColour {
    TFLOAT x, y, z, w;
};

AJimmy::AJimmy()
    : APlayerEntity(0, g_iUseCutsceneModels ? g_strJimmycs : g_strJimmy)
    , m_iHandBone(-1)
    , m_iHeadBone(-1)
    , m_pShrinkGun(TNULL)
    , m_fOverchargeTime(0.0f)
    , m_iUnk560(0)
    , m_fShrinkGunTime(0.0f)
{
    m_iMaxHealth = AGameplayData::ms_pSingleton->m_pHealth->m_iJimmy;
    m_iHealth = m_iMaxHealth;
    CreateBaseComponents();
    CreateInputComponent();
    CreateAIComponents();
    ResetComponents();
    AJimmy::SetHumanControlled(0);
    {
        TVector4 vColour(0.15f, 0.6f, 0.15f, 1.0f);
        ANTCharEntity::SetHalfSize(vColour);
    }
    UpdateRadius();
    m_pAirBlaster = new AWeaponAirBlaster;
    m_pAirBlaster->SetOwner(this);
    m_pShrinkGun = new AWeaponShrinkGun;
    m_pShrinkGun->SetOwner(this);
    m_pFlareGun = new AWeaponFlareGun;
    m_pFlareGun->SetOwner(this);
    m_pQuarterBackGear = new AWeaponQuarterBackGear;
    m_pQuarterBackGear->SetOwner(this);
    m_iHandBone = m_pAnimatable->GetModelRef()->GetBone(TString8("ch_r_locator"));
    m_iHeadBone = m_pAnimatable->GetModelRef()->GetBone(TString8("c_head"));
    m_pRibbonEffect = new AMissileEffect(this, 0x28, &g_strJumpSlam, &g_strDustRing, -0xB1, 1.0f);
    m_pPlayerDizzyStars = new ADizzyStars(this, -0.6f);
    m_pShield = new AShieldJimmy(this, 1.0f);
    AJimmy::SetWeapon(0);
    AWeaponManager::ms_pSingleton->SelectFirst(0);
    AJimmy::SetVisible(1);
    m_pAnimatable->GetModelRef()->SetCallback(ANTWorldEntity::UpdateAttachmentsCallback, this);
    m_strActorName = "jimmy";
    AShadowManagerView::ms_pSingleton->AddShadow(this, 0.85f);
    m_iIdleCue = -1;
    m_iOutOfEnergyCue = 0x82;
    m_iVoiceCue = 0x8B;
}

AJimmy::~AJimmy()
{
    if (m_pShield)
        delete m_pShield;
    if (m_pPlayerDizzyStars)
        delete m_pPlayerDizzyStars;
    if (m_pRibbonEffect)
        delete m_pRibbonEffect;
    if (m_pAirBlaster)
        delete m_pAirBlaster;
    if (m_pShrinkGun)
        delete m_pShrinkGun;
    if (m_pFlareGun)
        delete m_pFlareGun;
    if (m_pQuarterBackGear)
        delete m_pQuarterBackGear;
}

void *AJimmy::CreateBehaviour()
{
    AJimmyBehaviour *pBehaviour = (AJimmyBehaviour *)AJimmyBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(this);
    pBehaviour->m_pOwner = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(static_cast<TObject *>(pBehaviour));
    return pBehaviour;
}

void AJimmy::CreateSchedule()
{
    AJimmySchedule *pSchedule = (AJimmySchedule *)AJimmySchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(this);
    pSchedule->m_pOwner = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(static_cast<TObject *>(pSchedule));
}

void AJimmy::CheckLanding()
{
    TVector4 vVelocity;
    switch (GetState()) {
    case 0x14:
    case 0x16:
        m_oComponents.m_pMotor->GetVelocity(vVelocity);
        if (m_oComponents.m_pMotor->FindGroundContact(0.2f, TNULL) != 0 || m_oComponents.m_pMotor->IsOnGround() != 0) {
            if (vVelocity.y >= 0.0f) {
                m_pAnimatable->StopAnimation(g_strJumpStart);
                m_pAnimatable->StopAnimation(g_strJumpUp);
                m_pAnimatable->StopAnimation(g_strJumpDown);
                m_pAnimatable->StopAnimation(g_strJumpEnd);
                m_pAnimatable->StopAnimation(g_strJumpStartSTATIC);
                m_pAnimatable->StopAnimation(g_strJumpUpSTATIC);
                m_pAnimatable->StopAnimation(g_strJumpDownSTATIC);
                m_pAnimatable->StopAnimation(g_strJumpEndSTATIC);
                SetState(0x17, -1.0f);
            }
        }
        break;
    case 0x17:
        break;
    }
}

// Per-frame update (slot 11): updates the weapons and runs Jimmy's timers.
void AJimmy::Tick(TFLOAT a_fDeltaTime)
{
    if (IsAttacking() && m_iWeapon != 2)
        TurnTowardsTarget();
    APlayerEntity::Tick(a_fDeltaTime);
    m_pAirBlaster->Update(a_fDeltaTime);
    m_pShrinkGun->Update(a_fDeltaTime);
    m_pFlareGun->Update(a_fDeltaTime);
    m_pQuarterBackGear->Update(a_fDeltaTime);
    AShrinkAimEffect &rAim = m_pShrinkGun->m_aRays[0];
    if (rAim.IsAiming() && rAim.m_pTarget) {
        TVector4 vTarget;
        m_pShrinkGun->GetAimDirection(vTarget);
        m_oComponents.m_pMotor->SetFacing(vTarget);
    }
    if (m_fOverchargeTime > 0.0f) {
        m_fOverchargeTime -= a_fDeltaTime;
        if (m_fOverchargeTime <= 0.0f) {
            m_pShrinkGun->GetMaxTargets();
            SetState(7, -1.0f);
            m_oComponents.m_pMotor->StopImmediate();
            m_oComponents.m_pMotor->SetSteeringEnabled(0);
            m_oComponents.m_pMotor->SetFaceVelocity(0);
        }
    }
    if (GetState() == 0x89)
        m_oComponents.m_pMotor->SetMovementLocked(1);
    if (m_pQuarterBackGear && m_pQuarterBackGear->m_bRunning == TTRUE && !m_pQuarterBackGear->HasEnergyLeft())
        EndGearCharge(0);
    if (m_fShrinkGunTime > 0.0f) {
        m_fShrinkGunTime -= a_fDeltaTime;
        if (m_fShrinkGunTime <= 0.0f) {
            m_fShrinkGunTime = 0.0f;
            SetWeapon(m_iNextWeapon);
        }
    }
}

// Moves the weapon in use to Jimmy's hand ("ch_r_locator"), and the flare
// gun's goggles to his head ("c_head").
void AJimmy::UpdateWeaponAttachments()
{
    if (m_pWeaponInUse == TNULL)
        return;
    TMatrix44 oHand;
    TMatrix44 oLocal;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->GetBoneLocalMatrix(m_iHandBone, oHand);
    }
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->m_pSceneObject->GetLocalMatrixImp(oLocal);
    }
    oMatrix = Multiply(oLocal, oHand);
    m_pWeaponInUse->GetModel()->SetMatrix(oMatrix);
    if (m_iWeapon == 3) {
        AModelInstance *pGoggles = m_pFlareGun->m_pGoggles;
        TMatrix44 oHead;
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->GetBoneLocalMatrix(m_iHeadBone, oHead);
        }
        oMatrix = Multiply(oLocal, oHead);
        pGoggles->SetMatrix(oMatrix);
    }
}

void AJimmy::UpdateJumpStates(TFLOAT a_fDeltaTime)
{
    if (m_iAttackState != 2) {
        ANTCharEntity::UpdateJumpStates(a_fDeltaTime);
    }
}

TBOOL AJimmy::SetWeapon(TINT a_iState)
{
    if (a_iState == 1)
        m_fShrinkGunTime = AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkGunCharge + 5.0f;
    else
        m_fShrinkGunTime = 0.0f;
    ClearQueuedVoice();
    if (m_pPossessedCharacter != TNULL)
        EndPossession();
    if (m_pWeaponInUse != TNULL) {
        if (m_pQuarterBackGear->m_iEquipped == 1 && (a_iState == 1 || a_iState == 2)) {
            if (m_pWeaponInUse == m_pShrinkGun)
                m_pWeaponInUse->SetVisible(0);
        } else {
            m_pWeaponInUse->SetVisible(0);
            m_pQuarterBackGear->SetEquipped(0);
        }
        m_pWeaponInUse = TNULL;
    }
    if (m_iWeapon != a_iState) {
        StopWeaponAnimations();
        if (m_iWeapon == 1 && m_pAnimatable->IsPlayingAnimation(g_strShrinkerCharged.m_oString)) {
            m_pAnimatable->StopAnimation(g_strShrinkerCharged.m_oString);
            m_fOverchargeTime = 0.0f;
        }
    }
    switch (a_iState) {
    case -1:
        break;
    case 0:
        m_pWeaponInUse = m_pAirBlaster;
        UpdateWeaponAttachments();
        m_iNextWeapon = a_iState;
        PlayBlasterAnimation(GetState(), -1.0f);
        break;
    case 1:
        m_pWeaponInUse = m_pShrinkGun;
        UpdateWeaponAttachments();
        QueueVoice(0x87, AVoiceData::ms_pSingleton->m_pPlayers->m_fJimmyWeaponDelay);
        break;
    case 3:
        m_pWeaponInUse = m_pFlareGun;
        UpdateWeaponAttachments();
        m_iNextWeapon = a_iState;
        PlayFlareGunAnimation(GetState(), -1.0f);
        break;
    case 2:
        m_iNextWeapon = a_iState;
        m_pWeaponInUse = m_pQuarterBackGear;
        m_pQuarterBackGear->SetEquipped(1);
        break;
    }
    m_pWeaponInUse->SetVisible(1);
    return APlayerEntity::SetWeapon(a_iState);
}

// Animation breakpoints (slot 138): attaching, detaching and firing the
// weapons.
void AJimmy::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    TBOOL bHandled = TFALSE;

    if (pFrame->GetClass() == pClass) {
        if (pFrame->m_strName == g_strBlasterAttach) {
            UpdateWeaponAttachments();
            bHandled = TTRUE;
        } else if (pFrame->m_strName == g_strBlasterDetach) {
            bHandled = TTRUE;
            SetWeapon(-1);
        } else if (pFrame->m_strName == g_strFireBlaster) {
            if (m_pAirBlaster == m_pWeaponInUse) {
                TMatrix44 oMatrix;
                TVector4 vPos;
                {
                    TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
                    oModel->GetBoneMatrix(m_iHandBone, oMatrix);
                }
                oMatrix.GetTranslation(vPos);
                TVector4 vDirection = GetAimDirection(this, vPos);
                bHandled = TTRUE;
                m_pAirBlaster->FireCharged(&vDirection);
            }
        } else if (g_strFlareFire.m_oString == pFrame->m_strName) {
            if (m_pFlareGun == m_pWeaponInUse) {
                TVector4 vPos;
                TMatrix44 oMatrix;
                TINT iNozzle = m_pFlareGun->GetModel()->GetBone(TString8("nozzle"));
                m_pWeaponInUse->GetModel()->GetBoneMatrix(iNozzle, oMatrix);
                oMatrix.GetTranslation(vPos);
                TVector4 vDirection = GetAimDirection(this, vPos);
                if (m_pAttackTarget == TNULL) {
                    m_pFlareGun->FireFlare(vDirection, TNULL);
                } else {
                    TVector4 vTarget = m_pAttackTarget->m_vTranslation;
                    m_pFlareGun->FireFlare(vDirection, &vTarget);
                }
                m_pFlareGun->m_iCharged = 0;
                bHandled = TTRUE;
            }
        } else if (g_strEndAirBlower.m_oString == pFrame->m_strName) {
            m_iAttackState = 0;
            bHandled = TTRUE;
            m_oComponents.m_pMotor->SetMaxSpeed(m_fMoveSpeed * m_fSpeedBoost + m_fMoveSpeed);
            ResetCharge();
        }
    }

    if (!bHandled)
        APlayerEntity::OnAnimationBreakpoint(a_pBreakpoint, a_pUnk);
}

// Animation ends (slot 140): the jump landings and the weapons' charge and
// fire animations. a_pBreakpoint is the animated object.
void AJimmy::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    TBOOL bHandled = TTRUE;

    if (GetState() == 0x17) {
        if (pFrame->m_strName == g_strJumpEndSTATIC) {
            ReturnToIdle(1);
            AToshiAnimationRef *pAnim = m_pAnimatable->m_oAnimations.GetMainAnimation();
            if (pAnim != TNULL) {
                pAnim->SetWeight(1.0f);
                PlayWeaponAnimation(2, 1.0f);
                pAnim->m_pSkeleton->UpdateState();
            }
        } else if (pFrame->m_strName == g_strJumpEnd) {
            SetState(1, -1.0f);
            AToshiAnimationRef *pAnim = m_pAnimatable->m_oAnimations.GetMainAnimation();
            if (pAnim != TNULL) {
                pAnim->SetWeight(1.0f);
                PlayWeaponAnimation(1, 1.0f);
                pAnim->m_pSkeleton->UpdateState();
            }
        }
    } else {
        bHandled = TFALSE;
    }

    if (pFrame->m_strName == g_strAirBlastCharging.m_oString) {
        if (m_iCharging == 0) {
            m_iAttackState = 1;
            m_pAnimatable->PlayAnimation(g_strAirBlastFire.m_oString);
        } else {
            OnWeaponCharged();
        }
        bHandled = TTRUE;
    } else if (pFrame->m_strName == g_strAirBlastFire.m_oString) {
        TINT iState = GetState();
        if (iState == 2)
            PlayWeaponAnimation(2, 1.0f);
        else
            PlayWeaponAnimation(iState, -1.0f);
        bHandled = TTRUE;
    } else if (pFrame->m_strName == g_strAirBlastFireCharged.m_oString) {
        bHandled = TTRUE;
        PlayWeaponAnimation(GetState(), -1.0f);
    } else if (pFrame->m_strName == g_strQBackFire01.m_oString || pFrame->m_strName == g_strQBackFire02.m_oString) {
        if (m_pQuarterBackGear->m_bRunning == TTRUE) {
            bHandled = TTRUE;
            m_pAnimatable->PlayAnimation(g_strQBackFire02.m_oString);
        } else {
            EndGearCharge(0);
            bHandled = TTRUE;
        }
    } else if (pFrame->m_strName == g_strQBackCharging.m_oString) {
        if (m_iCharging == 0) {
            if (m_iUnk560 == 0) {
                m_iAttackState = 1;
                m_pQuarterBackGear->StopCharge();
                m_pAnimatable->PlayAnimation(g_strQBackFire01.m_oString);
                SetState(0x87, -1.0f);
                m_oComponents.m_pMotor->SetFaceVelocity(0);
                m_pAttackTarget = FindTarget(1, 0);
                TVector4 vDirection = GetAimDirection(this, m_vTranslation);
                vDirection.NormaliseXZ();
                m_pQuarterBackGear->StartDash(vDirection, TFALSE);
                SetFacingDirection(vDirection);
                SetCallingForHelp(0);
                m_iUnk560 = 1;
            }
        } else {
            OnWeaponCharged();
        }
        bHandled = TTRUE;
    } else if (pFrame->m_strName == g_strShrinkerFire.m_oString) {
        if (m_pAttackTarget != TNULL) {
            // The shrink gun ignores the vector.
            m_pShrinkGun->Fire(*(const TVector4 *)TNULL, TFALSE);
            m_iFiringShrinker = 0;
            m_pAttackTarget = TNULL;
        }
        bHandled = TTRUE;
        m_pAnimatable->PlayAnimation(g_strShrinkerFireLp.m_oString);
    } else if (pFrame->m_strName == g_strShrinkerFireLp.m_oString) {
        m_iAttackState = 0;
        bHandled = TTRUE;
        m_oComponents.m_pMotor->SetMaxSpeed(m_fMoveSpeed * m_fSpeedBoost + m_fMoveSpeed);
        SetWeapon(m_iNextWeapon);
        StopAttack();
        ResetCharge();
    } else if (pFrame->m_strName == g_strShrinkerOverload.m_oString) {
        bHandled = TTRUE;
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        m_oComponents.m_pMotor->SetFaceVelocity(1);
        m_iAttackState = 0;
        ReturnToIdle(1);
        SetWeapon(m_iNextWeapon);
    } else if (pFrame->m_strName == g_strShrinkerCharging.m_oString) {
        if (m_iCharging == 0 && m_pAttackTarget != TNULL) {
            m_iAttackState = 1;
            m_pAnimatable->PlayAnimation(g_strShrinkerFire.m_oString);
            m_iFiringShrinker = 1;
            SetState(0x84, -1.0f);
            m_oComponents.m_pMotor->StopImmediate();
            m_oComponents.m_pMotor->SetSteeringEnabled(0);
            m_oComponents.m_pMotor->SetFaceVelocity(0);
        } else if (FindComponent<APlayerInputComponent>()->m_iActionHeld == 1) {
            OnWeaponCharged();
        }
        bHandled = TTRUE;
    } else if (pFrame->m_strName == g_strShrinkerCharged.m_oString) {
        if (!((AAnimatableObject *)a_pBreakpoint)->IsPlayingAnimation(g_strShrinkerOverload.m_oString) && m_pAttackTarget != TNULL) {
            m_iAttackState = 1;
            m_pAnimatable->PlayAnimation(g_strShrinkerFire.m_oString);
            m_iFiringShrinker = 1;
            m_fOverchargeTime = 0.0f;
            SetState(0x84, -1.0f);
            m_oComponents.m_pMotor->StopImmediate();
            m_oComponents.m_pMotor->SetSteeringEnabled(0);
            m_oComponents.m_pMotor->SetFaceVelocity(0);
        }
        bHandled = TTRUE;
    } else if (pFrame->m_strName == g_strAirBlastCharged.m_oString) {
        if (m_iAttackState == 2) {
            m_iAttackState = 1;
            m_pAnimatable->PlayAnimation(g_strAirBlastFireCharged.m_oString);
        }
    } else if (g_strFlareGunCharged.m_oString == pFrame->m_strName) {
        if (m_iAttackState == 2) {
            m_iAttackState = 1;
            m_pAnimatable->PlayAnimation(g_strFlareGunFire.m_oString);
        }
        bHandled = TTRUE;
    } else if (g_strFlareGunCharging.m_oString == pFrame->m_strName) {
        if (m_iCharging == 0) {
            m_iAttackState = 1;
            m_pAnimatable->PlayAnimation(g_strFlareGunFire.m_oString);
        } else {
            OnWeaponCharged();
        }
        bHandled = TTRUE;
    } else if (g_strFlareGunFire.m_oString == pFrame->m_strName) {
        m_iAttackState = 0;
        SetState(2, -1.0f);
        bHandled = TTRUE;
        ResetCharge();
        PlayWeaponAnimation(GetState(), -1.0f);
    } else if (g_strAmusingAb01.m_oString == pFrame->m_strName) {
        m_iPlayingIdle = 0;
        bHandled = TTRUE;
        PlayWeaponAnimation(GetState(), 1.0f);
    } else if (g_strAmusingFg01.m_oString == pFrame->m_strName) {
        m_iPlayingIdle = 0;
        bHandled = TTRUE;
        PlayWeaponAnimation(GetState(), 1.0f);
    }

    if (!bHandled)
        APlayerEntity::OnAnimationEnd(a_pBreakpoint, a_pEntry);
}

void AJimmy::OnWeaponCharged()
{
    switch (m_iWeapon) {
    case 0: {
        AToshiAnimationRef *pAnim = m_pAnimatable->PlayAnimation(g_strAirBlastCharged.m_oString);
        if (pAnim != TNULL)
            pAnim->SetWeight(1.0f);
        break;
    }
    case 3:
        m_pAnimatable->PlayAnimation(g_strFlareGunCharged.m_oString);
        m_pFlareGun->m_iCharged = 1;
        break;
    case 1:
        m_fOverchargeTime = AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkGunCharge;
        m_pAnimatable->PlayAnimation(g_strShrinkerCharged.m_oString);
        if (m_iNextWeapon == 2)
            StartGear();
        break;
    case 2:
        m_oComponents.m_pMotor->SetSkiddingDisabled(1);
        m_pQuarterBackGear->StartRun();
        m_pAnimatable->KillAllAnimations();
        StartGear();
        m_pQuarterBackGear->LockMotor();
        m_pAnimatable->PlayAnimation(g_strQBackFire02.m_oString);
        break;
    }
    SetState(2, -1.0f);
}

void AJimmy::StopActions(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    if (IsDead() == 0 && IsShielding() == 0) {
        if (m_iCharging != 0) {
            if (m_iWeapon == 0 || m_iWeapon == 2) {
                m_pAirBlaster->StopCharge();
                m_pQuarterBackGear->ResetGear();
                m_fMoveSpeed = 3.0f;
                m_oComponents.m_pMotor->SetMaxSpeed(3.0f);
            }
            m_iCharging = 0;
        }
        if (m_pQuarterBackGear->m_bDashing == TTRUE)
            EndGearCharge(0);
        m_fChargeTime = 0.0f;
        m_iAttackState = 0;
        m_pAnimatable->StopAnimation(g_strAirBlastCharged.m_oString);
        m_pAnimatable->StopAnimation(g_strAirBlastCharging.m_oString);
        APlayerEntity::StopActions(a_iUnk1, a_iUnk2, a_iUnk3);
    }
}

void AJimmy::SetState(TINT a_iState, TFLOAT a_fTime)
{
    if (SetPossessedState(a_iState, a_fTime))
        return;
    if (GetState() == 7 && m_oComponents.m_pMotor->IsSteeringEnabled() == 0)
        return;
    TINT iUnk = m_oComponents.m_pMotor->IsSteeringEnabled();
    APlayerEntity::SetState(a_iState, a_fTime);
    if (a_iState == 3 || a_iState == 0x81 || a_iState == 0xB)
        return;
    if (m_pShrinkGun == TNULL || !m_pShrinkGun->IsAiming())
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
    else if (iUnk == 0 && m_oComponents.m_pMotor->IsSteeringEnabled() == 1)
        m_oComponents.m_pMotor->SetSteeringEnabled(0);
}

void AJimmy::PlayStateAnimation(TINT a_iUnk)
{
    TBOOL bGear = TFALSE;
    if (m_iWeapon == 2 || (m_iWeapon == 1 && m_iNextWeapon == 2))
        bGear = TTRUE;
    if (a_iUnk == 7) {
        m_pAnimatable->StopAnimation(g_strShrinkerCharging.m_oString);
        m_pAnimatable->StopAnimation(g_strShrinkerCharged.m_oString);
        if (bGear == TTRUE)
            StartGear();
        m_pAnimatable->PlayAnimation(g_strShrinkerOverload.m_oString);
        return;
    }
    StopWeaponAnimations();
    if (m_pHeldProp == TNULL)
        PlayWeaponAnimation(a_iUnk, -1.0f);
    APlayerEntity::PlayStateAnimation(a_iUnk);
}

// The air blaster's move for the state a_iState (unless it fires or
// charges); a_fTime > 0 sets the move's time.
void AJimmy::PlayBlasterAnimation(TINT a_iState, TFLOAT a_fTime)
{
    if (m_pAnimatable->IsPlayingAnimation(g_strAirBlastCharged.m_oString) ||
        m_pAnimatable->IsPlayingAnimation(g_strAirBlastCharging.m_oString) ||
        m_pAnimatable->IsPlayingAnimation(g_strAirBlastFire.m_oString) ||
        m_pAnimatable->IsPlayingAnimation(g_strAirBlastFireCharged.m_oString))
        return;
    AToshiAnimationRef *pRef = TNULL;
    TFLOAT fSpeed = m_oComponents.m_pMotor->GetCurrentSpeed();
    switch (a_iState) {
    case 1:
        pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strBlasterRun.m_oString);
        if (!pRef)
            pRef = m_pAnimatable->PlayAnimation(g_strBlasterRun.m_oString);
        break;
    case 0:
        pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strBlasterWalk.m_oString);
        if (!pRef)
            pRef = m_pAnimatable->PlayAnimation(g_strBlasterWalk.m_oString);
        break;
    case 2:
        pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strBlasterIdle.m_oString);
        if (!pRef)
            pRef = m_pAnimatable->PlayAnimation(g_strBlasterIdle.m_oString);
        break;
    case 0x14:
        pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strBlasterStatJumpUp.m_oString);
        if (fSpeed >= 0.1f || pRef) {
            pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strBlasterRunJumpUp.m_oString);
            if (!pRef)
                pRef = m_pAnimatable->PlayAnimation(g_strBlasterRunJumpUp.m_oString);
        } else {
            pRef = m_pAnimatable->PlayAnimation(g_strBlasterStatJumpUp.m_oString);
        }
        break;
    case 0x16:
        if (fSpeed < 0.1f) {
            pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strBlasterStatJumpDown.m_oString);
            if (!pRef) {
                pRef = m_pAnimatable->PlayAnimation(g_strBlasterStatJumpDown.m_oString);
                if (pRef)
                    pRef->SetSpeed(1.3f);
            }
        } else {
            pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strBlasterRunJumpDown.m_oString);
            if (!pRef) {
                pRef = m_pAnimatable->PlayAnimation(g_strBlasterRunJumpDown.m_oString);
                if (pRef)
                    pRef->SetSpeed(1.3f);
            }
        }
        break;
    case 0x17:
        if (fSpeed < 0.1f) {
            pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strBlasterStatJumpLand.m_oString);
            if (!pRef)
                pRef = m_pAnimatable->PlayAnimation(g_strBlasterStatJumpLand.m_oString);
        } else {
            pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strBlasterRunJumpLand.m_oString);
            if (!pRef)
                pRef = m_pAnimatable->PlayAnimation(g_strBlasterRunJumpLand.m_oString);
        }
        break;
    case 0xF:
        pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strBlasterSkid.m_oString);
        if (!pRef)
            pRef = m_pAnimatable->PlayAnimation(g_strBlasterSkid.m_oString);
        break;
    case 0x10:
        pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strBlasterSkidTurn.m_oString);
        if (!pRef)
            pRef = m_pAnimatable->PlayAnimation(g_strBlasterSkidTurn.m_oString);
        break;
    }
    if (a_fTime > 0.0f && pRef)
        pRef->SetWeight(a_fTime);
}

void AJimmy::StopBlasterAnimations()
{
    m_pAnimatable->StopAnimation(g_strBlasterRun.m_oString);
    m_pAnimatable->StopAnimation(g_strBlasterWalk.m_oString);
    m_pAnimatable->StopAnimation(g_strBlasterIdle.m_oString);
    m_pAnimatable->StopAnimation(g_strBlasterSkid.m_oString);
    m_pAnimatable->StopAnimation(g_strBlasterSkidTurn.m_oString);
    m_pAnimatable->StopAnimation(g_strBlasterRunJumpDown.m_oString);
    m_pAnimatable->StopAnimation(g_strBlasterRunJumpLand.m_oString);
    m_pAnimatable->StopAnimation(g_strBlasterStatJumpUp.m_oString);
    m_pAnimatable->StopAnimation(g_strBlasterStatJumpDown.m_oString);
    m_pAnimatable->StopAnimation(g_strBlasterStatJumpLand.m_oString);
}

// The flare gun's move for the state a_iState (unless it fires or charges);
// a_fTime > 0 sets the move's time.
void AJimmy::PlayFlareGunAnimation(TINT a_iState, TFLOAT a_fTime)
{
    if (m_pAnimatable->IsPlayingAnimation(g_strFlareGunCharged.m_oString) ||
        m_pAnimatable->IsPlayingAnimation(g_strFlareGunCharging.m_oString) ||
        m_pAnimatable->IsPlayingAnimation(g_strFlareGunFire.m_oString))
        return;
    AToshiAnimationRef *pRef = TNULL;
    TFLOAT fSpeed = m_oComponents.m_pMotor->GetCurrentSpeed();
    switch (a_iState) {
    case 1:
        pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFlareGunRun.m_oString);
        if (!pRef)
            pRef = m_pAnimatable->PlayAnimation(g_strFlareGunRun.m_oString);
        break;
    case 0:
        pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFlareGunWalk.m_oString);
        if (!pRef)
            pRef = m_pAnimatable->PlayAnimation(g_strFlareGunWalk.m_oString);
        break;
    case 2:
        pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFlareGunIdle.m_oString);
        if (!pRef)
            pRef = m_pAnimatable->PlayAnimation(g_strFlareGunIdle.m_oString);
        break;
    case 0x14:
        if (fSpeed < 0.1f) {
            pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFlareGunStatJumpUp.m_oString);
            if (!pRef)
                pRef = m_pAnimatable->PlayAnimation(g_strFlareGunStatJumpUp.m_oString);
        } else {
            pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFlareGunRunJumpUp.m_oString);
            if (!pRef)
                pRef = m_pAnimatable->PlayAnimation(g_strFlareGunRunJumpUp.m_oString);
        }
        break;
    case 0x16:
        if (fSpeed < 0.1f) {
            pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFlareGunStatJumpDown.m_oString);
            if (!pRef) {
                pRef = m_pAnimatable->PlayAnimation(g_strFlareGunStatJumpDown.m_oString);
                if (pRef)
                    pRef->SetSpeed(1.3f);
            }
        } else {
            pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFlareGunRunJumpDown.m_oString);
            if (!pRef) {
                pRef = m_pAnimatable->PlayAnimation(g_strFlareGunRunJumpDown.m_oString);
                if (pRef)
                    pRef->SetSpeed(1.3f);
            }
        }
        break;
    case 0x17:
        if (fSpeed < 0.1f) {
            pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFlareGunStatJumpLand.m_oString);
            if (!pRef)
                pRef = m_pAnimatable->PlayAnimation(g_strFlareGunStatJumpLand.m_oString);
        } else {
            pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFlareGunRunJumpLand.m_oString);
            if (!pRef)
                pRef = m_pAnimatable->PlayAnimation(g_strFlareGunRunJumpLand.m_oString);
        }
        break;
    case 0xF:
        pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFlareGunSkid.m_oString);
        if (!pRef)
            pRef = m_pAnimatable->PlayAnimation(g_strFlareGunSkid.m_oString);
        break;
    case 0x10:
        pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(g_strFlareGunSkidTurn.m_oString);
        if (!pRef)
            pRef = m_pAnimatable->PlayAnimation(g_strFlareGunSkidTurn.m_oString);
        break;
    }
    if (a_fTime > 0.0f && pRef)
        pRef->SetWeight(a_fTime);
}

void AJimmy::StopFlareGunAnimations()
{
    m_pAnimatable->StopAnimation(g_strFlareGunRun.m_oString);
    m_pAnimatable->StopAnimation(g_strFlareGunWalk.m_oString);
    m_pAnimatable->StopAnimation(g_strFlareGunIdle.m_oString);
    m_pAnimatable->StopAnimation(g_strFlareGunSkid.m_oString);
    m_pAnimatable->StopAnimation(g_strFlareGunSkidTurn.m_oString);
    m_pAnimatable->StopAnimation(g_strFlareGunRunJumpUp.m_oString);
    m_pAnimatable->StopAnimation(g_strFlareGunRunJumpDown.m_oString);
    m_pAnimatable->StopAnimation(g_strFlareGunRunJumpLand.m_oString);
    m_pAnimatable->StopAnimation(g_strFlareGunStatJumpUp.m_oString);
    m_pAnimatable->StopAnimation(g_strFlareGunStatJumpDown.m_oString);
    m_pAnimatable->StopAnimation(g_strFlareGunStatJumpLand.m_oString);
}

void AJimmy::StartGear()
{
    if (m_pQuarterBackGear != TNULL) {
        m_pQuarterBackGear->PlayWearAnimation(1);
    }
}

void AJimmy::PlayWeaponAnimation(TINT a_iState, TFLOAT a_fTime)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() == 1)
        return;
    switch (m_iWeapon) {
    case 0:
        PlayBlasterAnimation(a_iState, a_fTime);
        return;
    case 3:
        PlayFlareGunAnimation(a_iState, a_fTime);
        return;
    case 2:
        StartGear();
        break;
    }
}

void AJimmy::StopWeaponAnimations()
{
    switch (m_iWeapon) {
    case 0:
        StopBlasterAnimations();
        return;
    case 3:
        StopFlareGunAnimations();
        return;
    }
}

void AJimmy::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    TINT iState = GetState();
    if (m_pHeldProp == TNULL && m_iPlayingIdle == 0 && iState != 0x16 && iState != 0x14 &&
        m_oComponents.m_pActorComponent->m_iEnabled == 0)
        PlayWeaponAnimation(iState, -1.0f);
    if (m_iWeapon == 2)
        PlayWeaponAnimation(iState, -1.0f);
    APlayerEntity::UpdateStateAnimation(a_fDeltaTime);
}

// Fires the weapon in hand (slot 162): unless it is charged and a_iUnk is
// set, starts its fire animation.
void AJimmy::Attack(TINT a_iUnk)
{
    switch (m_iWeapon) {
    case 0:
        m_pAnimatable->StopAnimation(g_strAirBlastCharging.m_oString);
        m_pAnimatable->StopAnimation(g_strAirBlastCharged.m_oString);
        if (!IsPlayerControlled() || a_iUnk == 0) {
            m_iAttackState = 1;
            StopBlasterAnimations();
            m_pAnimatable->PlayAnimation(g_strAirBlastFire.m_oString);
        }
        break;
    case 1:
        m_pAnimatable->StopAnimation(g_strShrinkerCharging.m_oString);
        m_pAnimatable->StopAnimation(g_strShrinkerCharged.m_oString);
        if (!IsPlayerControlled() || a_iUnk == 0) {
            m_iAttackState = 1;
            m_pAnimatable->PlayAnimation(g_strShrinkerFire.m_oString);
            m_iFiringShrinker = 1;
            SetState(0x84, -1.0f);
            m_oComponents.m_pMotor->StopImmediate();
            m_oComponents.m_pMotor->SetSteeringEnabled(0);
            m_oComponents.m_pMotor->SetFaceVelocity(0);
        }
        break;
    case 3:
        m_pAnimatable->StopAnimation(g_strFlareGunCharging.m_oString);
        m_pAnimatable->StopAnimation(g_strFlareGunCharged.m_oString);
        if (!IsPlayerControlled() || a_iUnk == 0) {
            m_iAttackState = 1;
            StopFlareGunAnimations();
            m_pAnimatable->PlayAnimation(g_strFlareGunFire.m_oString);
        }
        break;
    case 2:
        if (IsEmpty() == TTRUE)
            break;
        m_pAnimatable->StopAnimation(g_strQBackCharging.m_oString);
        if (!IsPlayerControlled() || a_iUnk == 0) {
            m_iAttackState = 1;
            m_pQuarterBackGear->StopCharge();
            m_pAnimatable->PlayAnimation(g_strQBackFire01.m_oString);
            SetState(0x87, -1.0f);
            m_oComponents.m_pMotor->SetFaceVelocity(0);
            m_pAttackTarget = FindTarget(1, 0);
            TVector4 vDirection = GetAimDirection(this, m_vTranslation);
            vDirection.NormaliseXZ();
            m_pQuarterBackGear->StartDash(vDirection, TFALSE);
            SetFacingDirection(vDirection);
            SetCallingForHelp(0);
        }
        break;
    }
}

void AJimmy::PickTarget(TINT a_iUnk)
{
    if (m_iWeapon == 1) {
        if (GetCurrentWeapon() == TNULL || HasEnergy(GetCurrentWeapon()->GetShotCost(a_iUnk, 0))) {
            m_pAttackTarget = FindTarget(7, 0);
            TryAttack(a_iUnk, m_pAttackTarget);
        }
    } else {
        APlayerEntity::PickTarget(a_iUnk);
    }
}

void AJimmy::PlayChargeAnimation()
{
    m_iAttackState = 2;
    switch (m_iWeapon) {
    case 0:
        m_pAirBlaster->StartCharge();
        StopBlasterAnimations();
        m_pAnimatable->PlayAnimation(g_strAirBlastCharging.m_oString);
        return;
    case 3:
        StopFlareGunAnimations();
        m_pAnimatable->PlayAnimation(g_strFlareGunCharging.m_oString);
        return;
    case 1:
        m_pAnimatable->PlayAnimation(g_strShrinkerCharging.m_oString);
        return;
    case 2:
        SetState(0x89, -1.0f);
        m_pQuarterBackGear->LockMotor();
        m_pAnimatable->PlayAnimation(g_strQBackCharging.m_oString);
        return;
    }
}

TBOOL AJimmy::CanAttack(TINT a_iUnk)
{
    if (m_iWeapon == 1) {
        ANTWorldEntity *pOther = (ANTWorldEntity *)a_iUnk;
        if (pOther == TNULL)
            return TFALSE;
        return pOther->CanBeShrunk();
    }
    return APlayerEntity::CanAttack(a_iUnk);
}

void AJimmy::SetVisible(TINT a_iUnk)
{
    APlayerEntity::SetVisible(a_iUnk);
    if (m_oComponents.m_pActorComponent->m_iEnabled == 0)
        SetWeaponVisible(a_iUnk);
}

TINT AJimmy::IgnoresTarget(ANTWorldEntity *a_pOther)
{
    if (a_pOther != TNULL && m_iWeapon == 1) {
        TINT iResult = 0;
        if (a_pOther->CanBeShrunk())
            iResult = a_pOther->IsResized() == 0;
        return iResult;
    }
    return 0;
}

void AJimmy::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    APlayerEntity::HandleMessage(a_pUnk, a_iUnk, a_pOut);
}

void AJimmy::UpdateAttackState()
{
    if (m_iAttackState == 2) {
        switch (m_iWeapon) {
        case 0:
            if (!m_pAnimatable->IsPlayingAnimation(g_strAirBlastCharged.m_oString) &&
                !m_pAnimatable->IsPlayingAnimation(g_strAirBlastCharging.m_oString))
                m_iAttackState = 0;
            break;
        case 3:
            if (!m_pAnimatable->IsPlayingAnimation(g_strFlareGunCharged.m_oString) &&
                !m_pAnimatable->IsPlayingAnimation(g_strFlareGunCharging.m_oString))
                m_iAttackState = 0;
            break;
        case 2:
            if (!m_pAnimatable->IsPlayingAnimation(g_strQBackCharging.m_oString))
                m_iAttackState = 0;
            break;
        }
    } else if (m_iAttackState == 1) {
        switch (m_iWeapon) {
        case 0:
            if (!m_pAnimatable->IsPlayingAnimation(g_strAirBlastFire.m_oString) &&
                !m_pAnimatable->IsPlayingAnimation(g_strAirBlastFireCharged.m_oString))
                m_iAttackState = 0;
            break;
        case 3:
            if (!m_pAnimatable->IsPlayingAnimation(g_strFlareGunFire.m_oString))
                m_iAttackState = 0;
            break;
        case 2:
            if (!m_pAnimatable->IsPlayingAnimation(g_strQBackFire01.m_oString) &&
                !m_pAnimatable->IsPlayingAnimation(g_strQBackFire02.m_oString))
                m_iAttackState = 0;
            break;
        }
    }
}

void AJimmy::OnDeath()
{
    m_pAnimatable->KillAllAnimations();
    PlayWeaponAnimation(GetState(), -1.0f);
    m_iAttackState = 0;
    m_iCharging = 0;
    m_fChargeTime = 0.0f;
    m_fOverchargeTime = 0.0f;
    if (m_iWeapon == 1)
        SetWeapon(m_iNextWeapon);
    APlayerEntity::OnDeath();
}

TBOOL AJimmy::CanCharge()
{
    TBOOL bReady = TTRUE;
    if (m_pQuarterBackGear != TNULL && m_iWeapon == 2)
        bReady = m_pQuarterBackGear->HasEnergyLeft();
    TBOOL bResult = TFALSE;
    if (bReady && APlayerEntity::CanCharge())
        bResult = TTRUE;
    return bResult;
}

void AJimmy::StopAttack()
{
    switch (m_iWeapon) {
    case 0:
        m_pAnimatable->StopAnimation(g_strAirBlastCharged.m_oString);
        m_pAnimatable->StopAnimation(g_strAirBlastCharging.m_oString);
        m_pAirBlaster->StopCharge();
        break;
    case 3:
        m_pAnimatable->StopAnimation(g_strFlareGunCharging.m_oString);
        m_pAnimatable->StopAnimation(g_strFlareGunCharged.m_oString);
        m_pFlareGun->StopCharge();
        break;
    case 1:
        m_pAnimatable->StopAnimation(g_strShrinkerCharging.m_oString);
        m_pAnimatable->StopAnimation(g_strShrinkerCharged.m_oString);
        m_pShrinkGun->StopCharge();
        SetWeapon(m_iNextWeapon);
        m_fOverchargeTime = 0.0f;
        break;
    case 2:
        m_pAnimatable->StopAnimation(g_strQBackCharging.m_oString);
        m_pQuarterBackGear->StopCharge();
        break;
    }
    APlayerEntity::StopAttack();
}

void AJimmy::SetWeaponVisible(TINT a_iUnk)
{
    if (m_pWeaponInUse != TNULL) {
        if (m_iWeapon == 2)
            m_pWeaponInUse->SetVisible(m_pAnimatable->GetModelInstance()->m_iFlags & 1);
        else
            m_pWeaponInUse->SetVisible(a_iUnk);
    }
}

void AJimmy::EndShrinkGun()
{
    m_pAnimatable->StopAnimation(g_strShrinkerFireLp.m_oString);
    m_oComponents.m_pMotor->SetSteeringEnabled(1);
    m_oComponents.m_pMotor->SetFaceVelocity(1);
    SetWeapon(m_iNextWeapon);
    ReturnToIdle(1);
}

TINT AJimmy::GetTouchAttack(TINT a_iState)
{
    switch (a_iState) {
    case 0x85:
    case 0x86:
        return 0x28;
    default:
        return -1;
    }
}

void AJimmy::UpdateAttackButton(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_iWeapon == 2) {
            if (m_pQuarterBackGear->m_bRunning == TTRUE)
                EndGearCharge(1);
            if (GetState() == 0x89) {
                m_iAttackOnRelease = 0;
                m_pAnimatable->StopAnimation(g_strQBackCharging.m_oString);
                m_iCharging = 0;
                m_fChargeTime = 0.0f;
                m_iAttackState = a_iUnk;
                m_pQuarterBackGear->StopCharge();
                m_pAnimatable->PlayAnimation(g_strQBackFire01.m_oString);
                SetState(0x87, -1.0f);
                m_oComponents.m_pMotor->SetFaceVelocity(0);
                m_pAttackTarget = FindTarget(1, 0);
                TVector4 vDirection = APlayerEntity::GetAimDirection(this, m_vTranslation);
                vDirection.NormaliseXZ();
                m_pQuarterBackGear->StartDash(vDirection, 0);
                SetFacingDirection(vDirection);
                SetCallingForHelp(0);
                m_iUnk560 = a_iUnk;
            }
        }
    } else if (m_fOverchargeTime > 0.0f) {
        SetWeapon(m_iNextWeapon);
    }
    APlayerEntity::UpdateAttackButton(a_iUnk);
}

void AJimmy::UpdateScale(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::UpdateScale(a_fDeltaTime);
    m_pAirBlaster->GetModel()->m_vScale.Set(m_fCurrentScale, m_fCurrentScale, m_fCurrentScale, 1.0f);
    m_pFlareGun->GetModel()->m_vScale.Set(m_fCurrentScale, m_fCurrentScale, m_fCurrentScale, 1.0f);
    m_pFlareGun->m_pGoggles->m_vScale.Set(m_fCurrentScale, m_fCurrentScale, m_fCurrentScale, 1.0f);
    m_pShrinkGun->GetModel()->m_vScale.Set(m_fCurrentScale, m_fCurrentScale, m_fCurrentScale, 1.0f);
    m_pQuarterBackGear->m_pHelmet->m_vScale.Set(m_fCurrentScale, m_fCurrentScale, m_fCurrentScale, 1.0f);
    m_pQuarterBackGear->GetModel()->m_vScale.Set(m_fCurrentScale, m_fCurrentScale, m_fCurrentScale, 1.0f);
}

void AJimmy::OnKilledEnemy()
{
    ASoundManager::ms_pSingleton->IsCueActive(m_iVoice);
}

TFLOAT AJimmy::GetEffectHeight()
{
    return AGameplayData::ms_pSingleton->m_pEffects->m_fJimmyEffectHeight;
}

void AJimmy::UpdateVisibility(void *a_pUnk, TINT a_iCount)
{
    APlayerEntity::UpdateVisibility(a_pUnk, a_iCount);
    m_pAirBlaster->UpdateGlowBillboard();
    m_pShrinkGun->StopRays();
}

void AJimmy::UpdateAttachments()
{
    UpdateWeaponAttachments();
    if (m_iWeapon == 2 || m_iNextWeapon == 2)
        m_pQuarterBackGear->UpdateHelmet();
    APlayerEntity::UpdateAttachments();
}

TBOOL AJimmy::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    if (APlayerEntity::SetInSequence(a_iStart, a_pSeq, a_iActor) == 1) {
        if (a_iStart != 0) {
            switch (m_iWeapon) {
            case 0:
                m_pAirBlaster->SetVisible(0);
                break;
            case 3:
                m_pFlareGun->SetVisible(0);
                break;
            case 1:
                m_pShrinkGun->SetVisible(0);
                break;
            case 2:
                m_pQuarterBackGear->SetVisible(0);
                m_pQuarterBackGear->PlayWearAnimation(0);
                break;
            }
            if (m_pQuarterBackGear->m_bRunning || m_pQuarterBackGear->m_bDashing) {
                EndGearCharge(0);
                m_pQuarterBackGear->ResetGear();
            }
        } else {
            switch (m_iWeapon) {
            case 0:
                m_pAirBlaster->SetVisible(1);
                break;
            case 3:
                m_pFlareGun->SetVisible(1);
                break;
            case 1:
                m_pShrinkGun->SetVisible(1);
                break;
            case 2:
                m_pQuarterBackGear->SetVisible(1);
                m_pQuarterBackGear->PlayWearAnimation(1);
                break;
            }
        }
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AJimmy::IsKnockedBack()
{
    if (m_iWeapon == 2)
        return TFALSE;
    return ANTCharEntity::IsKnockedBack();
}

TBOOL AJimmy::CanSwitchWeapon()
{
    TBOOL bBusy = TFALSE;
    if (m_pQuarterBackGear->m_bDashing || m_pQuarterBackGear->m_bRunning)
        bBusy = TTRUE;
    TBOOL bResult = TFALSE;
    TBOOL bShrinkGun = m_iWeapon == 1;
    if (APlayerEntity::CanSwitchWeapon() && !bBusy)
        bResult = !bShrinkGun;
    return bResult;
}

void AJimmy::EndGearCharge(TINT a_iUnk)
{
    m_iAttackState = 0;
    m_pAnimatable->StopAnimation(g_strQBackFire01.m_oString);
    m_pAnimatable->StopAnimation(g_strQBackFire02.m_oString);
    m_oComponents.m_pMotor->SetFaceVelocity(1);
    TVector4 vForward = GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
    m_oComponents.m_pMotor->SetFacing(vForward);
    m_oComponents.m_pMotor->SetSkiddingDisabled(0);
    SetState(0xF, -1.0f);
    if (a_iUnk == 1) {
        m_iAttackOnRelease = 0;
        m_pQuarterBackGear->ResetGear();
    } else {
        m_pQuarterBackGear->StopRun();
    }
    m_fMoveSpeed = 3.0f;
    m_oComponents.m_pMotor->SetMaxSpeed(3.0f);
    ResetCharge();
}

void AJimmy::GetTurnSettings(TINT a_iUnk, TVector4 &a_rOut)
{
    if (m_iWeapon == 2 && a_iUnk == 0x88 && m_pQuarterBackGear->m_bRunning) {
        AGeneralTuning *pInner = AGameplayData::ms_pSingleton->m_pGeneral;
        TFLOAT fX = pInner->m_fGearTurnX;
        TFLOAT fY = pInner->m_fGearTurnY;
        TFLOAT fZ = pInner->m_afGearTurnZW[0];
        TFLOAT fW = pInner->m_afGearTurnZW[1];
        static TJimmyColour s_oColour = { fX, fY, fZ, fW };
        a_rOut = *(const TVector4 *)&s_oColour;
        return;
    }
    APlayerEntity::GetTurnSettings(a_iUnk, a_rOut);
}

TFLOAT AJimmy::GetTurnTolerance()
{
    if (m_iWeapon == 2 && GetState() == 0x88 && m_pQuarterBackGear->m_bRunning)
        return 3.12f;
    return 0.05f;
}

TFLOAT AJimmy::GetEyeHeight()
{
    return 0.7f;
}

TINT AJimmy::HasQuarterBackGear()
{
    AWeaponManager *pCounters = AWeaponManager::ms_pSingleton;
    return pCounters->IsUnlocked(AWeaponManager::GetWeaponOwner(9), 9);
}

TBOOL AJimmy::CanUseSpecial()
{
    if (!HasQuarterBackGear() || m_iAttackState != 0 || (GetState() != 2 && !IsMoveState(GetState())))
        return TFALSE;
    if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(9), 9) > 0) {
        TINT iEnergy = m_iEnergy;
        if (iEnergy >= AWeaponManager::ms_pSingleton->GetEnergyCost(m_pShrinkGun->GetWeaponType(), 2))
            return TTRUE;
        SayOutOfEnergy();
        return TFALSE;
    }
    TINT iEnergy = m_iEnergy;
    if (iEnergy < AWeaponManager::ms_pSingleton->GetEnergyCost(m_pShrinkGun->GetWeaponType(), 0)) {
        SayOutOfEnergy();
        return TFALSE;
    }
    return FindTarget(7, 0) != TNULL;
}

void AJimmy::UseSpecial(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        SetWeapon(1);
        UpdateAttackButton(0);
        return;
    }
    if (m_iWeapon == 1) {
        UpdateAttackButton(a_iUnk);
        if (m_pAttackTarget == TNULL)
            SetWeapon(m_iNextWeapon);
    }
}

TBOOL AJimmy::AttackDrawsHelp()
{
    if (GetState() != 0x87)
        return TTRUE;
    return TFALSE;
}

const TCHAR *AJimmy::GetCharacterName()
{
    return "Jimmy";
}

TINT AJimmy::GetNumIdleAnimations()
{
    if (m_iWeapon == 0 || m_iWeapon == 3)
        return 1;
    return 0;
}

TINT AJimmy::PlayIdleAnimation(TINT a_iUnk)
{
    switch (m_iWeapon) {
    case 0:
        if (a_iUnk == 0) {
            m_pAnimatable->PlayAnimation(g_strAmusingAb01.m_oString);
            StopBlasterAnimations();
            return 1;
        }
        break;
    case 3:
        if (a_iUnk == 0) {
            m_pAnimatable->PlayAnimation(g_strAmusingFg01.m_oString);
            StopFlareGunAnimations();
            return 1;
        }
        break;
    }
    return 0;
}

TBOOL AJimmy::CanSwapPlayer()
{
    TBOOL bResult = TFALSE;
    if (m_iWeapon != 1 && APlayerEntity::CanSwapPlayer())
        bResult = TTRUE;
    return bResult;
}

void AJimmy::PlaySpecialSound()
{
    ASoundManager::ms_pSingleton->PlayCue3D(0xAE, m_vTranslation.AsVector3(), -1.0f);
}

// Stand-in: the -1.0f and 0.0f in the original's .rodata, after slot 188's
// -1.0f and before the vtables, belong to a function the original linker
// removed.
TSTRIPPED TFLOAT AJimmyUnkStripped(TBOOL a_bUnk)
{
    return a_bUnk ? -1.0f : 0.0f;
}
