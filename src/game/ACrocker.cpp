// Unit 0x7F10AF08-0x7F111658 (was game/ACrocker.cpp): ACrocker.
// The wand-wielding boss. The stage changes the pattern of power drains,
// missiles, toy blasts and grunt spawns; the wand has bone-attached effects.
#include <new>
// The original's .rodata has TRenderName.h's message after "bad_alloc".
#include "toshi/TRenderName.h"
// The two strings of this header sit between the TRenderName message and
// the first string this file uses.
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "game/ACrocker.h"
#include "game/ACrockerBehaviour.h"
#include "game/ACrockerSchedule.h"
#include "game/ASpawnRingManager.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/APlayerEntity.h"
#include "game/ASoundManager.h"
#include "game/APropCrockerValve.h"
#include "game/ABossData.h"
#include "game/AProjectileManager.h"
#include "game/AEnemyManager.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/APlayerManager.h"
#include "game/ACameraController.h"
#include "game/ACrockerStages.h"
#include "game/AHoverOffset.h"
#include "game/ACrockerWaypoints.h"
#include "game/AApplication.h"
#include "game/AAISteer.h"
#include "game/APlayerBehaviour.h"
#include "game/ARandom.h"
#include "game/ASSeqState.h"
#include "toshi/TMatrix44.h"
#include "game/AActorComponent.h"
#include "game/ASSeqController.h"
#include "game/AMotorComponentView.h"
#include "game/AModelInstance.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AAttackSlots.h"
#include "game/AFloatHudElement.h"
#include "game/AVoiceData.h"
#include "game/AWeaponShrinkGun.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AParticleEmitter.h"
#include "game/AProjectileCrockerToyBlast.h"
#include "game/AProjectileCrockerSpawnGrunt.h"
#include "game/AAnimationBreakpointFrame.h"
#include "toshi/TMath.h"

// Functions of other units that the code calls but whose class is not known.
class AHarvesterWalkBar;

TFLOAT sinf(TFLOAT a_fValue) __asm__("sinf");

TClass ACrocker::ms_oClass("ACrocker", &AEnemyBoss::ms_oClass, ACrocker::CreateTObject,
                           ACrocker::CreateTObjectInPlace, ACrocker::InitialiseClass,
                           ACrocker::DeinitialiseClass, 0x10000, sizeof(ACrocker), 16);

// The pooled animation and locator names, in the order of the static
// initialiser (all are TPString8Statics in .bss).
TPString8Static s_strCrockerBoss = "crocker_boss";

TPString8Static s_strCrockerIdle = "idle_lp";

TPString8Static s_strCrockerLaugh = "laugh";

TPString8Static s_strCrockerStrafestart = "strafe_start";

TPString8Static s_strCrockerStrafe = "strafe";

TPString8Static s_strCrockerStrafeend = "strafe_end";

TPString8Static s_strCrockerRecharge = "recharge";

TPString8Static s_strCrockerKnockback = "knock_back";

TPString8Static s_strCrockerFlyright = "fly_right";

TPString8Static s_strCrockerFlyleft = "fly_left";

TPString8Static s_strCrockerFallstart = "fall_start";

TPString8Static s_strCrockerFallloop = "fall_loop";

TPString8Static s_strCrockerFallend = "fall_end";

TPString8Static s_strCrockerReturn = "return";

TPString8Static s_strCrockerAttackpowerdrain = "attack_power_drain";

TPString8Static s_strCrockerAttackrapidmissiles = "attack_rapid_missiles";

TPString8Static s_strCrockerAttacktoyblast = "attack_toy_blast";

TPString8Static s_strCrockerAttackspawngrunts = "attack_spawn_grunts";

TPString8Static s_strCrockerSpawngruntfire = "spawn_grunt_fire";

TPString8Static s_strCrockerPowerdrainfireleft = "power_drain_fire_left";

TPString8Static s_strCrockerPowerdrainfireright = "power_drain_fire_right";

TPString8Static s_strCrockerToyblastfire = "toy_blast_fire";

TPString8Static s_strCrockerRapidmissilefire = "rapid_missile_fire";

TPString8Static s_strCrockerKnockbackend = "knockback_end";

TPString8Static s_strCrockerStrafebegincharge = "strafe_begin_charge";

extern "C" void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize, ...);

// The strafe lines: the number of each line's first point (its
// "Stage%dstrafe_%.2d" entity) and its direction.
struct AStrafeLine {
    TINT m_iPoint;                                      // 0x0
    TVector4 m_vDirection __attribute__((aligned(16))); // 0x10
};

static AStrafeLine s_aStrafeLines[3] = {
    { 3, TVector4(0.0f, 0.0f, 1.0f, 1.0f) },
    { 4, TVector4(0.0f, 0.0f, 1.0f, 1.0f) },
    { 5, TVector4(0.0f, 0.0f, 1.0f, 1.0f) },
};

// TMath::PI, read from memory.
extern const TFLOAT g_fPi __asm__("g_fPi");

// The two turn speeds of AHoverOffset (radians per second), set by the
// static initialiser. As const, Update reads them in the original's
// order.
extern const TFLOAT g_fHoverSpeed1 __asm__("g_fHoverSpeed1");
const TFLOAT g_fHoverSpeed1 = g_fPi * 0.9f;

extern const TFLOAT g_fHoverSpeed2 __asm__("g_fHoverSpeed2");
const TFLOAT g_fHoverSpeed2 = g_fPi * 0.5f;


extern TPString8 g_strCrockerstarseekerFiringglow __asm__("g_strCrockerstarseekerFiringglow");

extern TPString8 g_strCrockertoyzapFiringglow __asm__("g_strCrockertoyzapFiringglow");

// The boss's behaviour, through the entity (an inline the original
// expands with its own copy of the base pointer).
static inline ACrockerBehaviour *GetBehaviour(ANTCharEntity *a_pEntity)
{
    return (ACrockerBehaviour *)a_pEntity->m_oComponents.GetBehaviour();
}

// The entity's model, through its animated object (an inline the original
// expands with its own copy of the base pointer).
static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

static inline TRef<AModelInstance> GetModelRef(ANTWorldEntityAnimated *a_pEntity)
{
    return a_pEntity->m_pAnimatable->GetModelRef();
}

// The entity's animated object, through the base pointer.
static inline AAnimatableObject *GetAnim(ANTWorldEntityAnimated *a_pEntity) { return a_pEntity->m_pAnimatable; }

// Sets or clears bit 3 of the entity's flag byte at 0xB8.
static inline void SetUnkB8Bit3(ANTWorldEntity *a_pEntity, TBOOL a_bSet)
{
    if (a_bSet)
        a_pEntity->m_ucEntityBits |= 8;
    else
        a_pEntity->m_ucEntityBits &= ~8;
}

extern TPString8 g_strCrockerspawnFiringglow __asm__("g_strCrockerspawnFiringglow");

extern TPString8 g_strCrockerfootFire __asm__("g_strCrockerfootFire");

extern ACameraController *g_pCameraController __asm__("_17ACameraController.ms_pSingleton");


void InitPointList(ACrockerWaypoints *a_pRecord, const TCHAR *a_szName);
void SetPickerTest(AWaypointSearch *a_pRecord, AWaypointTest *a_pValue);
TBOOL PickRandomPoint(AWaypointSearch *a_pRecord, TVector4 &a_rOut);

void SetPickerList(AWaypointSearch *a_pRecord, ACrockerWaypoints *a_pValue);

void ResetPicker(AWaypointSearch *a_pRecord);

// ---- waypoint-list helpers -----------------------------------------------

static void ResetPointList(ACrockerWaypoints *a_pRecord);

static void FillPointList(ACrockerWaypoints *a_pRecord, const TCHAR *a_szName);

static void FillIndexList(AWaypointIndexList *a_pList, TINT a_iFirst, TINT a_iLast);

static TINT GetIndexCount(const AWaypointIndexList *a_pList);

static TINT GetIndex(const AWaypointIndexList *a_pList, TINT a_iIndex);

static void RemoveIndex(AWaypointIndexList *a_pList, TINT a_iIndex);

static void StartNextStage(ACrocker *a_pBoss);

TBOOL IsPlayerAttack(TINT a_iUnk) __asm__("IsPlayerAttack__Fi");

TINT GetAttackDamage(TINT a_iUnk) __asm__("GetAttackDamage__Fi");

