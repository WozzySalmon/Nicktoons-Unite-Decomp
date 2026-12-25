// Unit 0x7F106104-0x7F109C5C: APlankton (include/game/APlankton.h).
#include <new>
#include "game/APlankton.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/ATimmyWeapon.h"
#include "game/AWeaponGhostFist.h"
#include "game/ASoundManager.h"
#include "game/ASSeq.h"
#include "game/ACameraController.h"
#include "game/AAnimatableObject.h"
#include "game/AAIPathFinder.h"
#include "game/APlanktonBehaviour.h"
#include "game/APlanktonSchedule.h"
// Nothing here uses it, but its two HAL names follow the "[ERROR]" text in
// the original's .rodata.
#include "toshi/TTextureFactory.h"
#include "game/APropBomb.h"
#include "game/AAISteer.h"
#include "game/APlayerEntity.h"
#include "game/AGameplayData.h"
#include "game/AProjectilePlanktonPulseGrenade.h"
#include "game/ASSeqController.h"
#include "game/ASSeqState.h"
#include "game/AApplication.h"
#include "game/AModelInstance.h"
#include "game/TModelSceneObjectView.h"
#include "game/ANamedAnimationSet.h"
#include "game/ARandom.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ASpawnedEnemyView.h"
#include "game/AEnemyManager.h"
#include "game/ABossData.h"
#include "game/ACamera.h"
#include "game/APlayerManager.h"
#include "game/AShadowManagerView.h"
#include "game/AVoiceData.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "game/AProjectileManager.h"
#include "toshi/TMath.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"

TPString8Static s_strPlankton = "plankton";
TPString8Static s_strPlanktonIdleLp = "idle_lp";
TPString8Static s_strPlanktonDashIn = "dash_in";
TPString8Static s_strPlanktonDashCharge = "dash_charge";
TPString8Static s_strPlanktonDash = "dash";
TPString8Static s_strPlanktonDashOut = "dash_out";
TPString8Static s_strPlanktonStunnedLoop = "stunned_loop";
TPString8Static s_strPlanktonStunnedIn = "stunned_in";
TPString8Static s_strPlanktonStunnedOut = "stunned_out";
TPString8Static s_strPlanktonStunnedFlinch = "stunned_flinch";
TPString8Static s_strPlanktonClaws = "claws";
TPString8Static s_strPlanktonBlock = "block";
TPString8Static s_strPlanktonSlam = "slam";
TPString8Static s_strPlanktonSlamLand = "slamland";
TPString8Static s_strPlanktonFastMissile = "fastmissile";
TPString8Static s_strPlanktonSlowMissile = "slowmissile";
TPString8Static s_strPlanktonSummon = "summon";
TPString8Static s_strPlanktonFlee = "flee";
TPString8Static s_strPlanktonFleeUp = "fleeup";
TPString8Static s_strPlanktonFleeDown = "fleedown";
TPString8Static s_strPlanktonFleeLand = "fleeland";
TPString8Static s_strPlanktonTurnLeft = "turnleft";
TPString8Static s_strPlanktonTurnRight = "turnright";
TPString8Static s_strPlanktonLaserBeam = "laserbeam";
TPString8Static s_strPlanktonLaserPulseCharge = "laserpulsecharge";
TPString8Static s_strPlanktonLaserPulse = "laserpulse";
TPString8Static s_strPlanktonBubbleBlow = "bubbleblow";
TPString8Static s_strL8CS2 = "L8_CS2";

TDEFINE_CLASS(APlankton, AEnemyBoss, 0x10000, 16);

extern AGameStateController *g_pGameStateController __asm__("_t10TSingleton1Z20AGameStateController.ms_pSingleton");
extern const TFLOAT g_fHalfPi __asm__("g_fHalfPi");
extern TPString8 g_strFleabotbossDustJumpdown __asm__("g_strFleabotbossDustJumpdown");
extern TPString8 g_strFleabotbossDustJumpup __asm__("g_strFleabotbossDustJumpup");
extern TPString8 g_strHarvesterCraterBubbles __asm__("g_strHarvesterCraterBubbles");
extern TFLOAT g_fPlanktonBeamCos __asm__("g_fPlanktonBeamCos");
extern TINT g_iPlanktonBeamCosReady __asm__("g_iPlanktonBeamCosReady");
extern const TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");
extern void *g_pPlanktonDebug __asm__("g_pPlanktonDebug");

static inline TRef<AModelInstance> GetModelRef(ANTWorldEntityAnimated *a_pEntity)
{
    return a_pEntity->m_pAnimatable->GetModelRef();
}

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

static inline TINT GetBone(AModelInstance *a_pModel, const TCHAR *a_szName)
{
    TString8 sName(a_szName, TNULL);
    return a_pModel->GetBone(sName);
}

