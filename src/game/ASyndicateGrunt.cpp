// Unit 0x7F0C8FFC-0x7F0CB0C8: ASyndicateGrunt, the base of the syndicate
// grunts and troopers.
#include <new>
#include "game/AProjectileGruntBomb.h"
#include "toshi/TRenderName.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRandom.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMemory.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AAIPathFinder.h"
#include "game/ARandom.h"
#include "game/AGndMotorComponent.h"
#include "game/AModelInstance.h"
#include "game/ATimmyWeapon.h"
#include "game/ANTWorldEntity.h"
#include "game/AIceCube.h"
#include "game/AMotorComponentView.h"
#include "game/ANamedAnimationSet.h"
#include "game/APropBreakable.h"
#include "game/ASyndicateGrunt.h"
#include "game/AWalker.h"
#include "game/ASyndicateGruntMelee.h"
#include "game/ASyndicateGruntBomber.h"
#include "game/ASyndicateGruntW.h"
#include "game/ASyndicateGruntUWMelee.h"
#include "game/ASyndicateGruntUWBomber.h"
#include "game/ADoomsdayTrooper.h"
#include "game/ADoomsdayTrooperUW.h"
#include "game/ADoomsdayTrooperShielded.h"
#include "game/ADoomsdayTrooperShieldedUW.h"
#include "game/AGhostPirate.h"
#include "game/AGiantClam.h"
#include "game/APhaseSoldier.h"
#include "game/AGoddardISD.h"
#include "game/AGhostGuard.h"
#include "game/AGhostGeneric.h"
#include "game/AGhostRat.h"
#include "game/AVlad.h"
#include "game/AMiniFleabot.h"
#include "game/AFleabotBoss.h"
#include "game/APlankton.h"
#include "game/ACrocker.h"
#include "game/ACalamitous.h"
#include "game/ASyndicateGruntBehaviour.h"
#include "game/ASyndicateGruntSchedule.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/ASyndicateGruntData.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/ANTEntityManager.h"
#include "game/AProjectileManager.h"
#include "game/AShadowManagerView.h"
#include "game/AToyPool.h"
#include "game/AProjectile.h"
#include "game/AWalkerBehaviour.h"
#include "game/APopperBehaviour.h"
#include "game/APopper.h"
#include "game/AJackFenton.h"
#include "game/AJackFentonBehaviour.h"
#include "game/ADizzyStars.h"


// The pooled names built by this unit's static initialiser, in their order.
static TPString8Static s_strGruntgSG = "gruntg";
static TPString8Static s_strGruntwSG = "gruntw";
static TPString8Static s_strRecoilSG = "recoil";
static TPString8Static s_strShockSG = "shock";
static TPString8Static s_strSparkSG = "spark";
static TPString8Static s_strDeathSG = "death";
static TPString8Static s_strIdleLpSG = "idle_lp";
static TPString8Static s_strRunLpSG = "run_lp";
static TPString8Static s_strWalkLpSG = "walk_lp";
static TPString8Static s_strIdle2SG = "idle2";
static TPString8Static s_strGruntBombSG = "GruntBomb";
static TPString8Static s_strBombReleaseSG = "BombRelease";
static TPString8Static s_strGruntShockSG = "GruntShock";
static TPString8Static s_strImpactStartSG = "ImpactStart";
static TPString8Static s_strImpactEndSG = "ImpactEnd";
static TPString8Static s_strRestartSG = "restart";
static TPString8Static s_strKnockBackSG = "knockBack";
static TPString8Static s_strKnockDownSG = "knockDown";
static TPString8Static s_strStunnedSG = "stunned";
static TPString8Static s_strAwakenSG = "awaken";
static TPString8Static s_strSoundImpactSG = "SoundImpact";

TDEFINE_CLASS(ASyndicateGrunt, AEnemy, 0x10000, 16);

// Other units' functions called here. Every callee keeps its address name.
void GetBoneMatrix(TRef<AModelInstance> *a_pRef, TINT a_iBone, TMatrix44 &a_rMatrix) __asm__("GetBoneMatrix__14AModelInstanceiR9TMatrix44");
void ReturnToIdle(ANTWorldEntity *, TINT) __asm__("ReturnToIdle__13ANTCharEntityi");
TObject *CollideSweptAABB(ACollisionManager2 *, TVector4 *, const TVector4 *, const TVector4 *, const TFLOAT &,
    void *, void *, void *, void *, TFLOAT, TINT, TINT, TINT, TINT) __asm__("CollideSweptAABB__18ACollisionManager2RC8TVector4N21PfP8TVector4fPiPvT8iii");
