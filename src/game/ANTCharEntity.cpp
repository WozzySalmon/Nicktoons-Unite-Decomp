// ANTCharEntity: the character entity base class.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ANTCharEntity.h"
#include "game/AConsoleVar.h"
#include "game/AGameplayData.h"
#include "game/AAnimationEventsView.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionFunctor.h"
#include "game/ACharCollisionHits.h"
#include "game/AModelInstance.h"
#include "game/AGlowManagerView.h"
#include "game/AFollowerEffectManager.h"
#include "game/AHudElement.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"
#include "game/AToshiAnimationRef.h"
#include "toshi/TSkeleton.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AHudElementManager.h"
#include "game/APowerupData.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TUtil.h"
#include "game/APropTramp.h"
#include "game/APropTrampPlatform.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TPString8Static.h"
#include "game/AAnimatableObject.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AGndMotorComponent.h"
#include "game/AActorComponent.h"
#include "game/AAIPathFinder.h"
#include "game/AAIPath.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINavigator.h"
#include "game/AAISteer.h"
#include "game/APlayerInputComponent.h"
#include "game/ASSeq.h"
#include "game/ASSeqController.h"
#include "game/AParticleSystemGeneric.h"
#include "game/ABarHudElement.h"
#include "game/ACameraController.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/AGroundSearchFunctorBase.h"

// The AI state tests and maps (game/AAttackTables.cpp).
TBOOL IsPlayerAttack(TINT a_iState) __asm__("IsPlayerAttack__Fi");
TBOOL IsEnemyAttack(TINT a_iState) __asm__("IsEnemyAttack__Fi");
TBOOL IsPropAttack(TINT a_iState) __asm__("IsPropAttack__Fi");
TBOOL IsPickupMessage(TINT a_iState) __asm__("IsPickupMessage__Fi");
TBOOL IsAttack(TINT a_iState) __asm__("IsAttack__Fi");
TBOOL ShowsHitEffect(TINT a_iState) __asm__("ShowsHitEffect__Fi");
TINT GetHitEffectKind(TINT a_iState) __asm__("GetHitEffectKind__Fi");
TINT GetAttackDamage(TINT a_iState) __asm__("GetAttackDamage__Fi");
TINT GetAttackPlayer(TINT a_iState) __asm__("GetAttackPlayer__Fi");
TINT GetAttackKnockback(TINT a_iState) __asm__("GetAttackKnockback__Fi");

// The shared 0.0f in .sdata2, reached through r13.
extern const TFLOAT g_fHitCooldownTime;

TDEFINE_CLASS_NORUNTIME(ANTCharEntity, ANTWorldEntityAnimated, 0x10000, 1);

extern const TINT g_uiSolidCollisionFlags;

extern const TFLOAT g_fMaxFloat;

extern const TFLOAT g_fPi;

extern const TFLOAT g_fTwoPi;

extern TPString8 g_strFlashSparks __asm__("g_strFlashSparks");

extern TPString8 g_strFleeLp __asm__("g_strFleeLp");

extern TPString8 g_strIdleLp __asm__("g_strIdleLp");

extern TPString8 g_strRunLp __asm__("g_strRunLp");

extern TPString8 g_strWalkLp __asm__("g_strWalkLp");

extern TPString8 g_strJumpEnd __asm__("g_strJumpEnd");

extern TPString8 g_strJumpEndKarateSTATIC __asm__("g_strJumpEndKarateSTATIC");

extern TPString8 g_strJumpEndSTATIC __asm__("g_strJumpEndSTATIC");

extern TPString8 g_strJumpUp __asm__("g_strJumpUp");

extern TPString8 g_strJumpUpKarateSTATIC __asm__("g_strJumpUpKarateSTATIC");

extern TPString8 g_strJumpUpSTATIC __asm__("g_strJumpUpSTATIC");

extern TPString8 g_strPooledKnockBack __asm__("g_strPooledKnockBack");

extern TPString8 g_strRecoil __asm__("g_strRecoil");

// Two global pooled strings with their text (another unit builds them).
// The animation names the knock-down handling plays (slot 140, ANTCharEntity::PlayStateAnimation).
TPString8Static s_strANTCharEntityRestart("restart");

TPString8Static s_strANTCharEntityKnockDown("knockDown");

extern TPString8 g_strJumpDown __asm__("g_strJumpDown");

extern TPString8 g_strKnockDown __asm__("g_strKnockDown");

extern TPString8 g_strJumpDownSTATIC __asm__("g_strJumpDownSTATIC");

extern TFLOAT g_fRunningJumpSpeed __asm__("g_fRunningJumpSpeed");

extern TFLOAT g_fMinRunAnimSpeed __asm__("g_fMinRunAnimSpeed");

extern TFLOAT g_fMinWalkAnimSpeed __asm__("g_fMinWalkAnimSpeed");

extern TPString8 g_strDustPuff __asm__("g_strDustPuff");

// A trail kept per weapon swing: two lists of position nodes (0x2A0) and two
// state blocks (0x298), all freed by the destructor.
class AWeaponTrail : public T2GenericSList::Node {
public:
    TUINT8 m_aUnk04[0xC];
    TVector4 m_vPosition;
    TFLOAT m_fTime;
    TUINT8 m_aUnk24[0xC];
};

// Per trail: the time between two samples and the weight lost per step
// (external: the original writes it where it is defined, not at the end).
extern const TFLOAT g_aTrailTimes[2][2] __asm__("g_aTrailTimes");
const TFLOAT g_aTrailTimes[2][2] = { { 0.25f, 0.0f }, { 0.1f, 0.05f } };

// The original copies the position into a parameter on the stack before
// storing it: a by-value setter.
static inline void SetRespawn(ANTCharEntity *a_pChar, TVector4 a_vPosition) { a_pChar->m_vTeleportPosition = a_vPosition; }

static inline void SetCentre(ACollisionObject *a_pCollision, TVector4 a_vCentre) { a_pCollision->m_vCentre = a_vCentre; }

// The entity whose TObject (at 0x18) a_pUnk points to.
static inline ANTWorldEntity *SenderEntity(void *a_pUnk) { return (ANTWorldEntity *)((TUINT8 *)a_pUnk - 0x18); }

// By value: the call's result is built straight into the parameter.
static inline void SetModelScale(AModelInstance *a_pModel, TVector4 a_vScale) { a_pModel->m_vHitColour = a_vScale; }

// Slot 126's four values per state (the last four arguments of
// ANTWorldEntity::TurnToDirection in slot 144). A plain struct: the original's table has no
// constructor loop, and its dynamic initialiser clears each entry first.
struct AStateParams {
    TFLOAT x, y, z, w;
};

// An animation event record: its name is the pooled string at 0x8.
struct ABreakpointEventView {
    TUINT8 m_aUnk00[8];
    TPString8 m_strName;
};

ANTCharEntity::ANTCharEntity(const TPString8 &a_rName)
    : ANTWorldEntityAnimated(a_rName)
    , m_fUnk150(0.6f)
    , m_fUnk154(0.8f)
    , m_fSpeed(2.0f)
    , m_fMoveSpeed(3.0f)
    , m_fSpeedBoost(0.0f)
    , m_iMoveProbeFlags(1)
    , m_fTimeSinceAttack(g_fMaxFloat)
    , m_pAttackTarget(TNULL)
    , m_pEnemyBehaviour(TNULL)
    , m_iWeapon(-1)
    , m_fHitCooldown(0.0f)
    , m_iMaxHealth(0x64)
    , m_iHealth(0x64)
    , m_pMessageBox(TNULL)
    , m_iHasHealthBar(0)
    , m_pPhasedOut(TNULL)
    , m_fHoverTime(0.0f)
    , m_iInDeathZone(0)
    , m_fShrunkTime(0.0f)
    , m_fTurnElapsed(0.0f)
    , m_fStartScale(1.0f)
    , m_fTargetScale(1.0f)
    , m_fCurrentScale(1.0f)
    , m_vFullScale(TVector4::VEC_ZERO)
    , m_fScalingTime(0.0f)
    , m_iPlayerControlled(1)
    , m_iUnk288(0)
    , m_iUnk28C(3)
    , m_fPendingLifeTimer(0.01f)
    , m_iPendingLife(0)
    , m_fInvulnerableDuration(10.0f)
    , m_fInvulnerableTime(0.0f)
    , m_iJumpCut(0)
    , m_iPossessed(0)
    , m_pPossessor(TNULL)
    , m_iUnk2BC(0)
    , m_fHitFlashTime(0.0f)
    , m_iDeathZoneTint(0)
    , m_vTeleportPosition(TVector4::VEC_ZERO)
{
    TUtil::MemClear(m_apTrails.GetArray(), 8);
    TUtil::MemClear(m_apTrailPoints.GetArray(), 8);
    m_pCollision = new ACollisionObject(static_cast<TObject *>(this), g_uiSolidCollisionFlags);

    TINT iSet;
    {
        TRef<AModelInstance> oModel1(m_pAnimatable->GetModelRef());
        iSet = (TINT)oModel1->m_pModel->m_pCollision;
    }
    if (iSet != 0) {
        ACollisionModelInstance *pList = new ACollisionModelInstance();
        {
            TRef<AModelInstance> oModel2(m_pAnimatable->GetModelRef());
            pList->Create((ACollisionModelSet *)iSet, (AModelInstanceView *)oModel2->m_pSceneObject);
        }
        m_pCollision->m_pList = pList;
    }
    m_fEntityRadius = 0.4f;
    ANTCharEntity::SetHalfSize(TVector4(0.1f, 0.4f, 0.1f, 1.0f));
    m_oEntityFlags.Set(0, TTRUE);
    m_oEntityFlags.Set(1, TTRUE);
    m_oEntityFlags.Set(2, TTRUE);
    m_oEntityFlags.Set(4, TTRUE);
    m_oListener210.Connect(&m_pAnimatable->m_oEventEmitter, this, AnimationEventCallback, 0);
    ANTCharEntity::PlayStateAnimation(m_iEntityState);
    m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 8;
    TBOOL bTuning = APowerupData::ms_pSingleton != TNULL;
    if (bTuning == 1)
        m_fInvulnerableDuration = APowerupData::ms_pSingleton->GetValue(6);
    {
        TRef<AModelInstance> oModel3(m_pAnimatable->GetModelRef());
        m_iTargetBone = oModel3->FindBone(TString8("c_spine"));
    }
    {
        TRef<AModelInstance> oModel4(m_pAnimatable->GetModelRef());
        oModel4->Unk7F05D0AC();
    }
}