APlankton::APlankton()
    : AEnemyBoss(s_strPlankton.m_oString)
    , m_iMoveState(0)
    , m_iMaxMinions(6)
    , m_iMinionsToSpawn(0)
    , m_iMinionsStarted(0)
    , m_iSpawningMinions(0)
    , m_iNextSpawnPoint(0)
    , m_iDashToTarget(1)
    , m_iDashToCentre(1)
    , m_iBombStuck(0)
    , m_fMoveDelay(ABossData::ms_pSingleton->m_pTuning->m_fPlanktonWaitTime)
    , m_iMoveCount(0)
    , m_vDestination(TVector4::VEC_ZERO)
    , m_v4D0(TVector4::VEC_ZERO)
    , m_pAlarmLight(TNULL)
    , m_iAlarmOn(0)
    , m_fGrenadeDelay(0.0f)
    , m_fGrenadeTime(0.0f)
    , m_iNextGrenade(0)
    , m_vBeamDirection(TVector4::VEC_ZERO)
    , m_fBeamTurnDelay(1.3f)
    , m_pStuckBomb(TNULL)
    , m_fBeamCharge(1.0f)
    , m_fMinionTime(0.01f)
    , m_iMinionCount(1)
{
    ANTCharEntity *pChar = this;
    pChar->ANTWorldEntityAnimated::SetVisible(1);
    pChar->CreateBaseComponents();
    pChar->CreateAIComponents();
    pChar->ResetComponents();
    pChar->SetPlayerControlled(0);
    pChar->ANTCharEntity::SetHalfSize(TVector4(1.4f, 1.0f, 1.4f, 1.0f));
    pChar->FindComponent<AAIPathFinder>()->m_iMoveMask = 4;
    pChar->m_fSpeed = 5.5f;
    pChar->m_fMoveSpeed = 5.5f;
    TINT iHealth = ABossData::ms_pSingleton->m_piHealth[4];
    pChar->m_iMaxHealth = iHealth;
    m_iHealth = iHealth;
    AShadowManagerView::ms_pSingleton->AddShadow(pChar, 5.0f);
    SetHudElement((AHarvesterWalkBar *)new APlanktonWalkBar(pChar));
    m_iLeftHandBone = GetModelRef(this)->GetBone(TString8("ch_l_locator"));
    m_iRightHandBone = GetModelRef(this)->GetBone(TString8("ch_r_locator"));
    m_iLeftEyeBone = GetModelRef(this)->GetBone(TString8("ch_l_eye"));
    m_iRightEyeBone = GetModelRef(this)->GetBone(TString8("ch_r_eye"));
    m_aiMouthBones[0] = GetModelRef(this)->GetBone(TString8("mouthl"));
    m_aiMouthBones[1] = GetModelRef(this)->GetBone(TString8("mouthr"));
    m_pDizzyStars = new ADizzyStars(pChar, 1.8f);
    for (TINT i = 0; i < 4; i++)
        m_apGrenades[i] = TNULL;
    for (TINT i = 0; i < 2; i++) {
        m_aBeams[i].Create(1, 0.1f, 1.2f, 0.1f);
        m_aBeams[i].SetOwner(pChar);
    }
    for (TINT i = 0; i < 2; i++)
        m_apBubbles[i] = TNULL;
    Reset(1);
    m_oComponents.m_pMotor->SetEnabled(0);
    CreateVoice();
    SetBossIdleCue(0x260);
    SetIdleSound(AVoiceData::ms_pSingleton->m_pPlankton->m_iIdleChance, AVoiceData::ms_pSingleton->m_pPlankton->m_fMinIdleDelay,
                AVoiceData::ms_pSingleton->m_pPlankton->m_fMaxIdleDelay);
    TModel *pModel;
    {
        TRef<AModelInstance> oRef(GetModelRef(this));
        pModel = oRef->m_pSceneObject->m_pModelInstance->m_pModel;
    }
    // Doubles the radius the model is culled with.
    TModelLOD &rLOD = pModel->m_LODs[0];
    rLOD.m_BoundingSphere.m_fRadius *= 2.0f;
    pModel->m_fUnk0C *= 2.0f;
}

// Slot 35: limits the minions to half the spawn count each, and finds the
// floor points, the centre and the alarm light by name.
void APlankton::PostCreate()
{
    TString8 oName((T2Allocator *)TNULL);
    ANTWorldEntity *pPoint;
    AEnemyManager::ms_pSingleton->CreateEnemies(4, m_iMaxMinions / 2);
    AEnemyManager::ms_pSingleton->CreateEnemies(5, m_iMaxMinions / 2);
    for (TINT i = 0; i < 6; i++) {
        oName.Format("floorway0%d", i + 1);
        pPoint = ANTWorldEntity::FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        m_aFloorways[i].m_vPosition = pPoint->m_vTranslation;
        m_aFloorways[i].m_vPosition.w = 1.0f;
    }
    pPoint = ANTWorldEntity::FindEntity(
        TPString8::Create(TStringPools::GetTPString8Pool(), "centreway", (TBOOL *)TNULL));
    m_v4D0 = pPoint->m_vTranslation;
    m_vDestination = m_v4D0;
    m_pAlarmLight = ANTWorldEntity::FindEntity(
        TPString8::Create(TStringPools::GetTPString8Pool(), "alarmlight01", (TBOOL *)TNULL));
}

