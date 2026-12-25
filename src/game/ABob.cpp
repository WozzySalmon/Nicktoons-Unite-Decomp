// Unit 0x7F08B5CC-0x7F090440 (was game/Unk7F08B5CC.cpp): ABob.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AShieldBob.h"
#include "game/AVibrationManager.h"
#include "game/AModelInstance.h"
#include "toshi/TPString8Static.h"
#include "game/ABob.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/ARandom.h"
#include "game/APlayerEntity.h"
#include "game/AProjectileDrip.h"
#include "game/ADizzyStars.h"
#include "game/AAnimatableObject.h"
#include "game/AShadowManager.h"
#include "game/AShadowManagerView.h"
#include "game/AMissileEffect.h"
#include "game/ASoakSlamShockwave.h"
#include "game/AProjectileManager.h"
#include "game/AWeaponManager.h"
#include "game/AGameplayData.h"
#include "game/AVoiceData.h"
#include "game/AMotorComponentView.h"
#include "game/APropWater.h"
#include "game/AWeaponBubbleWand.h"
#include "toshi/TRef.h"
#include "game/AWeaponFoamGloves.h"
#include "game/AWeaponDoodleBob.h"
#include "game/AWeaponWaterSpray.h"
#include "game/ABobBehaviour.h"
#include "game/APlayerSchedule.h"
#include "toshi/TVector4.h"
#include "toshi/TRandom.h"
#include "toshi/TEvent.h"
#include "toshi/TPString8.h"
#include "game/ASSeqController.h"
#include "game/TModelSceneObjectView.h"
#include "game/AAIMoveProbe.h"
#include "game/ACollisionObject.h"
#include "game/ACameraController.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/APlayerInputComponent.h"

// The pooled names of the two Bob models (normal and costume).
extern TPString8 g_strBob __asm__("g_strBob");

extern TPString8 g_strBobcs __asm__("g_strBobcs");

// The two ribbon-effect names the karate trail is built with.
extern TPString8 g_strJumpSlam __asm__("g_strJumpSlam");

extern TINT g_iUseCutsceneModels;

extern TINT g_iSoakAnywhere;

extern const TFLOAT g_fHalfPi __asm__("g_fHalfPi");

extern const TFLOAT g_fPi __asm__("g_fPi");

// The pooled "drip_water" (game/APooledStrings.cpp).
extern TPString8 g_strDripWater;

// The pooled "FireBubbles" (game/APooledStrings.cpp).
extern TPString8 g_strFireBubbles;

// The motor speed below which Bob's karate idles and turns play.
extern TFLOAT g_fKarateMovingSpeed;

// The pooled names of the shared turn and step animations.
extern TPString8 g_strJumpDownKarateSTATIC __asm__("g_strJumpDownKarateSTATIC");

extern TPString8 g_strJumpEndKarateSTATIC __asm__("g_strJumpEndKarateSTATIC");

extern TPString8 g_strJumpUpKarateSTATIC __asm__("g_strJumpUpKarateSTATIC");

extern TPString8 g_strRunLp __asm__("g_strRunLp");

extern TPString8 g_strWalkLp __asm__("g_strWalkLp");

TDEFINE_CLASS(ABob, APlayerEntity, 0x10000, 16);

static TPString8Static s_strAmusing01 = "amusing_01";

static TPString8Static s_strAmusing02 = "amusing_02";

static TPString8Static s_strWandCharging = "wand_CHARGING";

static TPString8Static s_strWandCharged = "wand_CHARGED";

static TPString8Static s_strWandFire01 = "wand_FIRE_01";

static TPString8Static s_strSpatulaFire = "spatula_FIRE";

static TPString8Static s_strSpatulaCharging = "spatula_CHARGING";

static TPString8Static s_strSpatulaCharged = "spatula_CHARGED";

static TPString8Static s_strBobSquirt = "bob_squirt";

static TPString8Static s_strBobSquirtcs = "bob_squirtcs";

static TPString8Static s_strSwappose = "swapPose";

static TPString8Static s_strMouthwipe = "mouthWipe";

static TPString8Static s_strSoak = "soak";

static TPString8Static s_strSquirt = "squirt";

static TPString8Static s_strIdleSoaked = "idle_soaked";

static TPString8Static s_strWalkSoaked = "walk_soaked";

static TPString8Static s_strWaterbomb = "waterbomb";

static TPString8Static s_strJumpSoaked = "jump_soaked";

static TPString8Static s_strFall = "fall";

static TPString8Static s_strBombhit = "bombHit";

static TPString8Static s_strBombstop = "bombStop";

static TPString8Static s_strWaterbombGetup = "waterbomb_GetUp";

static TPString8Static s_strWaterbombSwappose = "waterbomb_swapPose";

static TPString8Static s_strAllowbomb = "AllowBomb";

static TPString8Static s_strStopbomb = "StopBomb";

static TPString8Static s_strIdleKarate = "idle_karate";

static TPString8Static s_strKarate01 = "karate_01";

static TPString8Static s_strKarateFire01 = "karate_FIRE_01";

static TPString8Static s_strKarateFire02 = "karate_FIRE_02";

static TPString8Static s_strKarateFire03 = "karate_FIRE_03";

static TPString8Static s_strKarateKick = "karate_KICK";

static TPString8Static s_strKarateend = "karateEnd";

static TPString8Static s_strKarateCharging = "karate_CHARGING";

static TPString8Static s_strKarateCharged = "karate_CHARGED";

static TPString8Static s_strKaratebothtrailstart = "karateBothTrailStart";

static TPString8Static s_strKaraterighttrailstart = "karateRightTrailStart";

static TPString8Static s_strDoodlebobfire = "DoodleBobFire";

static inline TMatrix44 Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight)
{
    TMatrix44 oResult;
    oResult.Multiply(a_rcLeft, a_rcRight);
    return oResult;
}

