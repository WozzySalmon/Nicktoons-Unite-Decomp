// Unit 0x7F0F25A8-0x7F0F5D60: AWalker (include/game/AWalker.h), the walking
// boss. Its two shockwaves, shield, attack states and four teleport points
// are driven by a state machine in slot 11.

#include "game/AWalker.h"
// Nothing here uses it, but its two HAL names follow the "[ERROR]" text in
// the original's .rodata.
#include "toshi/TTextureFactory.h"
#include "game/ANamedAnimation.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAINavigator.h"
#include "game/AAIBehaviour.h"
#include "game/APlayerBehaviour.h"
#include "game/AEntityHash.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AWalkerSchedule.h"
#include "game/AModelInstance.h"
#include "game/AMotorComponent.h"
#include "game/APlayerEntity.h"
#include "game/AAIPathFinder.h"
#include "game/AShield.h"
#include "game/AToshiAnimationRef.h"
#include "game/AEntityComponentList.h"
#include "game/AExcludeEntityCallback.h"
#include "game/ABossData.h"
#include "game/AShadowManager.h"
#include "game/ASSeqController.h"
#include "game/AEnemyManager.h"
#include "game/AWalkerBossBar.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TRefCounted.h"
#include "toshi/TRandom.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "game/AActorComponent.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/AAttackTables.h"

extern TPString8 g_strWalker;
extern TPString8 g_strWalkerDustTrail;
extern TPString8 g_strWalkerDash;
extern TPString8 g_strWalkerDashcharge;
extern TPString8 g_strWalkerGhostblast;
extern TPString8 g_strWalkerJumpslam;
extern TPString8 g_strWalkerSlam;
extern TPString8 g_strPhaseout;
extern TPString8 g_strPhasein;
extern TPString8 g_strRecoil;
extern TPString8 g_strPooledSummon;
extern TPString8 g_strFacing;
extern TPString8 g_strIdle1;
extern TPString8 g_strIdleLp;
extern TPString8 g_strBreakpoint;
extern TPString8 g_strChargeShield;
extern TPString8 g_strDeactivateShield;
extern TPString8 g_strGhostBlast;
extern TPString8 g_strSlam;
extern TPString8 g_strSummon;
extern TPString8 g_strGhostBlastFlash;
extern TQuaternion g_oIdentityQuat;
extern const TINT g_uiSolidCollisionFlags;

static void UpdateWalkerAttachments(void *a_pArg);

TDEFINE_CLASS(AWalker, AEnemyBoss, 0x10000, 16);

// A wrapper with the bone name as a literal; the model call is AModelInstance::GetBone.
static inline TINT GetBoneIndex(AModelInstance *a_pModel, const TCHAR *a_szName)
{
    TString8 sName(a_szName);
    return a_pModel->GetBone(sName);
}

// Adds the reference while the model is used, as TRef does.
static inline TRef<AModelInstance> GetModel(ANTCharEntity *a_pChar)
{
    return a_pChar->m_pAnimatable->GetModelRef();
}