void SetMatrix(void *a_pAnim, TFLOAT a_fTime) __asm__("SetMatrix__22ANTWorldEntityAnimatedRC9TMatrix44");
// AEnemyBehaviour slot 153 and AAIBehaviour slot 27 read an argument that
// their shared declarations lack; the address-named declarations are for the
// calls made through the objects' own code.

ASyndicateGrunt::ASyndicateGrunt(TINT a_iUnk0, TINT a_iUnk4)
    : AEnemy(a_iUnk0 == 0 ? s_strGruntgSG.m_oString : s_strGruntwSG.m_oString),
      m_iGruntType(a_iUnk4), m_iShockActive(0), m_iWantsRetreat(0), m_fIdleDelay(0.0f), m_iUnk418(0),
      m_fBombHoldTime(0.0f), m_pBomb(TNULL), m_iUnk424(0), m_iUnk428(0)
{
    ANTWorldEntityAnimated::SetVisible(1);
    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();
    SetPlayerControlled(0);
    ANTCharEntity::SetHalfSize(TVector4(0.2f, 0.45f, 0.2f, 1.0f));
    FindComponent<AAIPathFinder>()->m_iMoveMask = 4;
    ANTCharEntity *pChar = this;
    pChar->m_fSpeed = g_pGruntData->m_pAttack->m_fUnk0;
    pChar->m_fMoveSpeed = g_pGruntData->m_pAttack->m_fUnk4;
    pChar->m_iMaxHealth = g_pGruntData->m_pUnk0->m_iUnk0;
    m_iHealth = pChar->m_iMaxHealth;
    FindComponent<AGndMotorComponent>()->SetGroundFriction(1.0f);
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iBone404 = oModel->GetBone(TString8("ch_r_locator", TNULL));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        oModel->BlendToState(m_iGruntType, 0.0f);
    }
    AShadowManagerView::ms_pSingleton->AddShadow(pChar, 0.85f);
    m_pDizzyStars = new ADizzyStars(pChar, -0.4f);
    m_pToy = TNULL;
}

ASyndicateGrunt::~ASyndicateGrunt()
{
    if (m_pDizzyStars != TNULL)
        delete m_pDizzyStars;
}

// The model of the entity's animation object (an inline the original's
// units share; it takes the entity as ANTWorldEntityAnimated).
static inline TRef<AModelInstance> GetModelRef(ANTWorldEntityAnimated *a_pEntity)
{
    return a_pEntity->m_pAnimatable->GetModelRef();
}

void *ASyndicateGrunt::CreateBehaviour()
{
    ASyndicateGruntBehaviour *pBehaviour = (ASyndicateGruntBehaviour *)
        ASyndicateGruntBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(static_cast<ANTWorldEntity *>(this));
    pBehaviour->m_pOwner = static_cast<ANTWorldEntity *>(this);
    pBehaviour->GetListNode()->InsertAfter(&static_cast<ANTWorldEntity *>(this)->m_oComponentList.m_oRoot);
    ((AEntityComponentList *)&(static_cast<ANTWorldEntity *>(this)->m_oComponents.m_pMotor))->AddComponent(pBehaviour);
    return pBehaviour;
}

void ASyndicateGrunt::CreateSchedule()
{
    ASyndicateGruntSchedule *pSchedule = (ASyndicateGruntSchedule *)
        ASyndicateGruntSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(static_cast<ANTWorldEntity *>(this));
    pSchedule->m_pOwner = static_cast<ANTWorldEntity *>(this);
    pSchedule->GetListNode()->InsertAfter(&static_cast<ANTWorldEntity *>(this)->m_oComponentList.m_oRoot);
    ((AEntityComponentList *)&(static_cast<ANTWorldEntity *>(this)->m_oComponents.m_pMotor))->AddComponent(pSchedule);
}

void ASyndicateGrunt::Reset(TINT a_iUnk)
{
    m_iUnk418 = a_iUnk ^ 1;
    AEnemy::Reset(a_iUnk);
}