ABob::ABob()
    : APlayerEntity(2, g_iUseCutsceneModels != 0 ? g_strBobcs : g_strBob)
    , m_iHandBone(-1)
    , m_iEmitterBone(-1)
    , m_iSoaked(0)
    , m_pSoakedModel(TNULL)
    , m_iFloatingUp(0)
    , m_iFloatingDown(0)
    , m_iThrowingWaterbomb(0)
    , m_fSoakTimer(-1.0f)
    , m_pDripEmitter(TNULL)
    , m_iCanSoakAttack(0)
    , m_fSoakLevel(0.0f)
    , m_iLastKarate(-1)
    , m_iKarateHit(0)
    , m_iCharged(0)
    , m_iWeaponBeforeSoak(0)
    , m_iBobVibration(-1)
{
    m_iMaxHealth = AGameplayData::ms_pSingleton->m_pHealth->m_iBob;
    m_iHealth = m_iMaxHealth;
    m_pBubbleWand = TNULL;
    CreateSoakedModel();
    CreateBaseComponents();
    CreateInputComponent();
    CreateAIComponents();
    ResetComponents();
    APlayerEntity::SetHumanControlled(0);
    m_fSpeed = 2.0f;
    m_fMoveSpeed = 3.0f;
    m_oComponents.m_pMotor->SetMaxSpeed(m_fSpeedBoost * m_fMoveSpeed + m_fMoveSpeed);
    {
        m_fEntityRadius = 0.4f;
        TVector4 vColour(0.15f, 0.6f, 0.15f, 1.0f);
        ANTCharEntity::SetHalfSize(vColour);
    }
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        m_iHandBone = oModel->GetBone("ch_r_locator");
    }
    m_pBubbleWand = new AWeaponBubbleWand;
    ((AWeapon *)m_pBubbleWand)->SetOwner(this);
    m_pWaterSpray = new AWeaponWaterSpray;
    ((AWeapon *)m_pWaterSpray)->SetOwner(this);
    ((AWeaponWaterSpray *)m_pWaterSpray)->SetModel(m_pSoakedModel->GetModelRef(), -1);
    m_pDoodleBob = new AWeaponDoodleBob;
    ((AWeapon *)m_pDoodleBob)->SetOwner(this);
    m_pFoamGloves = new AWeaponFoamGloves;
    ((AWeapon *)m_pFoamGloves)->SetOwner(this);
    m_pSlamShockwave = new ASoakSlamShockwave(this);
    m_pRibbonEffect = new AMissileEffect(this, 0x2B, &g_strJumpSlam, &g_strDustRing, -0xB1, 1.0f);
    m_pPlayerDizzyStars = new ADizzyStars(this, -0.3f);
    m_pShield = new AShieldBob(this);
    ABob::SetWeapon(0);
    AWeaponManager::ms_pSingleton->SelectFirst(2);
    ABob::SetVisible(1);
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->SetCallback(ANTWorldEntity::UpdateAttachmentsCallback, this);
    }
    m_strActorName = "bob";
    AShadowManagerView::ms_pSingleton->AddShadow(this, 0.85f);
    m_iIdleCue = -1;
    m_iOutOfEnergyCue = 0x85;
    m_iVoiceCue = 0x8E;
}

ABob::~ABob()
{
    delete m_pShield;
    if (m_pPlayerDizzyStars != TNULL)
        delete m_pPlayerDizzyStars;
    delete m_pRibbonEffect;
    if (m_pSlamShockwave != TNULL)
        delete m_pSlamShockwave;
    delete (AWeapon *)m_pWaterSpray;
    delete (AWeapon *)m_pBubbleWand;
    delete (AWeapon *)m_pDoodleBob;
    delete (AWeapon *)m_pFoamGloves;
    if (m_pSoakedModel != TNULL) {
        if (m_iSoaked == 1)
            m_oEventListener.Disconnect();
        AAnimatableObjectManager::ms_pSingleton->DestroyObject(m_pSoakedModel);
    }
}

void *ABob::CreateBehaviour()
{
    ABobBehaviour *pBehaviour = (ABobBehaviour *)ABobBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(this);
    pBehaviour->m_pOwner = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void ABob::CreateSchedule()
{
    APlayerSchedule *pSchedule = (APlayerSchedule *)APlayerSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(this);
    pSchedule->m_pOwner = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

void ABob::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iFloatingUp == 1)
        m_oComponents.m_pMotor->SetMovementLocked(1);
    if (IsAttacking() != 0)
        TurnTowardsTarget();
    APlayerEntity::Tick(a_fDeltaTime);

    if (m_fSoakLevel > 0.25f && m_iSoaked == 1)
        SetState(0x90, -1.0f);

    if (GetState() != 0x85 && GetState() != 0x86 && GetState() != 0x90 &&
        GetState() != 0x91 && m_iFloatingUp == 0 && m_iFloatingDown == 0 &&
        m_oComponents.m_pMotor->IsOnGround() == 0)
        m_fSoakLevel += a_fDeltaTime;
    else
        m_fSoakLevel = 0.0f;

    if (GetState() == 0x90 && m_oComponents.m_pMotor->IsOnGround() == 1)
        SetState(0x91, -1.0f);

    ((AWeapon *)m_pBubbleWand)->Update(a_fDeltaTime);
    ((AWeapon *)m_pWaterSpray)->Update(a_fDeltaTime);
    ((AWeapon *)m_pFoamGloves)->Update(a_fDeltaTime);
    m_pSlamShockwave->Update(a_fDeltaTime);
    ((AWeapon *)m_pDoodleBob)->Update(a_fDeltaTime);

    TMatrix44 oTransform;
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->GetMatrix(oTransform);
    }
    {
        TRef<AModelInstance> oModel(m_pSoakedModel->GetModelRef());
        oModel->SetMatrix(oTransform);
    }
    m_pSoakedModel->Update(a_fDeltaTime);
}

void ABob::UpdateJumpStates(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::UpdateJumpStates(a_fDeltaTime);
}

void ABob::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    TBOOL bHandled = TFALSE;

    if (pFrame->GetClass() == pClass) {
        if (pFrame->m_strName == g_strFireBubbles) {
            if (IsEmpty() == TTRUE)
                return;
            ((AWeaponBubbleWand *)m_pBubbleWand)->StartBubble(0);
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strBombstop.m_oString) {
            m_oComponents.m_pMotor->SetMovementLocked(1);
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strBombhit.m_oString) {
            ACameraController::ms_pSingleton->AddShake(2, 0.15f, 0.4f);
            TMatrix44 oEmitter;
            {
                TRef<AModelInstance> oModel(m_pSoakedModel->GetModelRef());
                oModel->GetBoneMatrix(m_iEmitterBone, oEmitter);
            }
            TVector4 vPosition = oEmitter.GetTranslation();
            vPosition.y = m_vTranslation.y;
            TFLOAT fScale = 3.0f;
            if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(5), 5) == 2)
                fScale = 5.0f;
            bHandled = TTRUE;
            m_pSlamShockwave->Start(vPosition, fScale);
            ((AWeapon *)m_pWaterSpray)->GetShotCost(TTRUE, TTRUE);
        } else if (pFrame->m_strName == s_strKaratebothtrailstart.m_oString) {
            if (m_iCharged != 0)
                ((AWeaponFoamGloves *)m_pFoamGloves)->StartInflating(TTRUE, TTRUE, 20.0f);
            else
                ((AWeaponFoamGloves *)m_pFoamGloves)->StartInflating(TTRUE, TTRUE, 40.0f);
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strKaraterighttrailstart.m_oString) {
            ((AWeaponFoamGloves *)m_pFoamGloves)->StartInflating(TFALSE, TTRUE, 20.0f);
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strKarateend.m_oString) {
            m_fMoveSpeed = 3.0f;
            bHandled = TTRUE;
            TVector4 vDirection = GetFacing();
            vDirection.w = 1.0f;
            vDirection.NormaliseXZ();
            ((AWeapon *)m_pFoamGloves)->Fire(vDirection, TFALSE);
            m_iKarateHit = bHandled;
        } else if (pFrame->m_strName == s_strDoodlebobfire.m_oString) {
            TVector4 vDirection = GetFacing();
            ((AWeapon *)m_pDoodleBob)->Fire(vDirection, m_iCharged);
            m_iCharged = bHandled;
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strAllowbomb.m_oString) {
            m_iCanSoakAttack = 1;
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strStopbomb.m_oString) {
            m_iCanSoakAttack = bHandled;
            bHandled = TTRUE;
        }
    }

    if (!bHandled)
        APlayerEntity::OnAnimationBreakpoint(a_pBreakpoint, a_pUnk);
}