ANTCharEntity::~ANTCharEntity()
{
    for (TINT i = 0; i <= 1; i++) {
        if (m_apTrailPoints[i] != TNULL) {
            m_apTrailPoints[i]->DeleteAll();
            if (m_apTrailPoints[i] != TNULL)
                delete m_apTrailPoints[i];
        }
        if (m_apTrails[i] != TNULL)
            delete (TUINT8 *)m_apTrails[i];
    }
    m_oListener210.Disconnect();
    if (m_pCollision->m_pList != TNULL)
        m_pCollision->m_pList->Destruct(3);
    if (m_pCollision != TNULL)
        delete m_pCollision;
    if (m_pMessageBox != TNULL) {
        AHudElementManager::ms_pSingleton->RemoveMessageBox(m_pMessageBox);
        if (m_pMessageBox != TNULL)
            delete m_pMessageBox;
    }
}

void ANTCharEntity::CreateBaseComponents()
{
    CreateMotor();
    CreateActorComponent();
}

void ANTCharEntity::CreateInputComponent()
{
    APlayerInputComponent *pInput = (APlayerInputComponent *)APlayerInputComponent::ms_oClass.CreateObject();
    static_cast<ANTEntityComponent *>(pInput)->SetOwner(this);
    pInput->m_pOwner = this;
    pInput->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pInput);
    pInput->m_pMotor = m_oComponents.m_pMotor;
}

void ANTCharEntity::CreateAIComponents()
{
    m_pEnemyBehaviour = CreateBehaviour();
    AAIPathFinder *pPathFinder = (AAIPathFinder *)AAIPathFinder::ms_oClass.CreateObject();
    pPathFinder->SetOwner(this);
    pPathFinder->m_pOwner = this;
    pPathFinder->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pPathFinder);
    AAIPath *pPath = (AAIPath *)AAIPath::ms_oClass.CreateObject();
    pPath->SetOwner(this);
    pPath->m_pOwner = this;
    pPath->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pPath);
    AAIMoveProbe *pProbe = (AAIMoveProbe *)AAIMoveProbe::ms_oClass.CreateObject();
    pProbe->SetOwner(this);
    pProbe->m_pOwner = this;
    pProbe->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pProbe);
    AAINavigator *pNavigator = (AAINavigator *)AAINavigator::ms_oClass.CreateObject();
    pNavigator->SetOwner(this);
    pNavigator->m_pOwner = this;
    pNavigator->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pNavigator);
    AAISteer *pSteer = (AAISteer *)AAISteer::ms_oClass.CreateObject();
    pSteer->SetOwner(this);
    pSteer->m_pOwner = this;
    pSteer->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSteer);
    CreateSchedule();
}

void *ANTCharEntity::CreateBehaviour()
{
    AAIBehaviour *pBehaviour = (AAIBehaviour *)AAIBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(this);
    pBehaviour->m_pOwner = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void ANTCharEntity::CreateSchedule()
{
    AAISchedule *pSchedule = (AAISchedule *)AAISchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(this);
    pSchedule->m_pOwner = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

void *ANTCharEntity::CreateMotor()
{
    AGndMotorComponent *pMotor = (AGndMotorComponent *)AGndMotorComponent::ms_oClass.CreateObject();
    pMotor->SetOwner(this);
    pMotor->m_pOwner = this;
    pMotor->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pMotor);
    return pMotor;
}

void *ANTCharEntity::CreateActorComponent()
{
    AActorComponent *pActor = (AActorComponent *)AActorComponent::ms_oClass.CreateObject();
    pActor->SetOwner(this);
    pActor->m_pOwner = this;
    pActor->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pActor);
    pActor->SetEnabled(0);
    return pActor;
}

void ANTCharEntity::ReturnToIdle(TINT a_iForce)
{
    if (a_iForce != 0 || m_oComponents.m_pMotor->IsOnGround() != 0)
        SetState(2, -1.0f);
}

void ANTCharEntity::UpdateJumpStates(TFLOAT a_fDeltaTime)
{
    TINT iState = GetState();
    // A local, not a literal: the original compares >= 0x16 (cmpwi 0x16;
    // bge), which GCC would fold into > 0x15 for a literal.
    TINT iFirst = 0x16;
    if (iState > 6) {
        if (iState <= 0x17) {
            if (iState >= iFirst || iState == 0x14)
                CheckLanding();
        }
    }
}

void ANTCharEntity::CheckLanding()
{
    TVector4 oVelocity;
    switch (GetState()) {
    case 0x14:
    case 0x16:
        m_oComponents.m_pMotor->GetVelocity(oVelocity);
        if (m_oComponents.m_pMotor->FindGroundContact(0.2f, TNULL) != 0 || m_oComponents.m_pMotor->IsOnGround() != 0) {
            if (oVelocity.y >= 0.0f) {
                m_pAnimatable->KillAllAnimations();
                SetState(0x17, -1.0f);
            }
        }
        break;
    case 0x17:
        break;
    }
}

// Slot 11: the character's update.
void ANTCharEntity::Tick(TFLOAT a_fDeltaTime)
{
    TVector4 vOld = m_vTranslation;
    if (m_fHitFlashTime > 0.0f) {
        m_fHitFlashTime -= a_fDeltaTime;
        if (m_fHitFlashTime <= 0.0f) {
            {
                TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
                oModel->m_vHitColour = TVector4::VEC_ZERO;
            }
            m_fHitFlashTime = 0.0f;
        }
    } else if (m_iDeathZoneTint == 0) {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->m_vHitColour = TVector4::VEC_ZERO;
    }
    if (GetState() == 4) {
        ANTWorldEntityAnimated::Tick(a_fDeltaTime);
        return;
    }
    if (m_fHitCooldown > 0.0f)
        m_fHitCooldown -= a_fDeltaTime;
    if (IsPlayerControlled())
        UpdateJumpStates(a_fDeltaTime);
    UpdateStateAnimation(a_fDeltaTime);
    SetCentre(m_pCollision, GetCentre());
    UpdateFacing(a_fDeltaTime);
    UpdateScale(a_fDeltaTime);
    if (m_iHasHealthBar == 1) {
        if (m_iHealth < m_iMaxHealth / 4)
            static_cast<ABarHudElement *>(m_pMessageBox)->SetFlashing(1);
        else if (static_cast<ABarHudElement *>(m_pMessageBox)->m_iFlashing == 1)
            static_cast<ABarHudElement *>(m_pMessageBox)->SetFlashing(0);
    }
    if (!m_oComponents.m_pMotor->IsOnGround()) {
        if (m_fHoverTime > 0.0f) {
            m_fHoverTime -= a_fDeltaTime;
        } else {
            m_oComponents.m_pMotor->SetGravityDisabled(0);
            if (GetState() != 0x92 && GetState() != 0x85 && GetState() != 0x8A)
                m_oComponents.m_pMotor->SetMovementLocked(0);
        }
    }
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    m_fTimeSinceAttack += a_fDeltaTime;
    if (IsAttacking()) {
        m_fTimeSinceAttack = 0.0f;
        if (AttackDrawsHelp() == 1)
            SetCallingForHelp(1);
    }
    for (TINT i = 0; i <= 1; i++) {
        if (m_apTrails[i] != TNULL && m_apTrails[i]->m_iOn != 0)
            UpdateTrail(i, a_fDeltaTime);
    }
    if (IsPlayerControlled()) {
        ACameraController *pCamera = ACameraController::ms_pSingleton;
        if (pCamera->m_iMode == 2) {
            const TVector4 *pCentre = pCamera->GetLookAtPoint();
            TFLOAT fRadius = pCamera->GetFarViewRadius();
            TFLOAT fOld = TVector4::DistanceXZ(*pCentre, vOld);
            TFLOAT fNew = TVector4::DistanceXZ(*pCentre, GetTranslation());
            if (fOld < fRadius) {
                if (fNew >= fRadius) {
                    TVector4 vPosition(vOld.x, GetTranslation().y, vOld.z, 1.0f);
                    ANTWorldEntityAnimated::SetPosition(vPosition);
                }
                if (fRadius - TVector4::DistanceXZ(*pCentre, GetTranslation()) <= 0.1f) {
                    TVector4 vDirection = GetTranslation() - *pCentre;
                    vDirection.NormaliseXZ();
                    pCamera->AddPoint(vDirection);
                }
            } else {
                if (fNew > fOld) {
                    TVector4 vPosition(vOld.x, GetTranslation().y, vOld.z, 1.0f);
                    ANTWorldEntityAnimated::SetPosition(vPosition);
                }
                TVector4 vDirection = GetTranslation() - *pCentre;
                vDirection.NormaliseXZ();
                pCamera->AddPoint(vDirection);
            }
        }
    }
    AMotorComponentView *pMotor = m_oComponents.GetMotor();
    if (pMotor->IsOnGround() && pMotor->IsOnTerrain()) {
        if (m_oComponents.GetMoveProbe()->IsStandablePosition(GetCentre(), g_fGroundSkin, 0, 2.0f)) {
            GetPosition(m_vTeleportPosition);
            m_vTeleportPosition.y -= 0.2f;
            if (m_iPossessed != 0) {
                ANTCharEntity *pOther = reinterpret_cast<ANTCharEntity *>(m_pPossessor);
                SetRespawn(pOther, m_vTeleportPosition);
            }
        }
    }
}