// AProjectileCrockerPowerDrain::SetVelocity (sets the missile's velocity).
void SetVelocity(AProjectileShotView *a_pShot, const TVector4 &a_rVelocity) __asm__("SetVelocity__28AProjectileCrockerPowerDrainRC8TVector4");

TClass *ACrocker::GetClass() const { return &ms_oClass; }

TObject *ACrocker::CreateTObject() { return new ACrocker(); }

TObject *ACrocker::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACrocker(); }

void ACrocker::InitialiseClass() {}

void ACrocker::DeinitialiseClass() {}

ACrocker::ACrocker()
    : AEnemyBoss(s_strCrockerBoss.m_oString)
    , m_iStage(0)
    , m_iAction(0)
    , m_iUnk42C(0)
    , m_iUnk44C(-1)
    , m_pEffect(TNULL)
    , m_iEffectKind(0)
    , m_fRechargeTime(0.0f)
    , m_iPelvisBone(-1)
    , m_oRechargeFade(0.0f, 1.33f)
    , m_iRightFootBone(-1)
    , m_iLeftFootBone(-1)
    , m_pShieldEffectA(TNULL)
    , m_pShieldEffectB(TNULL)
    , m_oWanderOffset(1.2f, 3.0f, 0.3f, 30.0f)
    , m_bUnk630(TTRUE)
    , m_iUnk634(0)
    , m_iStageComplete(0)
    , m_pWaypoints(TNULL)
    , m_pWaypointSearch(TNULL)
    , m_iSoundCue(-1)
{
    m_pHover = new AHoverOffset;
    ANTCharEntity *pChar = this;
    pChar->ANTWorldEntityAnimated::SetVisible(1);
    pChar->CreateBaseComponents();
    pChar->CreateAIComponents();
    pChar->ResetComponents();
    pChar->SetPlayerControlled(0);
    pChar->ANTCharEntity::SetHalfSize(TVector4(1.0f, 2.5f, 0.5f, 1.0f));
    m_iLeftHandBone = GetModelRef(this)->GetBone(TString8("ch_locatorlhand"));
    m_iRightHandBone = GetModelRef(this)->GetBone(TString8("ch_locatorrhand"));
    m_iLeftWandBone = GetModelRef(this)->GetBone(TString8("ch_locator_wandl"));
    m_iRightWandBone = GetModelRef(this)->GetBone(TString8("ch_locator_wandr"));
    m_iPelvisBone = GetModelRef(this)->GetBone(TString8("c_pelvis"));

    m_oWand55C = (AModelInstance *)g_pModelManager->CreateInstance(TString8("crocker_wand"));
    m_oWand560 = (AModelInstance *)g_pModelManager->CreateInstance(TString8("crocker_wand"));
    m_oWand55C->SetVisible(1);
    m_oWand560->SetVisible(1);
    m_oRecharge564 = (AModelInstance *)g_pModelManager->CreateInstance(TString8("fx_crockerrecharge"));
    m_oRecharge564->SetVisible(0);
    m_oRecharge564->SetBlendModeAlpha();
    m_oRecharge564->m_iFlags |= 0x10;
    m_oRecharge564->SetOpacity(0.0f);
    m_oRecharge564->SetBillboardUp(TVector4::VEC_NEGY);
    m_oRecharge564->SetUVWrap(0, 0);
    m_iMissileBone = m_oWand55C->GetBone(TString8("ch_locator_missile"));

    TINT iHealth = g_pBossData->m_piHealth[5];
    pChar->m_iMaxHealth = iHealth;
    m_iHealth = iHealth;
    m_strActorName = "crocker";
    SetHudElement((AHarvesterWalkBar *)new ACrockerBossBar(static_cast<ANTCharEntity *>(this)));
    AEnemyBoss::Reset(1);
    GetAnim(this)->PlayAnimation(s_strCrockerIdle.m_oString);
    m_pBossBar->ShowElement(0);
    m_iRightFootBone = GetModelRef(this)->GetBone(TString8("ch_locatorrfoot"));
    m_iLeftFootBone = GetModelRef(this)->GetBone(TString8("ch_locatorlfoot"));
    m_pShieldEffectA = AParticleManager::ms_pSingleton->StartEffect(g_strCrockerfootFire, TVector4::VEC_ZERO, TVector4::VEC_POSY, TTRUE);
    m_pShieldEffectB = AParticleManager::ms_pSingleton->StartEffect(g_strCrockerfootFire, TVector4::VEC_ZERO, TVector4::VEC_POSY, TTRUE);
    UpdateShieldEffects();
    m_oComponents.m_pMotor->SetEnabled(0);
    GetModelRef(this)->SetCallback(UpdateAttachmentsCallback, this);
    m_oWanderOffset.Reset();
    CreateVoice();
    SetBossIdleCue(0x25B);
    SetIdleSound(AVoiceData::ms_pSingleton->m_pCrocker->m_iIdleChance, AVoiceData::ms_pSingleton->m_pCrocker->m_fMinIdleDelay,
                AVoiceData::ms_pSingleton->m_pCrocker->m_fMaxIdleDelay);
}