void ABob::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    TBOOL bHandled = TFALSE;

    if (m_iSoaked == 0) {
        if (s_strWandCharging.m_oString == pFrame->m_strName) {
            if (m_iCharging == 0) {
                SetState(0x84, -1.0f);
                m_iAttackState = 1;
            } else {
                FireWeapon();
            }
            bHandled = TTRUE;
        } else if (s_strWandFire01.m_oString == pFrame->m_strName || s_strWandCharged.m_oString == pFrame->m_strName) {
            m_iAttackState = 0;
            m_fMoveSpeed = 3.0f;
            bHandled = TTRUE;
            SetState(2, -1.0f);
            ReturnToIdle(1);
            ResetCharge();
        } else if (s_strSwappose.m_oString == pFrame->m_strName) {
            SetSoaked(1);
            m_iFloatingUp = 1;
            m_pSoakedModel->PlayAnimation(s_strSoak.m_oString);
            bHandled = TTRUE;
            if (m_iBobVibration == -1)
                m_iBobVibration = AVibrationManager::ms_pSingleton->PlayByStrength(m_iPlayerIndex, 1, 2, 2, 1);
        } else if (s_strSpatulaCharging.m_oString == pFrame->m_strName) {
            if (m_iCharging == 0) {
                SetState(0x84, -1.0f);
                m_iAttackState = 1;
                m_pAnimatable->KillAllAnimations();
                m_pAnimatable->PlayAnimation(s_strSpatulaFire.m_oString);
            } else {
                FireWeapon();
            }
            bHandled = TTRUE;
        } else if (s_strSpatulaCharged.m_oString == pFrame->m_strName) {
            if (m_iAttackState == 2) {
                SetState(0x84, -1.0f);
                m_iAttackState = 1;
                m_pAnimatable->PlayAnimation(s_strSpatulaFire.m_oString);
            }
            bHandled = TTRUE;
        } else if (s_strSpatulaFire.m_oString == pFrame->m_strName) {
            m_iAttackState = 0;
            bHandled = TTRUE;
            SetState(2, -1.0f);
            ReturnToIdle(1);
            ResetCharge();
        } else if (s_strKarateFire01.m_oString == pFrame->m_strName || s_strKarateFire02.m_oString == pFrame->m_strName ||
                   s_strKarateFire03.m_oString == pFrame->m_strName || s_strKarateKick.m_oString == pFrame->m_strName) {
            if (m_iKarateHit == 0) {
                m_fMoveSpeed = 3.0f;
                TVector4 vDirection = GetFacing();
                vDirection.w = 1.0f;
                vDirection.NormaliseXZ();
                ((AWeapon *)m_pFoamGloves)->Fire(vDirection, TFALSE);
            }
            m_iAttackState = 0;
            SetState(2, -1.0f);
            ReturnToIdle(1);
            m_iKarateHit = 0;
            if (s_strKarateKick.m_oString == pFrame->m_strName)
                ((AWeaponFoamGloves *)m_pFoamGloves)->m_iPunching = 0;
            bHandled = TTRUE;
            ResetCharge();
        } else if (s_strWaterbombSwappose.m_oString == pFrame->m_strName) {
            UseWater(1);
            bHandled = TTRUE;
            m_pAnimatable->PlayAnimation(s_strWaterbombGetup.m_oString);
        } else if (s_strWaterbombGetup.m_oString == pFrame->m_strName) {
            m_iThrowingWaterbomb = 0;
            bHandled = TTRUE;
            m_oComponents.m_pMotor->SetMovementLocked(0);
            m_oComponents.m_pMotor->SetSlidingDisabled(TFALSE);
            SetState(2, -1.0f);
        } else if (s_strKarateCharging.m_oString == pFrame->m_strName) {
            if (m_iCharging == 0)
                ((AWeaponFoamGloves *)m_pFoamGloves)->m_iPunching = 0;
            else
                FireWeapon();
            bHandled = TTRUE;
        } else if (s_strKarateCharged.m_oString == pFrame->m_strName) {
            if (m_iAttackState == 2) {
                SetState(0x84, -1.0f);
                m_iAttackState = 1;
                m_pAnimatable->PlayAnimation(s_strKarateKick.m_oString);
            } else {
                ((AWeaponFoamGloves *)m_pFoamGloves)->m_iPunching = 0;
            }
            bHandled = TTRUE;
        } else if (s_strKarate01.m_oString == pFrame->m_strName) {
            m_iPlayingIdle = 0;
            bHandled = TTRUE;
            m_pAnimatable->PlayAnimation(s_strIdleKarate.m_oString);
        } else if (s_strAmusing01.m_oString == pFrame->m_strName || s_strAmusing02.m_oString == pFrame->m_strName) {
            bHandled = TTRUE;
            SetWeaponVisible(1);
            m_iPlayingIdle = 0;
        }
    } else if (m_iSoaked == 1) {
        if (s_strSquirt.m_oString == pFrame->m_strName) {
            m_pSoakedModel->PlayAnimation(s_strSwappose.m_oString);
            m_iFloatingDown = 0;
            bHandled = TTRUE;
            ((AWeaponWaterSpray *)m_pWaterSpray)->StopFiring();
            SetState(2, -1.0f);
            if (FindComponent<APlayerInputComponent>()->m_iAttackHeld == 0)
                m_oComponents.m_pMotor->SetMovementLocked(0);
        } else if (s_strSwappose.m_oString == pFrame->m_strName) {
            m_fMoveSpeed = 3.0f;
            bHandled = TTRUE;
            SetSoaked(0);
            m_pAnimatable->PlayAnimation(s_strMouthwipe.m_oString);
        } else if (s_strSoak.m_oString == pFrame->m_strName) {
            m_iFloatingUp = 0;
            bHandled = TTRUE;
            m_oComponents.m_pMotor->SetMovementLocked(0);
            m_fMoveSpeed = 2.1f;
            SetState(2, -1.0f);
            if (m_iBobVibration != -1) {
                AVibrationManager::ms_pSingleton->Stop(m_iBobVibration);
                m_iBobVibration = -1;
            }
        } else if (s_strWaterbomb.m_oString == pFrame->m_strName) {
            m_fMoveSpeed = 3.0f;
            m_oComponents.m_pMotor->SetGravityDisabled(TFALSE);
            m_pAnimatable->KillAllAnimations();
            AToshiAnimationRef *pAnim = m_pAnimatable->PlayAnimation(s_strWaterbombSwappose.m_oString);
            if (pAnim)
                pAnim->SetWeight(1.0f);
            bHandled = TTRUE;
            SetSoaked(0);
        } else if (s_strJumpSoaked.m_oString == pFrame->m_strName) {
            if (GetState() != 0x90 && GetState() != 0x91)
                SetState(2, -1.0f);
            bHandled = TTRUE;
        }
    }

    if (!bHandled)
        APlayerEntity::OnAnimationEnd(a_pBreakpoint, a_pEntry);
}