AWalker::AWalker()
    : AEnemyBoss(g_strWalker)
    , m_oGrabBeam(TString8("fx_walkerfastattack"), TString8("fx_walkerfastattackadd"), g_strGhostBlastFlash, 1.5f, 2.5f, 0.57f)
    , m_iPlayerCaught(0), m_iAttacking(0), m_iHitCount(0), m_iDamageLeft(0), m_iCurrentPoint(0), m_fPhaseTime(-1.0f), m_fFidgetTime(-1.0f)
    , m_oTrail(g_strWalkerDustTrail, ABossData::ms_pSingleton->m_pEffects->m_fWalkerTrailStep)
{
    ANTWorldEntityAnimated::SetVisible(1);
    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();
    SetPlayerControlled(0);
    ANTCharEntity::SetHalfSize(TVector4(0.4f, 1.2f, 0.4f, 1.0f));
    FindComponent<AAIPathFinder>()->m_iMoveMask = 4;
    {
        ANTCharEntity *pChar = this;
        pChar->m_fSpeed = 3.0f;
        pChar->m_fMoveSpeed = 6.0f;
        pChar->m_iMaxHealth = ABossData::ms_pSingleton->m_piHealth[1];
        m_iHealth = pChar->m_iMaxHealth;
        pChar->m_iMoveProbeFlags = 5;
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
        m_iLeftFingerBone = oModel->GetBone(TString8("c_l_finger0", TNULL));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iRightFingerBone = oModel->GetBone(TString8("c_r_finger0", TNULL));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iLeftHandBone = oModel->GetBone(TString8("c_l_hand", TNULL));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iHeadBone = oModel->GetBone(TString8("c_head", TNULL));
    }
    FindPoints();
    m_iPhase = 0;
    AShadowManager::ms_pSingleton->AddShadow(pChar, 1.5f);
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        oModel->SetPhase1();
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        oModel->SetCallback(UpdateWalkerAttachments, this);
    }
    pChar->m_pCollision->m_iFlags = 3;
    pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 2;
    SetHudElement((AHarvesterWalkBar *)new AWalkerBossBar(pChar));
}

AWalker::~AWalker()
{
}

void AWalker::Tick(TFLOAT a_fDeltaTime)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() == TTRUE)
        return;

    for (TINT i = 0; i < 2; i++)
        m_aShockwaves[i].Tick(a_fDeltaTime);

    if (m_oGrabBeam.IsActive()) {
        // The beam follows the point between the two fingers.
        TVector4 vFirst;
        TVector4 vSecond;
        // DEADLOCAL: 16 bytes of the original's frame that no instruction
        // touches; the function matches only with an unused local here. Its
        // type and name are guesses.
        TVector4 vUnused;
        TMatrix44 mFirst;
        TMatrix44 mSecond;
        {
            TRef<AModelInstance> oModel(GetAnimatable()->GetModelRef());
            oModel->GetBoneMatrix(m_iLeftFingerBone, mFirst);
        }
        {
            TRef<AModelInstance> oModel(GetAnimatable()->GetModelRef());
            oModel->GetBoneMatrix(m_iRightFingerBone, mSecond);
        }
        mFirst.GetTranslation(vFirst);
        mSecond.GetTranslation(vSecond);
        m_oGrabBeam.Update((vFirst + vSecond) * 0.5f, a_fDeltaTime);
    }

    if (m_iPlayerCaught == 1) {
        if (!m_oChains.IsActive() && m_iCaughtPlayer != 0)
            m_oChains.Catch((APlayerEntity *)m_iCaughtPlayer);
        SetCaughtPlayer(0, 0);
    }
    m_oChains.Update(a_fDeltaTime);
    if (m_oShield890.IsActive())
        m_oShield890.Tick(a_fDeltaTime);
    UpdatePhase(a_fDeltaTime);

    if (GetState() == 0x56) {
        GrabPlayerInHand();
    } else if (GetState() == 0x54) {
        TVector4 vDirection = m_apWalkPoints[m_iCurrentPoint]->GetTranslation() - GetTranslation();
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vDirection);
    } else if (m_iPhase == 3 || m_iPhase == 6) {
        TurnTowardsSelectedEnemy();
    }

    if (IsDead() != 0 && GetState() != 0x83) {
        OnDeath();
        if (m_oShield890.IsActive())
            m_oShield890.LowerShield();
        m_oTrail.Stop();
        FindComponent<AWalkerSchedule>()->StartSchedule(0x10);
    }

    if (m_fFidgetTime > 0.0f)
        m_fFidgetTime -= a_fDeltaTime;
    TVector4 vPosition = GetTranslation();
    vPosition.y += -0.2f;
    m_oTrail.Update(vPosition, a_fDeltaTime);
    AEnemyBoss::Tick(a_fDeltaTime);
}

void AWalker::SetCaughtPlayer(TINT a_iPlayerCaught, TINT a_iCaughtPlayer)
{
    m_iPlayerCaught = a_iPlayerCaught;
    m_iCaughtPlayer = a_iCaughtPlayer;
}

