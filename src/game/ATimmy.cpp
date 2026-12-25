// Timmy's player entity (was game/Unk7F0A9A08.cpp).
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TSkeleton.h"
#include "toshi/TVector4.h"
#include "game/ATimmy.h"
#include "game/ADizzyStars.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ASoundManager.h"
#include "game/AShieldTimmy.h"
#include "game/ATimmyBehaviour.h"
#include "game/APlayerSchedule.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/APropValve.h"
#include "game/APlayerManager.h"
#include "game/AShadowManagerView.h"
#include "game/AWeaponManager.h"
#include "game/AGameplayData.h"
#include "game/AVoiceData.h"
#include "game/AModelManager.h"
#include "game/AMissileEffect.h"
#include "game/AMotorComponentView.h"
#include "game/AActorComponent.h"
#include "game/ACamera.h"

extern TINT g_iUseCutsceneModels __asm__("g_iUseCutsceneModels");
extern TPString8 g_strTimmy __asm__("g_strTimmy");
extern TPString8 g_strTimmycs __asm__("g_strTimmycs");
extern const TFLOAT g_fPi; // pi
extern const TFLOAT g_fHalfPi; // pi / 2
extern TPString8 g_strTimmyHealBox __asm__("g_strTimmyHealBox");
extern TPString8 g_strDustRing __asm__("g_strDustRing");
extern TPString8 g_strJumpSlam __asm__("g_strJumpSlam");
extern TPString8 g_strImpactStart __asm__("g_strImpactStart");
extern TPString8 g_strFirePoofer __asm__("g_strFirePoofer");
extern TPString8 g_strFireFreezeRay __asm__("g_strFireFreezeRay");
extern TPString8 g_strRunLp __asm__("g_strRunLp");

void APlayerEntity_SetVisible() __asm__("SetVisible__13APlayerEntityi");
TBOOL IsJumpState(TINT a_iIndex);
TBOOL IsMoveState(TINT a_iIndex);
/* fn_7F024B3C is AToshiAnimationInterface::FindRef, declared in AToshiAnimationInterface.h. */
void AAnimatableObject_KillAllAnimations(AAnimatableObject *a_pObject) __asm__("KillAllAnimations__17AAnimatableObject");

// Pooled animation names, defined at the end of this file in the order of
// the original static initialiser.
extern TPString8Static g_strEndToyZap;
extern TPString8Static g_strToyZapFire;
extern TPString8Static g_strSlamCharging;
extern TPString8Static g_strSlamCharged;
extern TPString8Static g_strSlamChargedO;
extern TPString8Static g_strSlamChargingO;
extern TPString8Static g_strSlamFire;
extern TPString8Static g_strSlamFireO;
extern TPString8Static g_strEndFire;
extern TPString8Static g_strAttackCombo1;
extern TPString8Static g_strAttackCombo2;
extern TPString8Static g_strAttackCombo3;
extern TPString8Static g_strAttackCombo1O;
extern TPString8Static g_strAttackCombo2O;
extern TPString8Static g_strAttackCombo3O;
extern TPString8Static g_strCanCombo2;
extern TPString8Static g_strCanCombo3;
extern TPString8Static g_strComboEnd;
extern TPString8Static g_strSlamFireAnim;
extern TPString8Static g_strFreezeCharging;
extern TPString8Static g_strFreezeCharged;
extern TPString8Static g_strFreezeChargedO;
extern TPString8Static g_strFreezeChargingO;
extern TPString8Static g_strFreezeFire;
extern TPString8Static g_strEndFreezeRay;
extern TPString8Static g_strRemedyStart;
extern TPString8Static g_strRemedyLoop;
extern TPString8Static g_strRemedyEnd;
extern TPString8Static g_strOpenRemedyBox;
extern TPString8Static g_strShowRemedyBox;
extern TPString8Static g_strAmusing01;
extern TPString8Static g_strAmusing02;
extern TPString8Static g_strShowProp;
extern TPString8Static g_strHideProp;
extern TPString8Static g_strOpenValve;
extern TPString8Static g_strTouchValve;
extern TPString8Static g_strLeverPull;
extern TPString8Static g_strStartCleftTrail;
extern TPString8Static g_strEndCleftTrail;
extern TPString8Static g_strRestart;
extern TPString8Static g_strIdleSS;
extern TPString8Static g_strWalkSS;
extern TPString8Static g_strRunSS;

TDEFINE_CLASS(ATimmy, APlayerEntity, 0x10000, 16);

ATimmy::ATimmy()
    : APlayerEntity(1, g_iUseCutsceneModels ? g_strTimmycs : g_strTimmy)
    , m_iUnk540(0)
    , m_iHandBone(-1)
    , m_iForearmBone(-1)
    , m_iCharged(0)
    , m_pRemedy560(TNULL)
    , m_iChargeState(0)
    , m_iComboStep(0)
    , m_fComboTime(0.0f)
    , m_fRemedyTime(-1.0f)
    , m_iShownModel(0)
{
    m_iMaxHealth = AGameplayData::ms_pSingleton->m_pHealth->m_iTimmy;
    m_iHealth = m_iMaxHealth;
    CreateBaseComponents();
    CreateInputComponent();
    CreateAIComponents();
    ResetComponents();
    ATimmy::SetHumanControlled(0);
    m_oComponents.m_pMotor->SetMaxSpeed(2.0f);
    {
        TVector4 vColour(0.15f, 0.6f, 0.15f, 1.0f);
        ANTCharEntity::SetHalfSize(vColour);
    }
    m_iHandBone = m_pAnimatable->GetModelRef()->GetBone(TString8("ch_r_locator"));
    m_iForearmBone = m_pAnimatable->GetModelRef()->GetBone(TString8("c_r_forearm"));
    m_pWeapon554 = new AWeaponStarFlinger;
    m_pWeapon554->AttachTo(this);
    m_pActiveWeapon = m_pWeapon554;
    m_pWeapon558 = new AWeaponCleftBoyWonder;
    m_pWeapon558->AttachTo(this);
    m_pWeapon55C = new AWeaponFreezeRay;
    m_pWeapon55C->AttachTo(this);
    m_pRemedy560 = new AWeaponRemedy(&g_strTimmyHealBox);
    m_pRemedy560->SetOwner(this);
    m_pRibbonEffect = new AMissileEffect(this, 0x29, &g_strJumpSlam, &g_strDustRing, -0xB1, 1.0f);
    m_pPlayerDizzyStars = new ADizzyStars(this, -0.6f);
    m_pShield = new AShieldTimmy(this);
    ATimmy::SetWeapon(0);
    AWeaponManager::ms_pSingleton->SelectFirst(1);
    ATimmy::SetVisible(1);
    m_pAnimatable->GetModelRef()->SetCallback(ANTWorldEntity::UpdateAttachmentsCallback, this);
    m_strActorName = "timmy";
    AShadowManagerView::ms_pSingleton->AddShadow(this, 0.85f);
    m_aModel598[0] = AModelManager::ms_pSingleton->CreateInstance(TString8("Timmy_Balloon"));
    m_aModel598[0]->SetVisible(0);
    m_aModel598[1] = AModelManager::ms_pSingleton->CreateInstance(TString8("Timmy_Comic"));
    m_aModel598[1]->SetVisible(0);
    m_iBone590 = ((AAnimatableObject *)m_pWeapon558->GetWeaponModel())->GetModelRef()->GetSkeletonInstance()->GetBoneID("ch_r_locator");
    m_iOutOfEnergyCue = 0x84;
    m_iVoiceCue = 0x8D;
}

