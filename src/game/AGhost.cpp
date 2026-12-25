// Unit 0x7F0D6434-0x7F0D9524: AGhost (include/game/AGhost.h), the shared
// base of the ghost enemies. It owns the ghost's weapon, its animation
// listener and the phase/swing timers, and starts the ribbon effect on the
// guard baton.

#include <new>
// Nothing here uses these strings directly, but the original's .rodata has
// TRenderName.h's message and TTextureFactory.h's two HAL names after
// "bad_alloc", so the file includes them or a header that does.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TMemory.h"
#include "game/AGhost.h"
#include "game/AGhostBehaviour.h"
#include "game/AGhostSchedule.h"
#include "game/AAIPathFinder.h"
#include "game/AGndMotorComponent.h"
#include "game/AAINavigator.h"
#include "game/AMotorComponent.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/AWeapon.h"
#include "game/AWeaponGhostPhaseable.h"
#include "game/ADanny.h"
#include "game/AZombieBase.h"
#include "game/AGhostData.h"
#include "game/APlayerManager.h"
#include "game/AShadowManagerView.h"
#include "game/AToshiAnimationInterface.h"
#include "game/AEntityParams.h"
#include "game/ARibbonParticlesView.h"
#include "game/APlayerBehaviour.h"
#include "game/ADizzyStars.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACollisionManager2.h"
#include "game/AExcludeEntityCallback.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AEntityHash.h"
#include "game/APlayerEntity.h"
#include "game/AProjectileManager.h"
#include "game/AAISchedule.h"
#include "game/AGhostPirateSchedule.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/ACollisionObject.h"

// The three ribbon effect names follow the HAL names in the original's
// .rodata, before this file's own data: strings of inline functions the
// linker removed (as in AWeaponFoamGloves.cpp). These stand-ins give them;
// StartRibbon's "bone_ribbon_particles" below is the same string.
static TSTRIPPED const TCHAR *AGhost_StrippedRibbon1() { return "ribbon_particles"; }
static TSTRIPPED const TCHAR *AGhost_StrippedRibbon2() { return "interp_ribbon_particles"; }
static TSTRIPPED const TCHAR *AGhost_StrippedRibbon3() { return "bone_ribbon_particles"; }

// The pooled strings are this unit's TPString8Statics at 0x80128738 through
// 0x80128804, in this order.
static TPString8Static s_strAGhostIdle = "idle_lp";
static TPString8Static s_strAGhostRun = "run_lp";
static TPString8Static s_strAGhostWalk = "walk_lp";
static TPString8Static s_strAGhostStunned = "stunned_lp";
static TPString8Static s_strAGhostStunnedFlinch = "stunned_flinch";
static TPString8Static s_strAGhostStunnedAwaken = "stunned_awaken";
static TPString8Static s_strAGhostRecoil = "recoil";
static TPString8Static s_strAGhostUnpossess = "unpossess";
static TPString8Static s_strAGhostSwing = "ghost_swing";
static TPString8Static s_strAGhostCharge = "ghost_charge";
static TPString8Static s_strAGhostPossess = "ghost_possess";
static TPString8Static s_strAGhostImpactStart = "ImpactStart";
static TPString8Static s_strAGhostImpactEnd = "ImpactEnd";
static TPString8Static s_strAGhostTrailStart = "TrailStart";
static TPString8Static s_strAGhostTrailEnd = "TrailEnd";
static TPString8Static s_strAGhostChargeStart = "ChargeStart";
static TPString8Static s_strAGhostChargeEnd = "ChargeEnd";
static TPString8Static s_strAGhostTrigger = "Trigger";

TDEFINE_CLASS_NORUNTIME(AGhost, AEnemy, 0x10000, 1);

// Functions of still-undecompiled units; their names are their addresses.
extern const TFLOAT g_fProbeSkin __asm__("g_fProbeSkin");

TBOOL IsPickupMessage(TINT a_iState) __asm__("IsPickupMessage__Fi");
TFLOAT cosf(TFLOAT a_fValue) __asm__("cosf");

#define GHOST_CHAR (static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this)))

AGhost::AGhost(const TPString8 &a_rName)
    : AEnemy(a_rName), m_pWeapon(TNULL), m_iUnk408(0), m_iUnk40C(1), m_iUnk410(1), m_iCanPossess(1),
      m_iWeaponBone2(-1), m_uiRibbonColour(0), m_fRibbonScale(0.0f), m_iFloatStep(-1), m_iUnk434(0),
      m_fUnk438(0.0f), m_fChargeTime(0.0f), m_iHitCount(0), m_fHitCountTime(0.0f), m_pRibbon(TNULL), m_fPushSlowdown(0.0f)
{
}

AGhost::~AGhost()
{
    if (m_pDizzyStars != TNULL)
        delete m_pDizzyStars;
}