ACrocker::~ACrocker()
{
    SetHoverSound(TFALSE);
    {
        AModelInstance *pModel = m_oWand560;
        m_oWand560 = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    {
        AModelInstance *pModel = m_oWand55C;
        m_oWand55C = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    if (m_oRecharge564 != TNULL) {
        AModelInstance *pModel = m_oRecharge564;
        m_oRecharge564 = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    if (m_pShieldEffectA) {
        m_pShieldEffectA->Kill();
        m_pShieldEffectA = TNULL;
    }
    if (m_pShieldEffectB) {
        m_pShieldEffectB->Kill();
        m_pShieldEffectB = TNULL;
    }
    if (m_pWaypoints) {
        delete[] m_pWaypoints;
        m_pWaypoints = TNULL;
    }
    if (m_pWaypointSearch) {
        delete m_pWaypointSearch;
        m_pWaypointSearch = TNULL;
    }
    StopWandEffect();
    if (m_pHover) {
        delete m_pHover;
        m_pHover = TNULL;
    }
}

// Slot 35 (the level has loaded): the behaviour builds its waypoints, the
// boss moves to its start point, and the three stages' spawn points and
// waypoint records are looked up by name.
void ACrocker::PostCreate()
{
    ACrockerBehaviour *pBehaviour = GetBehaviour(this);
    pBehaviour->CreateWaypoints();
    TVector4 vStart;
    pBehaviour->GetWaypointPosition(vStart);
    SetPosition(vStart);
    m_vAimPoint = m_vTranslation;

    TString8 oName((T2Allocator *)TNULL);
    m_iNumSpawns = 5;
    m_iUnk454 = 5;
    m_iUnk458 = 4;
    for (TINT i = 0; i < m_iNumSpawns; i++) {
        oName.Format("Stage1spawn_0%d", i + 1);
        ANTWorldEntity *pPoint = ANTWorldEntity::FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        m_aavSpawnPoints[0][i] = pPoint->m_vTranslation;
    }
    for (TINT i = 0; i < m_iUnk454; i++) {
        oName.Format("Stage2spawn_0%d", i + 1);
        ANTWorldEntity *pPoint = ANTWorldEntity::FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        m_aavSpawnPoints[1][i] = pPoint->m_vTranslation;
    }
    for (TINT i = 0; i < m_iUnk458; i++) {
        oName.Format("Stage3spawn_0%d", i + 1);
        ANTWorldEntity *pPoint = ANTWorldEntity::FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        m_aavSpawnPoints[2][i] = pPoint->m_vTranslation;
    }

    AEnemyManager::ms_pSingleton->CreateEnemies(0, 4);
    AEnemyManager::ms_pSingleton->CreateEnemies(2, 8);
    AEnemyManager::ms_pSingleton->CreateEnemies(1, 8);

    m_pWaypoints = new ACrockerWaypoints[3];
    for (TINT i = 0; i < 3; i++) {
        TString8 oFormat((T2Allocator *)TNULL);
        oFormat.Format("Stage%dspawn_%%.2d", i + 1);
        InitPointList(&m_pWaypoints[i], oFormat);
    }
    m_pWaypointSearch = new AWaypointSearch;
    SetPickerList(m_pWaypointSearch, m_pWaypoints);
    ANTWorldEntityAnimated::PostCreate();
}

void ACrocker::Tick(TFLOAT a_fDeltaTime)
{
    if (!m_iUnk634)
        SetHoverSound(TTRUE);

    switch (GetState()) {
    case 1:
    case 0x95: {
        TVector4 vMove;
        StopWandEffect();
        ((ACrockerBehaviour *)m_oComponents.GetBehaviour())->GetWaypointPosition(vMove);
        vMove -= m_vAimPoint;
        m_fFlySpeed += a_fDeltaTime * 15.0f;
        if (m_fFlySpeed > 10.0f)
            m_fFlySpeed = 10.0f;
        TFLOAT fSpeed = vMove.Magnitude() * 4.0f + 1.0f;
        if (fSpeed > m_fFlySpeed)
            fSpeed = m_fFlySpeed;
        vMove.ClampLength(fSpeed * a_fDeltaTime);
        vMove.Add(m_vAimPoint);
        vMove.w = 1.0f;
        m_vAimPoint = vMove;
        break;
    }
    case 0x93:
    case 0x94: {
        m_oWanderOffset.Update(a_fDeltaTime);
        TVector4 vMove = m_vAimDirection;
        vMove -= m_vFallTarget;
        TFLOAT fSpeed = vMove.Magnitude() + 1.0f;
        if (fSpeed > 6.0f)
            fSpeed = 6.0f;
        vMove.ClampLength(fSpeed * a_fDeltaTime);
        vMove.Add(m_vFallTarget);
        vMove.w = 1.0f;
        m_vFallTarget = vMove;

        // The reference gives the original's copy order (x direct, the rest
        // through a pointer).
        const TVector4 &rcOffset = m_oWanderOffset.m_vOffset;
        TVector4 vOffset = rcOffset;
        vOffset.x *= 5.0f;
        TMatrix44 oMatrix = GetTransform();
        TMatrix44::RotateVector(vOffset, oMatrix, vOffset);
        GetModelRef(this)->GetBoneMatrix(m_iRightFootBone, oMatrix);
        TVector4 vUp = oMatrix.AsBasisVector4(BASISVECTOR_UP);
        m_vFallVelocity.Add(vUp * a_fDeltaTime * 30.0f);
        m_vFallVelocity.ClampLength(10.0f);
        TVector4 vScale;
        vScale.Set(2.0f, 0.5f, 0.5f, 1.0f);
        TMatrix44::RotateVector(vScale, GetTransform(), vScale);
        TVector4 vVelocity = m_vFallVelocity;
        vVelocity.y *= 0.5f;
        m_vAimPoint.Add((vVelocity + vScale) * a_fDeltaTime);
        break;
    }
    case 0x81: {
        if (m_pEffect) {
            m_pEffect->StopEmitting(0, 1);
            m_pEffect = TNULL;
        }
        TVector4 vMove = m_vAimDirection;
        vMove -= m_vAimPoint;
        TFLOAT fSpeed = vMove.Magnitude() * 4.0f + 1.0f;
        if (fSpeed > 6.0f)
            fSpeed = 6.0f;
        vMove.ClampLength(fSpeed * a_fDeltaTime);
        vMove.Add(m_vAimPoint);
        vMove.w = 1.0f;
        m_vAimPoint = vMove;
        break;
    }
    case 0x96:
    case 0x98:
    case 0x99:
    case 0x9A:
        m_bUnk630 = TFALSE;
        break;
    case 0x97:
        m_bUnk630 = TTRUE;
        break;
    case 0x9B:
        m_vAimPoint.y -= a_fDeltaTime * 7.0f;
        break;
    case 0x9C: {
        TVector4 vMove;
        StopWandEffect();
        GetRechargePoint(vMove);
        vMove -= m_vAimPoint;
        m_fFlySpeed += a_fDeltaTime * 15.0f;
        if (m_fFlySpeed > 10.0f)
            m_fFlySpeed = 10.0f;
        TFLOAT fSpeed = vMove.Magnitude() * 4.0f + 1.0f;
        if (fSpeed > m_fFlySpeed)
            fSpeed = m_fFlySpeed;
        vMove.ClampLength(fSpeed * a_fDeltaTime);
        vMove.Add(m_vAimPoint);
        vMove.w = 1.0f;
        m_vAimPoint = vMove;
        break;
    }
    case 0x9E: {
        StopWandEffect();
        TVector4 vMove = m_vStrafePoint;
        vMove -= m_vAimPoint;
        m_fFlySpeed += a_fDeltaTime * 15.0f;
        if (m_fFlySpeed > 10.0f)
            m_fFlySpeed = 10.0f;
        TFLOAT fSpeed = vMove.Magnitude() * 4.0f + 1.0f;
        if (fSpeed > m_fFlySpeed)
            fSpeed = m_fFlySpeed;
        vMove.ClampLength(fSpeed * a_fDeltaTime);
        vMove.Add(m_vAimPoint);
        vMove.w = 1.0f;
        m_vAimPoint = vMove;
        break;
    }
    case 0x9F: {
        TVector4 vMove = m_vStrafePoint + m_vStrafeDirection * m_fStrafeDistance;
        m_vAimPoint = vMove;
        if (m_iStrafeStarted)
            m_fStrafeDistance += a_fDeltaTime * 13.0f;
        break;
    }
    case 0xA0:
        m_fStrafeDistance += m_fStrafeSpeed * a_fDeltaTime;
        m_fStrafeSpeed -= a_fDeltaTime * 3.25f;
        if (m_fStrafeSpeed < 0.0f)
            m_fStrafeSpeed = 0.0f;
        break;
    case 2:
    case 0x9D:
        break;
    }

    UpdateShieldEffects();
    UpdateRechargeEffect(a_fDeltaTime);
    if (m_oComponents.GetUnk14()->m_iEnabled == 0)
        UpdateHover(a_fDeltaTime);
    UpdateStateAnimation(a_fDeltaTime);
    UpdateFacing(a_fDeltaTime);
    UpdateWandEffect();
    ANTCharEntity *pChar = this;
    if (pChar->m_iPendingLife != 0)
        pChar->UpdatePendingLife(a_fDeltaTime);
    ((AAttackSlots *)&m_aUnk304[0xC])->UpdateSlots(a_fDeltaTime);
    m_pBossBar->Update(a_fDeltaTime);
    TVector4 vPosition = GetCentre();
    m_pCollision->m_vCentre = vPosition;
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    CheckStageComplete();
    if (m_fStageTime > 0.0f)
        m_fStageTime -= a_fDeltaTime;
}

// Slot 144: while the boss is busy, it turns to face the arena's centre.
// Near miss (14 of 43 differ): the original negates m_vTranslation.x
// (fneg) where this subtracts it from 0, and orders the stores differently.
void ACrocker::UpdateFacing(TFLOAT a_fDeltaTime)
{
    if (m_bFacingLocked) {
        TVector4 vDirection;
        GetPosition(vDirection);
        vDirection.x = 0.0f;
        vDirection.z = 0.0f;
        vDirection -= GetTranslation();
        vDirection.y = 0.0f;
        vDirection.NormaliseXZ();
        SetFacingDirection(vDirection);
    }
}

// Slot 55: puts the two wands on their bones, turned round.
void ACrocker::UpdateAttachments()
{
    TMatrix44 oMatrix;
    m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iLeftWandBone, oMatrix);
    oMatrix.RotateX2(DegreesToRadians(180.0f));
    m_oWand55C->SetMatrix(oMatrix);
    GetModelRef(this)->GetBoneMatrix(m_iRightWandBone, oMatrix);
    oMatrix.RotateX2(DegreesToRadians(180.0f));
    m_oWand560->SetMatrix(oMatrix);
    MoveAttachments();
}

void ACrocker::UpdateAttachmentsCallback(void *a_pArg)
{
    ((ACrocker *)a_pArg)->UpdateAttachments();
}

void ACrocker::PreRenderUpdate()
{
    ANTCharEntity::PreRenderUpdate();
    if (m_oRecharge564 != TNULL)
        m_oRecharge564->UpdateBillboard();
}

void ACrocker::OnVisibilityChanged(TBOOL a_bOn)
{
    ANTCharEntity::OnVisibilityChanged(a_bOn);
    if (a_bOn) {
        if (!m_pShieldEffectA)
            m_pShieldEffectA = AParticleManager::ms_pSingleton->StartEffect(g_strCrockerfootFire, TVector4::VEC_ZERO, TVector4::VEC_POSY, TTRUE);
        if (!m_pShieldEffectB)
            m_pShieldEffectB = AParticleManager::ms_pSingleton->StartEffect(g_strCrockerfootFire, TVector4::VEC_ZERO, TVector4::VEC_POSY, TTRUE);
    } else {
        if (m_pShieldEffectA) {
            m_pShieldEffectA->Kill();
            m_pShieldEffectA = TNULL;
        }
        if (m_pShieldEffectB) {
            m_pShieldEffectB->Kill();
            m_pShieldEffectB = TNULL;
        }
    }
}

void *ACrocker::CreateBehaviour()
{
    ACrockerBehaviour *pBehaviour = (ACrockerBehaviour *)ACrockerBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(static_cast<ANTCharEntity *>(this));
    pBehaviour->m_pOwner = static_cast<ANTCharEntity *>(this);
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void ACrocker::CreateSchedule()
{
    ACrockerSchedule *pSchedule = (ACrockerSchedule *)ACrockerSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(static_cast<ANTCharEntity *>(this));
    pSchedule->m_pOwner = static_cast<ANTCharEntity *>(this);
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

// A hit: outside the attack and knockback states, the first hit after the
// boss was opened up costs it health; at none left the valves close. The
// behaviour hears about every hit.
void ACrocker::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (!IsPlayerAttack(a_iUnk))
        return;
    switch (GetState()) {
    case 0x81:
    case 0x93:
    case 0x94:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
    case 0x9E:
    case 0x9F:
    case 0xA0:
        return;
    }
    if (!m_bUnk630)
        return;
    m_bUnk630 = TFALSE;
    m_iHealth -= GetAttackDamage(a_iUnk);
    if (m_iHealth <= 0) {
        m_iHealth = 0;
        SetStageValves(0);
    }
    GetBehaviour(this)->HandleMessage((TObject *)a_pUnk, a_iUnk, *a_pOut);
}

// Slot 138: the attack animations' fire frames.
void ACrocker::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = (AAnimationBreakpointFrame *)a_pUnk;
    if (!((TObject *)a_pUnk)->IsExactly(&AAnimationBreakpointFrame::ms_oClass))
        return;
    switch (GetState()) {
    case 0x97:
        // Rapid missiles: from the right hand, backwards along the hand,
        // homing on the closest player nobody else is after.
        if (pFrame->m_strName == s_strCrockerRapidmissilefire.m_oString) {
            TVector4 vPosition;
            TVector4 vDirection;
            TMatrix44 oMatrix;
            GetModelRef(this)->GetBoneMatrix(m_iRightHandBone, oMatrix);
            vPosition = oMatrix.GetTranslation();
            vDirection = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
            vDirection.Negate3();
            vDirection.Multiply(10.0f);
            AProjectileShotView *pShot = AProjectileManager::ms_pSingleton->Fire(0x1A, vPosition, vDirection);
            if (pShot) {
                pShot->m_iUnk54 = (TINT)FindClosestFreePlayer();
                ANTWorldEntity *pEntity = this;
                pShot->m_iUnk50 = (TINT)pEntity;
                StartWandEffect(1);
            }
        }
        break;
    case 0x9F:
        if (pFrame->m_strName == s_strCrockerPowerdrainfireleft.m_oString) {
            FireMissile(0);
        } else if (pFrame->m_strName == s_strCrockerPowerdrainfireright.m_oString) {
            FireMissile(1);
        } else if (pFrame->m_strName == s_strCrockerStrafebegincharge.m_oString) {
            m_iStrafeStarted = 1;
            SayMaybe(0x25C, AVoiceData::ms_pSingleton->m_pCrocker->m_iSayChance1);
        }
        break;
    case 0x99:
        // Spawns a grunt from the left hand at a free waypoint: any in the
        // first two stages, one past the line in the last.
        if (pFrame->m_strName == s_strCrockerSpawngruntfire.m_oString) {
            TVector4 vPosition;
            TMatrix44 oMatrix;
            GetModelRef(this)->GetBoneMatrix(m_iLeftHandBone, oMatrix);
            vPosition = oMatrix.GetTranslation();
            AAnyPositionTest oAnyPoint;
            AStrafePointTest oPastLine(vPosition, TVector4(0.0f, -42.0f, 0.0f, 1.0f), TVector4(3.5f, 6.5f, 2.0f, 1.0f));
            switch (m_iStage) {
            case 0:
            case 1:
                SetPickerTest(m_pWaypointSearch, &oAnyPoint);
                break;
            case 2:
                SetPickerTest(m_pWaypointSearch, &oPastLine);
                break;
            }
            TVector4 vTarget;
            if (PickRandomPoint(m_pWaypointSearch, vTarget)) {
                AProjectileShotView *pShot = AProjectileManager::ms_pSingleton->Fire(0x1B, vPosition, TVector4::VEC_ZERO);
                if (pShot) {
                    ((AProjectileCrockerSpawnGrunt *)pShot)->LaunchAt(vTarget);
                    pShot->m_pShooter = this;
                    StartWandEffect(3);
                    SayMaybe(0x25D, AVoiceData::ms_pSingleton->m_pCrocker->m_iSayChance2);
                }
            }
        }
        break;
    case 0x98:
        // The toy blast: from the left hand at the player near the boss.
        if (pFrame->m_strName == s_strCrockerToyblastfire.m_oString) {
            TVector4 vPosition;
            TMatrix44 oMatrix;
            GetModelRef(this)->GetBoneMatrix(m_iLeftHandBone, oMatrix);
            vPosition = oMatrix.GetTranslation();
            AProjectileShotView *pShot = AProjectileManager::ms_pSingleton->Fire(0x1C, vPosition, TVector4::VEC_ZERO);
            if (pShot) {
                ((AProjectileCrockerToyBlast *)pShot)->LaunchAt(
                    APlayerManager::ms_pSingleton->GetClosestPlayer(m_vTranslation, 0)->m_vTranslation);
                pShot->m_pBoss = this;
                StartWandEffect(2);
            }
        }
        break;
    }
}

// Not written yet: the original function is still linked from the game bytes.

// Not written yet: the original function is still linked from the game bytes.

// Not written yet: the original function is still linked from the game bytes.

// Not written yet: the original function is still linked from the game bytes.

// Animation events: the fall start loops into the fall, the knockback ends
// in state 2 and the strafe start goes on into the strafe.
void ACrocker::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);

    if (GetState() == 0x93 && pFrame->m_strName == s_strCrockerFallstart.m_oString) {
        GetAnim(this)->PlayAnimation(s_strCrockerFallloop.m_oString);
        GetAnim(this)->SetAnimationSpeed(s_strCrockerFallloop.m_oString, 0.8f);
    } else if (GetState() == 0x81 && pFrame->m_strName == s_strCrockerKnockback.m_oString) {
        SetState(2, -1.0f);
    } else if (GetState() == 0x9F && pFrame->m_strName == s_strCrockerStrafestart.m_oString) {
        GetAnim(this)->PlayAnimation(s_strCrockerStrafe.m_oString);
    } else {
        AEnemy::OnAnimationEnd(a_pBreakpoint, a_pEntry);
    }
}

