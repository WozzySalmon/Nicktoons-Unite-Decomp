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
#include "game/AMotorComponentView.h"
#include "game/AExcludeEntityCallback.h"
#include "game/ABossData.h"
#include "game/AShadowManagerView.h"
#include "game/AGlowManagerView.h"
#include "game/ASSeqController.h"
#include "game/AEnemyManager.h"
#include "game/AWalkerBossBar.h"
#include "game/ASpawnedEnemyView.h"
#include "game/TUnk7F0F5A7C.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TRefCounted.h"
#include "toshi/TRandom.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"

extern TPString8 lbl_801972C8 __asm__("lbl_801972C8");
extern TPString8 lbl_801972DC __asm__("lbl_801972DC");
extern TPString8 lbl_801972D4 __asm__("lbl_801972D4");
extern TPString8 lbl_801972D8 __asm__("lbl_801972D8");
extern TPString8 lbl_801972E0 __asm__("lbl_801972E0");
extern TPString8 lbl_801972E4 __asm__("lbl_801972E4");
extern TPString8 lbl_801972E8 __asm__("lbl_801972E8");
extern TPString8 lbl_80197160 __asm__("lbl_80197160");
extern TPString8 lbl_8019715C __asm__("lbl_8019715C");
extern TPString8 lbl_801971D8 __asm__("lbl_801971D8");
extern TPString8 lbl_80197278 __asm__("lbl_80197278");
extern TPString8 lbl_80196F7C __asm__("lbl_80196F7C");
extern TPString8 lbl_801970A0 __asm__("lbl_801970A0");
extern TPString8 lbl_801970A8 __asm__("lbl_801970A8");
extern TPString8 lbl_80196BE0 __asm__("lbl_80196BE0");
extern TPString8 lbl_80196BEC __asm__("lbl_80196BEC");
extern TPString8 lbl_80196C04 __asm__("lbl_80196C04");
extern TPString8 lbl_80196C78 __asm__("lbl_80196C78");
extern TPString8 lbl_80196D60 __asm__("lbl_80196D60");
extern TPString8 lbl_80196D9C __asm__("lbl_80196D9C");
extern TPString8 lbl_80197040 __asm__("lbl_80197040");
extern TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");
extern const TINT lbl_80197CFC __asm__("lbl_80197CFC");
extern const TINT lbl_80197CF8 __asm__("lbl_80197CF8");

static void Unk7F5A44(void *a_pArg);

TBOOL IsPlayerAttack(TINT a_iState) __asm__("IsPlayerAttack__Fi");

TDEFINE_CLASS(AWalker, AEnemyBoss, 0x10000, 16);

// A wrapper with the bone name as a literal; the model call is fn_7F05C1C0.
static inline TINT GetBoneIndex(AModelInstance *a_pModel, const TCHAR *a_szName)
{
    TString8 sName(a_szName);
    return a_pModel->GetBone(sName);
}

// Adds the reference while the model is used, as TRef does.
static inline TRef<AModelInstance> GetModel(ANTCharEntity *a_pChar)
{
    return a_pChar->m_pAnimD0->GetModelRef();
}

