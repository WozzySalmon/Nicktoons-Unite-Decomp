// game/APopper
#include <new>
#include "game/APopper.h"
#include "game/APlayerBehaviour.h"
#include "game/AAIPathFinder.h"
#include "game/AAIBehaviour.h"
#include "game/APopperBehaviour.h"
#include "game/APopperSchedule.h"
#include "game/AMotorComponent.h"
#include "game/AShieldPopper.h"
#include "game/AProjectilePopperMine.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AProjectileManager.h"
#include "game/AShadowManagerView.h"
#include "game/TUnk80195B70.h"
#include "game/AExplosionManager.h"
#include "game/ADizzyStars.h"
#include "game/TUnk7F0A0CE8.h"
#include "game/AMotorComponentView.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AToshiAnimationRef.h"
#include "game/AAnimatableObject.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMemory.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

extern TPString8 lbl_801971B8 __asm__("lbl_801971B8");

extern TPString8 lbl_80196F14 __asm__("lbl_80196F14");

extern TPString8 lbl_80196F18 __asm__("lbl_80196F18");

extern TPString8 lbl_80196F7C __asm__("lbl_80196F7C");

extern TPString8 lbl_80196F80 __asm__("lbl_80196F80");

extern TPString8 lbl_801970A0 __asm__("lbl_801970A0");

extern TPString8 lbl_801970A8 __asm__("lbl_801970A8");

extern TPString8 lbl_801971D8 __asm__("lbl_801971D8");

extern TPString8 lbl_8019722C __asm__("lbl_8019722C");

extern TPString8 lbl_8019726C __asm__("lbl_8019726C");

extern TPString8 lbl_80197270 __asm__("lbl_80197270");

extern TPString8 lbl_8019728C __asm__("lbl_8019728C");

extern TPString8 lbl_80197290 __asm__("lbl_80197290");

extern TPString8 lbl_801972C4 __asm__("lbl_801972C4");

extern TPooledString8 *lbl_80197224 __asm__("lbl_80197224");

extern TPooledString8 *lbl_80197228 __asm__("lbl_80197228");

extern const TFLOAT lbl_801984CC __asm__("lbl_801984CC");

static TPString8Static s_strSoundImpact __asm__("lbl_8012965C") = "SoundImpact";

TDEFINE_CLASS(APopper, AEnemy, 0x10000, 16);

// The entity's model, through its animated object (an inline the original
// expands with its own copy of the base pointer).
static inline TRef<AModelInstance> GetModelRef(ANTWorldEntityAnimated *a_pEntity)
{
    return a_pEntity->m_pAnimD0->GetModelRef();
}

// Starts an animation unless it is already playing (called with the entity
// pointer, so the original reads m_pAnimD0 through this + 0x10).
static inline void PlayAnimationOnce(ANTWorldEntityAnimated *a_pEntity, const TPString8 &a_rName)
{
    if (a_pEntity->m_pAnimD0->IsPlayingAnimation(a_rName) == 0)
        a_pEntity->m_pAnimD0->PlayAnimation(a_rName);
}

// The name is a guess. The constructor calls it before its first ANTCharEntity
// pointer (this decides which stores its loads are scheduled across).
static inline void SetMotorSpeeds(ANTCharEntity *a_pChar, TFLOAT a_fSpeed158, TFLOAT a_fSpeed15C)
{
    a_pChar->m_fSpeed = a_fSpeed158;
    a_pChar->m_fMoveSpeed = a_fSpeed15C;
}

APopper::APopper()
    : AEnemy(lbl_801971B8)
{
    m_pPopperShield = TNULL;
    m_fShotTime = -1.0f;
    SetVisible(1);
    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();
    SetPlayerControlled(0);
    SetHalfSize(TVector4(0.65f, 1.2f, 0.65f, 1.0f));
    FindComponent<AAIPathFinder>()->m_iMoveMask = 4;
    SetMotorSpeeds(this, 1.0f, 1.0f);
    ANTCharEntity *pChar = this;
    pChar->m_iMaxHealth = TUnk80195B70::ms_pSingleton->m_pUnk0->m_iUnk0;
    m_iHealth = pChar->m_iMaxHealth;
    FindComponent<AMotorComponent>()->SetMaxSpeed(0.6f);
    m_oEntityFlags.Set(2, TFALSE);
    ANTCharEntity *pSelf = this;
    m_pDizzyStars = new ADizzyStars(pSelf, -0.5f);
    AShadowManagerView::ms_pSingleton->AddShadow(pSelf, 2.5f);
    FindGunBones();
}