void ANTCharEntity::PreRenderUpdate()
{
    ANTWorldEntity::PreRenderUpdate();
}

void ANTCharEntity::UpdateScale(TFLOAT a_fDeltaTime)
{
    if (m_fCurrentScale != m_fTargetScale) {
        m_fScalingTime += a_fDeltaTime;
        if (m_fScalingTime >= 1.0f)
            m_fCurrentScale = m_fTargetScale;
        else
            m_fCurrentScale = m_fCurrentScale - (m_fStartScale - m_fTargetScale) * a_fDeltaTime;
        if (m_fTargetScale < m_fStartScale) {
            {
                TVector4 vScaled = m_vFullScale * m_fCurrentScale;
                m_pCollision->m_vHalfSize = vScaled;
            }
            {
                TVector4 vScaled = m_vFullScale * m_fCurrentScale;
                ANTWorldEntity::SetHalfSize(vScaled);
            }
            UpdateRadius();
        }
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->m_vScale.Set(m_fCurrentScale, m_fCurrentScale, m_fCurrentScale, 1.0f);
    }
    if (IsResized() != 0) {
        if (m_fShrunkTime < 0.0f) {
            if (CanGrow() != 0) {
                SetScale(1.0f);
                return;
            }
        }
        m_fShrunkTime = m_fShrunkTime - a_fDeltaTime;
    }
}

// Gives the character to the player (a_iMode 1: the AI components stop,
// the input component starts) or to the AI (0).
void ANTCharEntity::SetPlayerControlled(TINT a_iMode)
{
    if (a_iMode != 0 && FindComponent<APlayerInputComponent>() == TNULL)
        return;
    if (a_iMode == 0 && FindComponent<AAISchedule>() == TNULL)
        return;
    if (a_iMode == 1) {
        FindComponent<AAISchedule>()->SetEnabled(0);
        FindComponent<AAIBehaviour>()->SetEnabled(0);
        FindComponent<AAINavigator>()->SetEnabled(0);
        if (FindComponent<APlayerInputComponent>())
            FindComponent<APlayerInputComponent>()->SetEnabled(1);
        m_fSpeedBoost = 0.0f;
    } else {
        FindComponent<AAISchedule>()->SetEnabled(1);
        FindComponent<AAIBehaviour>()->SetEnabled(1);
        FindComponent<AAINavigator>()->SetEnabled(1);
        if (FindComponent<APlayerInputComponent>())
            FindComponent<APlayerInputComponent>()->SetEnabled(0);
        if (!IsDead())
            ResetComponents();
        m_fSpeedBoost = 0.0f;
    }
    m_iPlayerControlled = a_iMode;
    if (!IsDead())
        SetState(2, -1.0f);
}

void ANTCharEntity::SetHalfSize(const TVector4 &a_rcColour)
{
    m_pCollision->m_vHalfSize = a_rcColour;
    ANTWorldEntity::SetHalfSize(a_rcColour);
    UpdateRadius();
    m_vFullScale = a_rcColour;
}

void ANTCharEntity::SetState(TINT a_iState, TFLOAT a_fTime)
{
    if (a_iState != GetState()) {
        ANTWorldEntity::SetState(a_iState, a_fTime);
        AMotorComponentView *pMotor = m_oComponents.m_pMotor;
        switch (a_iState) {
        case 0:
            pMotor->SetMaxSpeed(m_fSpeed * m_fSpeedBoost + m_fSpeed);
            break;
        case 1:
            pMotor->SetMaxSpeed(m_fMoveSpeed * m_fSpeedBoost + m_fMoveSpeed);
            break;
        case 0x14:
            m_iJumpCut = 0;
            break;
        // Two cases with the same body: jump2 merges them with case 1's,
        // but before that the extra copy's reads of this keep it ahead of
        // a_iState in global allocation (this in r31, as in the original).
        case 2:
        case 3:
            pMotor->SetMaxSpeed(m_fMoveSpeed * m_fSpeedBoost + m_fMoveSpeed);
            break;
        case 0xB:
        case 0xE:
        case 0x16:
        case 0x81:
            pMotor->SetMaxSpeed(m_fMoveSpeed * m_fSpeedBoost + m_fMoveSpeed);
            break;
        case 0xC:
        case 0xD:
            pMotor->SetMaxSpeed(m_fMoveSpeed * m_fSpeedBoost + m_fMoveSpeed);
            LaunchKnockback(0);
            break;
        case 0x17:
            AParticleManager::ms_pSingleton->StartEffect(g_strDustPuff, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
            break;
        case 5:
        case 6:
        case 0x7A:
        case 0x7C:
        case 0x7D:
        case 0x7F:
        case 0x80:
        case 0x82:
        case 0x83:
        case 0xAB:
            pMotor->StopImmediate();
            pMotor->SetMaxSpeed(0.0f);
            break;
        }
        PlayStateAnimation(a_iState);
    }
}

TBOOL ANTCharEntity::IsBusy()
{
    TINT iState = GetState();
    switch (iState) {
    case 0:
    case 1:
    case 2:
    case 15:
    case 16:
        return 0;
    }
    return 1;
}

// Turns the motor towards the entity at 0x16C, unless the motor already
// moves away from it (its direction on XZ points the other way).
void ANTCharEntity::TurnTowardsTarget()
{
    if (m_pAttackTarget) {
        TVector4 vFacing = m_pAttackTarget->GetTranslation() - GetTranslation();
        vFacing.NormaliseXZ();
        TVector4 vVelocity;
        m_oComponents.m_pMotor->GetVelocity(vVelocity);
        TVector4 vDirection = vVelocity;
        vDirection.NormaliseXZ();
        if (vVelocity.MagnitudeSqXZ() != 0.0f && vDirection.x * vFacing.x + vDirection.z * vFacing.z <= 0.0f)
            return;
        m_oComponents.m_pMotor->SetFacing(vFacing);
    }
}

TBOOL ANTCharEntity::AnimationEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return static_cast<ANTCharEntity *>(a_pCaller)->HandleAnimationEvents(static_cast<AAnimationBreakpoint *>(a_pOwner),
                                                                static_cast<AAnimationEventsView *>(a_pData));
}

TBOOL ANTCharEntity::HandleAnimationEvents(AAnimationBreakpoint *a_pBreakpoint, AAnimationEventsView *a_pList)
{
    for (TINT i = 0, iCount = a_pList->GetCount(); i < iCount; i++) {
        AAnimationEventView *pEntry = &a_pList->m_aEntries[i];
        switch (pEntry->m_iType) {
        case 0:
            OnEntityBreakpoint(a_pBreakpoint, pEntry);
            break;
        case 1:
            OnAnimationEnd(a_pBreakpoint, pEntry);
            break;
        case 2:
            OnAnimationBreakpoint(a_pBreakpoint, pEntry->m_pBreakpoint);
            break;
        }
    }
    return 1;
}