void APlankton::PreRenderUpdate()
{
    ANTCharEntity::PreRenderUpdate();
    for (TINT i = 0; i < 2; i++) {
        if (m_aBeams[i].IsRunning())
            m_aBeams[i].UpdateBillboards();
    }
}

APlankton::~APlankton()
{
    delete m_pDizzyStars;
    for (TINT i = 0; i < 2; i++) {
        if (m_apBubbles[i]) {
            m_apBubbles[i]->Kill();
            m_apBubbles[i] = TNULL;
        }
    }
}

void APlankton::StopBeams()
{
    for (TINT i = 0; i < 4; i++) {
        if (m_apGrenades[i]) {
            m_apGrenades[i]->Finish();
            m_apGrenades[i] = TNULL;
        }
    }
}

// Slot 25: entering a state. The time is not used; the base always gets -1.
// The position is read through the ANTCharEntity pointer (so this + 0x10 is
// set up at entry), while case 0x16's virtual call goes through this.
void APlankton::SetState(TINT a_iState, TFLOAT a_fTime)
{
    ANTCharEntity *pChar = this;
    const TVector4 &rcPosition = pChar->m_vTranslation;
    TVector4 vPosition = rcPosition;
    switch (a_iState) {
    case 0:
    case 1:
        AEnemy::SetState(2, -1.0f);
        break;
    case 0x78: {
        for (TINT i = 0; i < 2; i++) {
            if (m_apBubbles[i]) {
                m_apBubbles[i]->StopEmitting(0, 1);
                m_apBubbles[i] = TNULL;
            }
        }
        TVector4 vAhead = m_oComponents.m_pMotor->GetFacing();
        vAhead.NormaliseXZ();
        vAhead.Multiply(10.0f);
        const TVector4 &rcStart = m_vTranslation;
        TVector4 vDestination = rcStart;
        vDestination.Add(vAhead);
        m_vDestination = vDestination;
        m_iDashToCentre = 1;
        m_iMoveCount++;
        break;
    }
    case 0x79:
        m_vDestination = m_aFloorways[0].m_vPosition;
        break;
    case 0x16:
        SetPosition(m_vDestination);
        break;
    case 0x1D:
        for (TINT i = 0; i < 2; i++) {
            if (m_apBubbles[i]) {
                m_apBubbles[i]->StopEmitting(0, 1);
                m_apBubbles[i] = TNULL;
            }
        }
        break;
    case 0x1F:
        SetStunEffect(1);
        break;
    case 0x20:
        SetStunEffect(0);
        break;
    case 0x14:
    case 0x74:
        AParticleManager::ms_pSingleton->StartEffect(g_strFleabotbossDustJumpup, rcPosition, TVector4::VEC_NEGY, TTRUE);
        break;
    case 0x75:
        StopBeams();
        if (m_iMoveState == 1 && m_iMoveCount > 0)
            m_vDestination = m_aFloorways[ARandom::GetSingleton()->m_oRandom.GetInt(6)].m_vPosition;
        break;
    case 0x67:
        m_iDashToTarget = 1;
        m_iMoveCount++;
        break;
    }
    AEnemy::SetState(a_iState, -1.0f);
}

TINT APlankton::ChooseDestination()
{
    switch (m_iMoveState) {
    case 0:
        m_vDestination = m_v4D0;
        if (TVector4::DistanceSq(m_vTranslation, m_vDestination) > 0.25f) {
            m_fMoveDelay = ABossData::ms_pSingleton->m_pTuning->m_fPlanktonWaitTime;
            if (ASSeqController::ms_pSingleton->IsPlaying() == 0)
                SayMaybe(0x264, AVoiceData::ms_pSingleton->m_pPlankton->m_iSayChance3);
            return 1;
        }
        break;
    case 1:
        if (m_iDashToTarget) {
            m_vDestination = m_aFloorways[ARandom::GetSingleton()->m_oRandom.GetInt(6)].m_vPosition;
            m_iDashToTarget = 0;
            return 1;
        }
        break;
    case 2:
        if (m_iDashToCentre) {
            m_vDestination = m_aFloorways[0].m_vPosition;
            if (TVector4::DistanceSq(m_vTranslation, m_vDestination) > 0.25f) {
                m_iDashToCentre = 0;
                return 1;
            }
        }
        break;
    }
    return 0;
}