APopper::~APopper()
{
    if (m_pDizzyStars != TNULL)
        delete m_pDizzyStars;
    if (m_pPopperShield != TNULL) {
        if (m_pPopperShield->IsUp() != 0)
            m_pPopperShield->Lower();
        delete m_pPopperShield;
    }
}

void APopper::FindGunBones()
{
    // Looks up the four gun bones and the gun centre.
    TString8 str((T2Allocator *)TNULL);
    for (TINT i = 0; i < 4; i++) {
        str.Format("ch_gun%d", i + 1);
        TRef<AModelInstance> oModel(GetModelRef(this));
        m_aiGunBones[i] = oModel->GetBone(str);
    }
    {
        TRef<AModelInstance> oModel(GetModelRef(this));
        m_iCentreGunBone = oModel->GetBone(TString8("ch_guncentre"));
    }
}

void APopper::Tick(TFLOAT a_fDeltaTime)
{
    AEnemy::Tick(a_fDeltaTime);
    ANTCharEntity *pChar = this;
    UpdateTurnAnimation();
    // Turning on the spot towards the motor's goal: turn left or right
    // (states 0x6B / 0x6A) beyond half a radian, else walk (state 1) or
    // stand (state 2 from state 1).
    if (pChar->m_iPossessed == 1 && m_oComponents.m_pMotor->IsSteeringEnabled() != 0) {
        TVector4 vGoal = m_oComponents.m_pMotor->GetFacing();
        TVector4 vFacing = pChar->GetFacing();
        TFLOAT fAngle = vFacing.GetAngleBetweenVector(vGoal);
        if (fAngle > 0.5f) {
            m_oComponents.m_pMotor->SetMovementLocked(1);
            SetState(0x6B, -1.0f);
        } else if (fAngle < -0.5f) {
            m_oComponents.m_pMotor->SetMovementLocked(1);
            SetState(0x6A, -1.0f);
        } else {
            m_oComponents.m_pMotor->SetMovementLocked(0);
            if (m_oComponents.m_pMotor->GetCurrentSpeed() > 0.0f)
                SetState(1, -1.0f);
            else if (GetState() == 1)
                SetState(2, -1.0f);
        }
    }
    // The shield follows the gun centre while the popper is free to act.
    if (m_pPopperShield != TNULL && IsDead() == 0 && GetPossessed() == 0 && IsResized() == 0
        && IsResizing() == 0 && IsKnockedDown() == 0 && m_pToy == TNULL) {
        if (m_pPopperShield->IsUp()) {
            m_pPopperShield->Tick(a_fDeltaTime);
            TMatrix44 mGun;
            {
                ANTWorldEntityAnimated *pAnimated = this;
                TRef<AModelInstance> oModel(pAnimated->m_pAnimD0->GetModelRef());
                oModel->GetBoneMatrix(m_iCentreGunBone, mGun);
            }
            TVector4 vPos = mGun.GetTranslation();
            vPos.y += GetHalfSize()->y * 0.85f;
            m_pPopperShield->SetPosition(vPos);
        }
        if (!m_pPopperShield->IsUp())
            m_pPopperShield->Raise();
    } else if (m_pPopperShield != TNULL && m_pPopperShield->IsUp()) {
        m_pPopperShield->Lower();
    }
    if (m_pToy != TNULL)
        SetStunEffect(0);
    if (m_fShotTime > 0.0f)
        m_fShotTime -= a_fDeltaTime;
}