void AGhost::CreateComponents()
{
    ANTCharEntity *pChar = GHOST_CHAR;

    pChar->CreateBaseComponents();
    pChar->CreateAIComponents();
    pChar->ResetComponents();
}

// Near miss by registers only: the original gives the second character
// pointer r30 (and its copy r29) where this uses r29 and r28.
void AGhost::ResetGhost()
{
    ANTCharEntity *pChar = GHOST_CHAR;
    GHOST_CHAR->SetVisible(1);
    pChar->SetPlayerControlled(0);
    SetGhostState(0);
    pChar->m_fSpeed = AGhostData::ms_pSingleton->m_pTuning->m_fUnk4;
    pChar->m_fMoveSpeed = AGhostData::ms_pSingleton->m_pTuning->m_fUnk8;
    GHOST_CHAR->SetHalfSize(TVector4(0.35f, 0.85f, 0.35f, 1.0f));
    m_fPossessRange = 0.3f;
    GHOST_CHAR->FindComponent<AAIPathFinder>()->m_iMoveMask = 4;

    ANTCharEntity *pOwner = GHOST_CHAR;
    m_pDizzyStars = new ADizzyStars(pOwner, -0.4f);
    TINT iUnk = AGhostData::ms_pSingleton->m_pTuning->m_iHealth;
    pOwner->m_iMaxHealth = iUnk;
    GHOST_CHAR->m_iHealth = iUnk;
    m_vPushDirection = TVector4::VEC_ZERO;
    {
        TRef<AModelInstance> oModel(pOwner->m_pAnimatable->GetModelRef());
        oModel->SetPhase1();
    }
    GHOST_CHAR->ShowPhased(1);
    AShadowManagerView::ms_pSingleton->AddShadow(GHOST_CHAR, 0.85f);
    GHOST_CHAR->FindComponent<AGndMotorComponent>()->SetGroundFriction(1.0f);
}