// Slot 25: entering a state.
// Near miss (6 of 357 differ): in state 1 the original copies the matrix's
// right vector with r10, r11 and r9 instead of r11, r9 and r10.
void ACrocker::SetState(TINT a_iState, TFLOAT a_fTime)
{
    m_bFacingLocked = TTRUE;
    switch (a_iState) {
    case 0x93:
        // Falls back from the aim point, away from where it faces.
        m_vAimDirection = GetFacing();
        m_vAimDirection.Negate3();
        m_vAimDirection.Multiply(6.0f);
        m_vAimDirection.Add(m_vAimPoint);
        m_vAimDirection.w = 1.0f;
        m_pHover->Stop();
        m_oWanderOffset.Reset();
        m_vFallTarget = m_vAimPoint;
        m_vFallVelocity = TVector4::VEC_ZERO;
        break;
    case 0x95:
        m_pHover->Start();
        m_fFlySpeed = 0.0f;
        break;
    case 0x97:
        m_aiPlayerSlots[0] = -1;
        m_aiPlayerSlots[1] = -1;
        m_aiPlayerSlots[2] = -1;
        m_pHover->Start();
        break;
    case 0x99:
        ResetPicker(m_pWaypointSearch);
    case 0x96:
    case 0x98:
    case 0x9A:
        m_pHover->Start();
        break;
    case 2:
        m_iAction = 0;
        m_bUnk630 = TTRUE;
        m_pHover->Start();
        m_bFacingLocked = TFALSE;
        break;
    case 1: {
        // Flies left or right, whichever side the behaviour's target is on.
        m_bUnk630 = TTRUE;
        TVector4 vTarget;
        GetBehaviour(this)->GetWaypointPosition(vTarget);
        const TVector4 &rcPosition = m_vTranslation;
        vTarget -= rcPosition;
        vTarget.y = 0.0f;
        vTarget.NormaliseXZ();
        TVector4 vLeft = GetTransform().AsBasisVector4(BASISVECTOR_RIGHT);
        vLeft.Negate3(vLeft);
        if (vTarget.DotProduct3(vLeft) < 0.0f)
            m_iAction = 2;
        else
            m_iAction = 1;
        m_fFlySpeed = 0.0f;
        m_pHover->Start();
        break;
    }
    case 0x81:
        m_vAimDirection = GetFacing();
        m_vAimDirection.Negate3();
        m_vAimDirection.Multiply(3.0f);
        m_vAimDirection.Add(m_vAimPoint);
        m_vAimDirection.w = 1.0f;
        m_vAimDirection.y -= 1.0f;
        m_pHover->Stop();
        break;
    case 0x9B: {
        m_pHover->Stop();
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerIdle.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerIdle.m_oString);
        TFLOAT fDrop = 5.0f;
        if (m_iStage == 2)
            fDrop += fDrop;
        m_bFacingLocked = TFALSE;
        m_fTargetHeight = m_vTranslation.y - fDrop;
        break;
    }
    case 0x9D:
        m_pHover->Start();
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerIdle.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerIdle.m_oString);
        RestoreLife();
        SetStageValves(1);
        m_bFacingLocked = TFALSE;
        break;
    case 0x9E:
        PickStrafeLine(m_vStrafePoint, m_vStrafeDirection);
        m_vAimPoint = m_vStrafePoint;
        m_vAimPoint.y -= 10.0f;
        break;
    case 0x9F:
        m_fStrafeDistance = 0.0f;
        m_iStrafeStarted = 0;
        m_bFacingLocked = TFALSE;
        break;
    case 0xA0:
        m_bFacingLocked = TFALSE;
        m_fStrafeSpeed = 13.0f;
        break;
    case 0x9C: {
        m_bFacingLocked = TFALSE;
        SetFacingDirection(TVector4(0.0f, 0.0f, 1.0f, 1.0f));
        MoveBelowRechargePoint();
        break;
    }
    }
    AEnemy::SetState(a_iState, a_fTime);
}