ATimmy::~ATimmy()
{
    m_pAnimatable = (AAnimatableObject *)m_pWeapon554->GetWeaponModel();
    delete m_pShield;
    if (m_pPlayerDizzyStars != TNULL)
        delete m_pPlayerDizzyStars;
    delete m_pRibbonEffect; // near miss: the original's vtable pointer is at 0xB0 (see ABob)
    delete m_pWeapon554;
    delete m_pWeapon558;
    delete m_pWeapon55C;
    delete m_pRemedy560;
    for (TINT i = 0; i < 2; i++) {
        AModelInstance *pModel = m_aModel598[i];
        m_aModel598[i] = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

static inline AToshiAnimationRef *FindAnim(AAnimatableObject *a_pAnim, const TPString8 &a_rName)
{
    return a_pAnim->m_oAnimations.FindRef(a_pAnim->m_oAnimations.m_llAnimRefs, a_rName);
}

static inline AToshiAnimationRef *FindOverlayAnim(AAnimatableObject *a_pAnim, const TPString8 &a_rName)
{
    return a_pAnim->m_oAnimations.FindRef(a_pAnim->m_oAnimations.m_llOverlayAnimRefs, a_rName);
}

void *ATimmy::CreateBehaviour()
{
    ATimmyBehaviour *pBehaviour = (ATimmyBehaviour *)ATimmyBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(this);
    pBehaviour->m_pOwner = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(static_cast<TObject *>(pBehaviour));
    return pBehaviour;
}

void ATimmy::CreateSchedule()
{
    APlayerSchedule *pSchedule = (APlayerSchedule *)APlayerSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(this);
    pSchedule->m_pOwner = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(static_cast<TObject *>(pSchedule));
}

void ATimmy::Tick(TFLOAT a_fDeltaTime)
{
    if (IsAttacking() != 0)
        TurnTowardsTarget();
    APlayerEntity::Tick(a_fDeltaTime);
    m_pActiveWeapon->Update(a_fDeltaTime);
    if (m_iWeapon == 2) {
        if (m_iHoldingProp == 1)
            UpdateAttachments();
        if (m_fComboTime > 0.0f) {
            m_fComboTime -= a_fDeltaTime;
            if (m_fComboTime <= 0.0f)
                m_iComboStep = 0;
        }
        if (m_iComboStep == 3 && !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo1.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo2.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo3.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo1O.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo2O.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo3O.m_oString))
            m_iComboStep = 0;
    }
    if (m_pRemedy560 != TNULL) {
        m_pRemedy560->Update(a_fDeltaTime);
        TBOOL bEmpty;
        if (m_pRemedy560->m_iActive != 0 && (bEmpty = m_iEnergy + m_iPendingEnergy <= 0) == TTRUE) {
            EndRemedy();
            m_fRemedyTime = -1.0f;
        } else if (m_fRemedyTime >= 0.0f) {
            m_fRemedyTime += a_fDeltaTime;
            if (m_fRemedyTime >= AGameplayData::ms_pSingleton->m_pWeapons->m_fRemedyDelay)
                StartRemedy();
        }
    }
    if (m_iTurningValve != 0) {
        if (m_iTurningValve == 1) {
            if (m_iWalkFinished == 1) {
                if (m_iWalkReached == 0) {
                    m_iTurningValve = 0;
                    m_pValve = TNULL;
                } else if (m_iWeapon == 2 && m_pValve != TNULL) {
                    SetState(0xAB, -1.0f);
                    m_iTurningValve = 0;
                }
            }
        } else {
            m_iTurningValve = 0;
            m_pValve = TNULL;
        }
    }
}

void ATimmy::UpdateJumpStates(TFLOAT a_fDeltaTime)
{
    if (m_iAttackState != 2)
        APlayerEntity::UpdateJumpStates(a_fDeltaTime);
}

void ATimmy::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    TBOOL bHandled = TFALSE;

    if (pFrame->GetClass() == pClass) {
        if (pFrame->m_strName == g_strImpactStart) {
            TVector4 vDirection = GetFacing();
            bHandled = TTRUE;
            vDirection.w = 1.0f;
            vDirection.NormaliseXZ();
            m_pActiveWeapon->Fire(vDirection, TFALSE);
        } else if (pFrame->m_strName == g_strFirePoofer || pFrame->m_strName == g_strFireFreezeRay) {
            TVector4 vDirection = GetAimDirection(this, m_pActiveWeapon->GetMuzzlePosition());
            m_pActiveWeapon->Fire(vDirection, m_iCharged);
            m_iCharged = bHandled;
            bHandled = TTRUE;
        } else if (pFrame->m_strName == g_strEndToyZap.m_oString ||
                   pFrame->m_strName == g_strEndFreezeRay.m_oString ||
                   pFrame->m_strName == g_strEndFire.m_oString) {
            m_iAttackState = 0;
            m_iChargeState = 0;
            bHandled = TTRUE;
            if (IsAtFullSpeed() == 1)
                SetState(1, -1.0f);
            else
                SetState(2, -1.0f);
            m_oComponents.m_pMotor->SetMaxSpeed(m_fMoveSpeed * m_fSpeedBoost + m_fMoveSpeed);
            ResetCharge();
        } else if (pFrame->m_strName == g_strCanCombo2.m_oString) {
            m_iAttackState = bHandled;
            m_iChargeState = bHandled;
            m_iComboStep = 1;
            bHandled = TTRUE;
            m_fComboTime = AGameplayData::ms_pSingleton->m_pWeapons->m_fStarComboTime;
        } else if (pFrame->m_strName == g_strComboEnd.m_oString) {
            bHandled = TTRUE;
        } else if (pFrame->m_strName == g_strSlamFireAnim.m_oString) {
            m_pWeapon558->FireChinShot();
            m_iCharged = bHandled;
            bHandled = TTRUE;
        } else if (g_strOpenRemedyBox.m_oString == pFrame->m_strName) {
            bHandled = TTRUE;
            m_pRemedy560->StartHealBeam();
        } else if (g_strShowRemedyBox.m_oString == pFrame->m_strName) {
            m_pRemedy560->SetRemedyVisible(1);
            bHandled = TTRUE;
        } else if (g_strStartCleftTrail.m_oString == pFrame->m_strName ||
                   g_strEndCleftTrail.m_oString == pFrame->m_strName) {
            bHandled = TTRUE;
        } else if (g_strTouchValve.m_oString == pFrame->m_strName) {
            bHandled = TTRUE;
            ((ANTWorldEntity *)m_pValve)->HandleMessage(static_cast<TObject *>(this), 0x71, TNULL);
            m_pValve = TNULL;
        } else if (g_strShowProp.m_oString == pFrame->m_strName) {
            m_aModel598[m_iShownModel]->SetVisible(1);
        } else if (g_strHideProp.m_oString == pFrame->m_strName) {
            m_aModel598[m_iShownModel]->SetVisible(0);
        }
    }

    if (!bHandled)
        APlayerEntity::OnAnimationBreakpoint(a_pBreakpoint, a_pUnk);
}