void *AGhost::CreateBehaviour()
{
    ANTCharEntity *pChar = GHOST_CHAR;
    AGhostBehaviour *pBehaviour =
        static_cast<AGhostBehaviour *>(AGhostBehaviour::ms_oClass.CreateObject());

    pBehaviour->SetOwner(pChar);
    pBehaviour->m_pOwner = pChar;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void AGhost::CreateSchedule()
{
    ANTCharEntity *pChar = GHOST_CHAR;
    AGhostSchedule *pSchedule =
        (AGhostSchedule *)AGhostSchedule::ms_oClass.CreateObject();

    pSchedule->SetOwner(pChar);
    pSchedule->m_pOwner = pChar;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.AddComponent(pSchedule);
}

void AGhost::Reset(TINT a_iUnk)
{
    AEnemy::Reset(a_iUnk);
    m_pPossessed = TNULL;
    if (a_iUnk == 1) {
        SetGhostState(0);
        SetState(2, -1.0f);
    } else {
        SetGhostState(7);
    }

    if (m_pWeapon != TNULL) {
        m_pWeapon->SetVisible(a_iUnk);
        m_pWeapon->GetModel()->SetOpacity(1.0f);
        if (a_iUnk != 0)
            UpdateAttachments();
    }
}

void AGhost::Tick(TFLOAT a_fDeltaTime)
{
    AEnemy::Tick(a_fDeltaTime);
    ANTCharEntity *pChar = GHOST_CHAR;
    if (pChar->m_iPossessed != 0 && m_iGhostState == 3 && GHOST_CHAR->GetState() != 0x32 && m_fChargeTime > 0.0f) {
        m_fChargeTime -= a_fDeltaTime;
        if (m_fChargeTime <= 0.0f)
            SetGhostState(0);
    }
    if (m_fHitCountTime > 0.0f) {
        m_fHitCountTime -= a_fDeltaTime;
        if (m_fHitCountTime <= 0.0f) {
            m_iHitCount = 0;
            static_cast<AGhostBehaviour *>(static_cast<AAIBehaviour *>(GHOST_CHAR->m_oComponents.m_pBehaviour))->ResetTaskHistory();
        }
    }
    switch (m_iGhostState) {
    case 5:
    case 6:
        GHOST_CHAR->SetPosition(((ANTWorldEntity *)static_cast<AGhostBehaviour *>(static_cast<AAIBehaviour *>(GHOST_CHAR->m_oComponents.m_pBehaviour))->m_pPossessTarget)->m_vTranslation);
        return;
    case 2:
        if (m_iFloatStep == 1) {
            UpdateDashVelocity(a_fDeltaTime);
        } else if (m_iFloatStep == 2) {
            m_fPushSpeed -= m_fPushSlowdown * a_fDeltaTime;
            if (m_fPushSpeed < 0.0f)
                m_fPushSpeed = 0.0f;
            UpdateDashVelocity(a_fDeltaTime);
        }
        break;
    }
    switch (GHOST_CHAR->GetState()) {
    case 0x81:
    case 0x82:
        UpdateGetUp();
        break;
    }
}

// Near miss: the original computes the other character's address
// (`subi r3, r28, 0x18`) before its vtable load, keeps the flag word's
// address from a `lwzu`, and loads slot 85's vtable through `this`.
void AGhost::HandleMessage(void *a_pUnk, TINT a_iState, TVector4 *a_pOut)
{
    TObject &rObject = *static_cast<TObject *>(a_pUnk);
    ANTCharEntity *pChar = GHOST_CHAR;
    if (GHOST_CHAR->GetState() == 0x83 || m_iGhostState == 5 || m_iGhostState == 6)
        return;

    switch (a_iState) {
    case 6:
    case 7:
        if (GetPhasedOut() && pChar->GetPossessed() == 0)
            SetGhostState(3);
        break;
    case 0x68:
    case 0x8C:
        AEnemy::HandleMessage(a_pUnk, a_iState, a_pOut);
        return;
    }

    switch (m_iGhostState) {
    case 2:
    case 4:
    case 5:
    case 6:
        return;
    case 0: {
        TClass *pClass = &ADanny::ms_oClass;
        if (rObject.GetClass()->IsA(pClass)) {
            ANTCharEntity *pOther = static_cast<ANTCharEntity *>(&rObject);
            if (pOther->GetPhasedOut()) {
                AEnemy::HandleMessage(a_pUnk, a_iState, a_pOut);
                return;
            }
        }
        if (IsPickupMessage(a_iState) == 1)
            AEnemy::HandleMessage(a_pUnk, a_iState, a_pOut);
        return;
    }
    default:
        AEnemy::HandleMessage(a_pUnk, a_iState, a_pOut);
        m_oEnemyFlags2.Toggle(0);
        if (!m_oEnemyFlags2.IsSet(0)) {
            StopRibbon();
            m_iHitCount++;
            m_fHitCountTime = 2.5f;
        }
        return;
    }
}

TINT AGhost::CanBePossessed()
{
    TINT iResult = 0;
    if (AEnemy::CanBePossessed() != 0) {
        AGhostBehaviour *pBehaviour2 = static_cast<AGhostBehaviour *>(static_cast<AAIBehaviour *>(GHOST_CHAR->m_oComponents.m_pBehaviour));
        iResult = (pBehaviour2->m_pPossessTarget == TNULL);
    }
    return iResult;
}

// Near miss: the original computes all three differences of each vector
// subtraction before storing any of them.
void AGhost::OnPlayerAttack(ANTWorldEntity *a_pEntity, TINT a_iUnk)
{
    if (GHOST_CHAR->GetState() == 3 && m_iGhostState != 1) {
        TVector4 vFacing = a_pEntity->GetFacing();
        TVector4 vToGhost = GHOST_CHAR->GetTranslation() - a_pEntity->GetTranslation();
        if (TMath::Abs(vFacing.GetAngleBetweenVector(vToGhost)) < 0.25f) {
            TVector4 vAway = a_pEntity->GetTranslation() - GHOST_CHAR->GetTranslation();
            vAway.NormaliseXZ();
            GHOST_CHAR->m_oComponents.m_pMotor->SetFacing(vAway);
            GHOST_CHAR->FindComponent<AGhostSchedule>()->StartSchedule(0x32);
        }
    }
}

void AGhost::UpdateDeathFade(TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    AEnemy::UpdateDeathFade(a_fUnk1, a_fUnk2);
    if (m_pWeapon != TNULL) {
        AModelInstance *pModel = m_pWeapon->GetModel();
        pModel->SetOpacity(1.0f - a_fUnk1 / a_fUnk2);
    }
}

void AGhost::OnShieldHit(TINT a_iUnk1, TINT a_iUnk2, const TVector4 *a_pVector)
{
    if (GetGhostState() == 5 || GetGhostState() == 6) {
        {
            ANTCharEntity *pChar = GHOST_CHAR;
            TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
            oModel->SetOpacity(1.0f);
        }
        ANTCharEntity *pChar = GHOST_CHAR;
        if (m_pWeapon != TNULL) {
            m_pWeapon->SetVisible(1);
            m_pWeapon->GetModel()->SetOpacity(1.0f);
        }
        SetGhostState(3);
        GHOST_CHAR->SetVisible(1);
        for (TUINT i = 0; i <= 3; i++)
            APlayerManager::ms_pSingleton->GetPlayer(i)->m_oComponents.m_pBehaviour->ResetComponent();
        AEntityComponentList &rComponents = GHOST_CHAR->m_oComponents;

        AGhostBehaviour *pBehaviour =
            static_cast<AGhostBehaviour *>(static_cast<AAIBehaviour *>(rComponents.m_pBehaviour));
        pBehaviour->SetEnabled(1);
        m_vPushDirection = TVector4::VEC_ZERO;

        if (a_pVector != TNULL) {
            TVector4 vDirection = *a_pVector - GHOST_CHAR->GetTranslation();
            vDirection.NormaliseXZ();
            GHOST_CHAR->m_oComponents.m_pMotor->SetFacing(vDirection);
            m_vPushDirection = GHOST_CHAR->GetTranslation() - *a_pVector;
            m_vPushDirection.y = 0.0f;
            m_vPushDirection.NormaliseXZ();
        }

        TVector4 vSize = *((ANTWorldEntity *)pBehaviour->m_pPossessTarget)->GetHalfSize();
        TFLOAT fScale = vSize.z;
        if (fScale < vSize.x)
            fScale = vSize.x;
        if (fScale < 1.6f)
            fScale = 1.6f;
        m_vPushDirection.Multiply(fScale);
        pBehaviour->OnShieldHit(a_iUnk1, a_iUnk2, a_pVector);
    }
}

void AGhost::OnDeath()
{
    SetStunEffect(0);
    SetGhostState(7);
    static_cast<AGhostBehaviour *>(static_cast<AAIBehaviour *>(GHOST_CHAR->m_oComponents.m_pBehaviour))->ReleaseTarget();
    AEnemy::OnDeath();
}

void AGhost::Die()
{
    GHOST_CHAR->FindComponent<AGhostSchedule>()->StartSchedule(0x38);
}

// Near miss: the original loads the motor pointer through `this` (0xAC)
// rather than through pOwner (0x9C), one instruction.
void AGhost::SetFloating(TINT a_iUnk)
{
    if (a_iUnk) {
        m_iFloatStep = 0;
        GHOST_CHAR->m_oComponents.m_pMotor->StopImmediate();
    } else {
        m_iFloatStep = -1;
        ANTCharEntity *pChar = GHOST_CHAR;
        pChar->m_iMoveProbeFlags = 1;
        GHOST_CHAR->m_oEntityFlags.Set(0, TTRUE);
        pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags;
        // The flags are stored in each branch: the two stores are merged
        // only after scheduling, so the motor load after them is free to
        // go first in its block.
        if (pChar->m_iPossessed != 0)
            pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0x108;
        else
            pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0xA;
        ANTCharEntity *pOwner = GHOST_CHAR;
        GHOST_CHAR->m_oComponents.m_pMotor->SetMaxSpeed(pOwner->m_fMoveSpeed * pOwner->m_fSpeedBoost + pOwner->m_fMoveSpeed);
        GHOST_CHAR->m_oComponents.m_pMotor->StopImmediate();
        AZombieMotorView *pMotor = (AZombieMotorView *)GHOST_CHAR->m_oComponents.m_pMotor;
        pMotor->m_fSpeed = pMotor->m_vVelocity.MagnitudeXZ();
    }
}

void AGhost::UpdateDashVelocity(TFLOAT a_fDeltaTime)
{
    const TVector4 &rDirection = GHOST_CHAR->GetFacing();
    TVector4 vVelocity;
    GHOST_CHAR->m_oComponents.m_pMotor->GetVelocity(vVelocity);
    vVelocity.x = rDirection.x * m_fPushSpeed;
    vVelocity.z = rDirection.z * m_fPushSpeed;
    GHOST_CHAR->m_oComponents.m_pMotor->SetVelocity(vVelocity);
}

// Near miss (34 of 93): the original gives the target vector the stack slot
// below the offset; the code is otherwise the same.
TFLOAT AGhost::GetFreeDistanceAhead()
{
    TFLOAT fDistance = 0.0f;
    TVector4 vDirection = GHOST_CHAR->GetFacing();
    vDirection.NormaliseXZ();
    AGhostTuning *pTable = AGhostData::ms_pSingleton->m_pAttack;
    TINT iCount = pTable->m_iTries;
    TFLOAT fStart = pTable->m_fUnk24;
    TFLOAT fStep = pTable->m_fUnk20;
    for (TINT i = 0; i < iCount; i++) {
        fDistance = fStart - (TFLOAT)i * fStep;
        AAINavigator *pNavigator = GHOST_CHAR->m_oComponents.GetNavigator();
        TVector4 vTarget = GHOST_CHAR->GetTranslation() + vDirection * fDistance;
        if (pNavigator->DestinationValid(vTarget, TNULL))
            break;
    }
    return fDistance - 0.5f;
}

void AGhost::SetPhased(TINT a_iUnk)
{
    GHOST_CHAR->m_oEntityFlags.Set(0, TTRUE);
    ANTCharEntity *pChar = GHOST_CHAR;
    if (a_iUnk) {
        if (m_pWeapon) {
            m_pWeapon->SetVisible(TTRUE);
            m_pWeapon->SetGhostly(TTRUE);
        }
        GHOST_CHAR->SetPhasedOut(1);
        pChar->m_pCollision->m_iFlags = 0x10;
        pChar->m_iCollisionFlags = 0x50;
    } else {
        if (m_pWeapon) {
            m_pWeapon->SetVisible(TTRUE);
            m_pWeapon->SetGhostly(TFALSE);
        }
        GHOST_CHAR->SetPhasedOut(0);
        GHOST_CHAR->ShowPhased(0);
        pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
        if (pChar->m_iPossessed != 0)
            pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0x108;
        else
            pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0xA;
    }
}

void AGhost::OnPossessed()
{
    ANTCharEntity *pChar = GHOST_CHAR;

    if (pChar->m_pPhasedOut != TNULL)
        m_pCollision->m_iFlags = 0x10;
}

// Near miss in case 6 only: the original keeps the character pointer in one
// register (r31) where this keeps a second copy (r27) for the virtual calls.
void AGhost::SetGhostState(TINT a_iUnk)
{
    if (a_iUnk == m_iGhostState)
        return;

    m_iGhostState = a_iUnk;
    switch (a_iUnk) {
    case 0: {
        ANTCharEntity *pChar = GHOST_CHAR;
        pChar->m_iMoveProbeFlags = 7;
        GHOST_CHAR->ShowPhased(1);
        SetPhased(1);
        break;
    }
    case 1: {
        ANTCharEntity *pChar = GHOST_CHAR;
        GHOST_CHAR->ShowPhased(0);
        pChar->m_iMoveProbeFlags = 1;
        SetPhased(0);
        break;
    }
    case 3: {
        ANTCharEntity *pChar = GHOST_CHAR;
        GHOST_CHAR->ShowPhased(0);
        pChar->m_iMoveProbeFlags = 1;
        SetPhased(0);
        break;
    }
    case 2: {
        SetPhased(0);
        ANTCharEntity *pChar = GHOST_CHAR;
        pChar->m_oEntityFlags.Set(0, TFALSE);
        pChar->m_iMoveProbeFlags = 0xF;
        pChar->m_pCollision->m_iFlags = 0x10;
        pChar->m_iCollisionFlags = 0x50;
        break;
    }
    case 5: {
        ANTCharEntity *pChar = GHOST_CHAR;
        ANTWorldEntity *pTarget = (ANTWorldEntity *)static_cast<AGhostBehaviour *>(static_cast<AAIBehaviour *>(GHOST_CHAR->m_oComponents.m_pBehaviour))->m_pPossessTarget;
        AEntityComponentList &rComponents = pTarget->m_oComponents;
        rComponents.m_pMotor->SetMovementLocked(0);
        TClass *pClass = &AZombieBase::ms_oClass;
        if (pTarget->GetClass()->IsA(pClass)) {
            static_cast<AZombieBase *>(pTarget)->SetGhost(pChar);
            pTarget->SetState(2, -1.0f);
            rComponents.m_pBehaviour->SelectSchedule();
        }
    }
    case 4:
        m_iGhostState = 5;
    case 6: {
        {
            ANTCharEntity *pChar = GHOST_CHAR;
            TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
            oModel->SetOpacity(1.0f);
        }
        ANTCharEntity *pChar = GHOST_CHAR;
        GHOST_CHAR->ShowPhased(0);
        pChar->m_oEntityFlags.Set(0, TTRUE);
        SetPhased(1);
        pChar->m_iMoveProbeFlags = 0xF;
        static_cast<AAIBehaviour *>(GHOST_CHAR->m_oComponents.m_pBehaviour)->SetEnabled(0);
        pChar->m_pAnimatable->KillAllAnimations();
        GHOST_CHAR->SetVisible(0);
        if (m_pWeapon != TNULL)
            m_pWeapon->SetVisible(0);
        for (TUINT i = 0; i <= 3; i++)
            APlayerManager::ms_pSingleton->GetPlayer(i)->m_oComponents.m_pBehaviour->ResetComponent();
        break;
    }
    case 7: {
        ANTCharEntity *pChar = GHOST_CHAR;
        GHOST_CHAR->SetPhasedOut(0);
        GHOST_CHAR->ShowPhased(0);
        if (m_pWeapon != TNULL) {
            m_pWeapon->SetVisible(1);
            m_pWeapon->SetGhostly(0);
        }
        break;
    }
    }
}

TBOOL AGhost::MatchTargetPhase()
{
    AEntityComponentList &rComponents = GHOST_CHAR->m_oComponents;

    if (rComponents.m_pBehaviour->GetSelectedEnemy() != TNULL) {
        ANTCharEntity *pTarget = static_cast<ANTCharEntity *>(rComponents.m_pBehaviour->GetSelectedEnemy());
        if (pTarget->GetPhasedOut() == TNULL && m_iGhostState == 0)
            SetGhostState(3);
        else if (pTarget->GetPhasedOut() != TNULL && m_iGhostState != 0)
            SetGhostState(0);
        return TTRUE;
    }
    return TFALSE;
}

void AGhost::UpdateScale(TFLOAT a_fDeltaTime)
{
    GHOST_CHAR->ANTCharEntity::UpdateScale(a_fDeltaTime);
    AModelInstance *pModel = m_pWeapon->GetModel();
    TFLOAT fScale = GHOST_CHAR->m_fCurrentScale;
    pModel->m_vScale.Set(fScale, fScale, fScale, 1.0f);
}

void AGhost::PutInPoofer()
{
    AEnemy::PutInPoofer();
    if (m_pToy != TNULL)
        m_pWeapon->SetVisible(0);
}

void AGhost::ReleaseFromPoofer()
{
    if (m_pToy != TNULL)
        m_pWeapon->SetVisible(1);
    AEnemy::ReleaseFromPoofer();
}

// The caller (Unk7F1A43FC.cpp) passes an entity in r4, which goes straight
// on to the behaviour.
TBOOL AGhost::AcceptsTarget(void *a_pEntity)
{
    return static_cast<AGhostBehaviour *>(static_cast<AAIBehaviour *>(GHOST_CHAR->m_oComponents.m_pBehaviour))->SetPossessTarget(a_pEntity);
}

TBOOL AGhost::SetWeapon(TINT a_iState)
{
    if (a_iState == 0xE) {
        ANTCharEntity *pChar = GHOST_CHAR;
        pChar->m_iMoveProbeFlags = GetMoveProbeFlags() | 4;
    }
    m_iWeapon = a_iState;
    return TTRUE;
}

TINT AGhost::Stun(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4)
{
    if (AEnemy::Stun(a_iUnk1, a_iUnk2, a_iUnk3, a_iUnk4) == 0)
        return 0;
    SetGhostState(1);
    return 1;
}

void AGhost::EndStun()
{
    AEnemy::EndStun();
    SetGhostState(3);
}

void AGhost::PlayStateAnimation(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x32:
        PlayLoopingAnimation(s_strAGhostSwing.m_oString);
        break;
    case 0x33:
        PlayLoopingAnimation(s_strAGhostCharge.m_oString);
        break;
    case 0x34:
        PlayLoopingAnimation(s_strAGhostPossess.m_oString);
        break;
    case 0x35:
        PlayLoopingAnimation(s_strAGhostUnpossess.m_oString);
        break;
    case 0x20:
        PlayLoopingAnimation(s_strAGhostStunnedAwaken.m_oString);
        break;
    case 0x1F:
        PlayLoopingAnimation(s_strAGhostStunned.m_oString);
        break;
    case 0x1E:
        PlayLoopingAnimation(s_strAGhostStunnedFlinch.m_oString);
        break;
    case 2:
    case 0x1B:
        PlayLoopingAnimation(s_strAGhostIdle.m_oString);
        break;
    case 3:
    case 0x37:
    case 0x80:
    case 0x81:
    case 0x82:
        PlayLoopingAnimation(s_strAGhostRecoil.m_oString);
        break;
    default:
        AEnemy::PlayStateAnimation(a_iUnk);
        break;
    }
}