void AWalker::UpdatePhase(TFLOAT a_fDeltaTime)
{
    if (m_fPhaseTime >= 0.0f)
        m_fPhaseTime -= a_fDeltaTime;

    switch (m_iPhase) {
    case 1:
        if (m_fPhaseTime >= 0.0f && m_iDamageLeft <= ABossData::ms_pSingleton->m_pTuning->m_iWalkerPhaseDamageLeft)
            break;
        SetPhase(2);
        break;
    case 3:
        if (m_fPhaseTime >= 0.0f)
            break;
        SetPhase(4);
        break;
    case 6:
        if (m_fPhaseTime >= 0.0f)
            break;
        SetPhase(1);
        break;
    }
}

void AWalker::SetPhase(TINT a_iState)
{
    m_iPhase = a_iState;
    switch (a_iState) {
    case 1:
    {
        TFLOAT fTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(ABossData::ms_pSingleton->m_pTuning->m_fWalkerMinDelay,
                                                                        ABossData::ms_pSingleton->m_pTuning->m_fWalkerMaxDelay);
        m_iDamageLeft = 0;
        m_fPhaseTime = fTime;
    }
        for (TINT i = 3; i >= 0; i--)
            m_aiPointsVisited[i] = 0;
        TurnTowardsSelectedEnemy();
        break;
    case 3: {
        TFLOAT fTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(ABossData::ms_pSingleton->m_pTuning->m_fState3TimeLow,
                                                                        ABossData::ms_pSingleton->m_pTuning->m_fState3TimeHigh);
        m_fFidgetTime = -1.0f;
        m_fPhaseTime = fTime;
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        SetPhasedOut(1);
        ShowPhased(1);
        pChar->m_iMoveProbeFlags = 7;
        pChar->m_pCollision->m_iFlags = 0x10;
        pChar->m_iCollisionFlags = 0x50;
        TurnTowardsSelectedEnemy();
        TVector4 vDirection = m_pAttackTarget->GetTranslation() - GetTranslation();
        vDirection.NormaliseXZ();
        SetFacingDirection(vDirection);
        m_oComponents.m_pMotor->SetFacing(vDirection);
        break;
    }
    case 5: {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        SetPhasedOut(0);
        ShowPhased(0);
        pChar->m_iMoveProbeFlags = a_iState;
        pChar->m_pCollision->m_iFlags = 3;
        pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 2;
        PickFarthestPoint();
        TVector4 vDirection = m_apWalkPoints[m_iCurrentPoint]->GetTranslation() - GetTranslation();
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vDirection);
        break;
    }
    case 6:
        m_fPhaseTime = 2.0f;
        m_fFidgetTime = -1.0f;
        break;
    }
}

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

void AWalker::GrabPlayerInHand()
{
    TVector4 vDir;
    TVector4 vTo;
    TVector4 vFace;
    TMatrix44 mHand;
    GetModel(this)->GetBoneMatrix(m_iRightFingerBone, mHand);
    AExcludeEntityCallback oCallback(this);
    TUINT32 uiCount;
    AEntityHashResult *pResults;
    {
        AEntityHash *pHash = AEntityHash::ms_pSingleton;
        TVector4 vSearch = GetTranslation() + GetFacing() * 0.5f;
        pResults = pHash->FindInRadius(&vSearch, 0.95f, &uiCount, &oCallback, 0, 0x1F4, 0);
    }
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (pResults[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
            ANTWorldEntity *pFound = pResults[i].m_pEntity;
            // The type test below goes through the entity as a TObject, taken
            // here (the name is a guess).
            const TObject &rObject = *pFound;
            vTo = pFound->m_vTranslation;
            vDir = vTo - GetTranslation();
            TFLOAT fHeight = vDir.y;
            vDir.NormaliseXZ();
            vFace = GetFacing();
            vFace.NormaliseXZ();
            if (vFace.GetAngleBetweenVector(vDir) < DegreesToRadians(50.0f) && fHeight < 0.2f) {
                TVector4 vPush = mHand.GetTranslation();
                if (rObject.IsA(&APlayerEntity::ms_oClass)) {
                    if (static_cast<APlayerEntity *>(pFound)->GetShield()->IsUp())
                        static_cast<APlayerEntity *>(pFound)->GetShield()->HandleMessage(static_cast<TObject *>(this), 0x4A, &vPush);
                    pFound->HandleMessage(static_cast<TObject *>(this), 0x4A, &vPush);
                }
            }
        }
    }
}