void ASyndicateGrunt::Tick(TFLOAT a_fDeltaTime)
{
    AEnemy::Tick(a_fDeltaTime);
    m_fTimeSinceShot += a_fDeltaTime;
    if (m_pBomb != 0) {
        m_fBombHoldTime += a_fDeltaTime;
        if (m_fBombHoldTime > 2.2f)
            ClearProjectile();
    }
    TINT eState = GetState();
    switch (eState) {
    case 0x21:
    case 0x22:
        m_fTimeSinceShot = 0.0f;
        if (m_iShockActive != 0)
            CheckShockContact();
        break;
    }
    m_pDizzyStars->Update(a_fDeltaTime);
}

void ASyndicateGrunt::CheckShockContact()
{
    static TVector4 s_vShockExtent(0.1f, 0.1f, 0.1f, 1.0f);
    // The shock: a short sweep down from the hand bone.
    TMatrix44 oMatrix;
    GetModelRef(this)->GetBoneMatrix(m_iBone404, oMatrix);
    ANTCharEntity *pChar = this;
    TVector4 vNormal;
    TINT iOut;
    TFLOAT fDelta = 0.05f;
    ACollisionObject *pHit = (ACollisionObject *)ACollisionManager2::ms_pSingleton->CollideSweptAABB(
        oMatrix.GetTranslation(), s_vShockExtent, TVector4::VEC_NEGY, &fDelta, &vNormal, 0.0f, &iOut, pChar->m_pCollision, TNULL, 0,
        -0x93, 0x27);
    if (pHit == TNULL || (TUINT)(pHit->m_iOwnerKind - 1) > 1)
        return;
    TObject &rObject = *pHit->m_pOwner;
    ANTCharEntity &rTarget = static_cast<ANTCharEntity &>(rObject);
    if ((pChar->m_iPossessed == 0 && FindComponent<AAIBehaviour>()->IsTargetValid(&rTarget) != 0) ||
        (pChar->m_iPossessed == 1 &&
         reinterpret_cast<ANTWorldEntity *>(pChar->m_pPossessor)->FindComponent<AAIBehaviour>()->IsTargetValid(&rTarget) != 0)) {
        TVector4 vHit = oMatrix.GetTranslation();
        if (pChar->m_iPossessed == 1)
            rTarget.HandleMessage(static_cast<TObject *>(this), 0x2D, &vHit);
        else
            rTarget.HandleMessage(static_cast<TObject *>(this), 0x3C, &vHit);
        if (CanAttackTarget(&rTarget))
            m_iShockActive = 0;
    }
}

void ASyndicateGrunt::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    ClearProjectile();
    AEnemy::HandleMessage(a_pUnk, a_iUnk, a_pOut);
}

void ASyndicateGrunt::OnDeath()
{
    SetStunEffect(0);
    m_iWantsRetreat = 0;
    ClearProjectile();
    AEnemy::OnDeath();
}

void ASyndicateGrunt::StartKnockback1()
{
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(this);
    if (pEntity->m_iPossessed == 1) {
        SetState(3, -1.0f);
        return;
    }
    if (IsKnockedDown() == 1)
        static_cast<ANTWorldEntity *>(this)->FindComponent<ASyndicateGruntSchedule>()->StartSchedule(0x17);
    else
        static_cast<ANTWorldEntity *>(this)->FindComponent<ASyndicateGruntSchedule>()->StartSchedule(0x26);
}

void ASyndicateGrunt::StartHitCooldown()
{
    TFLOAT *pf = &static_cast<ANTCharEntity *>(this)->m_fHitCooldown;
    switch (m_iGruntType) {
    case 0: *pf = g_pGruntData->m_pAttack->m_fHitCooldown; return;
    case 2: *pf = g_pGruntData->m_pAttack->m_fUnk10; return;
    case 1: *pf = g_pGruntData->m_pAttack->m_fUnk14; return;
    }
}

void ASyndicateGrunt::ClearProjectile()
{
    if (m_pBomb != TNULL) {
        m_fBombHoldTime = 0.0f;
        // The shock is a projectile (its vtable pointer is AProjectileShotView's
        // word at 0x8): Unk06 (vtable offset 0x38) ends it.
        reinterpret_cast<AProjectile *>(m_pBomb)->Finish();
        m_pBomb = TNULL;
    }
}