TFLOAT APlankton::GetChargeTime()
{
    TFLOAT fA = (TFLOAT)m_iHealth;
    TFLOAT fB = (TFLOAT)m_iMaxHealth * 0.5f;
    if (fA >= fB)
        return ABossData::ms_pSingleton->m_pTuning->m_fPlanktonChargeTime1;
    return ABossData::ms_pSingleton->m_pTuning->m_fPlanktonChargeTime2;
}

TFLOAT APlankton::GetMinionTime() const
{
    return ABossData::ms_pSingleton->m_pTuning->m_fPlanktonMinionTime;
}

void APlankton::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (IsKnockedDown()) {
        AEnemy::HandleMessage(a_pUnk, a_iUnk, a_pOut);
        PlayLoopingAnimation(s_strPlanktonStunnedFlinch.m_oString);
    }
}

// In state 0x77 a bomb that touches the boss sticks to it.
void APlankton::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (GetState() == 0x77 && a_rObject.IsA(&APropBomb::ms_oClass)) {
        m_pStuckBomb = static_cast<APropBomb *>(&a_rObject);
        m_pStuckBomb->SetPosition(m_vTranslation);
        m_pStuckBomb->m_iFuseKind = 1;
        KnockBack(a_rObject, a_pUnk);
        m_iBombStuck = 1;
    }
}

// Plays the animation for a new state.
void APlankton::PlayStateAnimation(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x14:
    case 0x16:
        break;
    case 2:
        PlayLoopingAnimation(ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0 ? s_strPlanktonTurnLeft.m_oString
                                                                      : s_strPlanktonTurnRight.m_oString);
        break;
    case 0x76:
        PlayLoopingAnimation(s_strPlanktonDashIn.m_oString);
        break;
    case 0x77:
        PlayLoopingAnimation(s_strPlanktonDashCharge.m_oString);
        break;
    case 0x78:
        PlayLoopingAnimation(s_strPlanktonDash.m_oString);
        break;
    case 0x79:
        PlayLoopingAnimation(s_strPlanktonDashOut.m_oString);
        break;
    case 0x1D:
        PlayLoopingAnimation(s_strPlanktonStunnedIn.m_oString);
        break;
    case 0x1F:
        PlayLoopingAnimation(s_strPlanktonStunnedLoop.m_oString);
        break;
    case 0x1E:
        PlayLoopingAnimation(s_strPlanktonStunnedFlinch.m_oString);
        break;
    case 0x20:
        PlayLoopingAnimation(s_strPlanktonStunnedOut.m_oString);
        break;
    case 0x74:
        PlayLoopingAnimation(s_strPlanktonSlam.m_oString);
        break;
    case 0x67:
        PlayLoopingAnimation(s_strPlanktonFastMissile.m_oString);
        break;
    case 0x68:
        PlayLoopingAnimation(s_strPlanktonSlowMissile.m_oString);
        break;
    case 0x4E:
        PlayLoopingAnimation(s_strPlanktonSummon.m_oString);
        break;
    case 0x75:
        PlayLoopingAnimation(s_strPlanktonFlee.m_oString);
        break;
    default:
        AEnemy::PlayStateAnimation(a_iUnk);
        break;
    }
}

void APlankton::SetMatrix(const TMatrix44 &a_rcTransform)
{
    ANTCharEntity::SetMatrix(a_rcTransform);
}

void APlankton::SetPosition(const TVector4 &a_rcPosition)
{
    ANTCharEntity::SetPosition(a_rcPosition);
}

// Slot 180: a hit from a_pPosition pushes the boss away along the ground
// (unless it is in state 0x1F) and tells the schedule (0x8E).
TINT APlankton::KnockBack(TObject &a_rObject, TVector4 *a_pPosition)
{
    if (GetState() == 0x1F)
        return 0;
    const TVector4 &rcPosition = m_vTranslation;
    TVector4 vAway = rcPosition - *a_pPosition;
    TVector4 vPush = vAway;
    vPush.y = 0.0f;
    vPush.Normalise();
    vPush.Multiply(AGameplayData::ms_pSingleton->m_pKnockbackDistances->m_fKind1 / AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind1);
    m_oComponents.m_pMotor->Push(vPush, AGameplayData::ms_pSingleton->m_pKnockbackTimes->m_fKind1, -15.0f);
    m_oComponents.m_pMotor->SetSteeringEnabled(1);
    FindComponent<APlanktonSchedule>()->StartSchedule(0x8E);
    return 1;
}