// Starts the animation of a new state (unless it is already playing).
void ACrocker::PlayStateAnimation(TINT a_iState)
{
    switch (a_iState) {
    case 2:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerIdle.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerIdle.m_oString);
        break;
    case 0x81:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerKnockback.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerKnockback.m_oString);
        break;
    case 0:
    case 1:
        switch (m_iAction) {
        case 1:
            if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerFlyleft.m_oString))
                GetAnim(this)->PlayAnimation(s_strCrockerFlyleft.m_oString);
            break;
        case 2:
            if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerFlyright.m_oString))
                GetAnim(this)->PlayAnimation(s_strCrockerFlyright.m_oString);
            break;
        }
        break;
    case 0x93:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerFallstart.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerFallstart.m_oString);
        break;
    case 0x94:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerFallend.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerFallend.m_oString);
        break;
    case 0x95:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerReturn.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerReturn.m_oString);
        break;
    case 0x96:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerAttackpowerdrain.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerAttackpowerdrain.m_oString);
        break;
    case 0x97:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerAttackrapidmissiles.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerAttackrapidmissiles.m_oString);
        break;
    case 0x98:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerAttacktoyblast.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerAttacktoyblast.m_oString);
        break;
    case 0x99:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerAttackspawngrunts.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerAttackspawngrunts.m_oString);
        break;
    case 0x9A:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerLaugh.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerLaugh.m_oString);
        break;
    case 0x9F:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerStrafestart.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerStrafestart.m_oString);
        break;
    case 0xA0:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerStrafeend.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerStrafeend.m_oString);
        break;
    case 0x9D:
        if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerRecharge.m_oString)) {
            GetAnim(this)->PlayAnimation(s_strCrockerRecharge.m_oString);
            if (m_oRecharge564) {
                m_oRecharge564->SetVisible(1);
                m_fRechargeTime = 0.0f;
                UpdateRechargeEffect(m_fRechargeTime);
            }
        }
        break;
    }
}

void ACrocker::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    if (GetState() == 1) {
        switch (m_iAction) {
        case 1:
            if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerFlyleft.m_oString))
                GetAnim(this)->PlayAnimation(s_strCrockerFlyleft.m_oString);
            break;
        case 2:
            if (!GetAnim(this)->IsPlayingAnimation(s_strCrockerFlyright.m_oString))
                GetAnim(this)->PlayAnimation(s_strCrockerFlyright.m_oString);
            break;
        }
    }
}

APlayerEntity *ACrocker::FindClosestFreePlayer()
{
    TFLOAT fClosest = g_fMaxFloat;
    TINT iClosest = -1;
    APlayerEntity *pClosest = TNULL;
    for (TINT i = 0; i <= 3; i++) {
        TBOOL bTargeted = TFALSE;
        for (TINT j = 0; j < 3; j++) {
            if (m_aiPlayerSlots[j] == i) {
                bTargeted = TTRUE;
                break;
            }
        }
        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
        if (pPlayer && bTargeted != TTRUE) {
            const TVector4 &rcPosition = m_vTranslation;
            TFLOAT fX = pPlayer->m_vTranslation.x - rcPosition.x;
            TFLOAT fZ = pPlayer->m_vTranslation.z - rcPosition.z;
            TFLOAT fDistanceSq = fX * fX + fZ * fZ;
            if (fDistanceSq < fClosest) {
                fClosest = fDistanceSq;
                pClosest = pPlayer;
                iClosest = i;
            }
        }
    }
    for (TINT j = 0; j < 3; j++) {
        if (m_aiPlayerSlots[j] == -1) {
            m_aiPlayerSlots[j] = iClosest;
            break;
        }
    }
    return pClosest;
}

// Once every valve of the stage is open (0x178 is 1), moves on: stages 0
// and 1 push the cut-scene state, stage 2 plays "L11_CS2" once.
void ACrocker::CheckStageComplete()
{
    ANTWorldEntity *apValves[4];
    TINT iCount;
    FindStageValves(&iCount, apValves);
    TINT iOpen = 0;
    for (TINT i = 0; i < iCount; i++) {
        if (((APropCrockerValve *)apValves[i])->m_iOpened == 1)
            iOpen++;
    }
    if (iOpen < iCount)
        return;
    switch (m_iStage) {
    case 0:
    case 1:
        AGameStateController::ms_pSingleton->PushState(
            new ACrockerCutSceneState(this));
        break;
    case 2:
        if (m_iStageComplete == 0) {
            m_iStageComplete = 1;
            TString8 sName("L11_CS2");
            AGameStateController::ms_pSingleton->PushState(new ASSeqState(sName, 1));
            SetHoverSound(TFALSE);
        }
        break;
    }
}

void ACrocker::UpdateHover(TFLOAT a_fDeltaTime)
{
    TVector4 vOffset;
    m_pHover->Update(a_fDeltaTime);
    m_pHover->GetOffset(vOffset);
    TMatrix44 oMatrix = GetTransform();
    // The reference keeps vOffset's address in a register, as the original does.
    TVector4 &rOffset = vOffset;
    TMatrix44::RotateVector(rOffset, oMatrix, rOffset);
    SetPosition(m_vAimPoint + rOffset);
}