void AGhost::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);

    if (pFrame->m_strName == s_strAGhostSwing.m_oString && GHOST_CHAR->GetPossessed() == 1) {
        m_fChargeTime = AGhostData::ms_pSingleton->m_pTuning->m_fUnk14;
        GHOST_CHAR->m_oComponents.m_pMotor->SetMovementLocked(0);
        GHOST_CHAR->SetState(2, -1.0f);
    } else if (pFrame->m_strName == s_strAGhostCharge.m_oString && GHOST_CHAR->GetPossessed() == 1) {
        GHOST_CHAR->m_oComponents.m_pMotor->SetSteeringEnabled(1);
        ANTCharEntity *pChar = GHOST_CHAR;
        if (pChar->m_pAnimatable->m_oAnimations.GetMainAnimation() == TNULL) {
            m_fChargeTime = AGhostData::ms_pSingleton->m_pTuning->m_fUnk14;
            GHOST_CHAR->SetState(2, -1.0f);
        }
    }
    AEnemy::OnAnimationEnd(a_pBreakpoint, a_pEntry);
}

// Near miss in the ImpactStart branch only: the original's subtraction
// takes the ghost's position into r9 and the target's into r11, and loads
// the ghost's y and z first.
void AGhost::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() != pClass)
        return;

    if (pFrame->m_strName == s_strAGhostImpactStart.m_oString) {
        ANTCharEntity *pChar = GHOST_CHAR;
        if (pChar->m_iWeapon != 0xC || pChar->m_iPossessed == 0)
            return;

        TVector4 vDirection;
        ANTWorldEntity *pTarget = reinterpret_cast<APlayerEntity *>(pChar->m_pPossessor)->FindTarget(5, 0);
        if (pTarget == TNULL) {
            vDirection = pChar->GetFacing();
        } else {
            TVector4 vToTarget = pTarget->GetTranslation() - GHOST_CHAR->GetTranslation();
            vToTarget.NormaliseXZ();
            vDirection = vToTarget;
            GHOST_CHAR->m_oComponents.m_pMotor->SetFacing(vDirection);
        }
        GHOST_CHAR->m_oComponents.m_pMotor->Push(vDirection * 4.0f, 0.85f, -15.0f);
        GHOST_CHAR->m_oComponents.m_pMotor->SetSteeringEnabled(0);
    } else if (pFrame->m_strName == s_strAGhostImpactEnd.m_oString) {
    } else if (pFrame->m_strName == s_strAGhostChargeStart.m_oString) {
        SetGhostState(2);
        m_iFloatStep = 1;
        TFLOAT fSpeed = GetFreeDistanceAhead();
        AZombieMotorView *pMotor = (AZombieMotorView *)GHOST_CHAR->m_oComponents.m_pMotor;
        pMotor->m_fSpeed = pMotor->m_vVelocity.MagnitudeXZ();
        ((AZombieMotorView *)GHOST_CHAR->m_oComponents.m_pMotor)->m_iDashing = 1;
        fSpeed *= 1.1764705f;
        TFLOAT fMax = AGhostData::ms_pSingleton->m_pAttack->m_fMaxChargeSpeed;
        TFLOAT fCharge;
        if (fSpeed < fMax)
            fCharge = fSpeed;
        else
            fCharge = fMax;
        m_fPushSpeed = fCharge;
        MeleeSwing();
    } else if (pFrame->m_strName == s_strAGhostChargeEnd.m_oString) {
        m_iFloatStep = 2;
        TVector4 vDirection = GHOST_CHAR->GetFacing();
        vDirection.NormaliseXZ();
        ((AZombieMotorView *)GHOST_CHAR->m_oComponents.m_pMotor)->m_iDashing = 0;
        m_fPushSlowdown = GHOST_CHAR->m_oComponents.m_pMotor->GetCurrentSpeed() * 5.0f;
    } else if (pFrame->m_strName == s_strAGhostTrailStart.m_oString) {
        StartRibbon();
    } else if (pFrame->m_strName == s_strAGhostTrailEnd.m_oString) {
        StopRibbon();
    } else if (pFrame->m_strName == s_strAGhostTrigger.m_oString) {
        ANTCharEntity *pChar = GHOST_CHAR;
        if (pChar->m_iWeapon == 0xD) {
            TINT iBone = 0x43;
            if (pChar->m_iPossessed != 0)
                iBone = 0x31;
            MeleeAttack(pChar->GetFacing(), AGhostData::ms_pSingleton->m_pAttack->m_fUnk4,
                        cosf(AGhostData::ms_pSingleton->m_pAttack->m_fUnk0), iBone, 1, TVector4::VEC_ZERO);
        } else {
            MeleeSwing();
        }
    }
}