AWalker::AWalker()
    : AEnemyBoss(lbl_801972C8)
    , m_oGrabBeam(TString8("fx_walkerfastattack"), TString8("fx_walkerfastattackadd"), lbl_80197040, 1.5f, 2.5f, 0.57f)
    , m_iUnkA50(0), m_iUnkA54(0), m_iUnkA6C(0), m_iUnkA70(0), m_iCurrentPoint(0), m_fUnkA78(-1.0f), m_fUnkA7C(-1.0f)
    , m_oTrail(lbl_801972DC, g_pBossData->m_pEffects->m_fWalkerTrailStep)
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
        pChar->m_iMaxHealth = g_pBossData->m_piHealth[1];
        m_iHealth = pChar->m_iMaxHealth;
        pChar->m_iMoveProbeFlags = 5;
    }
    FindComponent<AMotorComponent>()->SetMaxSpeed(0.6f);
    ANTCharEntity *pChar = this;
    m_oEntityFlags.Set(2, TFALSE);
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
        m_iBoneA58 = oModel->GetBone(TString8("c_r_foot", TNULL));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
        m_iBoneA5C = oModel->GetBone(TString8("c_l_finger0", TNULL));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
        m_iBoneA60 = oModel->GetBone(TString8("c_r_finger0", TNULL));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
        m_iBoneA64 = oModel->GetBone(TString8("c_l_hand", TNULL));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
        m_iBoneA68 = oModel->GetBone(TString8("c_head", TNULL));
    }
    FindPoints();
    m_iStateAC8 = 0;
    AShadowManagerView::ms_pSingleton->AddShadow(pChar, 1.5f);
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
        oModel->SetPhase1();
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
        oModel->SetCallback(Unk7F5A44, this);
    }
    pChar->m_pCollision->m_iFlags = 3;
    pChar->m_iCollisionFlags = lbl_80197CFC | 2;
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
            oModel->GetBoneMatrix(m_iBoneA5C, mFirst);
        }
        {
            TRef<AModelInstance> oModel(GetAnimatable()->GetModelRef());
            oModel->GetBoneMatrix(m_iBoneA60, mSecond);
        }
        mFirst.GetTranslation(vFirst);
        mSecond.GetTranslation(vSecond);
        m_oGrabBeam.Update((vFirst + vSecond) * 0.5f, a_fDeltaTime);
    }

    if (m_iUnkA50 == 1) {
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
        TVector4 vDirection = m_aPointsAA8[m_iCurrentPoint]->GetTranslation() - GetTranslation();
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vDirection);
    } else if (m_iStateAC8 == 3 || m_iStateAC8 == 6) {
        TurnTowardsSelectedEnemy();
    }

    if (IsDead() != 0 && GetState() != 0x83) {
        OnDeath();
        if (m_oShield890.IsActive())
            m_oShield890.LowerShield();
        m_oTrail.Stop();
        FindComponent<AWalkerSchedule>()->StartSchedule(0x10);
    }

    if (m_fUnkA7C > 0.0f)
        m_fUnkA7C -= a_fDeltaTime;
    TVector4 vPosition = GetTranslation();
    vPosition.y += -0.2f;
    m_oTrail.Update(vPosition, a_fDeltaTime);
    AEnemyBoss::Tick(a_fDeltaTime);
}

void AWalker::SetCaughtPlayer(TINT a_iUnk1, TINT a_iUnk2)
{
    m_iUnkA50 = a_iUnk1;
    m_iCaughtPlayer = a_iUnk2;
}

void AWalker::UpdatePhase(TFLOAT a_fDeltaTime)
{
    if (m_fUnkA78 >= 0.0f)
        m_fUnkA78 -= a_fDeltaTime;

    switch (m_iStateAC8) {
    case 1:
        if (m_fUnkA78 >= 0.0f && m_iUnkA70 <= g_pBossData->m_pTuning->m_iUnk04)
            break;
        SetPhase(2);
        break;
    case 3:
        if (m_fUnkA78 >= 0.0f)
            break;
        SetPhase(4);
        break;
    case 6:
        if (m_fUnkA78 >= 0.0f)
            break;
        SetPhase(1);
        break;
    }
}