TBOOL ABob::CanCharge()
{
    TBOOL bResult = TFALSE;
    if (m_iSoaked == 0 && APlayerEntity::CanCharge())
        bResult = TTRUE;
    return bResult;
}

void ABob::FireWeapon()
{
    TINT iWeapon = m_iWeapon;
    if (iWeapon == 1) {
        ((AWeaponBubbleWand *)m_pBubbleWand)->m_iEffectState = iWeapon;
        ((AWeaponBubbleWand *)m_pBubbleWand)->StartBubble(0);
        TBOOL bCharged = ((AWeaponBubbleWand *)m_pBubbleWand)->m_pBomb != TNULL;
        if (bCharged == TTRUE) {
            m_pAnimatable->PlayAnimation(s_strWandCharged.m_oString);
            m_pHeldProp = ((AWeaponBubbleWand *)m_pBubbleWand)->m_pBomb;
            m_vHeldOffset = *GetHalfSize();
            m_iCarryingBox = iWeapon;
            UpdateCarryBox(1);
        } else {
            StopAttack();
        }
    } else if (iWeapon == 0) {
        ((AWeaponFoamGloves *)m_pFoamGloves)->m_iPunching = 1;
        m_pAnimatable->PlayAnimation(s_strKarateCharged.m_oString);
    } else if (iWeapon == 3) {
        m_pAnimatable->PlayAnimation(s_strSpatulaCharged.m_oString);
    }
    SetState(2, -1.0f);
}

void ABob::PlayChargeAnimation() { 
    m_iAttackState = 2;
    switch (m_iWeapon) {
    case 1:
        ((AAnimatableObject *)m_pAnimatable)->PlayAnimation( s_strWandCharging.m_oString);
        return;
    case 3:
        ((AAnimatableObject *)m_pAnimatable)->PlayAnimation( s_strSpatulaCharging.m_oString);
        return;
    case 0:
        ((AAnimatableObject *)m_pAnimatable)->PlayAnimation( s_strKarateCharging.m_oString);
        return;
    }


}

TBOOL ABob::CanAttack(TINT a_iUnk)
{
    if (m_pAnimatable->IsPlayingAnimation(s_strSwappose.m_oString) != 0
        || (m_iSoaked == 1
            && (m_iFloatingUp == 1 || m_iFloatingDown == 1 || GetState() == 0x90 || GetState() == 0x91
                || GetState() == 0x8E)))
        return TFALSE;
    return APlayerEntity::CanAttack(a_iUnk);
}

TBOOL ABob::CanJumpAttack()
{
    if (m_pAnimatable->IsPlayingAnimation(s_strSwappose.m_oString) != 0)
        return TFALSE;
    if (m_iSoaked == 1) {
        if (m_iFloatingUp == 0 && m_iFloatingDown == 0 && GetState() != 0x90 && GetState() != 0x91
            && m_pSoakedModel->IsPlayingAnimation(s_strSwappose.m_oString) == 0
            && m_oComponents.m_pMotor->IsOnGround() != 0) {
            m_pSoakedModel->PlayAnimation(s_strJumpSoaked.m_oString);
            SetState(0x8E, -1.0f);
        }
        return TFALSE;
    }
    return APlayerEntity::CanJumpAttack();
}

void ABob::Attack(TINT a_iUnk)
{
    m_iCharged = a_iUnk;
    if (m_iSoaked == 0) {
        if (m_iAttackState == 1)
            return;
        switch (m_iWeapon) {
        case 1:
            if (a_iUnk == 1) {
                TBOOL bCharged = ((AWeaponBubbleWand *)m_pBubbleWand)->m_pBomb != TNULL;
                if (bCharged) {
                    ((AWeaponBubbleWand *)m_pBubbleWand)->ReleaseBubble();
                    m_pHeldProp = TNULL;
                    m_iCarryingBox = 0;
                    SetHalfSize(m_vHeldOffset);
                    UpdateRadius();
                    m_pCollision->m_vHalfSize = m_vHeldOffset;
                    m_pCollision->m_vCentre = m_vTranslation;
                }
            }
            m_pAnimatable->StopAnimation(s_strWandCharging.m_oString);
            m_pAnimatable->StopAnimation(s_strWandCharged.m_oString);
            if (!IsPlayerControlled() || a_iUnk == 0) {
                m_iAttackState = 1;
                m_pAnimatable->PlayAnimation(s_strWandFire01.m_oString);
            }
            break;
        case 3:
            m_pAnimatable->StopAnimation(s_strSpatulaCharging.m_oString);
            m_pAnimatable->StopAnimation(s_strSpatulaCharged.m_oString);
            if (!IsPlayerControlled() || a_iUnk == 0) {
                m_iAttackState = 1;
                m_pAnimatable->KillAllAnimations();
                m_pAnimatable->PlayAnimation(s_strSpatulaFire.m_oString);
            }
            SetState(0x8F, -1.0f);
            SetCallingForHelp(0);
            break;
        case 0: {
            TBOOL bCharged = TFALSE;
            if (a_iUnk != 0 && m_pAnimatable->IsPlayingAnimation(s_strKarateCharged.m_oString))
                bCharged = TTRUE;
            m_pAnimatable->StopAnimation(s_strKarateCharging.m_oString);
            m_pAnimatable->StopAnimation(s_strKarateCharged.m_oString);
            if (IsPlayerControlled() && bCharged)
                break;

            TINT iAnim = ARandom::ms_pSingleton->m_oRandom.GetInt(3);
            while (iAnim == m_iLastKarate)
                iAnim = ARandom::ms_pSingleton->m_oRandom.GetInt(3);
            m_iAttackState = 1;
            SetState(0x84, -1.0f);
            m_pAnimatable->KillAllAnimations();
            switch (iAnim) {
            case 0:
                m_pAnimatable->PlayAnimation(s_strKarateFire01.m_oString);
                break;
            case 1:
                m_pAnimatable->PlayAnimation(s_strKarateFire02.m_oString);
                break;
            case 2:
                m_pAnimatable->PlayAnimation(s_strKarateFire03.m_oString);
                break;
            }

            const TFLOAT fDistance = 0.15f;
            TVector4 vDirection = GetAimDirection(this, m_vTranslation);
            vDirection.Multiply(AGameplayData::ms_pSingleton->m_pAiming->m_fKarateLungeSpeed);
            TVector4 vTarget = GetCentre() + vDirection * fDistance;
            if (m_oComponents.GetMoveProbe()->IsStandablePosition(vTarget, GetGroundCheckRadius(), 2, 1.0f) == TTRUE) {
                m_fMoveSpeed = AGameplayData::ms_pSingleton->m_pAiming->m_fKarateLungeSpeed;
                m_oComponents.m_pMotor->Push(vDirection, fDistance, -15.0f);
            }
            m_iLastKarate = iAnim;
            break;
        }
        }
    } else if (m_iSoaked == 1) {
        if (m_iFloatingDown != 0)
            return;
        m_pSoakedModel->PlayAnimation(s_strSquirt.m_oString);
        ((AWeaponWaterSpray *)m_pWaterSpray)->StartFiring(TFALSE);
        m_oComponents.m_pMotor->StopImmediate();
        m_oComponents.m_pMotor->SetMovementLocked(1);
        m_iFloatingDown = 1;
        SetState(0x84, -1.0f);
    }
}