void APopper::UpdateTurnAnimation()
{
    // Aims the gun animation at the behaviour's target: the angle between
    // the facing and the direction from a point ahead of the popper to the
    // target goes to 0x400, and sets the animation's position (0.5 straight
    // ahead, towards 0 or 1 on either side).
    ANTCharEntity *pChar = this;
    TVector4 vDelta;
    TVector4 vTarget;
    TVector4 vFacing;
    TVector4 vCross;
    if (m_oComponents.GetBehaviour()->GetSelectedEnemy() == TNULL)
        return;
    m_oComponents.GetBehaviour()->GetEnemyPosition(&vTarget);
    vDelta = vTarget - (GetTranslation() + pChar->GetFacing());
    vDelta.NormaliseXZ();
    vFacing = pChar->GetFacing();
    vFacing.NormaliseXZ();
    m_fFacingAngle = vFacing.GetAngleBetweenVector(vDelta);
    vCross.CrossProduct(vDelta, vFacing);
    if (m_pAnimD0->IsPlayingAnimation(lbl_80196F7C) == 0)
        m_pAnimD0->PlayAnimation(lbl_80196F7C);
    AAnimatableObject *pAnim = m_pAnimD0;
    AToshiAnimationRef *pNode = pAnim->m_oAnimations.FindRef(pAnim->m_oAnimations.m_llAnimRefs, lbl_80196F7C);
    if (pNode == TNULL)
        pNode = pAnim->m_oAnimations.FindRef(pAnim->m_oAnimations.m_llOverlayAnimRefs, lbl_80196F7C);
    if (vCross.y <= 0.0f) {
        if (m_fFacingAngle < lbl_801984CC * 0.5f) {
            if (pNode != TNULL)
                pNode->SetTime(m_fFacingAngle / lbl_801984CC + 0.5f);
        } else {
            if (pNode != TNULL)
                pNode->SetTime(1.0f);
        }
    } else {
        if (m_fFacingAngle < lbl_801984CC * 0.5f) {
            if (pNode != TNULL)
                pNode->SetTime(0.5f - m_fFacingAngle / lbl_801984CC);
        } else {
            if (pNode != TNULL)
                pNode->SetTime(0.0f);
        }
    }
}

void *APopper::CreateBehaviour()
{
    ANTWorldEntity *pOwner = this;
    APopperBehaviour *pBehaviour = (APopperBehaviour *)APopperBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(pOwner);
    pBehaviour->m_pOwner = pOwner;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void APopper::CreateSchedule()
{
    ANTWorldEntity *pOwner = this;
    APopperSchedule *pSchedule = (APopperSchedule *)APopperSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(pOwner);
    pSchedule->m_pOwner = pOwner;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

void APopper::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (a_iUnk == 3) {
        if (m_fShotTime >= 0.0f)
            return;
        m_fShotTime = 3.0f;
    }
    if (m_pPopperShield != TNULL && m_pPopperShield->IsUp() != 0) {
        m_pPopperShield->HandleMessage(a_pUnk, a_iUnk, a_pOut);
        return;
    }
    AEnemy::HandleMessage(a_pUnk, a_iUnk, a_pOut);
}

void APopper::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    // Slot 138: the fire events. State 0x67 fires one mine from the first
    // gun at the target (or along the facing); state 0x68 fires one from
    // each gun outwards, at the speed the event's name picks.
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() != pClass)
        return;

    if (GetState() == 0x67) {
        TMatrix44 mGun;
        GetAnimatable()->GetModelRef()->GetBoneMatrix(m_aiGunBones[0], mGun);
        TVector4 vStart = mGun.GetTranslation();
        TVector4 vVelocity;
        TFLOAT fDistance;
        if (GetPossessed() == 0) {
            ANTWorldEntity *pTarget = (ANTWorldEntity *)m_oComponents.GetBehaviour()->GetSelectedEnemy();
            if (pTarget == TNULL) {
                vVelocity = GetFacing();
                fDistance = 8.0f;
            } else {
                vVelocity = pTarget->GetCentre() - vStart;
                fDistance = TVector4::DistanceXZ(pTarget->m_vTranslation, m_vTranslation);
            }
        } else {
            ANTWorldEntity *pTarget = reinterpret_cast<APlayerEntity *>(GetPossessor())->FindTarget(5, 0);
            if (pTarget == TNULL) {
                vVelocity = GetFacing();
                fDistance = 8.0f;
            } else {
                vVelocity = pTarget->GetCentre() - vStart;
                fDistance = TVector4::DistanceXZ(pTarget->m_vTranslation, m_vTranslation);
            }
        }
        vVelocity.Normalise();
        vVelocity *= TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnk1C;
        vVelocity.y -= TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnk18 * fDistance;
        vVelocity.w = 1.0f;
        AProjectilePopperMine *pMine =
            (AProjectilePopperMine *)AProjectileManager::ms_pSingleton->Fire(0xF, vStart, vVelocity);
        if (pMine != TNULL) {
            pMine->SetMineOwner(this);
            pMine->m_iUnk58 = 1;
        }
    } else if (GetState() == 0x68) {
        for (TINT i = 0; i < 4; i++) {
            TMatrix44 mGun;
            TVector4 vVelocity;
            TVector4 vTarget;
            TVector4 vStart;
            GetAnimatable()->GetModelRef()->GetBoneMatrix(m_aiGunBones[i], mGun);
            mGun.GetTranslation(vStart);
            vVelocity = vStart - GetTranslation();
            vVelocity.NormaliseXZ();
            m_oComponents.GetBehaviour()->GetEnemyPosition(&vTarget);
            if (pFrame->m_strName.GetPtr() == lbl_80197228)
                vVelocity *= TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnk14;
            else if (pFrame->m_strName.GetPtr() == lbl_80197224)
                vVelocity *= TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnk14 + TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnk14;
            AProjectilePopperMine *pMine =
                (AProjectilePopperMine *)AProjectileManager::ms_pSingleton->Fire(0xF, vStart, vVelocity);
            if (pMine != TNULL) {
                pMine->SetMineOwner(this);
                pMine->m_iUnk58 = 0;
            }
        }
    } else if (pFrame->m_strName == s_strSoundImpact.m_oString) {
        PlayHitSound(0x103);
    }
}