void AWalker::SetPhase(TINT a_iState)
{
    m_iStateAC8 = a_iState;
    switch (a_iState) {
    case 1:
    {
        TFLOAT fTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(g_pBossData->m_pTuning->m_fWalkerMinDelay,
                                                                        g_pBossData->m_pTuning->m_fWalkerMaxDelay);
        m_iUnkA70 = 0;
        m_fUnkA78 = fTime;
    }
        for (TINT i = 3; i >= 0; i--)
            m_aFlagsAB8[i] = 0;
        TurnTowardsSelectedEnemy();
        break;
    case 3: {
        TFLOAT fTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(g_pBossData->m_pTuning->m_fState3TimeLow,
                                                                        g_pBossData->m_pTuning->m_fState3TimeHigh);
        m_fUnkA7C = -1.0f;
        m_fUnkA78 = fTime;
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
        pChar->m_iCollisionFlags = lbl_80197CFC | 2;
        PickFarthestPoint();
        TVector4 vDirection = m_aPointsAA8[m_iCurrentPoint]->GetTranslation() - GetTranslation();
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vDirection);
        break;
    }
    case 6:
        m_fUnkA78 = 2.0f;
        m_fUnkA7C = -1.0f;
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
    GetModel(this)->GetBoneMatrix(m_iBoneA60, mHand);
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

void AWalker::HandleMessage(void *a_pUnk, TINT a_iState, TVector4 *a_pOut)
{
    switch (m_iStateAC8) {
    case 2:
    case 4:
    case 5:
        return;
    case 1:
        if (m_iUnkA54 == 1 || m_iUnkA6C >= g_pBossData->m_pTuning->m_iUnk00)
            return;
    default:
        if (IsPlayerAttack(a_iState) != 0 && a_iState != 4 && a_iState != 5) {
            if (GetState() != 0x56 && m_oShield890.IsActive())
                m_oShield890.LowerShield();
            m_oTrail.Stop();
            AEnemyBoss::HandleMessage(a_pUnk, a_iState, a_pOut);
        }
    }
}

void AWalker::ApplyDamage(TINT a_iUnk, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition)
{
    m_iUnkA6C++;
    m_iUnkA70 -= a_iUnk;
    AEnemy::ApplyDamage(a_iUnk, a_pAttacker, a_iKind, a_pPosition);
}

// Whether a shockwave is unused. Not a member: its -1.0f would then also be
// written into AWalkerShockwave's unit, after the class's vtable.
static inline TBOOL IsFree(const AWalkerShockwave &a_rcWave)
{
    return a_rcWave.m_fTime == -1.0f;
}

void AWalker::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    const TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    if (pFrame->GetClass() != pClass)
        return;
    if (pFrame->m_strName == lbl_80196D9C && GetState() == 0x4E) {
        SummonMinions();
    } else if (pFrame->m_strName == lbl_80196C78 && GetState() == 0x58) {
        // The beam starts between the two fingers, half a unit up.
        TVector4 vFirst;
        TVector4 vSecond;
        // DEADLOCAL: 16 bytes of the original's frame (0x28) that no
        // instruction touches; the function matches only with an unused
        // local here. Its type and name are guesses.
        TVector4 vUnused;
        TMatrix44 mFirst;
        TMatrix44 mSecond;
        GetModel(this)->GetBoneMatrix(m_iBoneA5C, mFirst);
        GetModel(this)->GetBoneMatrix(m_iBoneA60, mSecond);
        mFirst.GetTranslation(vFirst);
        mSecond.GetTranslation(vSecond);
        vFirst.y += 0.5f;
        vSecond.y += 0.5f;
        m_oGrabBeam.Fire((vFirst + vSecond) * 0.5f, this);
    } else if (pFrame->m_strName == lbl_80196D60) {
        // A shockwave from the foot, in the first free one.
        TVector4 vFoot;
        TMatrix44 mFoot;
        GetModel(this)->GetBoneMatrix(m_iBoneA58, mFoot);
        vFoot = mFoot.GetTranslation();
        for (TINT i = 0; i < 2; i++) {
            if (IsFree(m_aShockwaves[i])) {
                m_aShockwaves[i].StartWave(this, vFoot, (TINT)GetPhasedOut());
                return;
            }
        }
    } else if (pFrame->m_strName == lbl_80196BEC) {
        m_oShield890.RaiseShield();
    } else if (pFrame->m_strName == lbl_80196C04) {
        m_oShield890.LowerShield();
        m_oTrail.Stop();
    } else if (pFrame->m_strName == lbl_80196BE0) {
        if (GetState() == 0x5A) {
            AGlowManagerView::ms_pSingleton->StartGlow(static_cast<ANTCharEntity *>(this));
        } else if (GetState() == 0x55) {
            m_iUnkA6C = 0;
            m_iUnkA54 = 1;
        }
    }
}