void ACrocker::StartWandEffect(TINT a_iEffect)
{
    if (m_iEffectKind != a_iEffect || !m_pEffect) {
        StopWandEffect();
        m_iEffectKind = a_iEffect;
        switch (a_iEffect) {
        case 1:
            m_pEffect = AParticleManager::ms_pSingleton->StartEffect(g_strCrockerstarseekerFiringglow, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
            break;
        case 2:
            m_pEffect = AParticleManager::ms_pSingleton->StartEffect(g_strCrockertoyzapFiringglow, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
            break;
        case 3:
            m_pEffect = AParticleManager::ms_pSingleton->StartEffect(g_strCrockerspawnFiringglow, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
            break;
        default:
            return;
        }
        UpdateWandEffect();
        if (!m_pEffect)
            return;
    }
    m_pEffect->GetEmitter(g_strCrockerstarseekerFiringglow)->EmitOne();
}

void ACrocker::UpdateWandEffect()
{
    if (!m_pEffect)
        return;
    TINT iBone;
    switch (m_iEffectKind) {
    case 1:
        iBone = m_iRightHandBone;
        break;
    case 2:
    case 3:
        iBone = m_iLeftHandBone;
        break;
    default:
        return;
    }
    TVector4 vPosition;
    TMatrix44 oMatrix;
    GetModelRef(this)->GetBoneMatrix(iBone, oMatrix);
    vPosition = oMatrix.GetTranslation();
    m_pEffect->m_vPosition = vPosition;
}

void ACrocker::StopWandEffect()
{
    if (m_pEffect) {
        m_pEffect->StopEmitting(0, 1);
        m_pEffect = TNULL;
        m_iEffectKind = 0;
    }
}

void ACrocker::RestoreLife()
{
    ANTCharEntity *pChar = this;
    AddLife(pChar->m_iMaxHealth);
}

void ACrocker::FindStageValves(TINT *a_pCount, ANTWorldEntity **a_pEntities) const
{
    TString8 sName;
    TINT iStage = m_iStage;
    for (TINT i = 0; i < 4; ++i) {
        sName.Format("Stage%dvalve_0%d", iStage + 1, i + 1);
        TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), sName, TNULL);
        a_pEntities[i] = ANTWorldEntity::FindEntity(oName);
    }
    *a_pCount = 4;
}

void ACrocker::SetStageValves(TINT a_iUnk)
{
    ANTWorldEntity *apValves[4];
    TINT iCount;
    FindStageValves(&iCount, apValves);
    for (TINT i = 0; i < iCount; i++)
        ((APropCrockerValve *)apValves[i])->SetShielded(a_iUnk);
}

TBOOL ACrocker::HasReachedHeight() const { return m_vAimPoint.y <= m_fTargetHeight; }

TBOOL ACrocker::IsAtRechargePoint() const
{
    TVector4 vDiff;
    GetRechargePoint(vDiff);
    vDiff.Substract(m_vAimPoint);
    return vDiff.MagnitudeSq() < 0.3f;
}

// The position of this stage's recharge point ("Stage%drecharge").
void ACrocker::GetRechargePoint(TVector4 &a_rOut) const
{
    static TString8 s_strRechargeName;
    s_strRechargeName.Format("Stage%drecharge", m_iStage + 1);
    ANTWorldEntity *pEntity = ANTWorldEntity::FindEntity(
        TPString8::Create(TStringPools::GetTPString8Pool(), s_strRechargeName, TNULL));
    a_rOut = pEntity->m_vTranslation;
}

// Picks the strafe line whose plane is closest to all four players: for each
// line, the distance of every player from the line's plane plus a twentieth
// of its distance from the line's first point. Returns that point and the
// line's direction.
// Near miss (74 of 210 differ, register allocation): the original keeps
// avPlayers' address relative to avPoints inside the outer loop instead of in
// a register of its own, and only the high half of the table's address.
void ACrocker::PickStrafeLine(TVector4 &a_rOut1, TVector4 &a_rOut2)
{
    TVector4 avPoints[3];
    for (TINT i = 0; i < 3; i++) {
        TString8 sName;
        sName.Format("Stage%dstrafe_%.2d", m_iStage + 1, s_aStrafeLines[i].m_iPoint + 1);
        ANTWorldEntity *pEntity = ANTWorldEntity::FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), sName, TNULL));
        avPoints[i] = pEntity->m_vTranslation;
    }
    TVector4 avPlayers[4];
    for (TINT j = 0; j < 4; j++)
        avPlayers[j] = APlayerManager::ms_pSingleton->GetPlayer(j)->m_vTranslation;
    TFLOAT fBest = 0.0f;
    TVector4 vUp;
    vUp.Set(0.0f, 1.0f, 0.0f, 1.0f);
    TINT iBest = -1;
    for (TINT k = 0; k < 3; k++) {
        TVector4 vNormal;
        vNormal.CrossProduct(s_aStrafeLines[k].m_vDirection, vUp);
        vNormal.Normalise();
        TFLOAT fPlane = TVector4::DotProduct3(vNormal, avPoints[k]);
        TFLOAT fScore = 0.0f;
        for (TINT l = 0; l < 4; l++) {
            fScore += TMath::Abs(TVector4::DotProduct3(vNormal, avPlayers[l]) - fPlane);
            TVector4 vOffset = avPlayers[l] - avPoints[k];
            fScore += vOffset.Magnitude() * 0.05f;
        }
        if (fScore < fBest || iBest == -1) {
            iBest = k;
            fBest = fScore;
        }
    }
    a_rOut1 = avPoints[iBest];
    a_rOut2 = s_aStrafeLines[iBest].m_vDirection;
}

TBOOL ACrocker::IsAtStrafeEnd() const { return (m_vAimPoint - m_vStrafePoint).MagnitudeSq() < 0.3f; }

TBOOL ACrocker::IsStrafeDone() const { return m_fStrafeDistance >= 40.0f; }

void ACrocker::SetStageTime(TFLOAT a_fValue) { m_fStageTime = a_fValue; }

TBOOL ACrocker::IsStageTimeUp() const { return m_fStageTime <= 0.0f; }

// Fires a missile from the wand in a_iHand (0 or 1) along the strafe
// direction, curving it sideways.
void ACrocker::FireMissile(TINT a_iHand)
{
    TVector4 vPosition;
    TMatrix44 oMatrix;
    switch (a_iHand) {
    case 0:
        m_oWand560->GetBoneMatrix(m_iMissileBone, oMatrix);
        break;
    case 1:
        m_oWand55C->GetBoneMatrix(m_iMissileBone, oMatrix);
        break;
    }
    vPosition = oMatrix.GetTranslation();
    TVector4 vDirection = m_vStrafeDirection;
    vDirection.y = 1.6f;
    vDirection.Normalise();
    vDirection.Multiply(7.5f);
    AProjectileShotView *pShot = AProjectileManager::ms_pSingleton->Fire(0x1D, vPosition, vDirection);
    if (pShot) {
        TVector4 vVelocity;
        switch (a_iHand) {
        case 0:
            vVelocity.CrossProduct(TVector4(0.0f, 1.0f, 0.0f, 1.0f), vDirection);
            break;
        case 1:
            vVelocity.CrossProduct(TVector4(0.0f, -1.0f, 0.0f, 1.0f), vDirection);
            break;
        }
        vVelocity.Normalise();
        vVelocity.Multiply(3.0f);
        vVelocity.Add(m_vStrafeDirection * 13.0f * 0.3f);
        pShot->m_pBoss = (ANTWorldEntity *)this;
        SetVelocity(pShot, vVelocity);
    }
}

// Puts the strafe point 20 units below the stage's recharge point.
void ACrocker::MoveBelowRechargePoint()
{
    TVector4 vRecharge;
    GetRechargePoint(vRecharge);
    TVector4 vUp;
    switch (m_iStage) {
    case 0:
    case 1:
    case 2:
        vUp.Set(0.0f, 1.0f, 0.0f, 1.0f);
        break;
    }
    const TVector4 &rcRecharge = vRecharge;
    m_vAimPoint = rcRecharge - vUp * 20.0f;
}

AHoverOffset::AHoverOffset()
{
    m_fAngle1 = 0.0f;
    m_fAngle2 = 0.0f;
    m_fStrength = 0.0f;
    m_iHovering = 0;
}

void AHoverOffset::Update(TFLOAT a_fDeltaTime)
{
    switch (m_iHovering) {
    case 0:
        m_fStrength -= a_fDeltaTime;
        if (m_fStrength < 0.0f)
            m_fStrength = 0.0f;
        break;
    case 1:
        m_fStrength += a_fDeltaTime;
        if (m_fStrength > 1.0f)
            m_fStrength = 1.0f;
        break;
    }
    m_fAngle1 += a_fDeltaTime * g_fHoverSpeed1;
    TFLOAT fTwoPi = g_fPi * 2.0f;
    if (m_fAngle1 > fTwoPi)
        m_fAngle1 -= fTwoPi;
    m_fAngle2 += a_fDeltaTime * g_fHoverSpeed2;
    if (m_fAngle2 > fTwoPi)
        m_fAngle2 -= fTwoPi;
}

void AHoverOffset::GetOffset(TVector4 &a_rOut)
{
    sinf(m_fAngle1);
    a_rOut.x = 0.0f;
    a_rOut.y = sinf(m_fAngle2) * m_fStrength * 0.4f;
    a_rOut.z = 0.0f;
    a_rOut.w = 1.0f;
}

// Helpers built from the object's state flags.
void AHoverOffset::Start() { m_iHovering = 1; }