void ATimmy::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);

    if (g_strToyZapFire.m_oString == pFrame->m_strName || g_strFreezeFire.m_oString == pFrame->m_strName) {
        if (GetState() == 0x84) {
            m_iAttackState = 0;
            m_iChargeState = 0;
            if (IsAtFullSpeed())
                SetState(1, -1.0f);
            else
                SetState(2, -1.0f);
            ResetCharge();
        }
    } else if (g_strFreezeCharging.m_oString == pFrame->m_strName || g_strFreezeChargingO.m_oString == pFrame->m_strName) {
        if (m_iCharging == 0) {
            SetState(0x84, -1.0f);
            m_iAttackState = 1;
            m_pAnimatable->PlayAnimation(g_strFreezeFire.m_oString);
        } else {
            OnWeaponCharged();
        }
    } else if (g_strFreezeCharged.m_oString == pFrame->m_strName || g_strFreezeChargedO.m_oString == pFrame->m_strName) {
        if (m_iAttackState == 1) {
            SetState(0x84, -1.0f);
            m_pAnimatable->PlayAnimation(g_strFreezeFire.m_oString);
        }
    } else if (g_strSlamCharging.m_oString == pFrame->m_strName) {
        if (m_iCharging == 0) {
            SetState(0x84, -1.0f);
            m_iAttackState = 1;
            m_pAnimatable->PlayAnimation(g_strAttackCombo1.m_oString);
            m_iComboStep = 3;
        } else {
            OnWeaponCharged();
        }
    } else if (g_strSlamChargingO.m_oString == pFrame->m_strName) {
        if (m_iCharging == 0) {
            if (GetState() == 2)
                m_pAnimatable->PlayAnimation(g_strAttackCombo1.m_oString);
            else
                m_pAnimatable->PlayAnimation(g_strAttackCombo1O.m_oString);
            SetState(0x84, -1.0f);
            m_iAttackState = 1;
            m_iComboStep = 3;
        } else {
            OnWeaponCharged();
        }
    } else if (g_strSlamFire.m_oString == pFrame->m_strName || g_strSlamFireO.m_oString == pFrame->m_strName) {
    } else if (g_strSlamCharged.m_oString == pFrame->m_strName || g_strSlamChargedO.m_oString == pFrame->m_strName) {
        if (m_iAttackState == 1) {
            SetState(0x84, -1.0f);
            m_pAnimatable->PlayAnimation(g_strSlamFire.m_oString);
            m_pWeapon558->GetShotCost(TTRUE, TTRUE);
            m_iComboStep = 3;
        }
    } else if (g_strAttackCombo1.m_oString == pFrame->m_strName || g_strAttackCombo1O.m_oString == pFrame->m_strName) {
        if (m_iComboStep != 3 && GetState() == 0x84)
            SetState(2, -1.0f);
    } else if (g_strAttackCombo2.m_oString == pFrame->m_strName || g_strAttackCombo2O.m_oString == pFrame->m_strName) {
        if (GetState() == 0x84)
            SetState(2, -1.0f);
    } else if (g_strRemedyStart.m_oString == pFrame->m_strName) {
        if (m_pRemedy560->m_iActive == 1) {
            m_oComponents.m_pMotor->SetMovementLocked(1);
            m_oComponents.m_pMotor->SetFaceVelocity(0);
            m_pAnimatable->PlayAnimation(g_strRemedyLoop.m_oString);
        }
    } else if (g_strRemedyLoop.m_oString == pFrame->m_strName) {
        if (m_pRemedy560->m_iActive == 1)
            m_pAnimatable->PlayAnimation(g_strRemedyEnd.m_oString);
    } else if (g_strRemedyEnd.m_oString == pFrame->m_strName) {
        m_pRemedy560->SetRemedyActive(0);
        SetWeaponVisible(1);
        m_oComponents.m_pMotor->SetMovementLocked(0);
        m_oComponents.m_pMotor->SetFaceVelocity(1);
        SetState(2, -1.0f);
    } else if (g_strOpenValve.m_oString == pFrame->m_strName) {
        m_pValve = TNULL;
        m_iTurningValve = 0;
        SetState(2, -1.0f);
    } else if (g_strAmusing01.m_oString == pFrame->m_strName || g_strAmusing02.m_oString == pFrame->m_strName) {
        if (m_aModel598[m_iShownModel]->m_iFlags & 1)
            m_aModel598[m_iShownModel]->SetVisible(0);
        m_iPlayingIdle = 0;
    } else {
        APlayerEntity::OnAnimationEnd(a_pBreakpoint, a_pEntry);
    }
}