// Slot 33: a hit of kind a_iId from a_pUnk (the sender's TObject, 0x18 into
// its entity) at *a_pOut. 0x8B hands the character to the sender and 0x8C
// gives it back; otherwise a character that slot 81 says is not under AI
// passes the hit to its behaviour, and the others flinch, take the
// knockback (slot 98) and lose health.
void ANTCharEntity::HandleMessage(void *a_pUnk, TINT a_iId, TVector4 *a_pOut)
{
    switch (a_iId) {
    case 0x8B:
        if (CanBeControlled()) {
            m_pAnimatable->KillAllAnimations();
            m_oComponents.GetMotor()->SetMovementLocked(0);
            SetControlled(1, reinterpret_cast<TObject *>(SenderEntity(a_pUnk)));
            SetState(2, -1.0f);
            return;
        }
        break;
    case 0x8C:
        SetControlled(0, TNULL);
        return;
    }
    if (!IsPlayerControlled()) {
        m_oComponents.m_pBehaviour->HandleMessage((TObject *)a_pUnk, a_iId, *a_pOut);
        return;
    }
    if (IsKnockedBack() == 1)
        return;
    if (m_fHitCooldown <= 0.0f && (IsEnemyAttack(a_iId) == 1 || IsPropAttack(a_iId) == 1) && !IsDead() &&
        GetState() != 0x85 && GetState() != 0x86 && (!IsShielding() || ShowsHitEffect(a_iId) == 0)) {
        StartHitFlash();
        TVector4 vDir = *a_pOut - GetTranslation();
        vDir.NormaliseXZ();
        AParticleManager::ms_pSingleton->StartEffect(g_strFlashSparks, GetCentre(), vDir, TTRUE);
        AGlowManagerView::ms_pSingleton->StartStunRing(this);
        if (a_pOut != TNULL) {
            if (a_iId == 0x69) {
                if (SenderEntity(a_pUnk)->m_iTouchKnockback != 0)
                    StartKnockback(SenderEntity(a_pUnk)->m_iTouchKnockback, &(GetTranslation() - *a_pOut));
            } else {
                StartKnockback(GetAttackKnockback(a_iId), &(GetTranslation() - *a_pOut));
            }
        } else if (SenderEntity(a_pUnk) != TNULL) {
            if (a_iId == 0x69) {
                if (SenderEntity(a_pUnk)->m_iTouchKnockback != 0)
                    StartKnockback(SenderEntity(a_pUnk)->m_iTouchKnockback, &(GetTranslation() - SenderEntity(a_pUnk)->GetTranslation()));
            } else {
                StartKnockback(GetAttackKnockback(a_iId), &(GetTranslation() - SenderEntity(a_pUnk)->GetTranslation()));
            }
        }
        StopActions((TINT)a_pUnk, a_iId, (TINT)a_pOut);
        TINT iDamage = 0;
        if (!IsInvulnerable()) {
            if (a_iId == 0x69) {
                if (SenderEntity(a_pUnk)->m_iTouchDamage > 0)
                    iDamage = -SenderEntity(a_pUnk)->m_iTouchDamage;
            } else {
                iDamage = -GetAttackDamage(a_iId);
            }
        }
        switch (GetHitEffectKind(a_iId)) {
        case 1:
            AddLife(iDamage);
            break;
        case 2:
            if (IsA(&APlayerEntity::ms_oClass))
                static_cast<APlayerEntity *>(this)->AddEnergy(iDamage);
            break;
        case 0:
            break;
        }
    } else if (IsShielding() == 1 && (IsEnemyAttack(a_iId) == 1 || IsPropAttack(a_iId) == 1) &&
               IsA(&APlayerEntity::ms_oClass)) {
        APlayerEntity *pPlayer = static_cast<APlayerEntity *>(this);
        if (!pPlayer->HasUnk2F4()) {
            TINT iDamage = a_iId == 0x69 ? -SenderEntity(a_pUnk)->m_iTouchDamage : -GetAttackDamage(a_iId);
            pPlayer->AddEnergy((TINT)(AGameplayData::ms_pSingleton->m_pGeneral->m_fEnergyPerDamage * (TFLOAT)iDamage));
        }
    }
    if (GetState() == 0x85 && a_iId == 0x68) {
        SetState(0x86, -1.0f);
        SetState(2, -1.0f);
        AddLife(-GetAttackDamage(0x68));
    }
}

void ANTCharEntity::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    TINT iState = GetState();
    if (iState != 0x14) {
        if (iState == 0x17) {
            const TPString8 &rName = static_cast<ABreakpointEventView *>(a_pEntry)->m_strName;
            if (rName == g_strJumpEndSTATIC || rName == g_strJumpEndKarateSTATIC) {
                ReturnToIdle(1);
                AToshiAnimationRef *pAnim = m_pAnimatable->m_oAnimations.GetMainAnimation();
                if (pAnim != TNULL) {
                    pAnim->SetWeight(1.0f);
                    pAnim->m_pSkeleton->UpdateState();
                }
            } else if (rName == g_strJumpEnd) {
                SetState(1, -1.0f);
                AToshiAnimationRef *pAnim = m_pAnimatable->m_oAnimations.GetMainAnimation();
                if (pAnim != TNULL) {
                    pAnim->SetWeight(1.0f);
                    pAnim->m_pSkeleton->UpdateState();
                }
            } else {
                SetState(2, -1.0f);
            }
        }
    } else {
        if (g_strJumpUp == static_cast<ABreakpointEventView *>(a_pEntry)->m_strName ||
            g_strJumpUpSTATIC == static_cast<ABreakpointEventView *>(a_pEntry)->m_strName ||
            g_strJumpUpKarateSTATIC == static_cast<ABreakpointEventView *>(a_pEntry)->m_strName)
            SetState(0x16, -1.0f);
    }
    TPooledString8 *pName = static_cast<ABreakpointEventView *>(a_pEntry)->m_strName.GetPtr();
    if (pName == s_strANTCharEntityKnockDown.m_oString.GetPtr()) {
        reinterpret_cast<AAnimatableObject *>(a_pBreakpoint)->PlayAnimation(s_strANTCharEntityRestart.m_oString);
        return;
    }
    if (pName == s_strANTCharEntityRestart.m_oString.GetPtr()) {
        if (m_oComponents.m_pActorComponent->m_iEnabled == 0) {
            m_oComponents.m_pMotor->SetFaceVelocity(1);
            m_oComponents.m_pMotor->SetSteeringEnabled(1);
            m_oComponents.m_pMotor->StopImmediate();
            SetState(2, -1.0f);
            SetPlayerControlled(IsPlayerControlled());
        }
    } else {
        if (pName == g_strPooledKnockBack.GetPtr()) {
            m_oComponents.m_pMotor->SetFaceVelocity(1);
            m_oComponents.m_pMotor->SetSteeringEnabled(1);
            ReturnToIdle(1);
            return;
        }
        if (pName == g_strRecoil.GetPtr()) {
            m_oComponents.m_pMotor->SetSteeringEnabled(1);
            m_oComponents.m_pMotor->SetFaceVelocity(1);
            ReturnToIdle(1);
        }
    }
}

void ANTCharEntity::GetTurnSettings(TINT a_iState, TVector4 &a_rOut)
{
    static const TFLOAT s_fScale = g_fPi * 4.0f;
    static AStateParams s_aParams[3] = {
        { g_fTwoPi, 0.1f, 18.0f, 18.0f },
        { s_fScale, 0.1f, 18.0f, 18.0f },
        { g_fPi, 0.1f, 21.0f, 19.0f },
    };
    switch (a_iState) {
    case 0x84:
        a_rOut = *(const TVector4 *)&s_aParams[1];
        break;
    case 0x10:
        a_rOut = *(const TVector4 *)&s_aParams[2];
        break;
    default:
        a_rOut = *(const TVector4 *)&s_aParams[0];
        break;
    }
}

void ANTCharEntity::UpdateFacing(TFLOAT a_fDeltaTime)
{
    {
        TVector4 vDirection = m_oComponents.m_pMotor->GetFacing();
        vDirection.NormaliseXZ();
        TVector4 vUnk;
        GetTurnSettings(GetState(), vUnk);
        if (TurnToDirection(vDirection, a_fDeltaTime, m_fTurnElapsed, GetTurnTolerance(), vUnk.x, vUnk.y, vUnk.z, vUnk.w) == 1)
            m_fTurnElapsed = 0.0f;
    }
    TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
    oModel->SetPositionAndDirection(m_vTranslation, GetFacing());
}

