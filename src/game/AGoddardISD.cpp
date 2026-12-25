// Unit 0x7F0E86AC-0x7F0EAAFC: AGoddardISD (include/game/AGoddardISD.h).

#include <new>
// The original's .rodata has these headers' strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AGoddardISD.h"
#include "game/AGoddardISDBehaviour.h"
#include "game/AEnemyBehaviour.h"
#include "game/AGoddardISDSchedule.h"
#include "game/AAIPathFinder.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/APlayerBehaviour.h"
#include "game/AGoddardISDData.h"
#include "game/AProjectileManager.h"
#include "game/AExplosionManager.h"
#include "game/AGlowManagerView.h"
#include "game/ACollisionManager2.h"
#include "game/ASoundManager.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AWeaponGhostFist.h"
#include "toshi/T2SList.h"
#include "toshi/TString8.h"
#include "toshi/TPString8Static.h"

// Functions of units that are still the original's code.
TINT IsPickupMessage(TINT a_iState) __asm__("IsPickupMessage__Fi");

extern TPString8 g_strDdtrooperExplodeDark __asm__("g_strDdtrooperExplodeDark");
extern TPString8 g_strDdtrooperExplodeLight __asm__("g_strDdtrooperExplodeLight");

// The pooled names built by the static initialiser, in the original's order.
static TPString8Static s_strGoddardisd("goddardisd");
static TPString8Static s_strRecoil("recoil");
static TPString8Static s_strDeath("death");
static TPString8Static s_strImpactStart("ImpactStart");
static TPString8Static s_strSoundImpactGISD("SoundImpact");
static TPString8Static s_strGoddardClaw("goddard_claw");
static TPString8Static s_strGoddardPulse("goddard_pulse");
static TPString8Static s_strGoddardBeam("goddard_beam");
static TPString8Static s_strGoddardSpawn("goddard_spawn");
static TPString8Static s_strGoddardSpawnOut("goddard_spawnout");
static TPString8Static s_strSpin("spin");
static TPString8Static s_strShootRight("shoot_right");
static TPString8Static s_strShootLeft("shoot_left");
static TPString8Static s_strShootBeam("shoot_beam");
static TPString8Static s_strShootMove("shoot_move");
static TPString8Static s_strShootEnd("shoot_end");
static TPString8Static s_strLaserFlash("laser_flash");
static TPString8Static s_strGoddardImmShield("Goddard_Imm_Shield");

TClass *AGoddardISD::GetClass() const { return &ms_oClass; }
TObject *AGoddardISD::CreateTObject() { return new AGoddardISD(); }
TObject *AGoddardISD::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGoddardISD(); }

void AGoddardISD::InitialiseClass() {}
void AGoddardISD::DeinitialiseClass() {}

AGoddardISD::AGoddardISD()
    : AEnemy(s_strGoddardisd.m_oString)
{
    m_iClawActive = 0;
    m_iBeamState = -1;
    m_oLaser.Unk7F1DC898();
    m_pModel4F0 = TNULL;
    m_iSound4F4 = -1;
    m_oLaser.Create(
        0, 0.1f,
        g_pGoddardISDData->m_pWaitTimes->m_afUnk0[3] + g_pGoddardISDData->m_pWaitTimes->m_afUnk0[4] - 0.2f,
        0.1f);
    m_oLaser.m_pOwner = this;

    SetVisible(1);
    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();
    SetVisible(1);
    SetPlayerControlled(0);

    {
        TVector4 vColour(0.4f, 0.7f, 0.4f, 1.0f);
        SetHalfSize(vColour);
    }
    {
        ANTCharEntity *pThis = static_cast<ANTCharEntity *>(this);
        pThis->m_fSpeed = g_pGoddardISDData->m_pTuning->m_afUnk04[1];
        pThis->m_fMoveSpeed = g_pGoddardISDData->m_pTuning->m_afUnk04[2];
    }

    SetImmuneShield(1);

    FindComponent<AAIPathFinder>()->m_iMoveMask = 4;

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    m_iHealth = pChar->m_iMaxHealth = g_pGoddardISDData->m_pTuning->m_iUnk00;

    m_iBone408 = GetAnimatable()->GetModelRef()->GetBone(TString8("ch_slow_missile"));
    m_iBone40C = GetAnimatable()->GetModelRef()->GetBone(TString8("cb_l_finger02"));
    m_iBone410 = GetAnimatable()->GetModelRef()->GetBone(TString8("cb_r_finger02"));
    m_iBone414 = GetAnimatable()->GetModelRef()->GetBone(TString8("cb_body"));
    m_iTargetBone = m_iBone414;

    m_pModel4F0 = new ANTWorldEntityAnimated(s_strGoddardImmShield.m_oString);
    SetImmuneShield(0);
    AShadowManagerView::ms_pSingleton->AddShadow(static_cast<ANTCharEntity *>(this), 0.85f);
}