void AGhost::MeleeSwing()
{
    TINT iBone = 0x44;
    ANTCharEntity *pChar = GHOST_CHAR;
    if (pChar->m_iPossessed != 0)
        iBone = 0x32;

    MeleeAttack(pChar->GetFacing(), AGhostData::ms_pSingleton->m_pAttack->m_fUnkC, cosf(AGhostData::ms_pSingleton->m_pAttack->m_fUnk8), iBone, 1, TVector4::VEC_ZERO);

    if (pChar->m_iPossessed == 0) {
        TFLOAT fDistance = 1.5f;
        ACollisionManager2 *pCollision = ACollisionManager2::ms_pSingleton;
        ACollisionObject *pHit = pCollision->CollideRaySolidFast(
            GHOST_CHAR->GetCentre(), pChar->GetFacing(), fDistance, pChar->m_pCollision, TNULL, 0x28, -0xB1, 0x27);
        if (pHit == TNULL) {
            TVector4 vEnd = GHOST_CHAR->GetCentre() + pChar->GetFacing() * fDistance;
            TFLOAT fHeight = 2.0f * (GHOST_CHAR->GetHalfSize()->y + g_fProbeSkin);
            if (ACollisionManager2::ms_pSingleton->CollideRaySolidFast(vEnd, TVector4::VEC_POSY, fHeight, pChar->m_pCollision,
                                                         TNULL, 0, -0xB1, 0x27) != TNULL)
                return;
        }
        m_fPushSpeed = 0.0f;
    }
}