void ATimmy::OnWeaponCharged()
{
    m_iChargeState = 2;
    // The empty case 1 gives the original's compare order (2, then < 2, then 3).
    switch (m_iWeapon) {
    case 1:
        break;
    case 3:
        if (GetState() == 2)
            m_pAnimatable->PlayAnimation(g_strFreezeCharged.m_oString);
        else
            m_pAnimatable->PlayAnimation(g_strFreezeChargedO.m_oString);
        break;
    case 2:
        if (GetState() == 2)
            m_pAnimatable->PlayAnimation(g_strSlamCharged.m_oString);
        else
            m_pAnimatable->PlayAnimation(g_strSlamChargedO.m_oString);
        break;
    }
}

void ATimmy::PlayChargeAnimation()
{
    m_iAttackState = 2;
    m_iChargeState = 1;
    switch (m_iWeapon) {
    case 0:
        m_pWeapon554->StartCharge();
        break;
    case 3:
        if (GetState() == 2)
            m_pAnimatable->PlayAnimation(g_strFreezeCharging.m_oString);
        else
            m_pAnimatable->PlayAnimation(g_strFreezeChargingO.m_oString);
        break;
    case 2:
        if (GetState() == 2)
            m_pAnimatable->PlayAnimation(g_strSlamCharging.m_oString);
        else
            m_pAnimatable->PlayAnimation(g_strSlamChargingO.m_oString);
        break;
    }
}

TBOOL ATimmy::CanAttack(TINT a_iUnk)
{
    return APlayerEntity::CanAttack(a_iUnk);
}

void ATimmy::Attack(TINT a_iUnk)
{
    if (m_iChargeState == 1 && m_iWeapon == 3 &&
        !m_pAnimatable->IsPlayingAnimation(g_strFreezeCharging.m_oString) &&
        !m_pAnimatable->IsPlayingAnimation(g_strFreezeChargingO.m_oString))
        m_iChargeState = 0;
    m_iAttackState = 1;
    m_pAnimatable->StopAnimation(g_strFreezeCharging.m_oString);
    m_pAnimatable->StopAnimation(g_strFreezeChargingO.m_oString);
    m_pAnimatable->StopAnimation(g_strFreezeChargedO.m_oString);
    m_pAnimatable->StopAnimation(g_strFreezeCharged.m_oString);
    m_pAnimatable->StopAnimation(g_strSlamCharging.m_oString);
    m_pAnimatable->StopAnimation(g_strSlamChargingO.m_oString);
    m_pAnimatable->StopAnimation(g_strSlamChargedO.m_oString);
    m_pAnimatable->StopAnimation(g_strSlamCharged.m_oString);
    m_iCharged = a_iUnk;
    if (IsPlayerControlled() && m_iChargeState != 0 && m_iWeapon != 0)
        return;
    switch (m_iWeapon) {
    case 0:
        m_pAnimatable->PlayAnimation(g_strToyZapFire.m_oString);
        SetState(0x84, -1.0f);
        m_iAttackState = 1;
        break;
    case 3:
        m_pAnimatable->PlayAnimation(g_strFreezeFire.m_oString);
        SetState(0x84, -1.0f);
        m_iAttackState = 1;
        break;
    case 2: {
        // Each combo sets its state with the animation, then starts the
        // weapon once the moving and stationary paths rejoin.
        TBOOL bStarted = TTRUE;
        TBOOL bMoving = m_oComponents.m_pMotor->GetCurrentSpeed() > 0.1f;
        switch (m_iComboStep) {
        case 0:
            if (!bMoving) {
                m_pAnimatable->PlayAnimation(g_strAttackCombo1.m_oString);
                m_iComboStep = 3;
            } else {
                m_pAnimatable->PlayAnimation(g_strAttackCombo1O.m_oString);
                m_iComboStep = 3;
            }
            m_pWeapon558->GetShotCost(0, 1);
            break;
        case 1:
            if (!bMoving) {
                m_pAnimatable->PlayAnimation(g_strAttackCombo2.m_oString);
                m_iComboStep = 3;
            } else {
                m_pAnimatable->StopAnimation(g_strAttackCombo1.m_oString);
                m_pAnimatable->StopAnimation(g_strAttackCombo1O.m_oString);
                m_pAnimatable->PlayAnimation(g_strAttackCombo2O.m_oString);
                m_iComboStep = 3;
            }
            m_pWeapon558->GetShotCost(0, 1);
            break;
        default:
            bStarted = TFALSE;
            break;
        }
        if (bStarted == TTRUE) {
            if (!bMoving)
                SetState(0x84, -1.0f);
            m_iAttackState = bStarted;
        }
        break;
    }
    }
}

TBOOL ATimmy::SetWeapon(TINT a_iState)
{
    TBOOL bOne = a_iState == 1;
    ClearQueuedVoice();
    if (m_iWeapon == a_iState) {
        if (m_iHudElement)
            ((ACharacterHudElement *)m_iHudElement)->ShowWeaponPicture();
        return TFALSE;
    }

    m_pAnimatable->GetModelRef()->m_vHitColour = TVector4::VEC_ZERO;
    if (m_pPossessedCharacter)
        EndPossession();

    if (m_pActiveWeapon && !bOne) {
        StopAttack();
        m_pAnimatable->KillAllAnimations();
        m_pAnimatable->SetVisible(0);
        m_pActiveWeapon->SetFiring(0);
        if (m_pActiveWeapon->IsVisible())
            m_pActiveWeapon->SetVisible(TFALSE);
    }

    switch (a_iState) {
    case -1:
        m_pActiveWeapon = TNULL;
        break;
    case 0:
        m_pActiveWeapon = m_pWeapon554;
        break;
    case 2:
        m_pActiveWeapon = m_pWeapon558;
        QueueVoice(0x8A, AVoiceData::ms_pSingleton->m_pPlayers->m_fTimmyWeaponDelay2);
        break;
    case 3:
        m_pActiveWeapon = m_pWeapon55C;
        break;
    case 1:
        QueueVoice(0x89, AVoiceData::ms_pSingleton->m_pPlayers->m_fTimmyWeaponDelay1);
        break;
    }

    if (m_pActiveWeapon && !bOne) {
        SetAnimatable((AAnimatableObject *)m_pActiveWeapon->GetWeaponModel());
        ConnectAnimationEvents();
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        m_oComponents.m_pMotor->SetFaceVelocity(1);
        m_oComponents.m_pMotor->SetSlidingDisabled(TFALSE);
        m_oComponents.m_pMotor->SetMovementLocked(0);
        m_iPlayingIdle = 0;
        m_pAnimatable->SetVisible(1);
        m_pAnimatable->GetModelRef()->SetMatrix(GetTransform());
        m_pActiveWeapon->SetFiring(1);
        m_pActiveWeapon->SetVisible(TTRUE);
        SetState(2, -1.0f);
    }
    return APlayerEntity::SetWeapon(a_iState);
}