void ASyndicateGrunt::PlayStateAnimation(TINT a_iState)
{
    switch (a_iState) {
    case 0x21:
        if (m_pAnimatable->IsPlayingAnimation(s_strShockSG.m_oString) == 0) {
            if (GetPossessed() == 1) {
                m_oComponents.m_pMotor->StopImmediate();
                m_oComponents.m_pMotor->SetMovementLocked(1);
            }
            m_pAnimatable->PlayAnimation(s_strShockSG.m_oString);
            SetStateTimeOut(m_pAnimatable->m_oAnimations.GetNamedAnimationSet()->GetAnimation(s_strShockSG.m_oString)->m_fDuration);
        }
        break;
    case 0x22:
        if (m_pAnimatable->IsPlayingAnimation(s_strSparkSG.m_oString) == 0) {
            if (m_iPossessed == 1) {
                m_oComponents.m_pMotor->StopImmediate();
                m_oComponents.m_pMotor->SetMovementLocked(1);
            }
            m_pAnimatable->PlayAnimation(s_strSparkSG.m_oString);
        }
        break;
    case 0x83:
        PlayLoopingAnimation(s_strDeathSG.m_oString);
        break;
    case 0x1F:
        PlayLoopingAnimation(s_strStunnedSG.m_oString);
        break;
    case 0x20:
        PlayLoopingAnimation(s_strAwakenSG.m_oString);
        break;
    case 0x1E:
        PlayLoopingAnimation(s_strRecoilSG.m_oString);
        break;
    case 0x1B:
        PlayLoopingAnimation(s_strIdleLpSG.m_oString);
        break;
    default:
        AEnemy::PlayStateAnimation(a_iState);
        break;
    }
}

void ASyndicateGrunt::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    if (GetState() == 2) {
        m_fIdleDelay -= a_fDeltaTime;
        if (m_fIdleDelay <= 0.0f && m_pAnimatable->IsPlayingAnimation(s_strIdle2SG.m_oString) == 0) {
            m_pAnimatable->PlayAnimation(s_strIdle2SG.m_oString);
            m_fIdleDelay = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(3.0f, 7.0f);
        } else if (m_pAnimatable->IsPlayingAnimation(s_strIdle2SG.m_oString) == 0 &&
                   m_pAnimatable->IsPlayingAnimation(s_strIdleLpSG.m_oString) == 0) {
            m_pAnimatable->PlayAnimation(s_strIdleLpSG.m_oString);
        }
    } else {
        ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
    }
}

void ASyndicateGrunt::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    const TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    if (pFrame->GetClass() != pClass)
        return;
    if (pFrame->m_strName == s_strImpactStartSG.m_oString) {
        m_iShockActive = 1;
    } else if (pFrame->m_strName == s_strImpactEndSG.m_oString) {
        m_iShockActive = 0;
    } else if (pFrame->m_strName == s_strGruntBombSG.m_oString) {
        // Throws a bomb from the hand bone, forward and up.
        TVector4 vStart;
        TVector4 vVelocity;
        TMatrix44 oBone;
        GetModelRef(this)->GetBoneMatrix(m_iBone404, oBone);
        ANTCharEntity *pChar = this;
        vStart = oBone.GetTranslation();
        vVelocity = pChar->GetFacing();
        vVelocity.y = -2.0f;
        vVelocity.Multiply(3.5f);
        ClearProjectile();
        m_pBomb = AProjectileManager::ms_pSingleton->Fire(0, vStart, vVelocity);
        if (m_pBomb != TNULL) {
            m_fBombHoldTime = 0.0f;
            m_pBomb->m_pShooter = pChar;
            m_pBomb->SetBone(m_iBone404);
        }
    } else if (pFrame->m_strName == s_strBombReleaseSG.m_oString) {
        if (m_pBomb != TNULL) {
            TVector4 vVelocity;
            vVelocity = GetFacing();
            vVelocity.y = -2.0f;
            vVelocity.Multiply(3.5f);
            ((AProjectileGruntBomb *)m_pBomb)->Launch(vVelocity);
            m_pBomb = TNULL;
        }
    } else if (pFrame->m_strName == s_strGruntShockSG.m_oString) {
        TVector4 vPosition;
        TMatrix44 oBone;
        GetModelRef(this)->GetBoneMatrix(m_iBone404, oBone);
        ANTCharEntity *pChar = this;
        vPosition = oBone.GetTranslation();
        TINT iId = 0x3D;
        if (pChar->m_iPossessed != 0)
            iId = 0x2E;
        AShockwaveManager::ms_pSingleton->StartShockwave(pChar, iId, &vPosition, 0, 1.0f, 16.0f, -90.0f, 0.35f);
    } else if (pFrame->m_strName == s_strSoundImpactSG.m_oString) {
        PlayHitSound(0x108);
    }
}