void AGhost::OnHitBy(ANTWorldEntity *a_pEntity, TINT a_iUnk)
{
    if (GHOST_CHAR->m_iPossessed == 0 && a_pEntity != TNULL) {
        TClass *pClass = &APlayerEntity::ms_oClass;
        if (!a_pEntity->GetClass()->IsA(pClass) || a_iUnk != 0x44)
            return;
        APlayerEntity *pPlayer = static_cast<APlayerEntity *>(a_pEntity);
        if (pPlayer->IsShieldUp() || pPlayer->IsGuarded())
            GHOST_CHAR->FindComponent<AAISchedule>()->StartSchedule(0x36);
    }
}

void AGhost::PossessedAttack()
{
    if (m_iGhostState != 3)
        SetGhostState(3);

    ANTCharEntity *pChar = GHOST_CHAR;
    SetWeapon(0xD);
    SetState(0x32, -1.0f);

    AExcludeEntityCallback oCallback(pChar);
    TUINT32 uiCount;
    AEntityHashResult *pFound = AEntityHash::ms_pSingleton->FindInRadius(&pChar->m_vTranslation, 1.0f, &uiCount,
                                                                        &oCallback, 0, 0x1F4, 0);
    m_pAttackTarget = TNULL;
    for (TUINT32 i = 0; i < uiCount; ++i) {
        if (pFound[i].m_pEntity->GetClass()->IsA(&AEnemy::ms_oClass))
            m_pAttackTarget = pFound[i].m_pEntity;
    }
    GHOST_CHAR->TurnTowardsTarget();
}