AWalkerBehaviour *AWalker::CreateBehaviour()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AWalkerBehaviour *pBehaviour = (AWalkerBehaviour *)AWalkerBehaviour::ms_oClass.CreateObject();

    pBehaviour->SetOwner(pChar);
    pBehaviour->m_pOwner = pChar;
    pBehaviour->InsertAfter(&pChar->m_oComponentList.m_oRoot);
    pChar->m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void AWalker::CreateSchedule()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AWalkerSchedule *pSchedule = (AWalkerSchedule *)AWalkerSchedule::ms_oClass.CreateObject();

    pSchedule->SetOwner(pChar);
    pSchedule->m_pOwner = pChar;
    pSchedule->InsertAfter(&pChar->m_oComponentList.m_oRoot);
    pChar->m_oComponents.AddComponent(pSchedule);
}

void AWalker::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    switch (m_iPhase) {
    case 2:
    case 4:
    case 5:
        return;
    case 1:
        if (m_iAttacking == 1 || m_iHitCount >= ABossData::ms_pSingleton->m_pTuning->m_iWalkerMaxHits)
            return;
    default:
        if (IsPlayerAttack(a_iMessage) != 0 && a_iMessage != 4 && a_iMessage != 5) {
            if (GetState() != 0x56 && m_oShield890.IsActive())
                m_oShield890.LowerShield();
            m_oTrail.Stop();
            AEnemyBoss::HandleMessage(a_pSender, a_iMessage, a_pPosition);
        }
    }
}

void AWalker::ApplyDamage(TINT a_iLifeChange, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition)
{
    m_iHitCount++;
    m_iDamageLeft -= a_iLifeChange;
    AEnemy::ApplyDamage(a_iLifeChange, a_pAttacker, a_iKind, a_pPosition);
}

// Whether a shockwave is unused. Not a member: its -1.0f would then also be
// written into AWalkerShockwave's unit, after the class's vtable.
static inline TBOOL IsFree(const AWalkerShockwave &a_rcWave)
{
    return a_rcWave.m_fTime == -1.0f;
}

void AWalker::OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint)
{
    const TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pBreakpoint);
    if (pFrame->GetClass() != pClass)
        return;
    if (pFrame->m_strName == g_strSummon && GetState() == 0x4E) {
        SummonMinions();
    } else if (pFrame->m_strName == g_strGhostBlast && GetState() == 0x58) {
        // The beam starts between the two fingers, half a unit up.
        TVector4 vFirst;
        TVector4 vSecond;
        // DEADLOCAL: 16 bytes of the original's frame (0x28) that no
        // instruction touches; the function matches only with an unused
        // local here. Its type and name are guesses.
        TVector4 vUnused;
        TMatrix44 mFirst;
        TMatrix44 mSecond;
        GetModel(this)->GetBoneMatrix(m_iLeftFingerBone, mFirst);
        GetModel(this)->GetBoneMatrix(m_iRightFingerBone, mSecond);
        mFirst.GetTranslation(vFirst);
        mSecond.GetTranslation(vSecond);
        vFirst.y += 0.5f;
        vSecond.y += 0.5f;
        m_oGrabBeam.Fire((vFirst + vSecond) * 0.5f, this);
    } else if (pFrame->m_strName == g_strSlam) {
        // A shockwave from the foot, in the first free one.
        TVector4 vFoot;
        TMatrix44 mFoot;
        GetModel(this)->GetBoneMatrix(m_iRightFootBone, mFoot);
        vFoot = mFoot.GetTranslation();
        for (TINT i = 0; i < 2; i++) {
            if (IsFree(m_aShockwaves[i])) {
                m_aShockwaves[i].StartWave(this, vFoot, GetPhasedOut());
                return;
            }
        }
    } else if (pFrame->m_strName == g_strChargeShield) {
        m_oShield890.RaiseShield();
    } else if (pFrame->m_strName == g_strDeactivateShield) {
        m_oShield890.LowerShield();
        m_oTrail.Stop();
    } else if (pFrame->m_strName == g_strBreakpoint) {
        if (GetState() == 0x5A) {
            AGlowManager::ms_pSingleton->StartGlow(static_cast<ANTCharEntity *>(this));
        } else if (GetState() == 0x55) {
            m_iHitCount = 0;
            m_iAttacking = 1;
        }
    }
}