// The movement state machine: 0 waits at the centre, then dashes (2 once
// health is at least half, otherwise 1); 1 and 2 go back after three dashes.
TINT APlankton::UpdateMoveState()
{
    switch (m_iMoveState) {
    case 0:
        if (m_fMoveDelay < 0.0f) {
            TFLOAT fHealth = (TFLOAT)m_iHealth;
            TFLOAT fHalf = (TFLOAT)m_iMaxHealth * 0.5f;
            m_iMoveState = (fHealth < fHalf) ? 1 : 2;
            m_iMinionsStarted = 0;
        }
        break;
    case 1:
        if (m_iMoveCount > 3) {
            m_iMoveState = 2;
            m_iMoveCount = 0;
            m_iDashToTarget = 1;
        }
        break;
    case 2:
        if (m_iMoveCount > 3 || m_iBombStuck == 1) {
            m_iMoveState = 0;
            m_iMoveCount = 0;
            m_iBombStuck = 0;
            m_iDashToCentre = 1;
        }
        break;
    }
    return m_iMoveState;
}

// Slot 11: the per-frame update (skipped while a cutscene runs).
void APlankton::Tick(TFLOAT a_fDeltaTime)
{
    AEnemyBoss::Tick(a_fDeltaTime);
    if (ASSeqController::ms_pSingleton->IsPlaying() == 1)
        return;
    if (g_pPlanktonDebug)
        Unk7F1080C8();
    m_fMoveDelay -= a_fDeltaTime;
    for (TINT i = 0; i < 2; i++)
        m_aShockwaves[i].Update(a_fDeltaTime);
    UpdateWaveScroll(a_fDeltaTime);
    switch (GetState()) {
    case 0x16: {
        // Turn towards the behaviour's target, or the first floor point.
        ANTWorldEntity *pTarget = (ANTWorldEntity *)((APlanktonBehaviour *)m_oComponents.GetBehaviour())->GetSelectedEnemy();
        TVector4 vDirection;
        if (pTarget) {
            const TVector4 &rcPosition = m_vTranslation;
            vDirection = pTarget->m_vTranslation - rcPosition;
        } else {
            const TVector4 &rcPosition = m_vTranslation;
            vDirection = m_aFloorways[0].m_vPosition - rcPosition;
        }
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vDirection);
        break;
    }
    case 0x78:
        if (MoveToDestination(a_fDeltaTime))
            AParticleManager::ms_pSingleton->StartEffect(g_strFleabotbossDustJumpdown, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
        break;
    case 0x68:
        m_fGrenadeDelay -= a_fDeltaTime;
        if (m_fGrenadeDelay > 0.0f)
            UpdateGrenadeThrow(a_fDeltaTime);
        break;
    case 0x67: {
        // The beams: their ends swing around the boss while they last.
        TVector4 avStarts[2];
        TMatrix44 aMatrices[2];
        TINT aiEyes[2] = { m_iLeftEyeBone, m_iRightEyeBone };
        for (TINT i = 0; i < 2; i++) {
            if (m_aBeams[i].IsRunning()) {
                m_fBeamTurnDelay -= a_fDeltaTime;
                if (m_fBeamTurnDelay <= 0.0f)
                    m_vBeamDirection.RotateY(a_fDeltaTime * 0.7f);
                const TVector4 &rcPosition = m_vTranslation;
                TVector4 vEnd(rcPosition);
                vEnd += m_vBeamDirection;
                m_aBeams[i].SetEnd(vEnd);
                GetModelRef(this)->GetBoneMatrix(aiEyes[i], aMatrices[i]);
                avStarts[i] = aMatrices[i].GetTranslation();
                m_aBeams[i].Update(avStarts[i], a_fDeltaTime);
            } else {
                m_fBeamTurnDelay = 1.3f;
            }
        }
        break;
    }
    case 0x1D:
        m_fBeamCharge -= a_fDeltaTime * 0.5f;
        TMath::Clip(m_fBeamCharge, 0.0f, 1.0f);
        break;
    case 0x20:
        m_fBeamCharge += a_fDeltaTime * 0.5f;
        TMath::Clip(m_fBeamCharge, 0.0f, 1.0f);
        break;
    }
    if (m_iSpawningMinions)
        UpdateMinionSpawning(a_fDeltaTime);
    if (m_iMoveState == 0 && !ASSeqController::ms_pSingleton->IsPlaying())
        SayMaybe(0x262, AVoiceData::ms_pSingleton->m_pPlankton->m_iSayChance1);
}

void APlankton::Unk7F1080C8() {}

// Per-frame effects by state: bubbles from both mouth corners (0x77), the
// stuck bomb (0x1D) and the beam (0x78).
// Near miss (99 vs 101 instructions): the original copies the entity
// pointer into a second register in every case and indexes both arrays
// with one offset register.
void APlankton::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    switch (GetState()) {
    case 0x78:
        FireBeam();
        break;
    case 0x1D:
        if (m_pStuckBomb)
            m_pStuckBomb->Hide();
        break;
    case 0x77:
        for (TINT i = 0; i < 2; i++) {
            if (!m_apBubbles[i]) {
                TMatrix44 oMatrix;
                GetAnimatable()->GetModelRef()->GetBoneMatrix(m_aiMouthBones[i], oMatrix);
                m_apBubbles[i] = AParticleManager::ms_pSingleton->StartEffect(g_strHarvesterCraterBubbles, oMatrix.GetTranslation(),
                                                                         TVector4::VEC_NEGY, TTRUE);
            }
        }
        break;
    }
    ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
}