void APopper::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    (void)a_pBreakpoint;
    if (pFrame->m_strName == lbl_801971D8 || pFrame->m_strName == lbl_8019726C) {
        if (GetPossessed() == 1)
            SetState(2, -1.0f);
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        return;
    }
    if (pFrame->m_strName == lbl_80197270) {
        if (GetPossessed() == 1) {
            SetState(2, -1.0f);
            m_oComponents.m_pMotor->SetSteeringEnabled(1);
        }
    } else if (pFrame->m_strName == lbl_80196F80 || pFrame->m_strName == lbl_8019722C) {
        if (GetPossessed() == 1) {
            SetState(2, -1.0f);
            SetWeapon(-1);
            m_oComponents.m_pMotor->SetSteeringEnabled(1);
        }
    } else {
        AEnemy::OnAnimationEnd(a_pBreakpoint, a_pEntry);
    }
}

void APopper::PlayStateAnimation(TINT a_iUnk)
{
    // Slot 137: entering a state plays its animation; turning (0x69) picks
    // the left or right turn by the side the motor's goal is on.
    switch (a_iUnk) {
    case 0x69: {
        ANTCharEntity *pChar = this;
        if (m_oComponents.GetBehaviour()->GetSelectedEnemy() != TNULL) {
            TVector4 vDelta;
            TVector4 vTarget;
            TVector4 vFacing;
            TVector4 vCross;
            m_oComponents.GetBehaviour()->GetEnemyPosition(&vTarget);
            vDelta = vTarget - GetTranslation();
            vDelta.NormaliseXZ();
            vFacing = pChar->GetFacing();
            vFacing.GetAngleBetweenVector(vDelta);
            vFacing.NormaliseXZ();
            vFacing.GetAngleBetweenVector(vDelta);
            vDelta.NormaliseXZ();
            vCross.CrossProduct(vDelta, vFacing);
            if (vCross.y >= 0.0f && m_pAnimD0->IsPlayingAnimation(lbl_80197290) == 0)
                m_pAnimD0->PlayAnimation(lbl_80197290);
            else if (m_pAnimD0->IsPlayingAnimation(lbl_8019728C) == 0)
                m_pAnimD0->PlayAnimation(lbl_8019728C);
            TurnTowardsSelectedEnemy();
        }
        break;
    }
    case 0x67:
        if (m_pAnimD0->IsPlayingAnimation(lbl_80196F80) == 0)
            m_pAnimD0->PlayAnimation(lbl_80196F80);
        break;
    case 0x68:
        if (m_pAnimD0->IsPlayingAnimation(lbl_8019722C) == 0)
            m_pAnimD0->PlayAnimation(lbl_8019722C);
        break;
    case 0:
    case 1:
        PlayAnimationOnce(this, lbl_801972C4);
        break;
    case 0x6B:
        PlayAnimationOnce(this, lbl_80197290);
        break;
    case 0x6A:
        PlayAnimationOnce(this, lbl_8019728C);
        break;
    case 0x1E:
        PlayAnimationOnce(this, lbl_8019726C);
        break;
    case 0x1F:
        PlayAnimationOnce(this, lbl_80197270);
        break;
    case 2:
        PlayAnimationOnce(this, lbl_801970A0);
        break;
    case 3:
    case 0xB:
    case 0xC:
    case 0xD:
        if (m_pAnimD0->IsPlayingAnimation(lbl_801971D8) == 0)
            m_pAnimD0->PlayAnimation(lbl_801971D8);
        break;
    case 0x83:
        if (m_pAnimD0->IsPlayingAnimation(lbl_801970A8) == 0)
            m_pAnimD0->PlayAnimation(lbl_801970A8);
        break;
    default:
        AEnemy::PlayStateAnimation(a_iUnk);
        break;
    }
    // The gun animation stops in state 0x68 and runs otherwise.
    if (m_pAnimD0->IsPlayingAnimation(lbl_80196F7C) == 1) {
        AToshiAnimationRef *pNode = m_pAnimD0->m_oAnimations.FindAnimationRef(lbl_80196F7C);
        if (a_iUnk == 0x68) {
            if (pNode != TNULL)
                pNode->SetWeight(0.0f);
        } else if (pNode != TNULL) {
            pNode->SetWeight(1.0f);
        }
    }
}