void AWalker::OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    if (m_oComponents.m_pActorComponent->m_iEnabled == 1)
        return;
    const void *iId = a_pEvent->m_strName.GetPtr();
    if (iId == g_strWalkerDash.GetPtr()) {
        pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
        pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 2;
        m_aiPointsVisited[m_iCurrentPoint] = 1;
        PickFarthestPoint();
    } else if (iId == g_strWalkerJumpslam.GetPtr()) {
        m_iAttacking = 0;
    } else if (iId == g_strWalkerSlam.GetPtr()) {
        m_iHitCount = 0;
        m_iAttacking = 0;
        if (m_iPhase == 5 && m_aiPointsVisited[0] != 0 && m_aiPointsVisited[1] != 0 &&
            m_aiPointsVisited[2] != 0 && m_aiPointsVisited[3] != 0)
            SetPhase(6);
    } else if (iId == g_strPhaseout.GetPtr()) {
        pChar->m_pCollision->m_iFlags = 0;
        pChar->m_iCollisionFlags = 0x40;
        ShowPhased(0);
        SetVisible(0);
    } else {
        AEnemy::OnAnimationEnd(a_pObject, a_pEvent);
    }
}

void AWalker::PlayStateAnimation(TINT a_iState)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() == TTRUE)
        return;

    switch (a_iState) {
    case 0x4E:
        if (m_pAnimatable->IsPlayingAnimation(g_strPooledSummon) == 0)
            m_pAnimatable->PlayAnimation(g_strPooledSummon);
        break;
    case 0x59:
        if (m_pAnimatable->IsPlayingAnimation(g_strPhasein) == 0)
            m_pAnimatable->PlayAnimation(g_strPhasein);
        SetVisible(1);
        if (m_iPhase == 2) {
            SetPosition(m_pRoofPoint->m_vTranslation);
            SetPhase(3);
        } else if (m_iPhase == 4) {
            TINT i = ARandom::GetSingleton()->m_oRandom.GetInt(1) + 1;
            m_aiPointsVisited[i] = 1;
            SetPosition(m_apWalkPoints[i]->m_vTranslation);
            SetPhase(5);
        }
        break;
    case 0x5A:
        if (m_pAnimatable->IsPlayingAnimation(g_strPhaseout) == 0)
            m_pAnimatable->PlayAnimation(g_strPhaseout);
        break;
    case 0x57: {
        if (m_pAnimatable->IsPlayingAnimation(g_strWalkerDashcharge) == 0)
            m_pAnimatable->PlayAnimation(g_strWalkerDashcharge);
        TVector4 vDirection = m_apWalkPoints[m_iCurrentPoint]->GetTranslation() - GetTranslation();
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vDirection);
        break;
    }
    case 0x56: {
        // The jump to the current point.
        if (m_pAnimatable->IsPlayingAnimation(g_strWalkerDash) == 0)
            m_pAnimatable->PlayAnimation(g_strWalkerDash);
        TVector4 vDirection = m_apWalkPoints[m_iCurrentPoint]->GetTranslation() - GetTranslation();
        m_vStepDirection = vDirection;
        m_vStepDirection.NormaliseXZ();
        SetFacingDirection(m_vStepDirection);
        m_fPhaseTime = 1.0f;
        TFLOAT fDistance = TVector4::DistanceXZ(GetTranslation(), m_apWalkPoints[m_iCurrentPoint]->m_vTranslation);
        vDirection = m_vStepDirection * 1.965f * fDistance;
        m_oComponents.m_pMotor->Push(vDirection, 0.5f, -15.0f);
        ANTCharEntity *pChar = this;
        pChar->m_iCollisionFlags = 0x40;
        pChar->m_pCollision->m_iFlags = 0x40;
        m_oTrail.Start(pChar->GetFacing());
        break;
    }
    case 0x55:
        if (m_iHitCount < ABossData::ms_pSingleton->m_pTuning->m_iWalkerMaxHits) {
            if (m_pAnimatable->IsPlayingAnimation(g_strWalkerJumpslam) == 0)
                m_pAnimatable->PlayAnimation(g_strWalkerJumpslam);
        } else {
            if (m_pAnimatable->IsPlayingAnimation(g_strWalkerSlam) == 0)
                m_pAnimatable->PlayAnimation(g_strWalkerSlam);
            m_iAttacking = 1;
        }
        TurnTowardsSelectedEnemy();
        break;
    case 0x54:
        if (m_pAnimatable->IsPlayingAnimation(g_strWalkerSlam) == 0)
            m_pAnimatable->PlayAnimation(g_strWalkerSlam);
        break;
    case 0x58:
        if (m_pAnimatable->IsPlayingAnimation(g_strWalkerGhostblast) == 0)
            m_pAnimatable->PlayAnimation(g_strWalkerGhostblast);
        m_pAttackTarget = static_cast<ANTWorldEntity *>(m_oComponents.m_pBehaviour->GetSelectedEnemy());
        break;
    case 0x81:
    case 3:
    case 0xB: {
        ANTCharEntity *pChar = this;
        if (pChar->m_pAnimatable->IsPlayingAnimation(g_strRecoil) == 0) {
            pChar->m_pAnimatable->PlayAnimation(g_strRecoil);
            SetStateTimeOut(pChar->m_pAnimatable->GetAnimationDuration(g_strRecoil));
        }
        break;
    }
    default:
        if (m_oComponents.m_pActorComponent->m_iEnabled == 0)
            AEnemy::PlayStateAnimation(a_iState);
        break;
    }
}