void AGhost::PossessedChargeAttack(TINT a_iUnk)
{
    if (m_iGhostState != 3)
        SetGhostState(3);
    SetWeapon(0xC);
    SetState(0x33, -1.0f);
}

void AGhost::SetControlled(TINT a_iUnk, TObject *a_pOther)
{
    TINT iState = a_iUnk;

    AEnemy::SetControlled(a_iUnk, a_pOther);
    if (iState == 0) {
        SetGhostState(3);
        return;
    }
    SetGhostState(0);
}

// Near miss (4 of 85): the original loads the effect name before the
// manager, and 1.0 before 0.5.
void AGhost::StartRibbon()
{
    if (m_pRibbon == TNULL) {
        const TCHAR *szType = "bone_ribbon_particles";
        ARibbonParticlesEffectView *pEffect = (ARibbonParticlesEffectView *)AParticleManager::ms_pSingleton->TakeEffect(szType, TNULL);
        pEffect->Unk7F2218E0(AParticleManager::ms_pSingleton->FindDefinition("ghost_guard_batton"));
        m_pRibbon = pEffect;
        pEffect->Unk7F22A928(0x64);
        m_pRibbon->SetFlag(1, TTRUE);
        m_pRibbon->SetFlag(4, TTRUE);
        TFLOAT fHalf = 0.5f;
        m_pRibbon->SetLifetime(fHalf);
        m_pRibbon->SetBone(m_pWeapon->GetModel(), m_iWeaponBone2);
        m_pRibbon->m_fWidth = m_fRibbonScale * fHalf;
        m_pRibbon->SetInterval(1.0f / 60.0f);
        m_pRibbon->SetInterpFlag(TTRUE, TTRUE);
        m_pRibbon->m_uUnk74 = 7;
        m_pRibbon->m_uUnk76 = 5;
        m_pRibbon->m_uColour = m_uiRibbonColour;
    }
}