TBOOL ABob::SetWeapon(TINT a_iUnk)
{
    ClearQueuedVoice();
    if (m_pPossessedCharacter != TNULL)
        EndPossession();

    switch (a_iUnk) {
    case 1:
        ((AWeapon *)m_pFoamGloves)->SetVisible(TFALSE);
        ((AWeapon *)m_pBubbleWand)->SetVisible(TTRUE);
        ((AWeapon *)m_pDoodleBob)->SetVisible(TFALSE);
        m_pWeaponInUse = (AWeapon *)m_pBubbleWand;
        QueueVoice(0x88, AVoiceData::ms_pSingleton->m_pPlayers->m_fBobWeaponDelay);
        break;
    case 3:
        ((AWeapon *)m_pFoamGloves)->SetVisible(TFALSE);
        ((AWeapon *)m_pBubbleWand)->SetVisible(TFALSE);
        ((AWeapon *)m_pDoodleBob)->SetVisible(TTRUE);
        m_pWeaponInUse = (AWeapon *)m_pDoodleBob;
        break;
    case 2:
        ((AWeapon *)m_pFoamGloves)->SetVisible(TFALSE);
        ((AWeapon *)m_pBubbleWand)->SetVisible(TFALSE);
        ((AWeapon *)m_pDoodleBob)->SetVisible(TFALSE);
        m_pWeaponInUse = (AWeapon *)m_pWaterSpray;
        break;
    case 0:
        if (m_iSoaked == 1)
            SetSoaked(0);
        ((AWeapon *)m_pFoamGloves)->SetVisible(TTRUE);
        ((AWeapon *)m_pBubbleWand)->SetVisible(TFALSE);
        ((AWeapon *)m_pDoodleBob)->SetVisible(TFALSE);
        m_pWeaponInUse = (AWeapon *)m_pFoamGloves;
        break;
    }

    APlayerEntity::SetWeapon(a_iUnk);
    if (GetState() == 2)
        PlayStateAnimation(2);
    return TTRUE;
}

void ABob::StopActions(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    if (IsDead() != 0 || m_iThrowingWaterbomb != 0 || IsShielding() != 0)
        return;
    m_iCharging = 0;
    m_fChargeTime = 0.0f;
    m_iAttackState = 0;
    if (m_iSoaked == 1) {
        m_iFloatingDown = 0;
        m_iFloatingUp = 0;
        m_iThrowingWaterbomb = 0;
        ((AWeaponWaterSpray *)m_pWaterSpray)->StopFiring();
        SetSoaked(0);
        m_fMoveSpeed = 3.0f;
        if (m_iBobVibration != -1) {
            AVibrationManager::ms_pSingleton->Stop(m_iBobVibration);
            m_iBobVibration = -1;
        }
    }
    switch (m_iWeapon) {
    case 1:
        m_pAnimatable->StopAnimation(s_strWandCharged.m_oString);
        m_pAnimatable->StopAnimation(s_strWandCharging.m_oString);
        break;
    case 2:
        break;
    case 3:
        m_pAnimatable->StopAnimation(s_strSpatulaCharging.m_oString);
        break;
    case 0:
        ((AWeaponFoamGloves *)m_pFoamGloves)->m_iPunching = 0;
        m_pAnimatable->StopAnimation(s_strKarateCharged.m_oString);
        break;
    }
    m_oComponents.m_pMotor->SetMovementLocked(0);
    m_oComponents.m_pMotor->SetSlidingDisabled(0);
    APlayerEntity::StopActions(a_iUnk1, a_iUnk2, a_iUnk3);
}

void ABob::DripWater()
{
    if (m_pDripEmitter == TNULL)
        return;
    TRandom &rRandom = ARandom::ms_pSingleton->m_oRandom;
    m_fSoakTimer = rRandom.GetFloatMinMax(0.5f, 2.0f) * 0.33f;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_pSoakedModel->GetModelRef());
        oModel->GetBoneMatrix(m_aiDripBones[rRandom.GetInt(8)], oMatrix);
    }
    TVector4 vVelocity;
    m_oComponents.m_pMotor->GetVelocity(vVelocity);
    AProjectileShotView *pProjectile = AProjectileManager::ms_pSingleton->Fire(3, oMatrix.GetTranslation(), vVelocity);
    if (pProjectile == TNULL)
        return;
    AParticle *pParticle = m_pDripEmitter->EmitOne();
    if (pParticle != TNULL)
        ((AProjectileDrip *)pProjectile)->SetUp((TINT)m_pCollision, pParticle, 9.8f, 1.0f, 0);
    else
        AProjectileManager::ms_pSingleton->Finish((AProjectile *)pProjectile);
}

void ABob::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    TBOOL bHandled = TFALSE;
    if (m_iSoaked == 1) {
        m_fSoakTimer -= a_fDeltaTime;
        if (m_fSoakTimer <= 0.0f)
            DripWater();
        TINT iState = GetState();
        if (iState >= 0 && (iState <= 1 || iState == 0xE))
            bHandled = TTRUE;
    }
    if (m_iAttackState == 1) {
        if (m_iWeapon != 1) {
            if (m_pAnimatable->IsPlayingAnimation(g_strRunLp) != 0)
                m_pAnimatable->StopAnimation(g_strRunLp);
            else if (m_pAnimatable->IsPlayingAnimation(g_strWalkLp) != 0)
                m_pAnimatable->StopAnimation(g_strWalkLp);
        }
        bHandled = TTRUE;
    }
    if (m_iSoaked == 1 && GetState() == 2 && m_iFloatingUp == 0)
        m_pSoakedModel->PlayAnimation(s_strIdleSoaked.m_oString);
    if (!bHandled)
        APlayerEntity::UpdateStateAnimation(a_fDeltaTime);
}