// The animation of a move (a_iMove 20, 22 or 23): one set unless the motor's
// slot 11 is below g_fRunningJumpSpeed, another then; none for other moves.
TPString8 ANTCharEntity::GetJumpAnimation(TINT a_iMove)
{
    if (m_oComponents.m_pMotor->GetCurrentSpeed() >= g_fRunningJumpSpeed) {
        switch (a_iMove) {
        case 20:
            return g_strJumpUp;
        case 22:
            return g_strJumpDown;
        case 23:
            return g_strJumpEnd;
        }
    } else {
        switch (a_iMove) {
        case 20:
            return g_strJumpUpSTATIC;
        case 22:
            return g_strJumpDownSTATIC;
        case 23:
            return g_strJumpEndSTATIC;
        }
    }
    return TPString8();
}

// Plays the animation of a state (slot 133) unless it already plays.
void ANTCharEntity::PlayStateAnimation(TINT a_iState)
{
    switch (a_iState) {
    case 20:
        if (!m_pAnimatable->IsPlayingAnimation(GetJumpAnimation(20)))
            m_pAnimatable->PlayAnimation(GetJumpAnimation(a_iState));
        break;
    case 22:
        if (!m_pAnimatable->IsPlayingAnimation(GetJumpAnimation(22))) {
            m_pAnimatable->PlayAnimation(GetJumpAnimation(a_iState));
            AAnimatableObject *pAnim = m_pAnimatable;
            AToshiAnimationRef *pRef = pAnim->m_oAnimations.FindAnimationRef(GetJumpAnimation(a_iState));
            if (pRef)
                pRef->SetSpeed(1.3f);
        }
        break;
    case 23:
        if (!m_pAnimatable->IsPlayingAnimation(GetJumpAnimation(23))) {
            m_pAnimatable->PlayAnimation(GetJumpAnimation(a_iState));
            AToshiAnimationRef *pRef = m_pAnimatable->m_oAnimations.GetMainAnimation();
            if (pRef) {
                pRef->SetWeight(1.0f);
                pRef->m_pSkeleton->UpdateState();
            }
        }
        break;
    case 3:
        if (!m_pAnimatable->IsPlayingAnimation(g_strRecoil)) {
            m_pAnimatable->PlayAnimation(g_strRecoil);
            SetStateTimeOut(m_pAnimatable->GetAnimationDuration(g_strRecoil));
        }
        break;
    case 1:
        if (!m_pAnimatable->IsPlayingAnimation(g_strRunLp))
            m_pAnimatable->PlayAnimation(g_strRunLp);
        break;
    case 14:
        if (!m_pAnimatable->IsPlayingAnimation(g_strFleeLp))
            m_pAnimatable->PlayAnimation(g_strFleeLp);
        break;
    case 0:
        if (!m_pAnimatable->IsPlayingAnimation(g_strWalkLp))
            m_pAnimatable->PlayAnimation(g_strWalkLp);
        break;
    case 11:
        if (!m_pAnimatable->IsPlayingAnimation(s_strANTCharEntityKnockDown.m_oString) && m_pAnimatable->HasAnimation(s_strANTCharEntityKnockDown.m_oString) == TTRUE)
            m_pAnimatable->PlayAnimation(s_strANTCharEntityKnockDown.m_oString);
        break;
    case 12:
    case 0x81:
        if (!m_pAnimatable->IsPlayingAnimation(g_strPooledKnockBack))
            m_pAnimatable->PlayAnimation(g_strPooledKnockBack);
        break;
    case 13:
        switch (m_iKnockbackKind) {
        case 5:
        case 6:
            if (!m_pAnimatable->IsPlayingAnimation(g_strPooledKnockBack))
                m_pAnimatable->PlayAnimation(g_strPooledKnockBack);
            break;
        case 8:
        case 9:
            if (!m_pAnimatable->IsPlayingAnimation(g_strKnockDown))
                m_pAnimatable->PlayAnimation(g_strKnockDown);
            break;
        }
        break;
    case 2:
    case 5:
        if (!m_pAnimatable->IsPlayingAnimation(g_strIdleLp)) {
            m_pAnimatable->PlayAnimation(g_strIdleLp);
            m_pAnimatable->StopAnimation(g_strWalkLp);
            m_pAnimatable->StopAnimation(g_strRunLp);
        }
        break;
    }
}

void ANTCharEntity::OnStateTimedOut()
{
    if (GetState() == 6)
        ReturnToIdle(1);
}

void ANTCharEntity::UpdateStateAnimation(TFLOAT)
{
    AMotorComponentView *pMotor = m_oComponents.m_pMotor;
    switch (GetState()) {
    case 1:
    case 14: {
        TPString8 strAnim;
        if (GetState() == 1)
            strAnim = g_strRunLp;
        else
            strAnim = g_strFleeLp;
        if (m_pAnimatable->IsPlayingAnimation(strAnim) != 0) {
            TFLOAT fRatio = pMotor->GetCurrentSpeed() / pMotor->GetMaxSpeed();
            TFLOAT fSpeed = TMath::Max(fRatio, g_fMinRunAnimSpeed);
            m_pAnimatable->SetAnimationSpeed(strAnim, fSpeed);
        } else {
            m_pAnimatable->PlayAnimation(strAnim);
        }
        return;
    }
    case 0:
        if (m_pAnimatable->IsPlayingAnimation(g_strWalkLp) != 0) {
            TFLOAT fRatio = pMotor->GetCurrentSpeed() / pMotor->GetMaxSpeed();
            TFLOAT fSpeed = TMath::Max(fRatio, g_fMinWalkAnimSpeed);
            m_pAnimatable->SetAnimationSpeed(g_strWalkLp, fSpeed);
            return;
        }
        m_pAnimatable->PlayAnimation(g_strWalkLp);
        return;
    case 2:
        TBOOL bPlaying = m_pAnimatable->m_oAnimations.GetMainAnimation() != TNULL;
        if (bPlaying == 0)
            m_pAnimatable->PlayAnimation(g_strIdleLp);
        break;
    }
}

void ANTCharEntity::SetScale(TFLOAT a_fScale)
{
    TFLOAT fCurrent = m_fCurrentScale;
    if (a_fScale != fCurrent) {
        TBOOL bGrow = a_fScale > fCurrent;
        m_fStartScale = fCurrent;
        m_fScalingTime = 0.0f;
        m_fTargetScale = a_fScale;
        if (bGrow) {
            {
                TVector4 vScaled = m_vFullScale * m_fTargetScale;
                m_pCollision->m_vHalfSize = vScaled;
            }
            {
                TVector4 vScaled = m_vFullScale * m_fTargetScale;
                ANTWorldEntity::SetHalfSize(vScaled);
            }
            UpdateRadius();
        }
    }
}

TINT ANTCharEntity::CanGrow()
{
    TVector4 vStart = m_vTranslation;
    TVector4 *pExtent = &m_vFullScale;
    AGroundSearchFunctorBase oFilter;
    vStart.y -= pExtent->y;
    return ACollisionManager2::ms_pSingleton->CollideAABB(vStart, pExtent, m_pCollision, &oFilter, 0, -0xB1, 0x27) == TNULL;
}

// A sequence's commands (slot 5): Spawn places the character, Goto walks or
// runs it to a position (through its actor component), Rotate turns it.
TBOOL ANTCharEntity::StartSeqCommand(TINT a_iType, void *a_pCommand)
{
    if (!IsIdle())
        return TFALSE;
    switch (a_iType) {
    case ASSeq::COMMAND_SPAWN: {
        ASSeq::SpawnCommand *pPlace = (ASSeq::SpawnCommand *)a_pCommand;
        TVector4 vPos(pPlace->m_fX, pPlace->m_fY, pPlace->m_fZ, 1.0f);
        vPos.Multiply(-1.0f);
        vPos.x = -vPos.x;
        SetMatrix(TMatrix44::IDENTITY);
        SetPosition(vPos);
        m_vTeleportPosition = vPos;
        m_oComponents.m_pMotor->SetVelocity(TVector4::VEC_ZERO);
        TMatrix44 mTransform = GetTransform();
        mTransform.RotateY2(pPlace->m_fDir * 0.017453294f);
        SetMatrix(mTransform);
        m_oComponents.m_pMotor->SetFacing(GetFacing());
        m_iSeqAction = a_iType;
        break;
    }
    case ASSeq::COMMAND_GOTO: {
        ASSeq::GotoCommand *pGoto = (ASSeq::GotoCommand *)a_pCommand;
        TVector4 vPos(pGoto->m_fX, pGoto->m_fY, pGoto->m_fZ, 1.0f);
        vPos.Multiply(-1.0f);
        vPos.x = -vPos.x;
        FindComponent<AActorComponent>()->StartMove(vPos.x, vPos.y, vPos.z, pGoto->m_iWalk == 1);
        m_iSeqAction = SEQACTION_MOVE;
        break;
    }
    case ASSeq::COMMAND_ROTATE: {
        ASSeq::RotateCommand *pTurn = (ASSeq::RotateCommand *)a_pCommand;
        ((AActorComponent *)m_oComponents.m_pActorComponent)->StartTurn(pTurn->m_fRotY, pTurn->m_fDuration);
        m_iSeqAction = SEQACTION_TURN;
        break;
    }
    default:
        return ANTWorldEntityAnimated::StartSeqCommand(a_iType, a_pCommand);
    }
    return TTRUE;
}