void AWalker::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    if (m_oComponents.m_pUnk14->m_iEnabled == 1)
        return;
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    const void *iId = pFrame->m_strName.GetPtr();
    if (iId == lbl_801972D4.GetPtr()) {
        pChar->m_pCollision->m_iFlags = lbl_80197CF8 & ~0x10;
        pChar->m_iCollisionFlags = lbl_80197CFC | 2;
        m_aFlagsAB8[m_iCurrentPoint] = 1;
        PickFarthestPoint();
    } else if (iId == lbl_801972E4.GetPtr()) {
        m_iUnkA54 = 0;
    } else if (iId == lbl_801972E8.GetPtr()) {
        m_iUnkA6C = 0;
        m_iUnkA54 = 0;
        if (m_iStateAC8 == 5 && m_aFlagsAB8[0] != 0 && m_aFlagsAB8[1] != 0 &&
            m_aFlagsAB8[2] != 0 && m_aFlagsAB8[3] != 0)
            SetPhase(6);
    } else if (iId == lbl_80197160.GetPtr()) {
        pChar->m_pCollision->m_iFlags = 0;
        pChar->m_iCollisionFlags = 0x40;
        ShowPhased(0);
        SetVisible(0);
    } else {
        AEnemy::OnAnimationEnd(a_pBreakpoint, a_pEntry);
    }
}

void AWalker::PlayStateAnimation(TINT a_iState)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() == TTRUE)
        return;

    switch (a_iState) {
    case 0x4E:
        if (m_pAnimD0->IsPlayingAnimation(lbl_80197278) == 0)
            m_pAnimD0->PlayAnimation(lbl_80197278);
        break;
    case 0x59:
        if (m_pAnimD0->IsPlayingAnimation(lbl_8019715C) == 0)
            m_pAnimD0->PlayAnimation(lbl_8019715C);
        SetVisible(1);
        if (m_iStateAC8 == 2) {
            SetPosition(m_pTargetA94->m_vTranslation);
            SetPhase(3);
        } else if (m_iStateAC8 == 4) {
            TINT i = ARandom::GetSingleton()->m_oRandom.GetInt(1) + 1;
            m_aFlagsAB8[i] = 1;
            SetPosition(m_aPointsAA8[i]->m_vTranslation);
            SetPhase(5);
        }
        break;
    case 0x5A:
        if (m_pAnimD0->IsPlayingAnimation(lbl_80197160) == 0)
            m_pAnimD0->PlayAnimation(lbl_80197160);
        break;
    case 0x57: {
        if (m_pAnimD0->IsPlayingAnimation(lbl_801972D8) == 0)
            m_pAnimD0->PlayAnimation(lbl_801972D8);
        TVector4 vDirection = m_aPointsAA8[m_iCurrentPoint]->GetTranslation() - GetTranslation();
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vDirection);
        break;
    }
    case 0x56: {
        // The jump to the current point.
        if (m_pAnimD0->IsPlayingAnimation(lbl_801972D4) == 0)
            m_pAnimD0->PlayAnimation(lbl_801972D4);
        TVector4 vDirection = m_aPointsAA8[m_iCurrentPoint]->GetTranslation() - GetTranslation();
        m_vUnkA80 = vDirection;
        m_vUnkA80.NormaliseXZ();
        SetFacingDirection(m_vUnkA80);
        m_fUnkA78 = 1.0f;
        TFLOAT fDistance = TVector4::DistanceXZ(GetTranslation(), m_aPointsAA8[m_iCurrentPoint]->m_vTranslation);
        vDirection = m_vUnkA80 * 1.965f * fDistance;
        m_oComponents.m_pMotor->Push(vDirection, 0.5f, -15.0f);
        ANTCharEntity *pChar = this;
        pChar->m_iCollisionFlags = 0x40;
        pChar->m_pCollision->m_iFlags = 0x40;
        m_oTrail.Start(pChar->GetFacing());
        break;
    }
    case 0x55:
        if (m_iUnkA6C < g_pBossData->m_pTuning->m_iUnk00) {
            if (m_pAnimD0->IsPlayingAnimation(lbl_801972E4) == 0)
                m_pAnimD0->PlayAnimation(lbl_801972E4);
        } else {
            if (m_pAnimD0->IsPlayingAnimation(lbl_801972E8) == 0)
                m_pAnimD0->PlayAnimation(lbl_801972E8);
            m_iUnkA54 = 1;
        }
        TurnTowardsSelectedEnemy();
        break;
    case 0x54:
        if (m_pAnimD0->IsPlayingAnimation(lbl_801972E8) == 0)
            m_pAnimD0->PlayAnimation(lbl_801972E8);
        break;
    case 0x58:
        if (m_pAnimD0->IsPlayingAnimation(lbl_801972E0) == 0)
            m_pAnimD0->PlayAnimation(lbl_801972E0);
        m_pAttackTarget = static_cast<ANTWorldEntity *>(m_oComponents.m_pBehaviour->GetSelectedEnemy());
        break;
    case 0x81:
    case 3:
    case 0xB: {
        ANTCharEntity *pChar = this;
        if (pChar->m_pAnimD0->IsPlayingAnimation(lbl_801971D8) == 0) {
            pChar->m_pAnimD0->PlayAnimation(lbl_801971D8);
            SetStateTimeOut(pChar->m_pAnimD0->GetAnimationDuration(lbl_801971D8));
        }
        break;
    }
    default:
        if (m_oComponents.m_pUnk14->m_iEnabled == 0)
            AEnemy::PlayStateAnimation(a_iState);
        break;
    }
}