void ABob::UpdateAttackState()
{
    if (m_iAttackState == 1) {
        switch (m_iWeapon) {
        case 1:
            if (m_pAnimatable->IsPlayingAnimation(s_strWandFire01.m_oString) == 0)
                m_iAttackState = 0;
            break;
        case 3:
            if (m_pAnimatable->IsPlayingAnimation(s_strSpatulaFire.m_oString) == 0)
                m_iAttackState = 0;
            break;
        }
    } else if (m_iAttackState == 2) {
        switch (m_iWeapon) {
        case 1:
            if (m_pAnimatable->IsPlayingAnimation(s_strWandCharged.m_oString) == 0
                && m_pAnimatable->IsPlayingAnimation(s_strWandCharging.m_oString) == 0)
                m_iAttackState = 0;
            break;
        case 3:
            if (m_pAnimatable->IsPlayingAnimation(s_strSpatulaCharging.m_oString) == 0
                && m_pAnimatable->IsPlayingAnimation(s_strSpatulaCharged.m_oString) == 0)
                m_iAttackState = 0;
            break;
        case 0:
            if (m_pAnimatable->IsPlayingAnimation(s_strKarateCharging.m_oString) == 0
                && m_pAnimatable->IsPlayingAnimation(s_strKarateCharged.m_oString) == 0)
                m_iAttackState = 0;
            break;
        }
    }
}

void ABob::CreateSoakedModel()
{
    AAnimatableObjectManager *pMgr = AAnimatableObjectManager::ms_pSingleton;
    // Made from a null pointer (OpenBarnyard's TPString8(TPooledString8 *)):
    // the original's assignments reread the source, as they do when CSE
    // doesn't see the null.
    TPString8 strName(TNULL);
    if (g_iUseCutsceneModels != 0)
        strName = s_strBobSquirtcs.m_oString;
    else
        strName = s_strBobSquirt.m_oString;
    void *pFound = pMgr->FindType(&strName);
    if (pFound == TNULL) {
        m_pSoakedModel = pMgr->CreateObjectFromModel(strName.GetString(), (TINT)this, 0);
    } else {
        m_pSoakedModel = pMgr->CreateObjectFromType(pFound, (TINT)this, 0);
    }
    TRef<AModelInstance> oModel(m_pSoakedModel->GetModelRef());
    m_iEmitterBone = oModel->GetBone("emitter_splash");
    for (TINT i = 0; i < 8; i++) {
        TString8 strJoint;
        strJoint.Format("emitter_drip_0%d", i + 1);
        m_aiDripBones[i] = oModel->GetBone(strJoint.m_pBuffer);
    }
    oModel->Unk7F05D0AC();
}

void ABob::PlayStateAnimation(TINT a_iUnk)
{
    if (m_iSoaked == 1) {
        if (m_iFloatingDown != 0 || m_iFloatingUp != 0)
            return;
        switch (a_iUnk) {
        case 2:
            m_pSoakedModel->PlayAnimation(s_strIdleSoaked.m_oString);
            break;
        case 0:
        case 1:
            m_pSoakedModel->PlayAnimation(s_strWalkSoaked.m_oString);
            break;
        case 0x84:
            if (m_iWeapon != 1)
                m_pAnimatable->KillAllAnimations();
            break;
        case 0x90:
            m_iCanSoakAttack = 0;
            if (!m_pSoakedModel->IsPlayingAnimation(s_strFall.m_oString))
                m_pSoakedModel->PlayAnimation(s_strFall.m_oString);
            break;
        case 0x91:
            if (!m_pSoakedModel->IsPlayingAnimation(s_strWaterbomb.m_oString))
                m_pSoakedModel->PlayAnimation(s_strWaterbomb.m_oString);
            break;
        }
    } else if (m_iWeapon == 0) {
        TBOOL bMoving = m_oComponents.m_pMotor->GetCurrentSpeed() >= g_fKarateMovingSpeed;
        if (a_iUnk == 2 && ASSeqController::IsSingletonCreated() == TTRUE &&
            !ASSeqController::ms_pSingleton->IsPlaying() && m_pHeldProp == TNULL) {
            if (!m_pAnimatable->IsPlayingAnimation(s_strIdleKarate.m_oString))
                m_pAnimatable->PlayAnimation(s_strIdleKarate.m_oString);
        } else if (a_iUnk == 0x14 && !bMoving) {
            if (!m_pAnimatable->IsPlayingAnimation(g_strJumpUpKarateSTATIC))
                m_pAnimatable->PlayAnimation(g_strJumpUpKarateSTATIC);
        } else if (a_iUnk == 0x16 && !bMoving) {
            if (!m_pAnimatable->IsPlayingAnimation(g_strJumpDownKarateSTATIC))
                m_pAnimatable->PlayAnimation(g_strJumpDownKarateSTATIC);
        } else if (a_iUnk == 0x17 && !bMoving) {
            if (!m_pAnimatable->IsPlayingAnimation(g_strJumpEndKarateSTATIC))
                m_pAnimatable->PlayAnimation(g_strJumpEndKarateSTATIC);
        } else {
            APlayerEntity::PlayStateAnimation(a_iUnk);
        }
    } else {
        APlayerEntity::PlayStateAnimation(a_iUnk);
    }
}

void ABob::SetSoaked(TINT a_iSoaked)
{
    m_iSoaked = a_iSoaked;
    if (a_iSoaked == 0) {
        m_oEventListener.Disconnect();
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            m_oEventListener.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
        }
        m_oListener210.Disconnect();
        m_oListener210.Connect(&m_pAnimatable->m_oEventEmitter, this, AnimationEventCallback, 0);
        m_pAnimatable->KillAllAnimations();
        m_pSoakedModel->KillAllAnimations();
        m_pAnimatable->SetVisible(1);
        m_pSoakedModel->SetVisible(0);
        if (m_pDripEmitter != TNULL) {
            m_pDripEmitter->m_pData->m_pSystem->StopEmitting(0, 1);
            m_pDripEmitter = TNULL;
        }
        SetWeapon(m_iWeaponBeforeSoak);
        SetState(2, -1.0f);
    } else if (a_iSoaked == 1) {
        m_oEventListener.Disconnect();
        {
            TRef<AModelInstance> oModel(m_pSoakedModel->GetModelRef());
            m_oEventListener.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
        }
        m_oListener210.Disconnect();
        m_oListener210.Connect(&m_pSoakedModel->m_oEventEmitter, this, AnimationEventCallback, 0);
        m_pAnimatable->KillAllAnimations();
        m_pAnimatable->SetVisible(0);
        m_pSoakedModel->SetVisible(1);
        m_iWeaponBeforeSoak = m_iWeapon;
        SetWeapon(2);
        AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(
            g_strDripWater, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        m_pDripEmitter = pSystem ? pSystem->GetEmitter(g_strDripWater) : TNULL;
        DripWater();
    }
    SetState(2, -1.0f);
}

TINT ABob::IsVisible()
{
    if (ANTWorldEntityAnimated::IsVisible() != 0
        || (m_pSoakedModel != TNULL && (m_pSoakedModel->GetModelInstance()->m_iFlags & 1)))
        return 1;
    return 0;
}