// Slot 6, as ACrocker's and ACalamitous's: a scripted sequence takes
// (a_iStart != 0) or gives back control. It first drops the attachments and
// particle effects, as ANTWorldEntityAnimated's does.
TBOOL ANTCharEntity::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    for (TINT i = 0; i < 2; i++) {
        m_aAttachments[i].m_pEntity = TNULL;
        m_aAttachments[i].m_iBone = -1;
    }
    m_iNumAttachments = 0;
    for (TINT j = 0; j < 5; j++) {
        if (m_aParticles[j].m_pSystem)
            m_aParticles[j].m_pSystem->Kill();
        m_aParticles[j].m_pSystem = TNULL;
        m_aParticles[j].m_iBone = -1;
    }
    m_iNumParticles = 0;
    if (a_iStart != 0) {
        if (FindComponent<AActorComponent>()->m_iEnabled == 0) {
            m_pActorSlot = ASSeqController::ms_pSingleton->TakeSlot();
            if (IsVisible())
                m_ucEntityBits |= 8;
            else
                m_ucEntityBits &= ~8;
            SetState(5, -1.0f);
            m_pActorSlot->m_oSavedTransform = GetTransform();
            m_pActorSlot->m_iSavedCollisionFlags = m_iCollisionFlags;
            m_iCollisionFlags = 0x240;
            SetVisible(1);
            m_iSeqAction = SEQACTION_NONE;
            TINT i = 0;
            T2SList<ANTEntityComponent>::Iterator end = &m_oComponentList.m_oRoot;
            for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next(); it != end; it++) {
                m_pActorSlot->m_oSavedComponents.SetBit(i, it->m_iEnabled);
                it->SetEnabled(0);
                i++;
            }
            FindComponent<AGndMotorComponent>()->SetEnabled(1);
            FindComponent<AActorComponent>()->SetEnabled(1);
            return TTRUE;
        }
    } else if (FindComponent<AActorComponent>()->m_iEnabled != 0) {
        m_iSeqAction = SEQACTION_NONE;
        TINT i = 0;
        T2SList<ANTEntityComponent>::Iterator end = &m_oComponentList.m_oRoot;
        for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next(); it != end; it++) {
            it->SetEnabled(m_pActorSlot->m_oSavedComponents.IsBitSet(i));
            i++;
        }
        if (!ASSeqController::ms_pSingleton->IsActorFlagSet(a_iActor, ASSeq::ACTOR_FLAG_NORESTOREPOS)) {
            SetMatrix(m_pActorSlot->m_oSavedTransform);
            TVector4 vDirection = m_pActorSlot->m_oSavedTransform.AsBasisVector4(BASISVECTOR_FORWARD);
            vDirection.w = 1.0f;
            SetFacingDirection(vDirection);
            m_oComponents.m_pMotor->SetFacing(vDirection);
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->SetPositionAndDirection(m_vTranslation, GetFacing());
        }
        m_pAnimatable->KillAllAnimations();
        SetState(2, -1.0f);
        FindComponent<AActorComponent>()->SetEnabled(0);
        m_oComponents.GetNavigator()->Stop(1);
        SetVisible(TestEntityBits(8));
        m_iCollisionFlags = m_pActorSlot->m_iSavedCollisionFlags;
        ASSeqController::ms_pSingleton->FreeSlot(m_pActorSlot);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ANTCharEntity::UpdateSeqCommand(TINT a_iType, void *a_pCommand, TFLOAT a_fDeltaTime)
{
    TINT iValue;
    switch (m_iSeqAction) {
    case SEQACTION_MOVE:
        iValue = ((AActorComponent *)m_oComponents.m_pActorComponent)->m_iMoving;
        if (iValue == 0) {
            m_iSeqAction = iValue;
            return TTRUE;
        }
        break;
    case SEQACTION_TURN:
        iValue = ((AActorComponent *)m_oComponents.m_pActorComponent)->m_iTurning;
        if (iValue == 0) {
            m_iSeqAction = iValue;
            return TTRUE;
        }
        break;
    default:
        return ANTWorldEntityAnimated::UpdateSeqCommand(a_iType, a_pCommand, a_fDeltaTime);
    }
    return TFALSE;
}

void ANTCharEntity::UpdatePendingLife(TFLOAT a_fDeltaTime)
{
    TFLOAT fTimer = m_fPendingLifeTimer;
    if (fTimer < 0.0f || (m_fPendingLifeTimer = fTimer - a_fDeltaTime, (m_fPendingLifeTimer < 0.0f))) {
        m_fPendingLifeTimer = m_fPendingLifeTimer + 0.01f;
        if (m_iPendingLife > 0) {
            if (m_iPendingLife >= (TINT)GetLifeStep()) {
                m_iHealth += (TINT)GetLifeStep();
                m_iPendingLife -= (TINT)GetLifeStep();
            } else {
                m_iHealth += m_iPendingLife;
                m_iPendingLife = 0;
            }
        } else if (m_iPendingLife < 0) {
            if (m_iPendingLife > -(TINT)GetLifeStep()) {
                m_iHealth += m_iPendingLife;
                m_iPendingLife = 0;
            } else {
                m_iHealth -= (TINT)GetLifeStep();
                m_iPendingLife += (TINT)GetLifeStep();
            }
        }
    }
    if (m_iHealth < 0)
        m_iHealth = 0;
    if (m_iHealth > m_iMaxHealth)
        m_iHealth = m_iMaxHealth;
}

void ANTCharEntity::AddLife(TINT a_iUnk)
{
    m_iPendingLife += a_iUnk;
    m_fHitCooldown = 0.75f;
}

TVector4 ANTCharEntity::GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    if (a_rcVec.y > 0.0f) {
        ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(a_pMotor->m_pOwner);
        TVector4 vDir = pOwner->GetTranslation() - GetTranslation();
        vDir.NormaliseXZ();
        return vDir;
    }
    return TVector4::VEC_ZERO;
}

TBOOL ANTCharEntity::SetInvulnerable(TINT a_iUnk)
{
    m_fInvulnerableTime = a_iUnk == 1 ? m_fInvulnerableDuration : 0.0f;
    if (m_iInDeathZone == 1 && a_iUnk == 0) {
        m_iInDeathZone = a_iUnk;
        return 1;
    }
    m_iInDeathZone = a_iUnk;
    return 0;
}

TBOOL ANTCharEntity::IsGuarded()
{
    if (m_pPossessor != TNULL)
        return reinterpret_cast<ANTCharEntity *>(m_pPossessor)->IsGuarded();
    return 0;
}

TINT ANTCharEntity::ChooseKnockbackState(TINT a_iState, TINT a_iSet, const TVector4 *a_pTarget)
{
    if (a_iState >= 7 && a_iState <= 9) {
        if (CanBeLaunched() == 0)
            a_iState -= 3;
    }
    if (a_iState >= 4 && a_iState <= 6) {
        if (CanBeKnockedDown() == 0)
            a_iState = 1;
    }
    if (a_iSet != 0) {
        m_iKnockbackKind = a_iState;
        if (a_pTarget != TNULL)
            m_vKnockback = *a_pTarget - GetTranslation();
    }
    return a_iState;
}

// Slot 98: starts the move of state a_iState towards a_pTarget (flattened;
// the facing when it is zero): the jumps 1-3 give the motor their speed
// along it, the others go to slot 102.
void ANTCharEntity::StartKnockback(TINT a_iState, const TVector4 *a_pTarget)
{
    if (!CanBeKnockedBack())
        return;
    TVector4 vTarget = *a_pTarget;
    vTarget.y = 0.0f;
    if (vTarget.MagnitudeSq() == 0.0f)
        vTarget = GetFacing();
    TINT iState = ChooseKnockbackState(a_iState, 1, &vTarget);
    switch (iState) {
    case 1: {
        m_iKnockbackKind = iState;
        m_vKnockback = vTarget;
        StartKnockback1();
        TVector4 vJump = vTarget;
        vJump.y = 0.0f;
        vJump.Normalise();
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind1 / AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind1);
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind1, -15.0f);
        m_oComponents.m_pMotor->SetSteeringEnabled(0);
        break;
    }
    case 2: {
        TVector4 vJump = vTarget;
        vJump.y = 0.0f;
        vJump.Normalise();
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind2 / AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind2);
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind2, -15.0f);
        m_oComponents.m_pMotor->Push(vJump * 0.1f, 0.0f, -15.0f);
        m_oComponents.m_pMotor->SetSteeringEnabled(0);
        StartKnockback2(vJump);
        break;
    }
    case 3: {
        TVector4 vJump = vTarget;
        vJump.y = 0.0f;
        vJump.Normalise();
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind3 / AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind3);
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind3, -15.0f);
        m_oComponents.m_pMotor->Push(vJump * 0.1f, 0.0f, -15.0f);
        TVector4 vFacing = vJump;
        vFacing.Negate3(vFacing);
        vFacing.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vFacing);
        m_oComponents.m_pMotor->SetSteeringEnabled(0);
        StartKnockback3(vJump);
        break;
    }
    case 4:
        StartKnockbackFall(4, vTarget);
        break;
    case 5:
        StartKnockbackFall(5, vTarget);
        break;
    case 6:
        StartKnockbackFall(6, vTarget);
        break;
    case 7:
        StartKnockbackFall(7, vTarget);
        break;
    case 8:
        StartKnockbackFall(8, vTarget);
        break;
    case 9:
        StartKnockbackFall(9, vTarget);
        break;
    }
}