AGoddardISD::~AGoddardISD()
{
    SetHoverSound(0);
    if (m_pModel4F0 != TNULL)
        delete m_pModel4F0;
    m_oLaser.Unk7F1DCBC0(2);
}

void *AGoddardISD::CreateBehaviour()
{
    ANTCharEntity *pOwner = this;
    AEnemyBehaviour *pBehaviour = (AEnemyBehaviour *)AGoddardISDBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(pOwner);
    pBehaviour->m_pOwner = pOwner;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void AGoddardISD::CreateSchedule()
{
    ANTCharEntity *pOwner = this;
    AEnemySchedule *pSchedule = (AEnemySchedule *)AGoddardISDSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(pOwner);
    pSchedule->m_pOwner = pOwner;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

void AGoddardISD::Reset(TINT a_iUnk)
{
    if (a_iUnk)
        SetImmuneShield(1);
    else
        SetHoverSound(0);
    m_oLaser.Stop();
    AEnemy::Reset(a_iUnk);
}

void AGoddardISD::OnDeath()
{
    SetHoverSound(0);
    SetStunEffect(0);
    AExplosionManager::GetSingleton()->StartExplosion(GetCentre(),
        g_strDdtrooperExplodeLight, g_strDdtrooperExplodeDark,
        TString8("fx_ddaytrooperexplosion"), TString8("fx_ddaytrooperexplosionadd"), 0,
        TVector4(0.992156982421875f, 0.5568600296974182f, 0.2980389893054962f, 1.0f), 1, 0.75f);
    AEnemy::OnDeath();
    NotifyRemoved();
}

void AGoddardISD::Tick(TFLOAT a_fDeltaTime)
{
    AEnemy::Tick(a_fDeltaTime);
    if (m_pModel4F0 != TNULL) {
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_iBone414, oMatrix);
        }
        m_pModel4F0->SetPosition(oMatrix.GetTranslation());
    }
    TBOOL bPulse = TFALSE;
    switch (GetState()) {
    case 0x4A:
        UpdateAttack(a_fDeltaTime);
        break;
    case 0:
    case 1:
        bPulse = TTRUE;
        break;
    }
    // Far away (level of detail 2) the pulse is switched off.
    ANTCharEntity *pEntity = this;
    if (pEntity->m_iLOD == 2)
        SetHoverSound(TFALSE);
    else if (bPulse == TTRUE)
        SetHoverSound(TTRUE);
    if (m_iSound4F4 != -1)
        ASoundManager::ms_pSingleton->SetCuePosition(m_iSound4F4, m_vTranslation, 0.0f);
}

void AGoddardISD::SetHoverSound(TBOOL a_bOn)
{
    if (a_bOn == 1) {
        if (m_iSound4F4 == -1)
            m_iSound4F4 = ASoundManager::ms_pSingleton->PlayCue3D(0x123, m_vTranslation.AsVector3(), -1.0f);
    } else if (m_iSound4F4 != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound4F4);
        m_iSound4F4 = -1;
    }
}

void AGoddardISD::PreRenderUpdate()
{
    ANTCharEntity::PreRenderUpdate();
    AShadowManagerView *pUnk = &m_oLaser;
    TBOOL bActive = pUnk->m_iUnk6C != 0;
    if (bActive != 0)
        pUnk->UpdateBillboards();
}