// Moves towards the destination; on arrival snaps onto it. Returns whether
// the boss has arrived.
TINT APlankton::MoveToDestination(TFLOAT a_fDeltaTime)
{
    const TVector4 &rcPosition = m_vTranslation;
    TVector4 vStep = m_vDestination;
    vStep -= rcPosition;
    vStep.ClampLength(a_fDeltaTime * 30.0f);
    vStep.Add(rcPosition);
    SetPosition(vStep);
    TINT iArrived = HasArrived();
    if (iArrived)
        SetPosition(m_vDestination);
    return iArrived;
}

TINT APlankton::HasArrived()
{
    return TVector4::DistanceSq(m_vTranslation, m_vDestination) <= 0.25f;
}

void APlankton::Reset(TINT a_iUnk)
{
    AEnemyBoss::Reset(a_iUnk);
    FindComponent<APlanktonSchedule>()->StartSchedule(0x8D);
}

// Slot 46 (defeat): keep the model's forward axis (reversed), drop the
// grenades and start the "L8_CS2" cutscene unless it is already running.
void APlankton::OnDeath()
{
    TVector4 vForward;
    TMatrix44 oMatrix;
    m_pAnimatable->GetModelRef()->GetMatrix(oMatrix);
    vForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vForward.Multiply(-1.0f);
    m_vKnockDirection = vForward;
    StopBeams();
    if (!ASSeqController::ms_pSingleton->FindScript(((const TString8 *)s_strL8CS2.m_oString)->m_pBuffer)->m_bWasPlayed)
        AGameStateController::ms_pSingleton->PushState(new ASSeqState(*(const TString8 *)s_strL8CS2.m_oString, 1));
}

// Animation frame events.
void APlankton::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = (AAnimationBreakpointFrame *)a_pUnk;
    if (!((TObject *)a_pUnk)->IsExactly(&AAnimationBreakpointFrame::ms_oClass))
        return;
    if (pFrame->m_strName == s_strPlanktonSlamLand.m_oString) {
        ACameraController::ms_pSingleton->AddShake(2, 0.1f, 0.4f);
        OnSlamLanded();
    } else if (pFrame->m_strName == s_strPlanktonSummon.m_oString) {
        StartMinions();
    } else if (pFrame->m_strName == s_strPlanktonLaserBeam.m_oString) {
        StartEyeBeams();
    } else if (pFrame->m_strName == s_strPlanktonLaserPulseCharge.m_oString) {
        FirePulseGrenades();
    } else if (pFrame->m_strName == s_strPlanktonLaserPulse.m_oString) {
        ResetGrenadeThrow();
    } else if (pFrame->m_strName == s_strPlanktonFleeUp.m_oString) {
        SetState(0x14, -1.0f);
    } else if (pFrame->m_strName == s_strPlanktonFleeDown.m_oString) {
        SetState(0x16, -1.0f);
        if (!ASSeqController::ms_pSingleton->IsPlaying())
            SayMaybe(0x261, AVoiceData::ms_pSingleton->m_pPlankton->m_iSayChance2);
    } else if (pFrame->m_strName == s_strPlanktonFleeLand.m_oString) {
        ACameraController::ms_pSingleton->AddShake(2, 0.1f, 0.4f);
        AParticleManager::ms_pSingleton->StartEffect(g_strFleabotbossDustJumpup, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
        if (m_iMoveState == 2)
            OnSlamLanded();
    } else if (pFrame->m_strName == s_strPlanktonBubbleBlow.m_oString) {
        if (m_pStuckBomb) {
            m_pStuckBomb->StartExplosion();
            m_pStuckBomb = TNULL;
        }
    }
}