void AHoverOffset::Stop() { m_iHovering = 0; }

// Slot 6, as ACalamitous's: a scripted sequence takes (a_iStart != 0) or
// gives back control. Taking it saves the transform and which components
// were on in an ASSeqController slot and turns them off; giving it back
// restores them, and the transform unless actor a_iActor keeps its sequence
// position.
TBOOL ACrocker::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    if (a_iStart != 0) {
        if (FindComponent<AActorComponent>()->m_iEnabled == 0) {
            m_pActorSlot = ASSeqController::ms_pSingleton->TakeSlot();
            SetUnkB8Bit3(this, IsVisible());
            SetState(5, -1.0f);
            m_pActorSlot->m_oSavedTransform = GetTransform();
            SetVisible(1);
            m_iSeqAction = SEQACTION_NONE;
            TINT i = 0;
            T2SList<ANTEntityComponent>::Iterator end = &m_oComponentList.m_oRoot;
            for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next(); it != end; it++) {
                m_pActorSlot->m_oSavedComponents.SetBit(i, it->m_iEnabled);
                it->SetEnabled(0);
                i++;
            }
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
            GetAnim(this)->GetModelRef()->SetPositionAndDirection(m_vTranslation, GetFacing());
        }
        GetAnim(this)->KillAllAnimations();
        SetState(2, -1.0f);
        FindComponent<AActorComponent>()->SetEnabled(0);
        ASSeqController::ms_pSingleton->FreeSlot(m_pActorSlot);
        return TTRUE;
    }
    return TFALSE;
}

void ACrocker::MoveToWaypoint()
{
    TVector4 v;
    AAIBehaviour *pBehaviour = static_cast<ANTWorldEntity &>(*this).m_oComponents.m_pBehaviour;
    static_cast<ACrockerBehaviour *>(pBehaviour)->GetWaypointPosition(v);
    m_vAimPoint = v;
}

// Updates the recharge effect: it fades in over the first second, stays,
// fades out until 3.66 seconds and then stops. It follows the pelvis.
void ACrocker::UpdateRechargeEffect(TFLOAT a_fDeltaTime)
{
    if (m_oRecharge564 && (m_oRecharge564->m_iFlags & 1)) {
        // A direct (not virtual) call through a reference keeps the
        // member's address in a register, as the original does.
        ALinearPair &rFade = m_oRechargeFade;
        rFade.ALinearPair::Update(a_fDeltaTime);
        m_oRecharge564->SetFXMeshValues(rFade.m_fValue1, 0, rFade.m_fValue2, 0);
        m_fRechargeTime += a_fDeltaTime;
        TFLOAT fAlpha = 0.0f;
        if (m_fRechargeTime <= 1.0f)
            fAlpha = 1.0f - (1.0f - m_fRechargeTime);
        else if (m_fRechargeTime <= 3.0f)
            fAlpha = 1.0f;
        else if (m_fRechargeTime <= 3.66f)
            fAlpha = 1.0f - (m_fRechargeTime - 3.0f) * 1.5151513f;
        else
            m_oRecharge564->SetVisible(0);
        m_oRecharge564->SetOpacity(fAlpha);
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        GetModelRef(this)->GetBoneMatrix(m_iPelvisBone, oMatrix);
        m_oRecharge564->SetPosition(oMatrix.GetTranslation());
    }
}

// Keeps the two shield effects on the feet, blowing down along each foot.
// Near miss (4 of 190 differ): the original loads the 1.0f into f11, not f12.
void ACrocker::UpdateShieldEffects()
{
    if (m_pShieldEffectA) {
        TVector4 vDown;
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iRightFootBone, oMatrix);
        m_pShieldEffectA->m_vPosition = oMatrix.GetTranslation();
        vDown = oMatrix.AsBasisVector4(BASISVECTOR_UP);
        vDown.Negate3();
        vDown.w = 1.0f;
        m_pShieldEffectA->GetEmitter(g_strCrockerfootFire)->m_pData->m_vVelocity = vDown;
    }
    if (m_pShieldEffectB) {
        TVector4 vDown;
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iLeftFootBone, oMatrix);
        m_pShieldEffectB->m_vPosition = oMatrix.GetTranslation();
        vDown = oMatrix.AsBasisVector4(BASISVECTOR_UP);
        vDown.Negate3();
        vDown.w = 1.0f;
        m_pShieldEffectB->GetEmitter(g_strCrockerfootFire)->m_pData->m_vVelocity = vDown;
    }
}

TVector4 ACrocker::GetCentre()
{
    TVector4 v = m_vTranslation;
    v.y -= 3.0f;
    return v;
}

// Slot 7: a sequence's Goto command walks the boss towards the
// command's point at up to 3 units a second; it is done once the boss is
// within 0.1 of it on the ground plane.
TBOOL ACrocker::UpdateSeqCommand(TINT a_iType, void *a_pCommand, TFLOAT a_fDeltaTime)
{
    if (a_iType == ASSeq::COMMAND_GOTO) {
        const ASSeq::GotoCommand *pGoto = (const ASSeq::GotoCommand *)a_pCommand;
        TVector4 vMove(pGoto->m_fX, pGoto->m_fY, pGoto->m_fZ, 1.0f);
        ANTWorldEntity *pEntity = this;
        vMove.Multiply(-1.0f);
        vMove.x = -vMove.x;
        const TVector4 &rcPosition = pEntity->m_vTranslation;
        vMove -= rcPosition;
        if (vMove.MagnitudeSqXZ() < 0.010000001f) {
            m_iSeqAction = SEQACTION_NONE;
            return TTRUE;
        }
        vMove.ClampLength(a_fDeltaTime * 3.0f);
        vMove.Add(rcPosition);
        SetPosition(vMove);
        return TFALSE;
    }
    return ANTCharEntity::UpdateSeqCommand(a_iType, a_pCommand, a_fDeltaTime);
}

void ACrocker::SetHoverSound(TBOOL a_bOn)
{
    if (a_bOn == 1) {
        if (m_iSoundCue == -1)
            m_iSoundCue = ASoundManager::ms_pSingleton->PlayCue3D(0xA1, *(const TVector3 *)&static_cast<ANTWorldEntity &>(*this).m_vTranslation, -1.0f);
    } else if (m_iSoundCue != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSoundCue);
        m_iSoundCue = -1;
    }
}

// The end of a stage's cut scene: clears the players' teleports, resets the
// three spawners, moves the four players to the next stage's spawn points
// and moves the boss on to that stage.
// Near miss (register allocation): the original works out iStage + 2 once for
// the first spawn point and again, kept, for the other three.
static void StartNextStage(ACrocker *a_pBoss)
{
    TString8 sName;
    TINT iOldStage = a_pBoss->m_iStage;
    if (APlayerManager::ms_pSingleton->m_apPlayers[2]->m_pPossessedCharacter)
        APlayerManager::ms_pSingleton->m_apPlayers[2]->EndPossession();
    if (APlayerManager::ms_pSingleton->m_apPlayers[3]->m_pPossessedCharacter)
        APlayerManager::ms_pSingleton->m_apPlayers[3]->EndPossession();
    if (APlayerManager::ms_pSingleton->m_apPlayers[0]->m_pPossessedCharacter)
        APlayerManager::ms_pSingleton->m_apPlayers[0]->EndPossession();
    if (APlayerManager::ms_pSingleton->m_apPlayers[1]->m_pPossessedCharacter)
        APlayerManager::ms_pSingleton->m_apPlayers[1]->EndPossession();
    AEnemyManager::ms_pSingleton->RemoveAllOfType(0);
    AEnemyManager::ms_pSingleton->RemoveAllOfType(2);
    AEnemyManager::ms_pSingleton->RemoveAllOfType(1);
    g_pCameraController->m_iTeleported = 1;
    switch (a_pBoss->m_iStage) {
    case 0:
    case 1: {
        ANTWorldEntity *pSpawn;
        TINT iStage = a_pBoss->m_iStage;
        sName.Format("Stage%dbobspawn", iStage + 2);
        pSpawn = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), sName, TNULL));
        APlayerManager::ms_pSingleton->m_apPlayers[2]->SetPosition(pSpawn->m_vTranslation);
        sName.Format("Stage%ddannyspawn", iStage + 2);
        pSpawn = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), sName, TNULL));
        APlayerManager::ms_pSingleton->m_apPlayers[3]->SetPosition(pSpawn->m_vTranslation);
        sName.Format("Stage%djimmyspawn", iStage + 2);
        pSpawn = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), sName, TNULL));
        APlayerManager::ms_pSingleton->m_apPlayers[0]->SetPosition(pSpawn->m_vTranslation);
        sName.Format("Stage%dtimmyspawn", iStage + 2);
        pSpawn = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), sName, TNULL));
        APlayerManager::ms_pSingleton->m_apPlayers[1]->SetPosition(pSpawn->m_vTranslation);
        ((ACrockerBehaviour *)a_pBoss->m_oComponents.GetBehaviour())->SetStage(iStage + 1);
        a_pBoss->MoveToWaypoint();
        a_pBoss->RestoreLife();
        a_pBoss->m_iStage = iStage + 1;
        break;
    }
    }
    if (a_pBoss->m_iStage != iOldStage)
        SetPickerList(a_pBoss->m_pWaypointSearch, &a_pBoss->m_pWaypoints[a_pBoss->m_iStage]);
}