void ATimmy::StopActions(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    if (!IsDead() && !IsShielding()) {
        StopAttack();
        APlayerEntity::StopActions(a_iUnk1, a_iUnk2, a_iUnk3);
    }
}

void ATimmy::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    TBOOL bHandled = TFALSE;
    if (m_iChargeAnimation == 1) {
        if (GetState() == 2) {
            if (m_iChargeState == 1) {
                switch (m_iWeapon) {
                case 3:
                    if (!FindAnim(m_pAnimatable, g_strFreezeCharging.m_oString)) {
                        m_pAnimatable->PlayAnimation(g_strFreezeCharging.m_oString);
                        m_pAnimatable->StopAnimation(g_strFreezeChargingO.m_oString);
                    }
                    break;
                case 2:
                    if (!FindAnim(m_pAnimatable, g_strSlamCharging.m_oString)) {
                        m_pAnimatable->PlayAnimation(g_strSlamCharging.m_oString);
                        m_pAnimatable->StopAnimation(g_strSlamChargingO.m_oString);
                    }
                    break;
                }
            } else if (m_iChargeState == 2) {
                switch (m_iWeapon) {
                case 3:
                    if (!FindAnim(m_pAnimatable, g_strFreezeCharged.m_oString)) {
                        m_pAnimatable->PlayAnimation(g_strFreezeCharged.m_oString);
                        m_pAnimatable->StopAnimation(g_strFreezeChargedO.m_oString);
                    }
                    break;
                case 2:
                    if (!FindAnim(m_pAnimatable, g_strSlamCharged.m_oString)) {
                        m_pAnimatable->PlayAnimation(g_strSlamCharged.m_oString);
                        m_pAnimatable->StopAnimation(g_strSlamChargedO.m_oString);
                    }
                    break;
                }
            }
            bHandled = TTRUE;
        } else {
            if (m_iChargeState == 1) {
                switch (m_iWeapon) {
                case 3:
                    if (!FindOverlayAnim(m_pAnimatable, g_strFreezeChargingO.m_oString)) {
                        m_pAnimatable->PlayAnimation(g_strFreezeChargingO.m_oString);
                        m_pAnimatable->StopAnimation(g_strFreezeCharging.m_oString);
                    }
                    break;
                case 2:
                    if (!FindOverlayAnim(m_pAnimatable, g_strSlamChargingO.m_oString)) {
                        m_pAnimatable->PlayAnimation(g_strSlamChargingO.m_oString);
                        m_pAnimatable->StopAnimation(g_strSlamCharging.m_oString);
                    }
                    break;
                }
            } else if (m_iChargeState == 2) {
                switch (m_iWeapon) {
                case 3:
                    if (!FindOverlayAnim(m_pAnimatable, g_strFreezeChargedO.m_oString)) {
                        m_pAnimatable->PlayAnimation(g_strFreezeChargedO.m_oString);
                        m_pAnimatable->StopAnimation(g_strFreezeCharged.m_oString);
                    }
                    break;
                case 2:
                    if (!FindOverlayAnim(m_pAnimatable, g_strSlamChargedO.m_oString)) {
                        m_pAnimatable->PlayAnimation(g_strSlamChargedO.m_oString);
                        m_pAnimatable->StopAnimation(g_strSlamCharged.m_oString);
                    }
                    break;
                }
            }
        }
    }

    if (GetState() == 2) {
        if (!m_pAnimatable->IsPlayingAnimation(g_strAttackCombo1O.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo2O.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo3O.m_oString) &&
            m_pAnimatable->IsPlayingAnimation(g_strRunLp))
            m_pAnimatable->StopAnimation(g_strRunLp);
        if (m_oComponents.GetUnk14()->m_iEnabled == 1 && !m_pAnimatable->IsPlayingAnimation(g_strIdleSS.m_oString)) {
            bHandled = TTRUE;
            m_pAnimatable->KillAllAnimations();
            m_pAnimatable->PlayAnimation(g_strIdleSS.m_oString);
        }
    }

    if (m_oComponents.GetUnk14()->m_iEnabled == 1) {
        switch (GetState()) {
        case 2:
            if (!m_pAnimatable->IsPlayingAnimation(g_strIdleSS.m_oString))
                m_pAnimatable->PlayAnimation(g_strIdleSS.m_oString);
            bHandled = TTRUE;
            break;
        case 0:
            if (!m_pAnimatable->IsPlayingAnimation(g_strWalkSS.m_oString))
                m_pAnimatable->PlayAnimation(g_strWalkSS.m_oString);
            bHandled = TTRUE;
            break;
        case 1:
            if (!m_pAnimatable->IsPlayingAnimation(g_strRunSS.m_oString))
                m_pAnimatable->PlayAnimation(g_strRunSS.m_oString);
            bHandled = TTRUE;
            break;
        default:
            bHandled = TFALSE;
            break;
        }
    }

    if (!bHandled)
        APlayerEntity::UpdateStateAnimation(a_fDeltaTime);
}