void ASyndicateGrunt::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName == s_strShockSG.m_oString && GetPossessed() == 1) {
        m_oComponents.m_pMotor->SetMovementLocked(0);
        SetState(2, -1.0f);
    } else if (pFrame->m_strName == s_strSparkSG.m_oString && GetPossessed() == 1) {
        m_oComponents.m_pMotor->SetMovementLocked(0);
        ANTWorldEntityAnimated *pAnimated = this;
        if (pAnimated->m_pAnimatable->m_oAnimations.GetMainAnimation() == 0)
            SetState(2, -1.0f);
    } else if (pFrame->m_strName == s_strKnockDownSG.m_oString) {
        ((AAnimatableObject *)a_pBreakpoint)->PlayAnimation(s_strRestartSG.m_oString);
        m_oComponents.m_pMotor->StopImmediate();
    } else if (pFrame->m_strName == s_strRestartSG.m_oString) {
        m_oComponents.m_pMotor->SetFaceVelocity(1);
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        m_oComponents.m_pMotor->StopImmediate();
        if (IsDead() == 0) {
            if (GetPossessed() != 1)
                ReturnToIdle(1);
            else
                SetState(2, -1.0f);
        }
    } else if (pFrame->m_strName == s_strKnockBackSG.m_oString) {
        if (GetState() != 0xC && GetState() != 0xD) {
            m_oComponents.m_pMotor->SetSteeringEnabled(1);
            if (IsDead() == 0) {
                if (GetPossessed() != 0)
                    SetState(2, -1.0f);
                else
                    ReturnToIdle(1);
            }
        }
    }
    AEnemy::OnAnimationEnd(a_pBreakpoint, a_pEntry);
}

void ASyndicateGrunt::SetState(TINT a_iState, TFLOAT a_fTime)
{
    if (a_iState == 0x14)
        return;
    if (a_iState != 3 && a_iState != 0x81 && a_iState != 0xB
        && a_iState != 0xC && a_iState != 0xD) {
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        m_oComponents.m_pMotor->SetFaceVelocity(1);
    }
    AEnemy::SetState(a_iState, a_fTime);
}

void ASyndicateGrunt::StartKnockback3(const TVector4 &a_rcDirection)
{
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(this);
    if (pEntity->m_iPossessed == 1) {
        SetState(0xB, -1.0f);
        return;
    }
    ((ANTWorldEntity *)pEntity)->FindComponent<ASyndicateGruntSchedule>()->StartSchedule(0x27);
}

void ASyndicateGrunt::StartKnockback2(const TVector4 &a_rcDirection)
{
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(this);
    if (pEntity->m_iPossessed == 1) {
        SetState(0x81, -1.0f);
        return;
    }
    ((ANTWorldEntity *)pEntity)->FindComponent<ASyndicateGruntSchedule>()->StartSchedule(0x26);
}

void ASyndicateGrunt::PossessedAttack()
{
    ClearProjectile();
    SetState(0x21, -1.0f);
}

void ASyndicateGrunt::PossessedChargeAttack(TINT /* a_iUnk */)
{
    SetWeapon(6);
    SetState(0x22, -1.0f);
}

// Stand-in for a function the linker removed: its only trace is a second
// -1.0f after PossessedChargeAttack's.
static TSTRIPPED TFLOAT StrippedNegOne() { return -1.0f; }

inline TINT ASyndicateGrunt::GetEnemyType() { return 0; }
inline TFLOAT ASyndicateGrunt::GetAttackMemoryTime() { return g_pGruntData->m_pMemory->m_fUnk0; }
// Its 1.0f comes after the class name in .rodata: deferred inline
// functions are compiled after the static initialiser.
inline TFLOAT ASyndicateGrunt::GetChargeTime() { return 1.0f; }
inline TBOOL ASyndicateGrunt::CanBeKnockedDown() { return TTRUE; }
inline TBOOL ASyndicateGrunt::CanBeLaunched() { return TTRUE; }