void APopper::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
}

void APopper::OnDeath()
{
    ANTCharEntity *pChar = this;
    m_fStunTimeLeft = -1.0f;
    m_iKnockedDown = 0;
    SetVisible(0);
    AExplosionManager *pEffects = AExplosionManager::ms_pSingleton;
    pEffects->StartExplosion(
        GetCentre(), lbl_80196F18, lbl_80196F14, TString8("fx_ddaytrooperexplosion", TNULL),
        TString8("fx_ddaytrooperexplosionadd", TNULL), 0,
        TVector4(0.99215698f, 0.55686003f, 0.29803899f, 1.0f), 1, 0.75f);
    m_pCollision->m_iFlags = 0;
    pChar->m_iCollisionFlags = 0;
    SetStunEffect(0);
    AEnemy::OnDeath();
}

void APopper::Reset(TINT a_iUnk)
{
    AEnemy::Reset(a_iUnk);
    APopperSchedule *pSchedule = FindComponent<APopperSchedule>();
    pSchedule->StartSchedule(1);
    if (a_iUnk != 0) {
        m_pPopperShield = new AShieldPopper((ANTWorldEntity *)this);
        m_pPopperShield->Raise();
        return;
    }
    if (m_pPopperShield != TNULL) {
        if (m_pPopperShield->IsUp() != 0)
            m_pPopperShield->Lower();
        delete m_pPopperShield;
        m_pPopperShield = TNULL;
    }
    APopperSchedule *pSchedule2 = FindComponent<APopperSchedule>();
    pSchedule2->m_iRunning = 0;
    pSchedule2->m_pManager->Reset();
}

void APopper::PossessedAttack()
{
    m_oComponents.m_pMotor->SetSteeringEnabled(0);
    m_oComponents.m_pMotor->StopImmediate();
    SetWeapon(0x1A);
    SetState(0x67, -1.0f);
}

void APopper::PossessedChargeAttack(TINT a_iUnk)
{
    // Each branch reads the motor through its own ANTCharEntity pointer, so
    // this + 0x10 is set up before the first motor call in both.
    if (a_iUnk == 1) {
        ANTCharEntity *pChar = this;
        pChar->m_oComponents.GetMotor()->SetSteeringEnabled(1);
        SetState(2, -1.0f);
        return;
    }
    ANTCharEntity *pChar = this;
    pChar->m_oComponents.GetMotor()->SetSteeringEnabled(0);
    m_oComponents.m_pMotor->StopImmediate();
    SetWeapon(0x1B);
    SetState(0x68, -1.0f);
}

void APopper::UpdateVisibility(void *a_pUnk, TINT a_iCount)
{
    AEnemy::UpdateVisibility(a_pUnk, a_iCount);
    if (m_pPopperShield != TNULL && m_pPopperShield->IsUp() != 0)
        m_pPopperShield->PreRenderUpdate();
}

inline void APopper::JumpAwayFrom(const TVector4 &a_rcFrom) {}

inline TINT APopper::GetEnemyType() { return 0x17; }

inline TINT APopper::CanBeFrozen() { return IsKnockedDown(); }

inline void APopper::StartKnockback(TINT /*a_iUnk*/, const TVector4 * /*a_pUnk*/) { StartKnockback1(); }

inline void APopper::LaunchKnockback(TINT /*a_iType*/) {}

inline TFLOAT APopper::GetChargeTime() { return -1.0f; }

inline TINT APopper::CanBeControlled() { return 1; }

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT APopper_StrippedMinusOne() { return -1.0f; }