void AWalker::PickFarthestPoint()
{
    TFLOAT fBest = 0.0f;
    m_iCurrentPoint = 0;
    for (TINT i = 0; i < 4; i++) {
        if (m_aiPointsVisited[i] == 0) {
            TFLOAT fDist = TVector4::DistanceSq(m_apWalkPoints[i]->m_vTranslation, m_vTranslation);
            if (fDist > fBest) {
                m_iCurrentPoint = i;
                fBest = fDist;
            }
        }
    }
}


void AWalker::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() == TTRUE)
        return;

    if (m_pAnimatable->IsPlayingAnimation(g_strFacing) == 0)
        m_pAnimatable->PlayAnimation(g_strFacing);
    if (GetState() == 2) {
        if (m_iPhase == 3 || m_iPhase == 6) {
            if (m_fFidgetTime < 0.0f) {
                if (m_pAnimatable->IsPlayingAnimation(g_strIdle1) == 0)
                    m_pAnimatable->PlayAnimation(g_strIdle1);
                m_fFidgetTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(2.5f, 4.0f);
            } else if (m_pAnimatable->IsPlayingAnimation(g_strIdle1) == 0 && m_pAnimatable->IsPlayingAnimation(g_strIdleLp) == 0) {
                m_pAnimatable->PlayAnimation(g_strIdleLp);
            }
        } else if (m_pAnimatable->IsPlayingAnimation(g_strIdleLp) == 0) {
            m_pAnimatable->PlayAnimation(g_strIdleLp);
        }
    }

    // The walk speed follows the turn towards the behaviour's target.
    AEntityComponentList &rComponents = m_oComponents;
    TFLOAT fSpeed;
    if (rComponents.GetBehaviour()->GetSelectedEnemy() != TNULL) {
        TVector4 vTarget;
        TVector4 vDir;
        TVector4 vFace;
        TVector4 vCross;
        ANTCharEntity *pChar = this;
        vFace = pChar->GetFacing();
        rComponents.GetBehaviour()->GetEnemyPosition(&vTarget);
        vDir = vTarget - GetTranslation();
        vDir.NormaliseXZ();
        TFLOAT fAngle = vFace.GetAngleBetweenVector(vDir);
        vCross.CrossProduct(vDir, vFace);
        if (vCross.y > 0.0f) {
            TFLOAT fLimit = DegreesToRadians(120.0f);
            if (fAngle < fLimit * 0.5f)
                fSpeed = 0.5f - fAngle / fLimit;
            else
                fSpeed = 0.0f;
        } else {
            TFLOAT fLimit = DegreesToRadians(120.0f);
            if (fAngle < fLimit * 0.5f)
                fSpeed = fAngle / fLimit + 0.5f;
            else
                fSpeed = 1.0f;
        }
        // The original also tests the distance to the target against 6.0f
        // here, with nothing left in the branch: the compare stays in the
        // code. An empty if loses it; a store to a variable that is dead by
        // then (removed after the first jump pass) keeps it.
        if (TVector4::DistanceXZ(vTarget, GetTranslation()) < 6.0f) {
            fAngle = 0.0f;
        }
    } else {
        fSpeed = 1.0f;
    }
    AAnimatableObject *pAnim = m_pAnimatable;
    AToshiAnimationRef *pRef = pAnim->m_oAnimations.FindRef(pAnim->m_oAnimations.m_llAnimRefs, g_strFacing);
    if (pRef == TNULL)
        pRef = pAnim->m_oAnimations.FindRef(pAnim->m_oAnimations.m_llOverlayAnimRefs, g_strFacing);
    pRef->SetWeight(fSpeed);
    if (GetState() == 0x57 && m_pAnimatable->IsPlayingAnimation(g_strWalkerDashcharge) != 0)
        m_pAnimatable->SetAnimationSpeed(g_strWalkerDashcharge, 2.0f);
    ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
}