void ANTCharEntity::StartKnockback1()
{
    if (IsPlayerControlled() == 1) {
        SetState(3, -1.0f);
        return;
    }
    FindComponent<AAISchedule>()->StartSchedule(4);
}

void ANTCharEntity::StartKnockback2(const TVector4 &a_rcDirection)
{
    if (IsPlayerControlled() == 1) {
        SetState(0x81, -1.0f);
        return;
    }
    FindComponent<AAISchedule>()->StartSchedule(5);
}

void ANTCharEntity::StartKnockback3(const TVector4 &a_rcDirection)
{
    if (IsPlayerControlled() == 1) {
        SetState(0xB, -1.0f);
        return;
    }
    FindComponent<AAISchedule>()->StartSchedule(6);
}

void ANTCharEntity::StartKnockbackFall(TINT a_iState, const TVector4 &a_rcTarget)
{
    m_iKnockbackKind = a_iState;
    m_vKnockback = a_rcTarget;
    if (IsPlayerControlled() == 1) {
        switch (a_iState) {
        case 4:
        case 7:
            SetState(0xC, -1.0f);
            break;
        case 5:
        case 6:
        case 8:
        case 9:
            SetState(0xD, -1.0f);
            break;
        }
    } else {
        switch (a_iState) {
        case 4:
        case 7:
            FindComponent<AAISchedule>()->StartSchedule(9);
            break;
        case 5:
        case 8:
            FindComponent<AAISchedule>()->StartSchedule(0xA);
            break;
        case 6:
        case 9:
            FindComponent<AAISchedule>()->StartSchedule(0xB);
            break;
        }
    }
}

TFLOAT ANTCharEntity::GetCameraDistance()
{
    TVector4 vCamera = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation();
    TVector4 vPosition = GetTranslation();
    TVector4 vDelta = vPosition - vCamera;
    return vDelta.Magnitude();
}

TVector4 ANTCharEntity::GetCameraOffset()
{
    return GetTranslation() - ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation();
}

TBOOL ANTCharEntity::IsKnockedBack()
{
    if (GetState() == 3 || GetState() == 0x81 || GetState() == 0xB || GetState() == 0xC
        || GetState() == 0xD)
        return 1;
    return m_oComponents.m_pMotor->GetPushTime() > 0.0f;
}

TINT ANTCharEntity::GetTouchAttack(TINT) { return -1; }

TBOOL ANTCharEntity::CanJumpBetween(const TVector4 &a_rcStart, const TVector4 &a_rcGoal)
{
    const TFLOAT fMaxRise = 1.7f;
    TFLOAT fDx = a_rcGoal.x - a_rcStart.x;
    TFLOAT fDz = a_rcGoal.z - a_rcStart.z;
    TFLOAT fDistSq = fDx * fDx + fDz * fDz;
    if (fDistSq > 6.25f || fDistSq < 0.09f)
        return 0;
    return TMath::Abs(a_rcStart.y - a_rcGoal.y) <= fMaxRise;
}

TBOOL ANTCharEntity::CanStandOn(ANTWorldEntity *a_pOther)
{
    if (a_pOther->IsA(&APropTramp::ms_oClass) || a_pOther->IsA(&APropTrampPlatform::ms_oClass))
        return 0;
    return 1;
}

// Samples trail a_iIndex: when its timer runs out, the oldest node takes
// the current position and time and goes to the front, and the trail's
// direction becomes the weighted mean of the steps between the samples.
void ANTCharEntity::UpdateTrail(TINT a_iIndex, TFLOAT a_fDeltaTime)
{
    ATrailState *pState = m_apTrails[a_iIndex];
    pState->m_fTimer -= a_fDeltaTime;
    if (pState->m_fTimer > 0.0f)
        return;
    pState->m_fTimer = g_aTrailTimes[a_iIndex][0];
    TINT iCount = 0;
    AWeaponTrail *pNode = static_cast<AWeaponTrail *>(m_apTrailPoints[a_iIndex]->PopBack());
    pNode->m_vPosition = m_vTranslation;
    pNode->m_fTime = TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime;
    pNode->InsertAfter(&m_apTrailPoints[a_iIndex]->m_oRoot);
    T2SList<AWeaponTrail>::Iterator it = m_apTrailPoints[a_iIndex]->Begin();
    T2SList<AWeaponTrail>::Iterator itPrev = it;
    T2SList<AWeaponTrail>::Iterator itEnd = m_apTrailPoints[a_iIndex]->End();
    it++;
    pState->m_vMeanStep = TVector4::VEC_ZERO;
    TFLOAT fWeight = 1.0f;
    while (it != itEnd) {
        TVector4 vStep;
        vStep = itPrev->m_vPosition - it->m_vPosition;
        if (vStep.MagnitudeSq() > 0.01f) {
            pState->m_vMeanStep.Add((itPrev->m_vPosition - it->m_vPosition) * fWeight);
            fWeight -= g_aTrailTimes[a_iIndex][1];
            fWeight = TMath::Max(0.0f, fWeight);
            iCount++;
        }
        it++;
        itPrev++;
    }
    if (iCount != 0) {
        pState->m_vMeanStep.Divide(iCount);
        if (pState->m_vMeanStep.MagnitudeSqXZ() > 0.01f) {
            pState->m_vLastStep = pState->m_vMeanStep;
            pState->m_vLastStep.y = 0.0f;
        }
    }
}

void ANTCharEntity::EnableTrail(TINT a_iIndex, TINT a_iOn)
{
    if (m_apTrails[a_iIndex] == TNULL && a_iOn != 0) {
        TUINT8 *pState = new TUINT8[0x30];
        TUtil::MemClear(pState, 0x30);
        m_apTrails[a_iIndex] = (ATrailState *)pState;
        m_apTrailPoints[a_iIndex] = new T2SList<AWeaponTrail>;
        for (TINT i = 0; i < 0x14; i++) {
            AWeaponTrail *pNode = new AWeaponTrail;
            pNode->m_vPosition = m_vTranslation;
            pNode->m_fTime = TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime;
            m_apTrailPoints[a_iIndex]->PushBack(pNode);
        }
        m_apTrails[a_iIndex]->m_iOn = 1;
        return;
    }
    ATrailState *pState = m_apTrails[a_iIndex];
    if (pState != TNULL && pState->m_iOn != 0 && a_iOn == 0) {
        T2SList<AWeaponTrail> *pList = m_apTrailPoints[a_iIndex];
        pList->DeleteAll();
        if (m_apTrailPoints[a_iIndex] != TNULL)
            delete m_apTrailPoints[a_iIndex];
        m_apTrailPoints[a_iIndex] = TNULL;
        delete (TUINT8 *)m_apTrails[a_iIndex];
        m_apTrails[a_iIndex] = TNULL;
    }
}

// Slot 103: points the character along the offset to its target (0x270)
// and gives the motor a jump of type a_iType (the state at 0x280 when 0):
// the offset's direction scaled by the type's speed ratio, with the type's
// upward speed.
void ANTCharEntity::LaunchKnockback(TINT a_iType)
{
    TVector4 vJump = m_vKnockback;
    vJump.Normalise();
    TINT iType;
    if (a_iType != 0)
        iType = a_iType;
    else
        iType = m_iKnockbackKind;
    switch (iType) {
    case 1:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind1 / AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind1);
        vJump.y = 0.0f;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind1, -15.0f);
        break;
    case 4:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind4 / AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind4);
        vJump.y = -AGameplayData::ms_pSingleton->m_pGeneral->m_fKnockbackFall4;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind4, -15.0f);
        break;
    case 5:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind5 / AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind5);
        vJump.y = -AGameplayData::ms_pSingleton->m_pGeneral->m_fKnockbackFall5;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind5, -15.0f);
        break;
    case 6:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind6 / AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind6);
        vJump.y = -AGameplayData::ms_pSingleton->m_pGeneral->m_fKnockbackFall6;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind6, -15.0f);
        break;
    case 7:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind7 / AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind7);
        vJump.y = -AGameplayData::ms_pSingleton->m_pGeneral->m_fKnockbackFall7;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind7, -15.0f);
        break;
    case 8:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind8 / AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind8);
        vJump.y = -AGameplayData::ms_pSingleton->m_pGeneral->m_fKnockbackFall8;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind8, -15.0f);
        break;
    case 9:
        vJump.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind9 / AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind9);
        vJump.y = -AGameplayData::ms_pSingleton->m_pGeneral->m_fKnockbackFall9;
        m_oComponents.m_pMotor->Push(vJump, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind9, -15.0f);
        break;
    default:
        return;
    }
    TVector4 vFacing;
    vFacing.Set(m_vKnockback.AsVector3());
    vFacing.Negate3();
    vFacing.w = 1.0f;
    vFacing.NormaliseXZ();
    m_oComponents.m_pMotor->SetFacing(vFacing);
    m_oComponents.m_pMotor->SetFaceVelocity(0);
    m_oComponents.m_pMotor->SetSteeringEnabled(0);
    m_oComponents.m_pMotor->SetGravityDisabled(0);
}