void ATimmy::UpdateAttackState()
{
    if (m_iAttackState == 2) {
        switch (m_iWeapon) {
        case 3:
            if (!m_pAnimatable->IsPlayingAnimation(g_strFreezeCharged.m_oString) &&
                !m_pAnimatable->IsPlayingAnimation(g_strFreezeCharging.m_oString) &&
                !m_pAnimatable->IsPlayingAnimation(g_strFreezeChargedO.m_oString) &&
                !m_pAnimatable->IsPlayingAnimation(g_strFreezeChargingO.m_oString))
                m_iAttackState = 0;
            break;
        case 2:
            if (!m_pAnimatable->IsPlayingAnimation(g_strSlamCharged.m_oString) &&
                !m_pAnimatable->IsPlayingAnimation(g_strSlamCharging.m_oString) &&
                !m_pAnimatable->IsPlayingAnimation(g_strSlamChargedO.m_oString) &&
                !m_pAnimatable->IsPlayingAnimation(g_strSlamChargingO.m_oString))
                m_iAttackState = 0;
            break;
        }
    } else if (m_iAttackState == 1) {
        if (!m_pAnimatable->IsPlayingAnimation(g_strToyZapFire.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strFreezeFire.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strSlamFire.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strSlamFireO.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo1.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo2.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo3.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo1O.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo2O.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(g_strAttackCombo3O.m_oString))
            m_iAttackState = 0;
    }
}

void ATimmy::SetVisible(TINT a_iUnk)
{
    APlayerEntity_SetVisible();
    if (m_pActiveWeapon)
        m_pActiveWeapon->SetVisible(a_iUnk);
}

void ATimmy::OnDeath()
{
    AAnimatableObject_KillAllAnimations(m_pAnimatable);
    m_fChargeTime = 0.0f;
    m_iAttackState = 0;
    m_iComboStep = 0;
    m_iCharging = 0;
    APlayerEntity::OnDeath();
}

void ATimmy::SetHumanControlled(TINT a_iUnk)
{
    if (m_pRemedy560) {
        EndRemedy();
        m_fRemedyTime = -1.0f;
    }
    APlayerEntity::SetHumanControlled(a_iUnk);
}

void ATimmy::StopAttack()
{
    m_fChargeTime = 0.0f;
    m_iCharging = 0;
    m_iAttackState = 0;
    m_iChargeState = 0;
    m_iComboStep = 0;
    m_pAnimatable->StopAnimation(g_strFreezeCharging.m_oString);
    m_pAnimatable->StopAnimation(g_strFreezeChargingO.m_oString);
    m_pAnimatable->StopAnimation(g_strFreezeChargedO.m_oString);
    m_pAnimatable->StopAnimation(g_strFreezeCharged.m_oString);
    m_pAnimatable->StopAnimation(g_strSlamCharging.m_oString);
    m_pAnimatable->StopAnimation(g_strSlamChargingO.m_oString);
    m_pAnimatable->StopAnimation(g_strSlamChargedO.m_oString);
    m_pAnimatable->StopAnimation(g_strSlamCharged.m_oString);
    m_pAnimatable->StopAnimation(g_strSlamFire.m_oString);
    m_pAnimatable->StopAnimation(g_strSlamFireO.m_oString);
    m_pAnimatable->StopAnimation(g_strAttackCombo1.m_oString);
    m_pAnimatable->StopAnimation(g_strAttackCombo2.m_oString);
    m_pAnimatable->StopAnimation(g_strAttackCombo3.m_oString);
    m_pAnimatable->StopAnimation(g_strAttackCombo1O.m_oString);
    m_pAnimatable->StopAnimation(g_strAttackCombo2O.m_oString);
    m_pAnimatable->StopAnimation(g_strAttackCombo3O.m_oString);
    m_pRemedy560->SetRemedyVisible(0);
    m_pRemedy560->CancelRemedy();
    m_fRemedyTime = -1.0f;
    m_oComponents.m_pMotor->SetMovementLocked(0);
    m_oComponents.m_pMotor->SetFaceVelocity(1);
    m_pAnimatable->StopAnimation(g_strRemedyStart.m_oString);
    m_pAnimatable->StopAnimation(g_strRemedyLoop.m_oString);
    m_pAnimatable->StopAnimation(g_strRemedyEnd.m_oString);
    EndRemedy();
    if (m_pActiveWeapon != TNULL)
        m_pActiveWeapon->StopCharge();
    APlayerEntity::StopAttack();
}

void ATimmy::SetWeaponVisible(TBOOL a_bUnk)
{
    if (m_pActiveWeapon)
        m_pActiveWeapon->SetVisible(a_bUnk);
}

TINT ATimmy::GetTouchAttack(TINT a_iState)
{
    switch (a_iState) {
    case 0x85:
    case 0x86:
        return 0x29;
    default:
        return -1;
    }
}

TFLOAT ATimmy::GetEffectHeight()
{
    return AGameplayData::ms_pSingleton->m_pEffects->m_fTimmyEffectHeight;
}

void ATimmy::UpdateScale(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::UpdateScale(a_fDeltaTime);
    m_pWeapon554->SetFairyScale(m_fCurrentScale);
    {
        TRef<AModelInstance> oModel(((AAnimatableObject *)m_pWeapon558->GetWeaponModel())->GetModelRef());
        oModel->m_vScale.Set(m_fCurrentScale, m_fCurrentScale, m_fCurrentScale, 1.0f);
    }
    m_pWeapon55C->SetChargeScale(m_fCurrentScale);
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->m_vScale.Set(m_fCurrentScale, m_fCurrentScale, m_fCurrentScale, 1.0f);
    }
}

void ATimmy::OnKilledEnemy()
{
}

void ATimmy::UpdateAttachments()
{
    if (m_pActiveWeapon != TNULL)
        m_pActiveWeapon->UpdateAttachments();
    if (m_pRemedy560->m_iActive == 1)
        m_pRemedy560->UpdateGlowBillboard();
    if (m_iPlayingIdle == 1 && (m_aModel598[m_iShownModel]->m_iFlags & 1)) {
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_iBone590, oMatrix);
        }
        oMatrix.RotateX2(-g_fHalfPi);
        oMatrix.RotateY2(g_fPi);
        m_aModel598[m_iShownModel]->SetMatrix(oMatrix);
    }
    APlayerEntity::UpdateAttachments();
}