void AWalker::OnDeath()
{
    if (m_oChains.IsActive())
        m_oChains.Break();
    if (m_oShield890.IsActive())
        m_oShield890.LowerShield();
    m_oTrail.Stop();
}

void AWalker::Reset(TINT a_iOpaque)
{
    AEnemyBoss::Reset(a_iOpaque);
    FindComponent<AWalkerSchedule>()->StartSchedule(1);
    if (a_iOpaque != 0)
        SetPhase(1);
}

void AWalker::SummonMinions()
{
    TINT iBest = 0;
    TVector4 vTarget;
    for (TINT i = ((AWalkerBehaviour *)m_oComponents.m_pBehaviour)->CountGhostGuards(); i < 4; i++) {
        TFLOAT fBest = 0.0f;
        for (TINT j = 0; j < 4; j++) {
            TFLOAT fScore = GetNearestCharacterDistanceSq(TVector4(m_apGhostPoints[j]->m_vTranslation), 5.0f);
            if (fScore > fBest) {
                fBest = fScore;
                iBest = j;
            }
        }
        vTarget = m_apGhostPoints[iBest]->m_vTranslation;
        ANTWorldEntity *pGhost;
        if (iBest == 0)
            pGhost = ANTWorldEntity::FindEntity(
                TPString8::Create(TStringPools::GetTPString8Pool(), TString8("Bossghost_s09")));
        else if (iBest == 1)
            pGhost = ANTWorldEntity::FindEntity(
                TPString8::Create(TStringPools::GetTPString8Pool(), TString8("Bossghost_s03")));
        else if (iBest == 2)
            pGhost = ANTWorldEntity::FindEntity(
                TPString8::Create(TStringPools::GetTPString8Pool(), TString8("Bossghost_s04")));
        else if (iBest == 3)
            pGhost = ANTWorldEntity::FindEntity(
                TPString8::Create(TStringPools::GetTPString8Pool(), TString8("Bossghost_s05")));
        else
            pGhost = TNULL;
        // CONSTLOCAL: The name is a guess.
        TINT iOne = 1;
        AEnemyManager::ms_pSingleton->SpawnEnemy(0xF, vTarget, g_oIdentityQuat, 1, 1, pGhost, 1, TNULL, iOne)
            ->m_oComponents.m_pBehaviour->StartAlert();
    }
}