void AGoddardISD::UpdateAttack(TFLOAT a_fDeltaTime)
{
    // Set on the first call (the compiler's guard flag, .sbss).
    static TFLOAT s_fAttackRatio = g_pGoddardISDData->m_pTuning->m_afUnk04[3] / g_pGoddardISDData->m_pWaitTimes->m_afUnk0[4];
    TMatrix44 oBoneMatrix;
    TVector4 vDirection;
    {
        TRef<AModelInstance> oModel(GetAnimatable()->GetModelRef());
        oModel->GetBoneMatrix(m_iBone408, oBoneMatrix);
    }
    TVector4 vStart = oBoneMatrix.GetTranslation();
    switch (m_iBeamState) {
    case 0: {
        TVector4 vTarget;
        ANTWorldEntity *pTarget = (ANTWorldEntity *)m_oComponents.m_pBehaviour->GetSelectedEnemy();
        if (pTarget == TNULL)
            vTarget = GetTranslation() + GetFacing() * 3.0f;
        else
            vTarget = pTarget->m_vTranslation;
        vDirection = vTarget - vStart;
        vDirection.RotateY(g_pGoddardISDData->m_pTuning->m_afUnk04[3] * -0.5f);
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vDirection);
        break;
    }
    case 2:
        m_vLaserSweep.RotateY(a_fDeltaTime * s_fAttackRatio);
        // fall through
    case 1: {
        vDirection = m_vLaserSweep;
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->SetFacing(vDirection);
        TVector4 vEnd;
        TraceBeam(vStart, m_vLaserSweep, vEnd);
        SetUnk4D0(vEnd);
        m_oLaser.Update(vStart, a_fDeltaTime);
        break;
    }
    case 3:
        StopBeam();
        break;
    }
}

// The original converts this to its ANTCharEntity base twice (once for the
// model, once for the later calls), in two registers.
void AGoddardISD::FireAtTarget()
{
    ANTCharEntity &rChar = GetChar();
    ANTWorldEntity *pTarget = (ANTWorldEntity *)m_oComponents.m_pBehaviour->GetSelectedEnemy();
    TMatrix44 oBoneMatrix;
    rChar.GetAnimatable()->GetModelRef()->GetBoneMatrix(m_iBone408, oBoneMatrix);
    TVector4 vStart = oBoneMatrix.GetTranslation();
    ANTCharEntity &rSelf = GetChar();
    TVector4 vTarget;
    TVector4 vVelocity;
    // Read and not used (the original copies the motor's vector too).
    vVelocity = m_oComponents.m_pMotor->GetFacing();
    if (pTarget == TNULL) {
        vTarget = GetTranslation() + rSelf.GetFacing() * 3.0f;
    } else {
        vTarget = pTarget->m_vTranslation;
        TFLOAT fDistance = 5.0f;
        ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(vTarget, TVector4::VEC_POSY, fDistance,
                    rSelf.m_pCollision, TNULL, 1, -0xB1, 0x27);
        if (pHit && pHit->m_iOwnerKind == 0)
            vTarget.y += fDistance;
    }
    m_vLaserSweep = vTarget - vStart;
    m_vLaserSweep.RotateY(g_pGoddardISDData->m_pTuning->m_afUnk04[3] * -0.5f);
    TVector4 vEnd = vStart + m_vLaserSweep;
    m_oLaser.Fire(&vStart, &vEnd);
}

void AGoddardISD::TraceBeam(const TVector4 &a_rFrom, const TVector4 &a_rDirection, TVector4 &a_rOut)
{
    TVector4 vDirection = a_rDirection;
    vDirection.Normalise();
    TFLOAT fDistance = g_pGoddardISDData->m_pRanges->m_afUnk0[14] + 3.0f;
    ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(a_rFrom, vDirection, fDistance, m_pCollision, TNULL,
                                                                    0, -0xB1, 0x27);
    if (pHit != TNULL) {
        if ((TUINT32)(pHit->m_iOwnerKind - 1) <= 1U) {
            TObject &rObject = *pHit->m_pOwner;
            ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
            rEntity.HandleMessage(static_cast<TObject *>(this), 0x48, const_cast<TVector4 *>(&a_rFrom));
        }
    } else {
        fDistance = g_pGoddardISDData->m_pRanges->m_afUnk0[14];
    }
    a_rOut = a_rFrom + vDirection * fDistance;
}

void AGoddardISD::StopBeam()
{
    AShadowManagerView *pUnk = &m_oLaser;
    TBOOL bActive = pUnk->m_iUnk6C != 0;
    if (bActive != 0) {
        m_iBeamState = -1;
        m_oLaser.Stop();
    }
}

void AGoddardISD::FireMissile(TINT a_iUnk)
{
    TVector4 vDirection;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(a_iUnk == 0 ? m_iBone40C : m_iBone410, oMatrix);
    }
    vDirection = oMatrix.AsBasisVector4(BASISVECTOR_UP);
    vDirection.NormaliseXZ();
    vDirection.y = 0.0f;
    vDirection.Multiply(g_pGoddardISDData->m_pTuning->m_afUnk04[4]);
    vDirection.w = 1.0f;
    AProjectileShotView *pShot = AProjectileManager::ms_pSingleton->Fire(4, oMatrix.GetTranslation(), vDirection);
    if (pShot != TNULL)
        pShot->m_pSummoner = this;
}