TFLOAT GetStageHeight(const ACrocker *a_pBoss)
{
    switch (a_pBoss->m_iStage) {
    case 2: return 11.5f;
    default: return 8.5f;
    }
}

ACrockerWaypoints::ACrockerWaypoints()
    : m_iInitialised(0)
{
}

ACrockerWaypoints::~ACrockerWaypoints()
{
    ResetPointList(this);
}

void InitPointList(ACrockerWaypoints *a_pRecord, const TCHAR *a_szName)
{
    if (a_pRecord->m_iInitialised == 0) {
        a_pRecord->m_iCount = 0;
        FillPointList(a_pRecord, a_szName);
        a_pRecord->m_iInitialised = 1;
    }
}

void ResetPointList(ACrockerWaypoints *a_pRecord)
{
    if (a_pRecord->m_iInitialised)
        a_pRecord->m_iInitialised = 0;
}

TINT GetNumPoints(const ACrockerWaypoints *a_pRecord) { return a_pRecord->m_iCount; }

TVector4 *GetPoint(ACrockerWaypoints *a_pList, TINT a_iIndex)
{
    return &a_pList->m_avPositions[a_iIndex];
}

// Reads the positions of the entities a_szFormat names (with 1, 2, ...)
// until one is missing.
void FillPointList(ACrockerWaypoints *a_pRecord, const TCHAR *a_szFormat)
{
    a_pRecord->m_iCount = 0;
    TString8 sName;
    for (TINT i = 0;; i++) {
        sName.Format(a_szFormat, i + 1);
        TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), sName, TNULL);
        ANTWorldEntity *pEntity = TNULL;
        if (oName.GetString8().Length() != 0) {
            ANTWorldEntity *pFound = ANTWorldEntity::FindEntity(oName);
            if (pFound)
                pEntity = pFound;
        }
        if (!pEntity)
            break;
        pEntity->GetPosition(a_pRecord->m_avPositions[a_pRecord->m_iCount++]);
    }
}

AWaypointSearch::AWaypointSearch()
    : m_pWaypoints(TNULL), m_pTest(TNULL)
{
}

void SetPickerList(AWaypointSearch *a_pRecord, ACrockerWaypoints *a_pValue) { a_pRecord->m_pWaypoints = a_pValue; }

void SetPickerTest(AWaypointSearch *a_pRecord, AWaypointTest *a_pValue) { a_pRecord->m_pTest = a_pValue; }

void ResetPicker(AWaypointSearch *a_pRecord)
{
    FillIndexList(&a_pRecord->m_oIndices, 0, GetNumPoints(a_pRecord->m_pWaypoints));
}

// Takes random waypoints out of the list until one passes the record's test
// and returns its position; TFALSE once the list is empty.
TBOOL PickRandomPoint(AWaypointSearch *a_pRecord, TVector4 &a_rOut)
{
    AWaypointIndexList *pList = &a_pRecord->m_oIndices;
    for (;;) {
        if (!GetIndexCount(pList))
            return TFALSE;
        TINT iPick = ARandom::GetSingleton()->m_oRandom.GetInt(GetIndexCount(pList));
        TINT iIndex = GetIndex(pList, iPick);
        RemoveIndex(pList, iPick);
        if (a_pRecord->m_pTest && a_pRecord->m_pTest->IsPositionAllowed(*GetPoint(a_pRecord->m_pWaypoints, iIndex))) {
            a_rOut = *GetPoint(a_pRecord->m_pWaypoints, iIndex);
            return TTRUE;
        }
    }
}

AStrafePointTest::AStrafePointTest(const TVector4 &a_r1, const TVector4 &a_r2, const TVector4 &a_r3)
{
    m_vStart = a_r1;
    m_vEnd = a_r2;
    m_vHalfSize = a_r3;
}

// Accepts a position unless the vertical plane through m_vUnk10 and it
// separates m_vUnk10 from m_vUnk20 by more than the box m_vUnk30 allows.
TBOOL AStrafePointTest::IsPositionAllowed(const TVector4 &a_rcPosition)
{
    TVector4 vDiff = a_rcPosition - m_vStart;
    TVector4 vNormal;
    vNormal.CrossProduct(vDiff, TVector4::VEC_POSY);
    vNormal.Normalise();
    TFLOAT fStart = m_vStart.DotProduct3(vNormal);
    TVector4 vSide;
    vSide.CrossProduct(vNormal, TVector4::VEC_POSY);
    TFLOAT fSideStart = vSide.DotProduct3(m_vStart);
    TFLOAT fSideEnd = vSide.DotProduct3(a_rcPosition);
    TVector4 vAbs;
    vAbs.Abs4(vNormal);
    TFLOAT fExtent = vAbs.DotProduct3(m_vHalfSize);
    if (TMath::Abs(vNormal.DotProduct3(m_vEnd) - fStart) > fExtent)
        return TTRUE;
    vAbs.Abs4(vSide);
    fExtent = TMath::Abs(vAbs.DotProduct3(m_vHalfSize));
    TFLOAT fToStart = vSide.DotProduct3(m_vEnd) - fSideStart;
    if (TMath::Abs(fToStart) > fExtent)
        return TTRUE;
    TFLOAT fToEnd = vSide.DotProduct3(m_vEnd) - fSideEnd;
    if (TMath::Abs(fToEnd) > fExtent)
        return TTRUE;
    return fToStart * fToEnd > 0.0f;
}

// ---- the state that plays the stage's cut scene --------------------------

ACrockerCutSceneState::ACrockerCutSceneState(ACrocker *a_pBoss)
{
    m_pBoss = a_pBoss;
}

ACrockerCutSceneState::~ACrockerCutSceneState() {}

void ACrockerCutSceneState::OnFadeOutDone()
{
    StartNextStage(m_pBoss);
}

void ACrockerCutSceneState::OnFadeInStart()
{
    for (TINT i = 0; i < 4; ++i)
        ASpawnRingManager::ms_pSingleton->Spawn(APlayerManager::ms_pSingleton->GetPlayer(i));
}

void ACrockerCutSceneState::OnInsertion()
{
    TINT i = 0;
    AFadeTransitionState::OnInsertion();
    for (; i < 4; ++i)
        ASpawnRingManager::ms_pSingleton->Spawn(APlayerManager::ms_pSingleton->GetPlayer(i));
}

TBOOL ACrockerCutSceneState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = AFadeTransitionState::OnUpdate(a_fDeltaTime);
    g_oTheApp.m_pParticles->AddTime(a_fDeltaTime);
    ASpawnRingManager::ms_pSingleton->Update(a_fDeltaTime);
    return bResult;
}

AWaypointIndexList::AWaypointIndexList() { SetCount(0); }

void FillIndexList(AWaypointIndexList *a_pList, TINT a_iFirst, TINT a_iLast)
{
    for (TINT i = 0; i < a_iLast - a_iFirst; ++i)
        *a_pList->At(i) = a_iFirst + i;
    a_pList->SetCount(a_iLast - a_iFirst);
}

TINT GetIndexCount(const AWaypointIndexList *a_pList) { return a_pList->Count(); }

TINT GetIndex(const AWaypointIndexList *a_pList, TINT a_iIndex) { return *a_pList->At(a_iIndex); }

void RemoveIndex(AWaypointIndexList *a_pList, TINT a_iIndex)
{
    *a_pList->At(a_iIndex) = *a_pList->At(a_pList->Count() - 1);
    a_pList->SetCount(a_pList->Count() - 1);
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT ACrocker_StrippedConstant()
{
    return -1.0f;
}