// Slam landing: a dust burst under the boss and a shockwave ring in the
// first free slot.
void APlankton::OnSlamLanded()
{
    ANTCharEntity *pChar = this;
    AParticleManager::ms_pSingleton->StartEffect(g_strFleabotbossDustJumpdown, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
    for (TINT i = 0; i < 2; i++) {
        if (!m_aShockwaves[i].IsActive()) {
            m_aShockwaves[i].Start(m_vTranslation, pChar->m_pCollision, pChar);
            break;
        }
    }
}

// Starts a beam from each eye that has none: it runs from the eye to a
// point ahead of the boss, along its movement turned a little.
void APlankton::StartEyeBeams()
{
    TMatrix44 aMatrices[2];
    TINT aiEyes[2] = { m_iLeftEyeBone, m_iRightEyeBone };
    TINT i = 0;
    ANTCharEntity *pChar = this;
    for (; i < 2 && !m_aBeams[i].IsRunning(); i++) {
        pChar->m_pAnimatable->GetModelRef()->GetBoneMatrix(aiEyes[i], aMatrices[i]);
        TVector4 vStart = aMatrices[i].GetTranslation();
        m_vBeamDirection = m_oComponents.m_pMotor->GetFacing();
        m_vBeamDirection.Normalise();
        m_vBeamDirection.RotateY(g_fHalfPi * -0.3f);
        m_vBeamDirection.Multiply(ABossData::ms_pSingleton->m_pEffects->m_fBeamLength);
        const TVector4 &rcPosition = m_vTranslation;
        TVector4 vEnd = rcPosition;
        vEnd.Add(m_vBeamDirection);
        m_aBeams[i].Fire(vStart, vEnd);
        ASoundManager::ms_pSingleton->PlayCue3D(0x257, vStart.AsVector3(), -1.0f);
    }
}

// Fires four pulse grenades, two from each eye in turn.
void APlankton::FirePulseGrenades()
{
    TVector4 avPositions[2];
    TMatrix44 oLeft;
    TMatrix44 oRight;
    TINT aiEyes[2] = { m_iLeftEyeBone, m_iRightEyeBone };
    GetModelRef(this)->GetBoneMatrix(m_iLeftEyeBone, oLeft);
    GetModelRef(this)->GetBoneMatrix(m_iRightEyeBone, oRight);
    oLeft.GetTranslation(avPositions[0]);
    oRight.GetTranslation(avPositions[1]);
    StopBeams();
    ANTCharEntity *pChar = this;
    for (TINT i = 0; i < 4; i++) {
        TINT iEye = i % 2;
        m_apGrenades[i] = (AProjectilePlanktonPulseGrenade *)AProjectileManager::ms_pSingleton->Fire(
            0x1F, avPositions[iEye], TVector4::VEC_ZERO);
        if (m_apGrenades[i]) {
            m_apGrenades[i]->m_pShooter = (APulseGrenadeTargetView *)pChar;
            m_apGrenades[i]->SetUp(aiEyes[iEye], 0);
            ASoundManager::ms_pSingleton->PlayCue3D(0x256, avPositions[iEye].AsVector3(), -1.0f);
        }
    }
}

// Throws the next charged pulse grenade every 0.225 seconds: towards the
// behaviour's target (a little short of it, by up to 2 units of its
// clamped distance), or ahead and upwards when there is none.
void APlankton::UpdateGrenadeThrow(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pChar = this;
    ANTWorldEntity *pTarget = (ANTWorldEntity *)((APlanktonBehaviour *)m_oComponents.GetBehaviour())->GetSelectedEnemy();
    m_fGrenadeTime -= a_fDeltaTime;
    if (m_fGrenadeTime < 0.0f) {
        // The original's constant is 0x3E666667, one bit above 0.225f: a
        // folded product (0.15f * 1.5f gives it; the real factors are unknown).
        m_fGrenadeTime = 0.15f * 1.5f;
        if (m_apGrenades[m_iNextGrenade] && m_iNextGrenade <= 3) {
            TVector4 vVelocity;
            vVelocity = pChar->GetFacing();
            if (pTarget) {
                vVelocity.y = -0.5f;
                const TVector4 &rcPosition = m_vTranslation;
                TVector4 vToTarget = pTarget->m_vTranslation;
                vToTarget -= rcPosition;
                TFLOAT fDistance = vToTarget.MagnitudeXZ();
                TMath::Clip(fDistance, 2.0f, 13.0f);
                vVelocity *= ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(fDistance - 2.0f, fDistance);
            } else {
                vVelocity.y = -1.5f;
                vVelocity *= ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(3.0f, 4.0f);
            }
            m_apGrenades[m_iNextGrenade]->Launch(vVelocity);
            m_apGrenades[m_iNextGrenade] = TNULL;
            m_iNextGrenade++;
        }
    }
}

void APlankton::ResetGrenadeThrow()
{
    m_fGrenadeDelay = 1.1f;
    m_fGrenadeTime = 0.275f;
    m_iNextGrenade = 0;
}

void APlankton::StartMinions()
{
    m_iMinionsToSpawn = m_iMaxMinions - GetNumMinions();
    if (!m_iAlarmOn) {
        m_pAlarmLight->OnTriggered(this, TNULL);
        m_iAlarmOn = 1;
    }
    m_iMinionsStarted = 1;
    m_iSpawningMinions = 1;
}

// Spawns the minions at the waypoints in turn (enemy type 4 at the even
// ones, 5 at the odd ones), each a little later than the one before.
void APlankton::UpdateMinionSpawning(TFLOAT a_fDeltaTime)
{
    m_fMinionTime -= a_fDeltaTime;
    if (m_fMinionTime <= 0.0f) {
        m_fMinionTime = 1.5f / (TFLOAT)m_iMinionCount++;
        TINT iRandom = ARandom::GetSingleton()->m_oRandom.GetInt(2);
        if ((m_iNextSpawnPoint & 1) == 0)
            AEnemyManager::ms_pSingleton->SpawnEnemy(4, m_aFloorways[m_iNextSpawnPoint].m_vPosition, g_oIdentityQuat, 1, 1, TNULL, iRandom,
                                                     TNULL, 1);
        else
            AEnemyManager::ms_pSingleton->SpawnEnemy(5, m_aFloorways[m_iNextSpawnPoint].m_vPosition, g_oIdentityQuat, 1, 1, TNULL, iRandom,
                                                     TNULL, 1);
        m_iNextSpawnPoint++;
        if (--m_iMinionsToSpawn <= 0) {
            m_iNextSpawnPoint = 0;
            m_iSpawningMinions = 0;
        }
    }
}

// The original's constants hold 50.0f, pi/180 and 3.2f here that no code
// reads: a function the linker removed, likely a twin of FireBeam with
// 3.2f for its 5.0f (TSTRIPPED, include/toshi/Defines.h). This stand-in gives
// them.
static TSTRIPPED TFLOAT APlankton_StrippedConstants()
{
    return cosf(DegreesToRadians(50.0f)) * 3.2f;
}

// Animation events: "summon" turns the alarm light back off; a flinch
// while stunned stops the boss and goes back to the stunned loop.
void APlankton::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName == s_strPlanktonSummon.m_oString) {
        if (m_iAlarmOn == 1) {
            m_pAlarmLight->OnTriggered(this, TNULL);
            m_iAlarmOn = 0;
        }
    } else if (pFrame->m_strName == s_strPlanktonStunnedFlinch.m_oString) {
        m_iLastAttack = -1;
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        PlayLoopingAnimation(s_strPlanktonStunnedLoop.m_oString);
    }
    AEnemy::OnAnimationEnd(a_pBreakpoint, a_pEntry);
}