void AGoddardISD::HandleMessage(void *a_pUnk, TINT a_iState, TVector4 *a_pOut)
{
    if (m_oEnemyFlags2.IsSet(3)) {
        if (TakesDamageFrom(a_iState) != 0) {
            Die();
            return;
        }
    }
    switch (a_iState) {
    case 4:
    case 5:
    case 6:
    case 7:
        if (m_iImmune != 0)
            return;
        // fall through
    case 0x68:
    case 0x8B:
    case 0x8C:
        StopBeam();
        AEnemy::HandleMessage(a_pUnk, a_iState, a_pOut);
        return;
    case 0x1A:
    case 0x1B:
    case 0x1C:
        if (m_iImmune != 0) {
            StopBeam();
            SetImmuneShield(0);
            return;
        }
        break;
    }
    ANTCharEntity *pEntity = this;
    if (pEntity->m_iPossessed != 0 && IsPickupMessage(a_iState) != 0) {
        reinterpret_cast<ANTWorldEntity *>(pEntity->m_pPossessor)->HandleMessage(a_pUnk, a_iState, a_pOut);
        return;
    }
    if (TakesDamageFrom(a_iState) == 0) {
        ANTCharEntity::HandleMessage(a_pUnk, a_iState, a_pOut);
        return;
    }
    TVector4 vDirection;
    TVector4 vFacing;
    if (m_iImmune == 0) {
        ANTCharEntity *pTarget = static_cast<AEnemyBehaviour *>(m_pEnemyBehaviour)->FindPlayerEntity(a_iState);
        if (pTarget != TNULL)
            vDirection = pTarget->m_vTranslation - GetTranslation();
        else
            vDirection = *a_pOut;
        vFacing = GetFacing();
        vFacing.NormaliseXZ();
        vDirection.NormaliseXZ();
        TFLOAT fAngle = vFacing.GetAngleBetweenVector(vDirection);
        if ((fAngle >= -g_fHalfPi && fAngle <= g_fHalfPi) || IsResized() != 0) {
            StopBeam();
            AEnemy::HandleMessage(a_pUnk, a_iState, a_pOut);
            AGlowManagerView::ms_pSingleton->StartStunRing(static_cast<ANTCharEntity *>(this));
        }
    } else {
        AGlowManagerView::ms_pSingleton->StartStunRing(static_cast<ANTCharEntity *>(this));
    }
}

void AGoddardISD::SetImmuneShield(TINT a_iUnk)
{
    m_iImmune = a_iUnk;
    if (m_pModel4F0 != TNULL) {
        m_pModel4F0->SetVisible(a_iUnk);
        m_pModel4F0->SetInHash(a_iUnk);
    }
}


void AGoddardISD::PossessedAttack()
{
    SetState(0x4B, -1.0f);
}

void AGoddardISD::PossessedChargeAttack(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        ANTCharEntity *pEntity = this;
        if (pEntity->m_pAnimatable->m_oAnimations.FindRef(pEntity->m_pAnimatable->m_oAnimations.m_llAnimRefs, s_strGoddardBeam.m_oString) != 0)
            pEntity->m_pAnimatable->KillAllAnimations();
    } else {
        SetState(0x49, -1.0f);
    }
}

void AGoddardISD::PlayStateAnimation(TINT a_iState)
{
    switch (a_iState) {
    case 0x49: PlayLoopingAnimation(s_strGoddardPulse.m_oString); break;
    case 0x4B: PlayLoopingAnimation(s_strGoddardClaw.m_oString); m_iClawActive = 1; break;
    case 0x4D: PlayLoopingAnimation(s_strGoddardSpawnOut.m_oString); break;
    case 0x4C: PlayLoopingAnimation(s_strGoddardSpawn.m_oString); break;
    case 0x83: PlayLoopingAnimation(s_strDeath.m_oString); break;
    case 0x4A: PlayLoopingAnimation(s_strGoddardBeam.m_oString); m_iBeamState = 0; break;
    case 0x1F: AEnemy::PlayStateAnimation(2); break;
    case 0x1E: AEnemy::PlayStateAnimation(3); break;
    default: AEnemy::PlayStateAnimation(a_iState); break;
    }
}

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