TBOOL ABob::IsAtWater()
{
    ANTWorldEntity *pEntity = TNULL;
    if (!IsBusy())
        pEntity = FindTarget(8, 0);
    if (pEntity == TNULL || !pEntity->IsExactly(&APropWater::ms_oClass)
        || pEntity->m_fEntityRadius <= TVector4::Distance(pEntity->m_vTranslation, m_vTranslation))
        return TFALSE;
    APropWater *pWater = (APropWater *)pEntity;
    TBOOL bActive = TFALSE;
    if (pWater->m_iHasWater != 0)
        bActive = pWater->m_iFrozen == 0;
    if (bActive)
        return TTRUE;
    return TFALSE;
}

void ABob::OnDeath()
{
    if (m_iSoaked == 1) {
        SetSoaked(0);
        m_fChargeTime = 0.0f;
        m_iFloatingDown = 0;
        m_iFloatingUp = 0;
        m_iAttackState = 0;
        m_iCharging = 0;
        if (m_iBobVibration != -1) {
            AVibrationManager::ms_pSingleton->Stop(m_iBobVibration);
            m_iBobVibration = -1;
        }
    } else if (m_iSoaked == 0) {
        m_pAnimatable->KillAllAnimations();
        m_iAttackState = 0;
        m_iCharging = 0;
        m_fChargeTime = 0.0f;
    }
    APlayerEntity::OnDeath();
}

void ABob::SetVisible(TINT a_iUnk)
{
    APlayerEntity::SetVisible(a_iUnk);
    if (m_oComponents.m_pActorComponent->m_iEnabled == 0)
        SetWeaponVisible(a_iUnk);
}

void ABob::SetWeaponVisible(TINT a_iUnk)
{
    switch (m_iWeapon) {
    case 1:
        ((AWeapon *)m_pBubbleWand)->SetVisible(a_iUnk);
        break;
    case 3:
        ((AWeapon *)m_pDoodleBob)->SetVisible(a_iUnk);
        break;
    case 0:
        ((AWeapon *)m_pFoamGloves)->SetVisible(IsVisible());
        break;
    }
}

void ABob::SetState(TINT a_iState, TFLOAT a_fTime)
{
    if (SetPossessedState(a_iState, a_fTime))
        return;
    if (m_iThrowingWaterbomb != 0 && a_iState != 0x84)
        return;
    if (m_iSoaked == 0) {
        APlayerEntity::SetState(a_iState, a_fTime);
        return;
    }
    if (a_iState != GetState() && a_iState == 0x83)
        OnDeath();
    if (a_iState == 0x90) {
        m_oComponents.m_pMotor->StopImmediate();
        m_oComponents.m_pMotor->SetSlidingDisabled(TTRUE);
        m_oComponents.m_pMotor->SetVelocity(TVector4::VEC_ZERO);
        m_oComponents.m_pMotor->SetGravityDisabled(TTRUE);
        m_oComponents.m_pMotor->SetMovementLocked(1);
    }
    if (a_iState != 3 && a_iState != 0x81 && a_iState != 0xB)
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
    if ((TUINT32)(a_iState - 0xF) > 1)
        APlayerEntity::SetState(a_iState, a_fTime);
}

void ABob::StopAttack()
{
    switch (m_iWeapon) {
    case 1: {
        m_pAnimatable->StopAnimation(s_strWandCharging.m_oString);
        m_pAnimatable->StopAnimation(s_strWandCharged.m_oString);
        TBOOL bCharged = ((AWeaponBubbleWand *)m_pBubbleWand)->m_pBomb != TNULL;
        if (bCharged) {
            ((AWeaponBubbleWand *)m_pBubbleWand)->ReleaseBubble();
            m_pHeldProp = TNULL;
            m_iCarryingBox = 0;
            SetHalfSize(m_vHeldOffset);
            UpdateRadius();
            m_pCollision->m_vHalfSize = m_vHeldOffset;
            m_pCollision->m_vCentre = m_vTranslation;
        }
        break;
    }
    case 3:
        m_pAnimatable->StopAnimation(s_strSpatulaCharging.m_oString);
        m_pAnimatable->StopAnimation(s_strSpatulaCharged.m_oString);
        break;
    case 0:
        m_pAnimatable->StopAnimation(s_strKarateCharging.m_oString);
        m_pAnimatable->StopAnimation(s_strKarateCharged.m_oString);
        if (m_pAnimatable->IsPlayingAnimation(s_strKarateKick.m_oString) == 0)
            ((AWeaponFoamGloves *)m_pFoamGloves)->m_iPunching = 0;
        break;
    }
    if (GetState() != 0x85 && GetState() != 0x92)
        m_oComponents.m_pMotor->SetMovementLocked(0);
    APlayerEntity::StopAttack();
}

void ABob::UpdateAttackButton(TINT a_iUnk)
{
    if (m_iSoaked == 0 && a_iUnk != 0 && GetState() != 0x85 && GetState() != 0x92)
        m_oComponents.m_pMotor->SetMovementLocked(0);
    APlayerEntity::UpdateAttackButton(a_iUnk);
}

TBOOL ABob::CanAirAttack()
{
    if (m_iSoaked == 0)
        return APlayerEntity::CanAirAttack();
    TBOOL bResult = TFALSE;
    if (m_iCanSoakAttack != 0 && HasSoakUpgrade())
        bResult = TTRUE;
    return bResult;
}

TBOOL ABob::CanSwitchWeapon()
{
    TBOOL bBusy = TFALSE;
    if (m_iWeapon == 2) {
        TBOOL bActive = TFALSE;
        if (m_iFloatingUp != 0 || m_iFloatingDown != 0 || m_iSoaked == 1)
            bActive = TTRUE;
        if (bActive == TTRUE)
            bBusy = TTRUE;
    }
    TBOOL bResult = TFALSE;
    if (APlayerEntity::CanSwitchWeapon())
        bResult = bBusy ^ 1;
    return bResult;
}

void ABob::UseWater(TINT a_iUnk)
{
    ANTWorldEntity *pEntity = TNULL;
    if (!IsBusy() || a_iUnk == 1)
        pEntity = FindTarget(8, 0);
    if (pEntity == TNULL
        || pEntity->m_fEntityRadius <= TVector4::Distance(pEntity->m_vTranslation, m_vTranslation) - m_fEntityRadius)
        return;
    APropWater *pWater = (APropWater *)pEntity;
    TBOOL bActive = TFALSE;
    if (pWater->m_iHasWater != 0)
        bActive = pWater->m_iFrozen == 0;
    if (!bActive)
        return;
    if (a_iUnk == 0)
        pEntity->HandleMessage((void *)((TUINT8 *)this + 0x18), 0x85, TNULL);
    else if (a_iUnk == 1)
        pEntity->HandleMessage((void *)((TUINT8 *)this + 0x18), 0x86, TNULL);
}

TBOOL ABob::CanSoak()
{
    TBOOL bResult = TFALSE;
    if ((IsAtWater() || g_iSoakAnywhere != 0) && m_oComponents.m_pMotor->IsOnGround() != 0
        && GetState() != 0x84) {
        AWeaponManager *pWeapons = AWeaponManager::ms_pSingleton;
        if (pWeapons->IsUnlocked(AWeaponManager::GetWeaponOwner(5), 5) == 1)
            bResult = TTRUE;
    }
    return bResult;
}