void AWalker::PickFarthestPoint()
{
    TFLOAT fBest = 0.0f;
    m_iCurrentPoint = 0;
    for (TINT i = 0; i < 4; i++) {
        if (m_aFlagsAB8[i] == 0) {
            TFLOAT fDist = TVector4::DistanceSq(m_aPointsAA8[i]->m_vTranslation, m_vTranslation);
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

    if (m_pAnimD0->IsPlayingAnimation(lbl_80196F7C) == 0)
        m_pAnimD0->PlayAnimation(lbl_80196F7C);
    if (GetState() == 2) {
        if (m_iStateAC8 == 3 || m_iStateAC8 == 6) {
            if (m_fUnkA7C < 0.0f) {
                if (m_pAnimD0->IsPlayingAnimation(lbl_801970A0) == 0)
                    m_pAnimD0->PlayAnimation(lbl_801970A0);
                m_fUnkA7C = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(2.5f, 4.0f);
            } else if (m_pAnimD0->IsPlayingAnimation(lbl_801970A0) == 0 && m_pAnimD0->IsPlayingAnimation(lbl_801970A8) == 0) {
                m_pAnimD0->PlayAnimation(lbl_801970A8);
            }
        } else if (m_pAnimD0->IsPlayingAnimation(lbl_801970A8) == 0) {
            m_pAnimD0->PlayAnimation(lbl_801970A8);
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
    AAnimatableObject *pAnim = m_pAnimD0;
    AToshiAnimationRef *pRef = pAnim->m_oAnimations.FindRef(pAnim->m_oAnimations.m_llAnimRefs, lbl_80196F7C);
    if (pRef == TNULL)
        pRef = pAnim->m_oAnimations.FindRef(pAnim->m_oAnimations.m_llOverlayAnimRefs, lbl_80196F7C);
    pRef->SetWeight(fSpeed);
    if (GetState() == 0x57 && m_pAnimD0->IsPlayingAnimation(lbl_801972D8) != 0)
        m_pAnimD0->SetAnimationSpeed(lbl_801972D8, 2.0f);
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

void AWalker::Reset(TINT a_iUnk)
{
    AEnemyBoss::Reset(a_iUnk);
    FindComponent<AWalkerSchedule>()->StartSchedule(1);
    if (a_iUnk != 0)
        SetPhase(1);
}

void AWalker::SummonMinions()
{
    TINT iBest = 0;
    TVector4 vTarget;
    for (TINT i = ((AWalkerBehaviour *)m_oComponents.m_pBehaviour)->CountGhostGuards(); i < 4; i++) {
        TFLOAT fBest = 0.0f;
        for (TINT j = 0; j < 4; j++) {
            TFLOAT fScore = GetNearestCharacterDistanceSq(TVector4(m_aTargetsA98[j]->m_vTranslation), 5.0f);
            if (fScore > fBest) {
                fBest = fScore;
                iBest = j;
            }
        }
        vTarget = m_aTargetsA98[iBest]->m_vTranslation;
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
        AEnemyManager::ms_pSingleton->SpawnEnemy(0xF, vTarget, lbl_8012EEC0, 1, 1, pGhost, 1, TNULL, iOne)
            ->m_oComponents.m_pUnk14->StartAlert();
    }
}

void AWalker::FindPoints()
{
    TString8 sName;
    for (TINT i = 0; i < 4; i++) {
        sName.Format("Summon_0%d", i + 1);
        ANTWorldEntity *pTarget = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), sName, TNULL));
        m_aTargetsA98[i] = pTarget;
    }
    for (TINT i = 0; i < 4; i++) {
        sName.Format("Bossnewpoint_s0%d", i + 1);
        ANTWorldEntity *pPoint = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), sName, TNULL));
        m_aPointsAA8[i] = pPoint;
        m_aFlagsAB8[i] = 0;
    }
    m_pTargetA94 = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), TString8("Bossroof_s05"), TNULL));
}