void ANTCharEntity::SetPhasedOut(TINT a_iUnk)
{
    if (m_pPhasedOut != (void *)a_iUnk) {
        if (IsVisible() != 0)
            AGlowManagerView::ms_pSingleton->StartGlow(this);
    }
    m_pPhasedOut = (void *)a_iUnk;
}

void ANTCharEntity::ConnectAnimationEvents()
{
    m_oListener210.Disconnect();
    m_oListener210.Connect(&m_pAnimatable->m_oEventEmitter, this, AnimationEventCallback, 0);
}

void ANTCharEntity::ShowPhased(TINT a_iUnk)
{
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        AModelInstance *pModel = oModel;
        if (a_iUnk != 0)
            pModel->m_iFlags |= 8;
        else
            pModel->m_iFlags &= ~8;
    }
    if (m_ucEntityBits & 0x10) {
        if (a_iUnk != 0)
            AFollowerEffectManager::ms_pSingleton->AddFollower(this, GetFollowerSize());
        else
            AFollowerEffectManager::ms_pSingleton->RemoveFollower(this);
    }
}

void ANTCharEntity::OnVisibilityChanged(TBOOL a_bOn)
{
    ANTWorldEntity::OnVisibilityChanged(a_bOn);
    TBOOL bFlag;
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        if (!(oModel->m_iFlags & 8))
            bFlag = 0;
        else
            bFlag = 1;
    }
    if (bFlag) {
        if (a_bOn != 0)
            AFollowerEffectManager::ms_pSingleton->AddFollower(this, GetFollowerSize());
        else
            AFollowerEffectManager::ms_pSingleton->RemoveFollower(this);
    }
}

void ANTCharEntity::GetTargetPosition(TVector4 &a_rOut)
{
    if (m_iTargetBone == -1) {
        ANTWorldEntity::GetTargetPosition(a_rOut);
    } else {
        GetTargetBonePosition(a_rOut);
    }
}

void ANTCharEntity::GetTargetBonePosition(TVector4 &a_rOut)
{
    TMatrix44 oMatrix;
    if (m_iTargetBone == -1) {
        GetPosition(a_rOut);
        return;
    }
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_iTargetBone, oMatrix);
    }
    a_rOut = oMatrix.GetTranslation();
}

TFLOAT ANTCharEntity::GetFollowerSize()
{
    return GetHalfSize()->y * 3.0f;
}

TFLOAT ANTCharEntity::GetAcceleration() { return 8.0f; }

TFLOAT ANTCharEntity::GetDeceleration() { return 16.0f; }

TBOOL ANTCharEntity::IsNearPathEnd()
{
    return m_oComponents.m_pNavigator->GetNumWaypointsLeft() <= 1;
}

void ANTCharEntity::StartHitFlash()
{
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        SetModelScale(oModel, GetHitFlashColour());
    }
    m_fHitFlashTime = 0.2f;
}

// Slot 112: a_iOn 1 hands the character to a_pOther (0x2B4/0x2B8) and
// stops its schedule, behaviour, navigator and motor; 0 gives it back.
void ANTCharEntity::SetControlled(TINT a_iOn, TObject *a_pOther)
{
    if (!CanBeControlled())
        return;
    if (a_iOn == 1) {
        m_iPossessed = a_iOn;
        m_pPossessor = a_pOther;
        FindComponent<AAISchedule>()->SetEnabled(0);
        FindComponent<AAIBehaviour>()->SetEnabled(0);
        FindComponent<AAINavigator>()->SetEnabled(0);
        FindComponent<AMotorComponent>()->SetGroundFriction(10.0f);
        ResetComponents();
    } else {
        m_iPossessed = 0;
        m_pPossessor = TNULL;
        FindComponent<AAISchedule>()->SetEnabled(1);
        FindComponent<AAIBehaviour>()->SetEnabled(1);
        FindComponent<AAINavigator>()->SetEnabled(1);
        FindComponent<AMotorComponent>()->SetGroundFriction(0.0f);
        ResetComponents();
    }
}

void ANTCharEntity::ReturnToSafePosition()
{
    SetPosition(m_vTeleportPosition);
    m_oComponents.m_pMotor->SetVelocity(TVector4::VEC_ZERO);
}

inline TBOOL ANTCharEntity::IsPlayerControlled() { return m_iPlayerControlled; }

inline TINT ANTCharEntity::IsDead() { return m_iHealth + m_iPendingLife <= 0; }

inline TINT ANTCharEntity::IsInvulnerable() { return m_iInDeathZone; }

inline void *ANTCharEntity::GetPhasedOut() { return m_pPhasedOut; }

inline TFLOAT ANTCharEntity::GetSteerTime() { return 1.5f; }

inline TINT ANTCharEntity::GetMoveProbeFlags() { return m_iMoveProbeFlags; }

inline TINT ANTCharEntity::IsAttacking() { return 0; }

inline TBOOL ANTCharEntity::SetWeapon(TINT a_iState) { m_iWeapon = a_iState; return 1; }

inline bool ANTCharEntity::IsResizing() { return m_fCurrentScale != m_fTargetScale; }

inline TINT ANTCharEntity::IsResized() { return m_fCurrentScale != 1.0f && !IsResizing(); }

inline TINT ANTCharEntity::IsShielding() { return 0; }

inline TBOOL ANTCharEntity::CanBeKnockedDown() { return 0; }

inline TBOOL ANTCharEntity::CanBeLaunched() { return 0; }

inline TINT ANTCharEntity::Unk7F080474() { return 0; }

inline void ANTCharEntity::SetHoverTime(TFLOAT a_fUnk) { m_fHoverTime = a_fUnk; }

inline TINT ANTCharEntity::CanBeControlled() { return 0; }

inline void ANTCharEntity::PossessedAttack() {}

inline void ANTCharEntity::PossessedChargeAttack(TINT) {}

inline TFLOAT ANTCharEntity::GetChargeTime() { return -1.0f; }

inline TBOOL ANTCharEntity::AttackDrawsHelp() { return 1; }

inline TINT ANTCharEntity::IsCallingForHelp() { return m_iCallingForHelp; }

inline void ANTCharEntity::SetCallingForHelp(TINT a_iUnk) { m_iCallingForHelp = a_iUnk; }

inline TINT ANTCharEntity::CanBeKnockedBack() { return 1; }

inline void ANTCharEntity::OnPossessed() {}

inline void ANTCharEntity::StartHitCooldown() { m_fHitCooldown = g_fHitCooldownTime; }

// The word at 0x24 of the object at 0xC of the tuning-data singleton: the
// other units read it as a float (ADannyBehaviour), this one as a word.
inline void *ANTCharEntity::GetLifeStep()
{
    return *reinterpret_cast<void **>(&AGameplayData::ms_pSingleton->m_pHud->m_fLifeStep);
}

inline TFLOAT ANTCharEntity::Unk7F0804E0() { return 0.001f; }

inline TFLOAT ANTCharEntity::Unk7F0804EC() { return 0.001f; }

inline TFLOAT ANTCharEntity::GetTurnTolerance() { return 0.05f; }

inline TVector4 ANTCharEntity::GetHitFlashColour() { return TVector4(1.0f, -1.0f, -1.0f, 1.0f); }

inline TINT ANTCharEntity::IsPlayer() { return 0; }

inline void ANTCharEntity::OnAnimationBreakpoint(AAnimationBreakpoint *, void *) {}

inline void ANTCharEntity::OnEntityBreakpoint(AAnimationBreakpoint *, void *) {}

inline void ANTCharEntity::StopActions(TINT, TINT, TINT) {}

inline TBOOL ANTCharEntity::IsCharacter() { return 1; }

inline TINT ANTCharEntity::Unk7F080548() { return 0; }

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT ANTCharEntity_StrippedConstant()
{
    return -1.0f;
}