// A -1.0f follows StartRibbon's constants, read by no code (TSTRIPPED
// stand-in, as for the ribbon names above).
static TSTRIPPED TFLOAT AGhost_StrippedConstant()
{
    return -1.0f;
}

void AGhost::StopRibbon()
{
    if (m_pRibbon != TNULL) {
        m_pRibbon->Unk7F229B44();
        m_pRibbon = TNULL;
    }
}

void AGhost::OnPathObstructed(ACollisionObject *a_pUnk)
{
    // The original flips bit 0x10 and tests it (`xori` then `andi.`).
    if (m_iGhostState != 0 && a_pUnk->m_iOwnerKind != 0 && ((a_pUnk->m_iFlags ^ 0x10) & 0x10))
        SetGhostState(0);
}

// Inline in the original: emitted after the static initialiser.
inline TINT AGhost::CanBeFrozen()
{
    TINT iResult = 0;

    if (GetPhasedOut() == TNULL && AEnemy::CanBeFrozen() != 0)
        iResult = 1;
    return iResult;
}

inline TINT AGhost::Unk7F080474() { return m_iUnk434; }

inline void AGhost::Unk7F0D9464(TINT a_iUnk) { m_iUnk434 = a_iUnk; }

inline TFLOAT AGhost::GetChargeTime() { return 2.2f; }

inline TINT AGhost::CanBeControlled() { return 1; }

inline void AGhost::StartHitCooldown()
{
    ANTCharEntity *pChar = GHOST_CHAR;

    pChar->m_fHitCooldown = AGhostData::ms_pSingleton->m_pTuning->m_fUnk18;
}

inline TFLOAT AGhost::GetDeceleration()
{
    TFLOAT fResult = m_fPushSlowdown;

    if (fResult == 0.0f)
        fResult = GHOST_CHAR->ANTCharEntity::GetDeceleration();
    return fResult;
}