void AWalker::UpdateVisibility(void *a_pUnk, TINT a_iCount)
{
    (void)a_pUnk;
    (void)a_iCount;

    AEnemyBoss::UpdateVisibility(a_pUnk, a_iCount);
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
    GetModel(static_cast<ANTCharEntity *>(this))->GetBoneMatrix(m_iBoneA64, mTransform);
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    TVector4 vOffset = pChar->GetFacing() * 0.4f;
    vOffset.y -= 0.5f;
    TMatrix44::TransformVector(mTransform.GetTranslation(), mTransform, vOffset);
    mTransform.LookAtDirection(pChar->GetFacing(), TVector4::VEC_NEGY);
    m_oShield890.SetMatrix(mTransform);
}

static void Unk7F5A44(void *a_pArg)
{
    AWalker *pWalker = static_cast<AWalker *>(a_pArg);
    AEnemyBoss *pBoss = static_cast<AEnemyBoss *>(pWalker);
    pBoss->UpdateAttachments();
}

// The base class's sequence-animation step without its return to the idle
// animation.
TBOOL AWalker::UpdateSequenceAnimation(void *a_pUnk)
{
    const ASSeq::AnimationInstruction *pAnim = (const ASSeq::AnimationInstruction *)a_pUnk;
    TBOOL bDone = TFALSE;
    TPString8 strName = TPString8::Create(TStringPools::GetTPString8Pool(), pAnim->m_szName);
    if (m_pAnimD0->IsPlayingAnimation(strName)) {
        AToshiAnimationRef *pRef = m_pAnimD0->m_oAnimations.FindAnimationRef(strName);
        TFLOAT fEnd = pRef->GetDuration();
        if (pRef->GetTime() > fEnd - 0.1f) {
            if (m_iSequenceLoops > 0) {
                if (--m_iSequenceLoops > 0)
                    pRef->SetTime(0.0f);
                else
                    bDone = TTRUE;
            } else {
                if (m_iSequenceEndless == 0)
                    m_pAnimD0->StopAnimation(pRef->m_pNamedAnimation->m_oName);
                bDone = TTRUE;
            }
        }
    } else {
        bDone = TTRUE;
    }
    if (bDone)
        m_iInstruction = 0;
    return bDone;
}

void AWalker::SetFrozen(TINT a_iUnk)
{
    AEnemyBoss *pBoss = static_cast<AEnemyBoss *>(this);
    pBoss->SetVisible(a_iUnk ^ 1);
    AEnemy::SetFrozen(a_iUnk);
}

// The original's last constant, -1.0f, is read by no code: a constant of a
// function the linker removed (TSTRIPPED, include/toshi/Defines.h). This
// stand-in gives it; what the function was is unknown.
static TSTRIPPED TFLOAT AWalker_StrippedConstant()
{
    return -1.0f;
}