void AWalker::FindPoints()
{
    TString8 sName;
    for (TINT i = 0; i < 4; i++) {
        sName.Format("Summon_0%d", i + 1);
        ANTWorldEntity *pTarget = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), sName, TNULL));
        m_apGhostPoints[i] = pTarget;
    }
    for (TINT i = 0; i < 4; i++) {
        sName.Format("Bossnewpoint_s0%d", i + 1);
        ANTWorldEntity *pPoint = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), sName, TNULL));
        m_apWalkPoints[i] = pPoint;
        m_aiPointsVisited[i] = 0;
    }
    m_pRoofPoint = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), TString8("Bossroof_s05"), TNULL));
}

void AWalker::UpdateVisibility(void *a_pPlanes, TINT a_iCount)
{
    (void)a_pPlanes;
    (void)a_iCount;

    AEnemyBoss::UpdateVisibility(a_pPlanes, a_iCount);
    AWalkerGrabBeam *pStates = &m_oGrabBeam;
    TINT iUnk = 1;
    if (pStates->m_iPhase == 0)
        iUnk = 0;
    if (iUnk != 0)
        pStates->UpdateBillboards();
}

void AWalker::UpdateAttachments()
{
    if (!m_oShield890.IsActive())
        return;

    TMatrix44 mTransform;
    GetModel(static_cast<ANTCharEntity *>(this))->GetBoneMatrix(m_iLeftHandBone, mTransform);
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    TVector4 vOffset = pChar->GetFacing() * 0.4f;
    vOffset.y -= 0.5f;
    TMatrix44::TransformVector(mTransform.GetTranslation(), mTransform, vOffset);
    mTransform.LookAtDirection(pChar->GetFacing(), TVector4::VEC_NEGY);
    m_oShield890.SetMatrix(mTransform);
}

static void UpdateWalkerAttachments(void *a_pArg)
{
    AWalker *pWalker = static_cast<AWalker *>(a_pArg);
    AEnemyBoss *pBoss = static_cast<AEnemyBoss *>(pWalker);
    pBoss->UpdateAttachments();
}

// The base class's sequence-animation step without its return to the idle
// animation.
TBOOL AWalker::UpdateSequenceAnimation(void *a_pUnk)
{
    const ASSeq::PlayAnimCommand *pAnim = (const ASSeq::PlayAnimCommand *)a_pUnk;
    TBOOL bDone = TFALSE;
    TPString8 strName = TPString8::Create(TStringPools::GetTPString8Pool(), pAnim->m_szAnimName);
    if (m_pAnimatable->IsPlayingAnimation(strName)) {
        AToshiAnimationRef *pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(strName);
        TFLOAT fEnd = pRef->GetDuration();
        if (pRef->GetTime() > fEnd - 0.1f) {
            if (m_iSequenceLoops > 0) {
                if (--m_iSequenceLoops > 0)
                    pRef->SetTime(0.0f);
                else
                    bDone = TTRUE;
            } else {
                if (m_iSequenceEndless == 0)
                    m_pAnimatable->StopAnimation(pRef->m_pNamedAnimation->m_oName);
                bDone = TTRUE;
            }
        }
    } else {
        bDone = TTRUE;
    }
    if (bDone)
        m_iSeqAction = SEQACTION_NONE;
    return bDone;
}

void AWalker::SetFrozen(TINT a_iFrozen)
{
    AEnemyBoss *pBoss = static_cast<AEnemyBoss *>(this);
    pBoss->SetVisible(a_iFrozen ^ 1);
    AEnemy::SetFrozen(a_iFrozen);
}

// The original's last constant, -1.0f, is read by no code: a constant of a
// function the linker removed (TSTRIPPED, include/toshi/Defines.h). This
// stand-in gives it; what the function was is unknown.
static TSTRIPPED TFLOAT AWalker_StrippedConstant()
{
    return -1.0f;
}