TBOOL ATimmy::SetInSequence(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    m_pRemedy560->SetRemedyVisible(0);
    m_pRemedy560->CancelRemedy();
    if (APlayerEntity::SetInSequence(a_iUnk1, a_pUnk2, a_iUnk3) == 1) {
        if (a_iUnk1 != 0) {
            m_pActiveWeapon->SetVisible(0);
            m_pActiveWeapon->SetFiring(0);
            m_pAnimatable->SetVisible(0);
            SetAnimatable((AAnimatableObject *)m_pWeapon554->GetWeaponModel());
            m_pAnimatable->SetVisible(1);
            m_pAnimatable->PlayAnimation(g_strIdleSS.m_oString);
        } else {
            m_pWeapon554->SetFiring(0);
            m_pActiveWeapon->SetFiring(1);
            m_pAnimatable->SetVisible(0);
            SetAnimatable((AAnimatableObject *)m_pActiveWeapon->GetWeaponModel());
            m_pAnimatable->SetVisible(1);
            m_pActiveWeapon->SetVisible(1);
        }
        return TTRUE;
    }
    return TFALSE;
}

void ATimmy::UpdateAttackButton(TINT a_iUnk)
{
    if ((m_iComboStep == 1 || m_iComboStep == 2) && a_iUnk == 1 && IsJumpState(GetState()) == 0) {
        m_iCharging = 0;
        if (m_iChargeAnimation == 1)
            StopAttack();
        if (HasEnergy(GetCurrentWeapon()->GetShotCost(0, 0)) == 1)
            Attack(0);
    } else {
        APlayerEntity::UpdateAttackButton(a_iUnk);
    }
}

void ATimmy::SetState(TINT a_iState, TFLOAT a_fTime)
{
    if (SetPossessedState(a_iState, a_fTime) == 0) {
        if (a_iState == 0x92)
            SetWeaponVisible(0);
        else if (GetState() == 0x92)
            SetWeaponVisible(1);
        else if (GetState() == 0x85 && m_pActiveWeapon == m_pWeapon558)
            static_cast<AWeaponCleftBoyWonder *>(m_pActiveWeapon)->ShowTrail(2);
        APlayerEntity::SetState(a_iState, a_fTime);
    }
}

void ATimmy::PlayStateAnimation(TINT a_iUnk)
{
    if (m_iWeapon != 2 || a_iUnk != 0x84) {
        if (a_iUnk == 0xAB) {
            if (!m_pAnimatable->IsPlayingAnimation(g_strOpenValve.m_oString)) {
                m_pAnimatable->PlayAnimation(g_strOpenValve.m_oString);
                SetStateTimeOut(m_pAnimatable->GetAnimationDuration(g_strOpenValve.m_oString));
            }
        } else if (m_oComponents.m_pActorComponent->m_iEnabled != 0) {
            switch (a_iUnk) {
            case 2:
                if (!m_pAnimatable->IsPlayingAnimation(g_strIdleSS.m_oString)) { m_pAnimatable->PlayAnimation(g_strIdleSS.m_oString); return; }
                break;
            case 0:
                if (!m_pAnimatable->IsPlayingAnimation(g_strWalkSS.m_oString)) { m_pAnimatable->PlayAnimation(g_strWalkSS.m_oString); return; }
                break;
            case 1:
                if (!m_pAnimatable->IsPlayingAnimation(g_strRunSS.m_oString)) { m_pAnimatable->PlayAnimation(g_strRunSS.m_oString); return; }
                break;
            default:
                APlayerEntity::PlayStateAnimation(a_iUnk);
                return;
            }
        } else {
            APlayerEntity::PlayStateAnimation(a_iUnk);
        }
    }
}

TINT ATimmy::IsAtFullSpeed()
{
    TFLOAT fValue = m_oComponents.m_pMotor->GetCurrentSpeed();
    TFLOAT fLimit = m_fMoveSpeed * m_fSpeedBoost + m_fMoveSpeed;
    return fValue >= fLimit;
}

TBOOL ATimmy::CanSwitchWeapon()
{
    TBOOL bAttack = TFALSE;
    TINT iUnk340 = m_iHoldingProp;
    if (GetState() == 0x85 || GetState() == 0x86)
        bAttack = TTRUE;
    TBOOL bUnk = IsKnockedBack();
    TINT iState = m_pRemedy560->m_iActive;
    TBOOL bResult = TFALSE;
    if (APlayerEntity::CanSwitchWeapon() && iUnk340 == 0 && !bAttack && !bUnk)
        bResult = iState == 0;
    return bResult;
}

TINT ATimmy::CanSwapPlayer()
{
    TINT iResult = 0;
    if (m_pRemedy560->m_iActive == 0) {
        TINT i = APlayerEntity::CanSwapPlayer();
        iResult = (0 - (i ^ 1)) + (i ^ 1) + ((i ^ 1) == 0);
    }
    return iResult;
}

TFLOAT ATimmy::GetEyeHeight()
{
    return 0.5f;
}

void ATimmy::StartRemedy()
{
    if (m_iWeapon == 2) {
        TINT iBone;
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            iBone = oModel->GetBone("ch_main_locator");
        }
        m_pRemedy560->SetLocatorBone(iBone);
    } else {
        m_pRemedy560->ResetLocatorBone();
    }
    if (CanUseRemedy() == 1) {
        SetWeaponVisible(0);
        m_pRemedy560->SetRemedyActive(1);
        m_pAnimatable->PlayAnimation(g_strRemedyStart.m_oString);
        SetState(0x8B, -1.0f);
        m_oComponents.m_pMotor->SetMovementLocked(1);
        m_oComponents.m_pMotor->SetFaceVelocity(0);
        m_iWeaponBeforeRemedy = m_iWeapon;
        SetWeapon(1);
    }
}

void ATimmy::EndRemedy()
{
    if (m_pRemedy560->m_iActive == 1) {
        m_pRemedy560->EndRemedy();
        m_pRemedy560->SetRemedyActive(0);
        SetWeapon(m_iWeaponBeforeRemedy);
        if (m_pAnimatable->IsPlayingAnimation(g_strRemedyLoop.m_oString) == 1) {
            m_pAnimatable->StopAnimation(g_strRemedyLoop.m_oString);
            m_pAnimatable->PlayAnimation(g_strRemedyEnd.m_oString);
        } else {
            SetWeaponVisible(1);
            m_pAnimatable->StopAnimation(g_strRemedyStart.m_oString);
            SetState(2, -1.0f);
        m_oComponents.m_pMotor->SetMovementLocked(0);
        m_oComponents.m_pMotor->SetFaceVelocity(1);
        }
        m_fRemedyTime = 0.0f;
    }
}