TINT ABob::GetTouchAttack(TINT a_iMode)
{
    switch (a_iMode) {
    case 0x85:
    case 0x86:
        return 0x2B;
    default:
        return -1;
    }
}

TFLOAT ABob::GetEffectHeight()
{
    return AGameplayData::ms_pSingleton->m_pEffects->m_fBobEffectHeight;
}

void ABob::UpdateScale(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::UpdateScale(a_fDeltaTime);
    ((AWeapon *)m_pBubbleWand)->GetModel()->m_vScale.Set(m_fCurrentScale, m_fCurrentScale, m_fCurrentScale, 1.0f);
    TFLOAT fScale = m_fCurrentScale; ((AWeaponFoamGloves *)m_pFoamGloves)->SetGloveScale(fScale);
    ((AWeapon *)m_pDoodleBob)->GetModel()->m_vScale.Set(m_fCurrentScale, m_fCurrentScale, m_fCurrentScale, 1.0f);
}

void ABob::OnKilledEnemy()
{
    ASoundManager::ms_pSingleton->IsCueActive(m_iVoice);
}

void ABob::UpdateAttachments()
{
    TMatrix44 oHead;
    TMatrix44 oMatrix1;
    TMatrix44 oMatrix2;
    switch (m_iWeapon) {
    case 1:
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->GetBoneLocalMatrix(m_iHandBone, oHead);
        }
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->m_pSceneObject->GetLocalMatrixImp(oMatrix1);
        }
        oMatrix2 = Multiply(oMatrix1, oHead);
        ((AWeaponBubbleWand *)m_pBubbleWand)->SetWandMatrix(oMatrix2);
        break;
    case 3: {
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_iHandBone, oHead);
        }
        TINT iLocator = ((AWeapon *)m_pDoodleBob)->GetModel()->GetBone(TString8("c_locator01"));
        ((AWeapon *)m_pDoodleBob)->GetModel()->GetBoneLocalMatrix(iLocator, oMatrix2);
        oHead.RotateX2(g_fHalfPi);
        oHead.RotateZ2(g_fPi);
        oMatrix1 = Multiply(oHead, oMatrix2);
        ((AWeapon *)m_pDoodleBob)->GetModel()->SetMatrix(oMatrix1);
        break;
    }
    case 0:
        ((AWeaponFoamGloves *)m_pFoamGloves)->UpdateGloves();
        break;
    }
    APlayerEntity::UpdateAttachments();
}

TBOOL ABob::SetInSequence(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    if (APlayerEntity::SetInSequence(a_iUnk1, a_pUnk2, a_iUnk3) == TTRUE) {
        if (a_iUnk1 != 0) {
            if (m_iSoaked == 1) {
                m_iFloatingDown = 0;
                m_iFloatingUp = 0;
                m_iThrowingWaterbomb = 0;
                ((AWeaponWaterSpray *)m_pWaterSpray)->StopFiring();
                SetSoaked(0);
                m_fMoveSpeed = 3.0f;
                if (m_iBobVibration != -1) {
                    AVibrationManager::ms_pSingleton->Stop(m_iBobVibration);
                    m_iBobVibration = -1;
                }
            }
            switch (m_iWeapon) {
            case 0:
                ((AWeapon *)m_pFoamGloves)->SetVisible(TFALSE);
                break;
            case 1:
                ((AWeapon *)m_pBubbleWand)->SetVisible(TFALSE);
                break;
            case 3:
                ((AWeapon *)m_pDoodleBob)->SetVisible(TFALSE);
                break;
            }
        } else {
            switch (m_iWeapon) {
            case 0:
                ((AWeapon *)m_pFoamGloves)->SetVisible(TTRUE);
                break;
            case 1:
                ((AWeapon *)m_pBubbleWand)->SetVisible(TTRUE);
                break;
            case 3:
                ((AWeapon *)m_pDoodleBob)->SetVisible(TTRUE);
                break;
            }
        }
        return TTRUE;
    }
    return TFALSE;
}

TFLOAT ABob::GetEyeHeight() { return 0.5f; }

TBOOL ABob::CanUseSpecial()
{
    if (m_iSoaked == 0 && CanSoak() == 1)
        return TTRUE;
    return TFALSE;
}

void ABob::UseSpecial(TINT a_iUnk)
{
    if (a_iUnk != 1 && m_iSoaked == 0) {
        m_oComponents.m_pMotor->StopImmediate();
        m_pAnimatable->PlayAnimation(s_strSwappose.m_oString);
        UseWater(0);
    }
}

TBOOL ABob::HasSoakUpgrade()
{
    AWeaponManager *pWeapons = AWeaponManager::ms_pSingleton;
    TINT r = pWeapons->GetLevel(pWeapons->GetWeaponOwner(5), 5);
    return r == 1 || r == 2;
}

TBOOL ABob::AttackDrawsHelp()
{
    return GetState() != 0x8F;
}

const TCHAR *ABob::GetCharacterName()
{
    return "Bob";
}

TINT ABob::GetNumIdleAnimations()
{
    switch (m_iWeapon) {
    case 0:
        return 1;
    case 1:
    case 3:
        return 2;
    }
    return 0;
}

TINT ABob::PlayIdleAnimation(TINT a_iUnk)
{
    switch (m_iWeapon) {
    case 0:
        if (a_iUnk == 0) {
            m_pAnimatable->PlayAnimation(s_strKarate01.m_oString);
            return 1;
        }
        break;
    case 1:
    case 3:
        switch (a_iUnk) {
        case 0:
            m_pAnimatable->PlayAnimation(s_strAmusing01.m_oString);
            return 1;
        case 1:
            m_pAnimatable->PlayAnimation(s_strAmusing02.m_oString);
            SetWeaponVisible(0);
            return 1;
        }
        break;
    }
    return 0;
}

TBOOL ABob::CanSwapPlayer()
{
    if (m_iSoaked == 1 || m_pAnimatable->IsPlayingAnimation(s_strSwappose.m_oString) != 0)
        return TFALSE;
    return APlayerEntity::CanSwapPlayer();
}

TBOOL ABob::CanUseWeapon()
{
    if (m_iSoaked == 1 || m_pAnimatable->IsPlayingAnimation(s_strSwappose.m_oString) != 0)
        return TFALSE;
    return APlayerEntity::CanUseWeapon();
}

void ABob::PlaySpecialSound()
{
    ASoundManager::ms_pSingleton->PlayCue3D(0xAD, *(const TVector3 *)((TUINT8 *)this + 0x60), -1.0f);
}

// The repository chose this unit for the projectile list's Clear
// (game/AShadowManager.cpp calls it).
template void T2DynamicVector<AEntityShadow>::Clear();

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT ABob_StrippedConstant()
{
    return -1.0f;
}