// Fires the beam: aimed ahead, off to one side (up or down at random)
// and dipped, with a 50-degree spread.
void APlankton::FireBeam()
{
    if (g_iPlanktonBeamCosReady == 0) {
        g_fPlanktonBeamCos = cosf(DegreesToRadians(50.0f));
        g_iPlanktonBeamCosReady = 1;
    }
    TVector4 vSide;
    TVector4 vUp;
    vUp = ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0 ? TVector4::VEC_NEGY : TVector4::VEC_POSY;
    ANTCharEntity *pChar = this;
    vSide.CrossProduct(pChar->GetFacing(), vUp);
    vSide.Normalise();
    vSide.Multiply(ABossData::ms_pSingleton->m_pTuning->m_fPlanktonGrenadeSpeed);
    TVector4 vForward = pChar->GetFacing();
    vForward.Multiply(ABossData::ms_pSingleton->m_pTuning->m_fPlanktonGrenadeSpeed);
    vSide.Add(vForward);
    vSide.y -= ABossData::ms_pSingleton->m_pTuning->m_fPlanktonGrenadeSpeed;
    MeleeAttack(pChar->GetFacing(), 5.0f, g_fPlanktonBeamCos, 0x62, 0, vSide);
}

TINT APlankton::GetNumMinions()
{
    return AEnemyManager::ms_pSingleton->GetNumOut(5) + AEnemyManager::ms_pSingleton->GetNumOut(4);
}

TFLOAT APlankton::GetBossHealthFraction()
{
    return m_fBeamCharge;
}

void *APlankton::CreateBehaviour()
{
    APlanktonBehaviour *pBehaviour = (APlanktonBehaviour *)APlanktonBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(static_cast<ANTCharEntity *>(this));
    pBehaviour->m_pOwner = static_cast<ANTCharEntity *>(this);
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void APlankton::CreateSchedule()
{
    APlanktonSchedule *pSchedule = (APlanktonSchedule *)APlanktonSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(static_cast<ANTCharEntity *>(this));
    pSchedule->m_pOwner = static_cast<ANTCharEntity *>(this);
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

TBOOL APlankton::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    TBOOL bResult = ANTCharEntity::SetInSequence(a_iStart, a_pSeq, a_iActor);
    if (a_iStart == 0)
        SetVisible(1);
    return bResult;
}

// A -1.0f follows FireBeam's constants, read by no code (TSTRIPPED
// stand-in, as above).
static TSTRIPPED TFLOAT APlankton_StrippedConstant()
{
    return -1.0f;
}