TBOOL ATimmy::CanUseRemedy()
{
    if ((GetState() == 2 || IsMoveState(GetState())) && m_iHoldingProp == 0) {
        TBOOL bEmpty = m_iEnergy + m_iPendingEnergy <= 0;
        if (!bEmpty && m_iTurningValve == 0 && m_iPullingLever == 0 && m_iPodUseStep == 0 &&
            AWeaponManager::ms_pSingleton->IsUnlocked(AWeaponManager::GetWeaponOwner(0xD), 0xD) != 0)
            return TTRUE;
    }
    return TFALSE;
}

TINT ATimmy::UseTarget(void *a_pUnk)
{
    ANTWorldEntity *pValve = (ANTWorldEntity *)a_pUnk;
    if (pValve != TNULL && pValve->IsA(&APropValve::ms_oClass) && m_iWeapon == 2) {
        TVector4 vDir = pValve->GetFacing();
        vDir.Normalise();
        m_vValveTarget = pValve->m_vTranslation;
        m_vValveTarget.y = m_vTranslation.y;
        TVector4 vOffset = vDir * 0.926f;
        m_vValveTarget.Add(vOffset);
        vDir.Multiply(-1.0f);
        WalkTo(&m_vValveTarget, &vDir);
        m_iTurningValve = 1;
        m_pValve = a_pUnk;
        return 1;
    }
    return APlayerEntity::UseTarget(a_pUnk);
}
AWeapon *ATimmy::GetCurrentWeapon()
{
    return m_pActiveWeapon;
}

TINT ATimmy::CanUseSpecial()
{
    TINT bCan = 1;
    if (m_iEnergy + m_iPendingEnergy > 0)
        bCan = 0;
    if (bCan == 1) {
        ((APlayerEntity *)this)->SayOutOfEnergy();
        return 0;
    }
    return CanUseRemedy();
}

void ATimmy::UseSpecial(TINT a_iUnk)
{
    if (a_iUnk != 0) {
        EndRemedy();
        m_fRemedyTime = -1.0f;
    } else {
        m_fRemedyTime = 0.0f;
    }
}

const TCHAR *ATimmy::GetCharacterName()
{
    return "Timmy";
}

TINT ATimmy::GetNumIdleAnimations()
{
    switch (m_iWeapon) {
    case 0: return 2;
    case 2: return 2;
    case 3: return 2;
    default: return 0;
    }
}

TINT ATimmy::PlayIdleAnimation(TINT a_iUnk)
{
    if (m_iWeapon == 2) {
        m_pAnimatable->PlayAnimation(g_strAmusing01.m_oString);
        m_iShownModel = a_iUnk;
        return 1;
    }
    switch (a_iUnk) {
    case 0:
        m_pAnimatable->PlayAnimation(g_strAmusing01.m_oString);
        return 1;
    case 1:
        m_pAnimatable->PlayAnimation(g_strAmusing02.m_oString);
        return 1;
    }
    return 0;
}

void ATimmy::PlaySpecialSound()
{
    ASoundManager::ms_pSingleton->PlayCue3D(0xAC, m_vTranslation.AsVector3(), -1.0f);
}

// Pooled strings, in the original's order.
TPString8Static g_strEndToyZap("EndToyZap");
TPString8Static g_strToyZapFire("toyzap_FIRE");
TPString8Static g_strSlamCharging("slam_CHARGING");
TPString8Static g_strSlamCharged("slam_CHARGED");
TPString8Static g_strSlamChargedO("slam_CHARGED_o");
TPString8Static g_strSlamChargingO("slam_CHARGING_o");
TPString8Static g_strSlamFire("slam_FIRE");
TPString8Static g_strSlamFireO("slam_FIRE_o");
TPString8Static g_strEndFire("EndFire");
TPString8Static g_strAttackCombo1("attack_combo1");
TPString8Static g_strAttackCombo2("attack_combo2");
TPString8Static g_strAttackCombo3("attack_combo3");
TPString8Static g_strAttackCombo1O("attack_combo1_o");
TPString8Static g_strAttackCombo2O("attack_combo2_o");
TPString8Static g_strAttackCombo3O("attack_combo3_o");
TPString8Static g_strCanCombo2("CanCombo2");
TPString8Static g_strCanCombo3("CanCombo3");
TPString8Static g_strComboEnd("ComboEnd");
TPString8Static g_strSlamFireAnim("SlamFire");
TPString8Static g_strFreezeCharging("freezeray_CHARGING");
TPString8Static g_strFreezeCharged("freezeray_CHARGED");
TPString8Static g_strFreezeChargedO("freezeray_CHARGEDo");
TPString8Static g_strFreezeChargingO("freezeray_CHARGINGo");
TPString8Static g_strFreezeFire("freezeray_FIRE");
TPString8Static g_strEndFreezeRay("EndFreezeRay");
TPString8Static g_strRemedyStart("remedy_start");
TPString8Static g_strRemedyLoop("remedy_loop");
TPString8Static g_strRemedyEnd("remedy_end");
TPString8Static g_strOpenRemedyBox("openRemedyBox");
TPString8Static g_strShowRemedyBox("showRemedyBox");
TPString8Static g_strAmusing01("amusing_01");
TPString8Static g_strAmusing02("amusing_02");
TPString8Static g_strShowProp("show_prop");
TPString8Static g_strHideProp("hide_prop");
TPString8Static g_strOpenValve("open_valve");
TPString8Static g_strTouchValve("TouchValve");
TPString8Static g_strLeverPull("lever_pull");
TPString8Static g_strStartCleftTrail("startCleftTrail");
TPString8Static g_strEndCleftTrail("endCleftTrail");
TPString8Static g_strRestart("restart");
TPString8Static g_strIdleSS("idleSS");
TPString8Static g_strWalkSS("walkSS");
TPString8Static g_strRunSS("runSS");

// The original's last constant, -1.0f, is read by no code: a constant of a
// function the linker removed (TSTRIPPED, include/toshi/Defines.h). This
// stand-in gives it; what the function was is unknown.
static TSTRIPPED TFLOAT ATimmy_StrippedConstant()
{
    return -1.0f;
}