void AGoddardISD::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = (AAnimationBreakpointFrame *)a_pUnk;
    if (pFrame->IsExactly(&AAnimationBreakpointFrame::ms_oClass)) {
        ANTCharEntity *pEntity = this;
        switch (GetState()) {
        case 0x49:
            if (pFrame->m_strName.GetPtr() == s_strShootLeft.m_oString.GetPtr())
                FireMissile(0);
            else if (pFrame->m_strName.GetPtr() == s_strShootRight.m_oString.GetPtr())
                FireMissile(1);
            break;
        case 0x4B:
            if (pFrame->m_strName.GetPtr() == s_strImpactStart.m_oString.GetPtr()) {
                m_iClawActive = 1;
                TINT iBone = 0x46;
                if (pEntity->m_iPossessed != 0)
                    iBone = 0x34;
                MeleeAttack(pEntity->GetFacing(), 1.7f, cosf(DegreesToRadians(140.0f)), iBone, 1,
                            TVector4::VEC_ZERO);
            }
            break;
        case 0x4A:
            if (pFrame->m_strName.GetPtr() == s_strShootBeam.m_oString.GetPtr()) {
                FireAtTarget();
                m_iBeamState = 1;
            } else if (pFrame->m_strName.GetPtr() == s_strShootMove.m_oString.GetPtr()) {
                m_iBeamState = 2;
            } else if (pFrame->m_strName.GetPtr() == s_strShootEnd.m_oString.GetPtr()) {
                m_iClawActive = 0;
                m_iBeamState = 3;
                // The original copies the motor's vector and never uses it.
                TVector4 vUnused = pEntity->m_oComponents.GetMotor()->GetFacing();
            }
            break;
        }
        if (pFrame->m_strName.GetPtr() == s_strSoundImpactGISD.m_oString.GetPtr())
            PlayHitSound(0xF9);
    }
}

void AGoddardISD::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pEntity = this;
    if (pEntity->m_pAnimatable->IsPlayingAnimation(s_strGoddardBeam.m_oString) != 0) {
        if (m_iBeamState == 1)
            pEntity->m_pAnimatable->SetAnimationSpeed(s_strGoddardBeam.m_oString, 0.05f / g_pGoddardISDData->m_pWaitTimes->m_afUnk0[3]);
        else if (m_iBeamState == 2)
            pEntity->m_pAnimatable->SetAnimationSpeed(s_strGoddardBeam.m_oString, 0.3f / g_pGoddardISDData->m_pWaitTimes->m_afUnk0[4]);
        else
            pEntity->m_pAnimatable->SetAnimationSpeed(s_strGoddardBeam.m_oString, 1.0f);
    }
    ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
}

void AGoddardISD::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName.GetPtr() == s_strGoddardClaw.m_oString.GetPtr()) {
        ANTCharEntity *pEntity = this;
        if (pEntity->m_iPossessed != 0)
            SetState(2, -1.0f);
        m_iClawActive = 0;
    } else if (pFrame->m_strName.GetPtr() == s_strGoddardPulse.m_oString.GetPtr()) {
        ANTCharEntity *pEntity = this;
        if (pEntity->m_iPossessed != 0 && pEntity->m_pAnimatable->m_oAnimations.GetMainAnimation() == 0)
            SetState(2, -1.0f);
    } else {
        AEnemy::OnAnimationEnd(a_pBreakpoint, a_pEntry);
    }
}

TClass AGoddardISD::ms_oClass("AGoddardISD", &AEnemy::ms_oClass,
                              AGoddardISD::CreateTObject, AGoddardISD::CreateTObjectInPlace,
                              AGoddardISD::InitialiseClass, AGoddardISD::DeinitialiseClass,
                              0x10000, sizeof(AGoddardISD), 16);

// The rest are the original's inline virtual functions: GCC writes them
// after the static initialiser, in the order of these definitions.
inline TINT AGoddardISD::GetEnemyType() { return 0xE; }
inline TFLOAT AGoddardISD::GetChargeTime() { return -1.0f; }
inline TINT AGoddardISD::CanBeFrozen()
{
    TINT iResult = 0;
    if (m_iImmune == 0 && AEnemy::CanBeFrozen() != 0)
        iResult = 1;
    return iResult;
}
inline void AGoddardISD::StartHitCooldown()
{
    m_fHitCooldown = g_pGoddardISDData->m_pTuning->m_afUnk04[5];
}

// Stand-in for a stripped function: its -1.0f sits after OnAnimationEnd's
// constants, before the vtables.
static TSTRIPPED void AGoddardISD_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; }
