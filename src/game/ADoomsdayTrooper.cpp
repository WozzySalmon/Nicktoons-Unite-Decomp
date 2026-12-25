// Unit 0x7F0CDF68-0x7F0D1874: ADoomsdayTrooper, the Doomsday trooper enemy.
// It owns a behaviour, a schedule, a shield and a missile/aim helper, and
// switches between its pooled animation names on animation breakpoints.
#include <new>
// The original has TRenderName.h's message, TTextureFactory.h's two HAL
// names and the three ribbon-particle names after its "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AWeaponFoamGloves.h"
#include "toshi/TObject.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"
#include "toshi/TMath.h"
#include "game/AAnimatableObject.h"
#include "game/ADoomsdayTrooper.h"
#include "game/APlayerBehaviour.h"
#include "game/ADoomsdayTrooperBehaviour.h"
#include "game/ADoomsdayTrooperSchedule.h"
#include "game/AAIPathFinder.h"
#include "game/AMotorComponent.h"
#include "game/AModelInstance.h"
#include "game/AIceCube.h"
#include "game/AEnemyBehaviour.h"
#include "game/AProjectileDoomsdayLaser.h"
#include "game/AProjectileManager.h"
#include "game/AModelManager.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ADoomsdayTrooperData.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ADizzyStars.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AShadowManagerView.h"
#include "game/AExplosionManager.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AAISchedule.h"
#include "game/AAINavigator.h"
#include "game/AGndMotorComponent.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"

// The three ribbon effect names follow the HAL names in the original's
// .rodata: strings of inline functions the linker removed (as in AGhost.cpp).
// These stand-ins give them.
static TSTRIPPED const TCHAR *ADoomsdayTrooper_StrippedRibbon1() { return "ribbon_particles"; }

static TSTRIPPED const TCHAR *ADoomsdayTrooper_StrippedRibbon2() { return "interp_ribbon_particles"; }

static TSTRIPPED const TCHAR *ADoomsdayTrooper_StrippedRibbon3() { return "bone_ribbon_particles"; }

// The pooled animation names, in the order of this unit's static initialiser.
static TPString8Static s_strDoomsdayName __asm__("s_strDoomsdayName") = "doomsday";

static TPString8Static s_strDoomsdayUWName __asm__("s_strDoomsdayUWName") = "doomsdayuw";

static TPString8Static s_strRecoil __asm__("s_strRecoil_ADoomsdayTrooper") = "recoil";

static TPString8Static s_strSpin __asm__("s_strSpin_ADoomsdayTrooper") = "spin";

static TPString8Static s_strDeath __asm__("s_strDeath_ADoomsdayTrooper") = "death";

static TPString8Static s_strRestart __asm__("s_strRestart") = "restart";

static TPString8Static s_strKnockDown __asm__("s_strKnockDown") = "knockDown";

static TPString8Static s_strKnockStand __asm__("s_strKnockStand") = "knockStand";

static TPString8Static s_strKnockBStart __asm__("s_strKnockBStart") = "knockBStart";

static TPString8Static s_strKnockDBHit __asm__("s_strKnockDBHit") = "knockDB_Hit";

static TPString8Static s_strKnockDownBack __asm__("s_strKnockDownBack") = "knock_down_back";

static TPString8Static s_strImpactStart __asm__("s_strImpactStart_ADoomsdayTrooper") = "ImpactStart";

static TPString8Static s_strImpactEnd __asm__("s_strImpactEnd_ADoomsdayTrooper") = "ImpactEnd";

static TPString8Static s_strSoundImpact __asm__("s_strSoundImpact_ADoomsdayTrooper") = "SoundImpact";

static TPString8Static s_strTriggerFront __asm__("s_strTriggerFront") = "TriggerFront";

static TPString8Static s_strTriggerBack __asm__("s_strTriggerBack") = "TriggerBack";

static TPString8Static s_strTrigger __asm__("s_strTrigger") = "Trigger";

static TPString8Static s_strMissileAim __asm__("s_strMissileAim") = "doomsday_missile_aim";

static TPString8Static s_strMissileCharge __asm__("s_strMissileCharge") = "doomsday_missile_charge";

static TPString8Static s_strMissileFire __asm__("s_strMissileFire") = "doomsday_missile_fire";

static TPString8Static s_strMissileEnd __asm__("s_strMissileEnd") = "doomsday_missile_end";

static TPString8Static s_strDashHold __asm__("s_strDashHold") = "dash_hold";

static TPString8Static s_strDashCharge __asm__("s_strDashCharge") = "dash_charge";

static TPString8Static s_strDashSlowdown __asm__("s_strDashSlowdown") = "dash_slowdown";

static TPString8Static s_strDashBrake __asm__("s_strDashBrake") = "dash_brake";

static TPString8Static s_strDoomsdayDash __asm__("s_strDoomsdayDash") = "doomsday_dash";

static TPString8Static s_strBlockStart __asm__("s_strBlockStart") = "doomsday_blockstart";

static TPString8Static s_strBlockLoop __asm__("s_strBlockLoop") = "doomsday_blockloop";

static TPString8Static s_strBlockEnd __asm__("s_strBlockEnd") = "doomsday_blockend";

static TPString8Static s_strStunned __asm__("s_strStunned_ADoomsdayTrooper") = "stunned";

static TPString8Static s_strStunnedAwaken __asm__("s_strStunnedAwaken_ADoomsdayTrooper") = "stunnedAwaken";

static TPString8Static s_strStunnedFlinch __asm__("s_strStunnedFlinch_ADoomsdayTrooper") = "stunnedFlinch";

static TPString8Static s_strIdle __asm__("s_strIdle_ADoomsdayTrooper") = "idle_lp";

// Entry points in units that are still the original's code, named by address.
void DestroyInstance(void *a_pUnk, void *a_pModel) __asm__("DestroyInstance__13AModelManagerP14AModelInstance");

void *CreateInstance(void *a_pUnk, const TString8 &a_rName) __asm__("CreateInstance__13AModelManagerRC8TString8");

TFLOAT cosf(TFLOAT a_fValue) __asm__("cosf");

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

TFLOAT asinf(TFLOAT a_fValue) __asm__("__ieee754_asinf");

TFLOAT sqrtf(TFLOAT a_fUnk) __asm__("__ieee754_sqrtf");

ANTWorldEntity *FindPlayerEntity(void *a_pUnk, TINT a_iUnk) __asm__("FindPlayerEntity__15AEnemyBehaviouri"); // AEnemyBehaviour::FindPlayerEntity

extern void *g_pModelManager __asm__("g_pModelManager");

extern TPString8 g_strDdtrooperExplodeDark __asm__("g_strDdtrooperExplodeDark");

extern TPString8 g_strDdtrooperExplodeLight __asm__("g_strDdtrooperExplodeLight");

extern TPString8 g_strDdtrooperFiringglow __asm__("g_strDdtrooperFiringglow");

extern const TFLOAT g_fHalfPi __asm__("g_fHalfPi");

extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

extern const TINT g_uiSolidCollisionFlags __asm__("g_uiSolidCollisionFlags");

extern const TINT g_uiCharacterCollisionFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");

extern TFLOAT g_fTrooperAttackCos __asm__("g_fTrooperAttackCos");

extern TINT g_iTrooperAttackCosReady __asm__("g_iTrooperAttackCosReady");

extern TFLOAT g_fTrooperFrontCos __asm__("g_fTrooperFrontCos");

extern TINT g_iTrooperFrontCosReady __asm__("g_iTrooperFrontCosReady");

TDEFINE_CLASS(ADoomsdayTrooper, AEnemy, 0x10000, 16);

inline const TCHAR *ADoomsdayTrooper::UnkStrippedEmpty() { return ""; }

ADoomsdayTrooper::ADoomsdayTrooper(TINT a_iUnk)
    : AEnemy((a_iUnk == 0 ? s_strDoomsdayName : s_strDoomsdayUWName).m_oString),
      m_iDashing(0), m_iImpacting(0), m_iUnk420(0), m_pMissileEffect(TNULL), m_fGlowTurnTime(0.0f),
      m_fUnk448(0.0f), m_fRecoil2(0.0f), m_iDashStep(-1),
      m_oShield(static_cast<ANTCharEntity *>(this))
{
    m_iKnockback = 0;
    m_iFrozenInIce = 0;
    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();
    FindComponent<AAIPathFinder>()->m_iMoveMask = 4;
    ANTCharEntity *pChar = this;
    pChar->ANTWorldEntityAnimated::SetVisible(1);
    pChar->SetPlayerControlled(0);
    pChar->ANTCharEntity::SetHalfSize(TVector4(0.4f, 0.7f, 0.4f, 1.0f));
    pChar->m_fSpeed = 2.0f;
    pChar->m_fMoveSpeed = 2.0f;
    pChar->m_iMaxHealth = GetStartHealth();
    m_iHealth = pChar->m_iMaxHealth;
    FindComponent<AMotorComponent>()->SetMaxSpeed(0.6f);
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iWeaponTipBone = oModel->GetBone(TString8("ch_weapon_tip_locator"));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iWeaponButtBone = oModel->GetBone(TString8("ch_weapon_butt_locator"));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iForearmBone = oModel->GetBone(TString8("c_r_forearm"));
    }
    m_oEntityFlags.Set(2, TFALSE);
    AShadowManagerView::ms_pSingleton->AddShadow(pChar, 1.0f);
    m_pDizzyStars = new ADizzyStars(pChar, -0.4f);
}

ADoomsdayTrooper::~ADoomsdayTrooper()
{
    if (m_pModel428) {
        AModelInstance *pModel = m_pModel428;
        m_pModel428 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pDizzyStars != TNULL)
        delete m_pDizzyStars;
}

void *ADoomsdayTrooper::CreateBehaviour()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    ADoomsdayTrooperBehaviour *pBehaviour =
        (ADoomsdayTrooperBehaviour *)ADoomsdayTrooperBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(pChar);
    pBehaviour->m_pOwner = pChar;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void ADoomsdayTrooper::CreateSchedule()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    ADoomsdayTrooperSchedule *pSchedule =
        (ADoomsdayTrooperSchedule *)ADoomsdayTrooperSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(pChar);
    pSchedule->m_pOwner = pChar;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.AddComponent(pSchedule);
}

void ADoomsdayTrooper::Reset(TINT a_iUnk)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    m_iFrozenInIce = 0;
    m_fShieldUpDelay = 0.0f;
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iSpineBone = oModel->GetBone(TString8("c_spine"));
    }
    AEnemy::Reset(a_iUnk);
    m_oUnk43C.Reset();
    FindComponent<ADoomsdayTrooperSchedule>()->StartSchedule(1);
}

void ADoomsdayTrooper::Tick(TFLOAT a_fDeltaTime)
{
    AEnemy::Tick(a_fDeltaTime);

    if (m_oUnk43C.Tick(a_fDeltaTime)) {
        ANTCharEntity *pChar = this;
        m_iLastAttack = -1;
        pChar->m_iKnockbackKind = 0;
        m_oUnk43C.Reset();
    }
    ANTCharEntity *pChar = this;

    switch (GetState()) {
    case 0x2C:
        switch (m_iDashStep) {
        case 2:
            // The slide slows down by 50 a second.
            m_fRecoil -= a_fDeltaTime * 50.0f;
            if (m_fRecoil < 0.0f)
                m_fRecoil = 0.0f;
        case 1:
            UpdateCharge(a_fDeltaTime);
            break;
        }
        break;
    case 0x27:
    case 0x28:
    case 0x29:
        FireMissile();
        break;
    }

    if (m_fShieldUpDelay > 0.0f) {
        m_fShieldUpDelay -= a_fDeltaTime;
        if (m_fShieldUpDelay < 0.0f) {
            SetShieldUp(1);
            if (m_pAnimatable->IsPlayingAnimation(s_strBlockStart.m_oString) != 0
                || m_pAnimatable->IsPlayingAnimation(s_strBlockLoop.m_oString) != 0)
                PlayLoopingAnimation(s_strBlockEnd.m_oString);
        }
    }

    TMatrix44 mBone;
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_iWeaponTipBone, mBone);
    }
    m_oDashEffect.Update(&mBone.GetTranslation(), a_fDeltaTime);
    UpdateMissileEffect(a_fDeltaTime);
    if (m_oShield.IsUp())
        m_oShield.Tick(a_fDeltaTime);
}

void ADoomsdayTrooper::PutInPoofer()
{
    m_fShieldUpDelay = 0.0f;
    AEnemy::PutInPoofer();
}

void ADoomsdayTrooper::PreRenderUpdate()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    pChar->ANTCharEntity::PreRenderUpdate();
    if (RefDiffers(0, &m_pModel428) != 0)
        m_pModel428->UpdateBillboard();
}

void ADoomsdayTrooper::SetState(TINT a_iState, TFLOAT a_fTime)
{
    // The motor is read through the ANTCharEntity pointer (so this + 0x10 is
    // set up at entry); the state calls below go through this.
    ANTCharEntity *pChar = this;
    AGndMotorComponent *pMotor =
        static_cast<AGndMotorComponent *>(static_cast<AMotorComponent *>(pChar->m_oComponents.GetMotor()));
    if (pMotor != TNULL)
        pMotor->m_iDashing = 0;

    if (GetState() == 0x23)
        Unk7F0D054C();
    else if (GetState() == 0x29)
        StopMissileEffect();
    else if (a_iState == 2)
        PlayLoopingAnimation(s_strIdle.m_oString);

    if (a_iState != 3 && a_iState != 0x81 && a_iState != 0xB && a_iState != 0xC && a_iState != 0xD) {
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        m_oComponents.m_pMotor->SetFaceVelocity(1);
    }
    AEnemy::SetState(a_iState, a_fTime);
}

void ADoomsdayTrooper::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    // While the shield is up the shield takes the hit. Otherwise the hit is
    // ignored in state 0x23 (unless its kind is 0x11 or 0x8C). When
    // `HasShield` is set, AEnemy only gets it if there is an output
    // vector, the behaviour finds the attacker, and the angle between the
    // facing and the direction to the attacker passes both tests against
    // g_fHalfPi.
    if (m_oShield.IsUp()) {
        m_oShield.HandleMessage(a_pUnk, a_iUnk, a_pOut);
        return;
    }
    if (GetState() == 0x23 && m_iImpacting == 1 && a_iUnk != 0x11 && a_iUnk != 0x8C)
        return;
    if (HasShield() != 0) {
        if (a_pOut == TNULL)
            return;
        ANTCharEntity *pTarget = static_cast<AEnemyBehaviour *>(m_pEnemyBehaviour)->FindPlayerEntity(a_iUnk);
        if (pTarget == TNULL)
            return;
        TVector4 vDir = pTarget->GetTranslation() - GetTranslation();
        vDir.NormaliseXZ();
        TVector4 vFacing = GetFacing();
        vFacing.NormaliseXZ();
        TFLOAT fAngle = vFacing.GetAngleBetweenVector(vDir);
        if (fAngle > -g_fHalfPi || fAngle < g_fHalfPi)
            return;
        AEnemy::HandleMessage(a_pUnk, a_iUnk, a_pOut);
    } else {
        AEnemy::HandleMessage(a_pUnk, a_iUnk, a_pOut);
    }
}

void ADoomsdayTrooper::OnPlayerAttack(ANTWorldEntity *a_pEntity, TINT a_iUnk)
{
    // Once the 0x440 counter is past 1, an entity whose behaviour range
    // (slot 25) contains its distance from this trooper (behaviour slot 54),
    // and which is no farther than this trooper's slot-60 range, sends the
    // schedule to state 0x1F.
    if (m_oUnk43C.m_iCount > 1) {
        TFLOAT fMin;
        TFLOAT fMax;
        a_pEntity->m_oComponents.m_pBehaviour->GetAttackRange(&fMin, &fMax);
        TFLOAT fDistance = static_cast<AEnemyBehaviour *>(m_pEnemyBehaviour)->GetDistanceSqTo(a_pEntity);
        if (fMin * fMin > fDistance || fDistance > fMax * fMax)
            return;
        TFLOAT fA;
        TFLOAT fRange;
        TFLOAT fB;
        static_cast<AEnemyBehaviour *>(static_cast<AAIBehaviour *>(m_oComponents.m_pBehaviour))
            ->GetPreferredRange(&fA, &fRange, &fB, 9);
        if (fDistance > fRange * fRange)
            return;
        FindComponent<ADoomsdayTrooperSchedule>()->StartSchedule(0x1F);
    }
}

void ADoomsdayTrooper::StartKnockback1()
{
    // Slot 99: marks 0x5F4; with 0x2B4 set it enters state 3, otherwise the
    // schedule goes to 0x17 (slot 158 returns 1) or 0x1E.
    m_iKnockback = 1;
    ANTCharEntity *pChar = this;
    if (pChar->m_iPossessed == 1)
        SetState(3, -1.0f);
    else if (IsKnockedDown() == 1)
        FindComponent<ADoomsdayTrooperSchedule>()->StartSchedule(0x17);
    else
        FindComponent<ADoomsdayTrooperSchedule>()->StartSchedule(0x1E);
}

void ADoomsdayTrooper::AttackFrontOrBack(TINT a_iUnk)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    TINT iBone = pChar->m_iPossessed != 0 ? 0x2F : 0x3E;
    if (g_iTrooperAttackCosReady == 0) {
        g_fTrooperAttackCos = cosf(DegreesToRadians(90.0f));
        g_iTrooperAttackCosReady = 1;
    }
    TVector4 vDir = (a_iUnk == 1) ? pChar->GetFacing() : pChar->GetFacing() * -1.0f;
    MeleeAttack(vDir, 1.7f, g_fTrooperAttackCos, iBone, 1, TVector4::VEC_ZERO);
}

void ADoomsdayTrooper::AttackFront()
{
    if (g_iTrooperFrontCosReady == 0) {
        g_fTrooperFrontCos = cosf(DegreesToRadians(45.0f));
        g_iTrooperFrontCosReady = 1;
    }
    // Near miss: the original loads the first float argument before r7.
    MeleeAttack(static_cast<ANTCharEntity *>(this)->GetFacing(), 1.7f, g_fTrooperFrontCos, 0x40, 1, TVector4::VEC_ZERO);
}

void ADoomsdayTrooper::FireMissile()
{
    // Turns the motor towards the target, offset so that a point 0.59 to
    // the side of the trooper faces it.
    if (m_oEnemyFlags2.IsSet(3))
        return;
    ANTCharEntity *pChar = this;
    ANTWorldEntity *pTarget;
    if (pChar->m_iPossessed == 0)
        pTarget = (ANTWorldEntity *)m_oComponents.GetBehaviour()->GetSelectedEnemy();
    else
        pTarget = reinterpret_cast<APlayerEntity *>(pChar->m_pPossessor)->FindTarget(5, 0);
    if (pTarget == TNULL)
        return;
    const TVector4 &rcPos = m_vTranslation;
    const TVector4 &rcTarget = pTarget->m_vTranslation;
    TFLOAT fX = rcTarget.x - rcPos.x;
    TFLOAT fZ = rcTarget.z - rcPos.z;
    TFLOAT fCos = 0.59f / sqrtf(fX * fX + fZ * fZ);
    if (fCos < -1.0f || fCos > 1.0f)
        return;
    TFLOAT fAngle = asinf(fCos);
    TVector4 vDir = rcTarget - rcPos;
    vDir.RotateY(-fAngle);
    vDir.y = 0.0f;
    vDir.NormaliseXZ();
    m_oComponents.m_pMotor->SetFacing(vDir);
}

void ADoomsdayTrooper::OnDeath()
{
    // Death: clears the flags, plays the trooper explosion at slot 29's
    // centre, drops the shield and runs AEnemy's death handling.
    ANTCharEntity *pChar = this;
    pChar->m_iPendingLife = 0;
    m_iHealth = 0;
    SetStunEffect(0);
    AExplosionManager::GetSingleton()->StartExplosion(GetCentre(), g_strDdtrooperExplodeLight, g_strDdtrooperExplodeDark,
                                             TString8("fx_ddaytrooperexplosion"),
                                             TString8("fx_ddaytrooperexplosionadd"), 0,
                                             TVector4(0.99215698f, 0.55686003f, 0.29803899f, 1.0f), 1, 0.75f);
    SetShieldUp(0);
    AEnemy::OnDeath();
    NotifyRemoved();
}

void ADoomsdayTrooper::Die()
{
    m_iPendingLife = 0;
    m_iHealth = 0;
    FindComponent<ADoomsdayTrooperSchedule>()->StartSchedule(0x10);
}

void ADoomsdayTrooper::PlayStateAnimation(TINT a_iUnk)
{
    // Slot 137: entering a state plays its animation (PlayLoopingAnimation returns
    // false when it starts it).
    m_oDashEffect.Stop();
    switch (a_iUnk) {
    case 0x2B:
        PlayLoopingAnimation(s_strDashCharge.m_oString);
        break;
    case 0x2C:
        PlayLoopingAnimation(s_strDoomsdayDash.m_oString);
        break;
    case 0x24:
        PlayLoopingAnimation(s_strBlockStart.m_oString);
        m_fShieldUpDelay = 0.8f;
        break;
    case 0x25:
        PlayLoopingAnimation(s_strBlockLoop.m_oString);
        break;
    case 0x26:
        SetShieldUp(0);
        SetState(2, -1.0f);
        break;
    case 0x23:
        if (PlayLoopingAnimation(s_strSpin.m_oString) == TFALSE) {
            if (m_iPossessed == 1) {
                m_oComponents.m_pMotor->StopImmediate();
                m_oComponents.m_pMotor->SetMovementLocked(1);
            }
            Unk7F0D0548();
        }
        break;
    case 0x27:
        if (PlayLoopingAnimation(s_strMissileAim.m_oString) == TFALSE && m_iPossessed == 1) {
            m_oComponents.m_pMotor->StopImmediate();
            m_oComponents.m_pMotor->SetMovementLocked(1);
        }
        break;
    case 0x28:
        if (PlayLoopingAnimation(s_strMissileCharge.m_oString) == TFALSE)
            m_oDashEffect.Start();
        break;
    case 0x29:
        if (PlayLoopingAnimation(s_strMissileFire.m_oString) == TFALSE) {
            // Fires the missile (projectile type 4) from the weapon tip
            // along the facing at speed 10; on the ground it also aims at
            // the target's height.
            m_pAnimatable->PlayAnimation(s_strMissileFire.m_oString);
            TVector4 vStart;
            TVector4 vVelocity;
            TMatrix44 mBone;
            {
                TRef<AModelInstance> oModel(GetAnimatable()->GetModelRef());
                oModel->GetBoneMatrix(m_iWeaponTipBone, mBone);
            }
            ANTCharEntity *pChar = this;
            vStart = mBone.GetTranslation();
            TVector4 vTarget;
            m_oComponents.m_pBehaviour->GetEnemyPosition(&vTarget);
            vVelocity = pChar->GetFacing();
            vVelocity.Multiply(10.0f);
            if (pChar->m_iPossessed == 0)
                vVelocity.y = vTarget.y - m_vTranslation.y;
            AProjectileDoomsdayLaser *pShot =
                (AProjectileDoomsdayLaser *)AProjectileManager::ms_pSingleton->Fire(4, vStart, vVelocity);
            if (pShot != TNULL) {
                pShot->SetPhased((TINT)GetPhasedOut());
                pShot->m_pShooter = pChar;
            }
            StartMissileEffect();
        }
        break;
    case 0x2A:
        PlayLoopingAnimation(s_strMissileEnd.m_oString);
        break;
    case 0x7C:
        PlayLoopingAnimation(s_strKnockDBHit.m_oString);
        break;
    case 0x7A:
        PlayLoopingAnimation(s_strKnockDownBack.m_oString);
        break;
    case 0x81:
        PlayLoopingAnimation(s_strKnockBStart.m_oString);
        break;
    case 0x80:
        PlayLoopingAnimation(s_strKnockStand.m_oString);
        break;
    case 0x83:
        PlayLoopingAnimation(s_strDeath.m_oString);
        break;
    case 0x1F:
        PlayLoopingAnimation(s_strStunned.m_oString);
        break;
    case 0x20:
        PlayLoopingAnimation(s_strStunnedAwaken.m_oString);
        break;
    case 0x1E:
        PlayLoopingAnimation(s_strStunnedFlinch.m_oString);
        break;
    default:
        AEnemy::PlayStateAnimation(a_iUnk);
        break;
    }
}

void ADoomsdayTrooper::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    // Slot 138: the animation events of the impact, trigger and dash
    // animations.
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() != pClass)
        return;

    if (pFrame->m_strName == s_strImpactStart.m_oString) {
        m_iImpacting = 1;
    } else if (pFrame->m_strName == s_strImpactEnd.m_oString) {
        m_iImpacting = 0;
        Unk7F0D054C();
    } else if (pFrame->m_strName == s_strTriggerFront.m_oString) {
        AttackFrontOrBack(1);
    } else if (pFrame->m_strName == s_strTriggerBack.m_oString) {
        AttackFrontOrBack(0);
    } else if (pFrame->m_strName == s_strTrigger.m_oString) {
        AttackFront();
    } else if (pFrame->m_strName == s_strDashCharge.m_oString) {
        m_iDashStep = 1;
        AGndMotorComponent *pMotor = (AGndMotorComponent *)m_oComponents.m_pMotor;
        pMotor->m_fSpeed = pMotor->m_vVelocity.MagnitudeXZ();
        ((AGndMotorComponent *)m_oComponents.m_pMotor)->m_iDashing = 1;
        m_fRecoil = 13.0f;
        SetShieldUp(0);
    } else if (pFrame->m_strName == s_strDashSlowdown.m_oString) {
        m_iDashStep = 2;
        TVector4 vDir = GetFacing();
        vDir.NormaliseXZ();
    } else if (pFrame->m_strName == s_strDashBrake.m_oString) {
        m_iDashStep = 3;
        m_fRecoil2 = 0.0f;
        ((AGndMotorComponent *)m_oComponents.m_pMotor)->m_iDashing = 0;
    } else if (pFrame->m_strName == s_strSoundImpact.m_oString) {
        PlayHitSound(0xF9);
    }
}

void ADoomsdayTrooper::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    // Slot 140: the end-of-animation events, then AEnemy's.
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName == s_strSpin.m_oString && GetPossessed() == 1) {
        m_oComponents.m_pMotor->SetMovementLocked(0);
        SetState(2, -1.0f);
    } else if (pFrame->m_strName == s_strMissileAim.m_oString && GetPossessed() == 1) {
        ANTWorldEntityAnimated *pAnimated = this;
        if (pAnimated->m_pAnimatable->m_oAnimations.GetMainAnimation() == 0)
            SetState(0x28, -1.0f);
        else
            m_oDashEffect.Stop();
    } else if (pFrame->m_strName == s_strMissileFire.m_oString && GetPossessed() == 1) {
        m_oComponents.m_pMotor->SetMovementLocked(0);
        SetState(2, -1.0f);
    } else if (pFrame->m_strName == s_strKnockDown.m_oString) {
        ((AAnimatableObject *)a_pBreakpoint)->PlayAnimation(s_strRestart.m_oString);
        m_oComponents.m_pMotor->StopImmediate();
    } else if (pFrame->m_strName == s_strRestart.m_oString) {
        m_oComponents.m_pMotor->SetFaceVelocity(1);
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        m_oComponents.m_pMotor->StopImmediate();
        SetState(2, -1.0f);
        SetPlayerControlled(IsPlayerControlled());
    } else if (pFrame->m_strName == s_strSpin.m_oString) {
        Unk7F0D054C();
    } else if (pFrame->m_strName == s_strBlockStart.m_oString) {
        ((AAnimatableObject *)a_pBreakpoint)->PlayAnimation(s_strBlockLoop.m_oString);
        SetState(0x25, -1.0f);
    } else if (pFrame->m_strName == s_strBlockEnd.m_oString) {
        SetState(2, -1.0f);
    }
    AEnemy::OnAnimationEnd(a_pBreakpoint, a_pEntry);
}

void ADoomsdayTrooper::SetDashing(TINT a_iUnk)
{
    m_iDashing = a_iUnk;
    m_fRecoil = 0.0f;
    if (a_iUnk != 0) {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        pChar->m_iMoveProbeFlags = 0xF;
        pChar->m_oEntityFlags.Set(0, TFALSE);
        pChar->m_pCollision->m_iFlags = 2;
        pChar->m_iCollisionFlags = 0x240;
        m_oComponents.m_pMotor->StopImmediate();
        m_iDashStep = 0;
    } else {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        pChar->m_iMoveProbeFlags = 1;
        pChar->m_oEntityFlags.Set(0, TTRUE);
        pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags;
        pChar->m_iCollisionFlags = g_uiCharacterCollisionFlags | 8;
        m_oComponents.m_pMotor->SetMaxSpeed(pChar->m_fMoveSpeed + pChar->m_fMoveSpeed * pChar->m_fSpeedBoost);
        m_fRecoil2 = 0.0f;
        m_iDashStep = -1;
    }
}

void ADoomsdayTrooper::UpdateGetUp()
{
    if (GetState() == 0x80
        && static_cast<ANTCharEntity *>(this)->m_pAnimatable->IsPlayingAnimation(s_strKnockStand.m_oString) == 0)
        this->SetState(2, -1.0f);
}

void ADoomsdayTrooper::PossessedAttack()
{
    SetWeapon(9);
    SetState(0x23, -1.0f);
}

void ADoomsdayTrooper::PossessedChargeAttack(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        SetWeapon(0xA);
        SetState(0x27, -1.0f);
    } else if (GetState() == 0x28) {
        SetState(0x29, -1.0f);
    } else {
        SetWeapon(9);
        SetState(0x23, -1.0f);
    }
}

void ADoomsdayTrooper::Unk7F0D0548() {}

void ADoomsdayTrooper::Unk7F0D054C() {}

void ADoomsdayTrooper::StartMissileEffect()
{
    // Starts the missile effect (once) and its first particle, loads the
    // missile glow model the first time, and picks the next flicker time.
    if (m_pMissileEffect == 0) {
        m_pMissileEffect = AParticleManager::ms_pSingleton->StartEffect(g_strDdtrooperFiringglow,
            TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
        UpdateMissileEffect(0.0f);
    }
    if (m_pMissileEffect != 0)
        static_cast<AParticleSystemGeneric *>(m_pMissileEffect)->GetEmitter(g_strDdtrooperFiringglow)->EmitOne();
    if (m_pModel428 == TNULL) {
        m_pModel428 = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_ddaytroopermissileadd"));
        m_pModel428->SetVisible(1);
        m_pModel428->SetBlendModeAlpha();
        m_pModel428->m_iFlags |= 0x10;
    }
    m_fGlowTurnTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.05f, 0.1f);
}

void ADoomsdayTrooper::UpdateMissileEffect(TFLOAT a_fDeltaTime)
{
    // Keeps the missile glow and effect on the weapon tip, and flickers
    // the glow at random intervals.
    TVector4 vTip;
    TMatrix44 mBone;
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_iWeaponTipBone, mBone);
    }
    vTip = mBone.GetTranslation();
    if (RefDiffers(0, &m_pModel428) != 0) {
        if (m_fGlowTurnTime > 0.0f) {
            m_fGlowTurnTime -= a_fDeltaTime;
            if (m_fGlowTurnTime < 0.0f) {
                m_fGlowTurnTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.05f, 0.1f);
                TFLOAT fTwoPi = g_fTwoPi;
                m_pModel428->m_fTurn = fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat();
            }
        }
        m_pModel428->SetPosition(vTip);
    }
    if (m_pMissileEffect != 0)
        static_cast<AParticleSystemGeneric *>(m_pMissileEffect)->m_vPosition = vTip;
}

// The original has six constants here that no code reads (7, 6, 5, 4, 13.5
// and 0.01): those of a function the linker removed (TSTRIPPED). This
// stand-in gives them, in that order.
static TSTRIPPED TFLOAT ADoomsdayTrooper_StrippedConstants(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0: return 7.0f;
    case 1: return 6.0f;
    case 2: return 5.0f;
    case 3: return 4.0f;
    case 4: return 13.5f;
    }
    return 0.01f;
}

void ADoomsdayTrooper::StopMissileEffect()
{
    if (m_pMissileEffect != 0) {
        static_cast<AParticleSystemGeneric *>(m_pMissileEffect)->StopEmitting(0, 1);
        m_pMissileEffect = 0;
    }
    if (m_pModel428 != TNULL) {
        AModelInstance *pOld = m_pModel428;
        m_pModel428 = TNULL;
        DestroyInstance(g_pModelManager, pOld);
    }
}

void ADoomsdayTrooper::UpdateVisibility(void *a_pUnk, TINT a_iCount)
{
    AEnemy::UpdateVisibility(a_pUnk, a_iCount);
    if (m_oShield.IsUp())
        m_oShield.PreRenderUpdate();
}

TBOOL ADoomsdayTrooper::HasShield()
{
    return m_oShield.m_iShieldUp == 0 ? TFALSE : TTRUE;
}

void ADoomsdayTrooper::UpdateCharge(TFLOAT a_fDeltaTime)
{
    // Slides the trooper along its facing at the speed at 0x5F0; the speed
    // drops to 0 when the point ahead is off the navigation mesh.
    const TVector4 &rDir = static_cast<ANTCharEntity *>(this)->GetFacing();
    // A reference: the components' address is then a pointer to the alias
    // analysis, so the navigator load is not held behind the vGoal stores
    // (an inline called on m_oComponents itself would make it a plain copy).
    AEntityComponentList &rComponents = m_oComponents;
    TVector4 vVelocity;
    rComponents.GetMotor()->GetVelocity(vVelocity);
    vVelocity.z = rDir.z * m_fRecoil;
    vVelocity.x = rDir.x * m_fRecoil;
    TVector4 vGoal = vVelocity * a_fDeltaTime * 5.0f;
    vGoal.Add(GetTranslation());
    if (rComponents.GetNavigator()->DestinationValid(vGoal, TNULL) == 0) {
        m_fRecoil = 0.0f;
        vVelocity.x = 0.0f;
        vVelocity.z = 0.0f;
    }
    rComponents.m_pMotor->SetVelocity(vVelocity);
}

TINT ADoomsdayTrooper::IsTrooperShieldUp()
{
    return m_oShield.m_iShieldUp;
}

TINT ADoomsdayTrooper::TakeKnockbackFlag()
{
    TINT iRet = m_iKnockback;
    m_iKnockback = 0;
    return iRet;
}

void ADoomsdayTrooper::GetShieldOffset(TVector4 &a_rOut)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    // DEADLOCAL: 16 bytes of the original's frame that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses.
    TVector4 vUnused;
    TMatrix44 mBone;
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_iSpineBone, mBone);
    }
    a_rOut = mBone.GetTranslation();
    a_rOut.Substract(m_vTranslation);
    a_rOut.y = 0.0f;
}

TBOOL ADoomsdayTrooper::TakesDamageFrom(TINT a_iKind)
{
    TBOOL bResult = AEnemy::TakesDamageFrom(a_iKind);
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    if (pChar->m_iPossessed == 0) {
        switch (GetState()) {
        case 0x23:
        case 0x2C:
            bResult = TFALSE;
            break;
        case 0x24:
        case 0x25:
            bResult = IsTrooperShieldUp() ^ 1;
            break;
        }
    }
    return bResult;
}

TINT ADoomsdayTrooper::GetStartHealth()
{
    TINT iState = GetEnemyType();
    switch (iState) {
    case 6: return g_pDoomsdayTrooperData->m_pStartHealth[0];
    case 7: return g_pDoomsdayTrooperData->m_pStartHealth[2];
    case 8: return g_pDoomsdayTrooperData->m_pStartHealth[1];
    case 9: return g_pDoomsdayTrooperData->m_pStartHealth[3];
    default: return 0xA;
    }
}

void ADoomsdayTrooper::OnHitBy(ANTWorldEntity *a_pEntity, TINT a_iUnk)
{
    // A player's kind-0x40 contact (when the player's 0x7F0A6F0C test or
    // slot 84 is set) sends the schedule to state 4.
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    if (pChar->m_iPossessed == 0 && a_pEntity != TNULL) {
        TClass *pClass = &APlayerEntity::ms_oClass;
        if (a_pEntity->GetClass()->IsA(pClass) && a_iUnk == 0x40) {
            APlayerEntity *pPlayer = static_cast<APlayerEntity *>(a_pEntity);
            if (pPlayer->IsShieldUp() != 0 || pPlayer->IsGuarded() != 0)
                FindComponent<AAISchedule>()->StartSchedule(4);
        }
    }
}

void ADoomsdayTrooper::OnFrozen(TINT a_iUnk)
{
    m_iFrozenInIce = a_iUnk;
    if (a_iUnk != 0)
        StopMissileEffect();
    AEnemy::OnFrozen(a_iUnk);
}

TINT ADoomsdayTrooper::CanBeFrozen()
{
    return m_oShield.m_iShieldUp == 0 && AEnemy::CanBeFrozen() != 0;
}

void ADoomsdayTrooper::SetShieldUp(TINT a_iUnk)
{
    if (a_iUnk != 0) {
        if (!m_oShield.IsUp())
            m_oShield.Raise();
        if (m_iFrozenInIce != 0 && static_cast<ANTCharEntity *>(this)->m_pIceCube != TNULL) {
            TBOOL bValid = static_cast<ANTCharEntity *>(this)->m_pIceCube->m_iPhase != -1;
            if (bValid)
                static_cast<ANTCharEntity *>(this)->m_pIceCube->Explode();
        }
    } else if (m_oShield.IsUp()) {
        m_oShield.Lower();
    }
}

void ADoomsdayTrooper::OnIceCubeBroken()
{
    if (IsTrooperShieldUp() != 0) {
        static_cast<ANTCharEntity *>(this)->m_pIceCube = TNULL;
        return;
    }
    AEnemy::OnIceCubeBroken();
}

// An unread 10.0f, from another function the linker removed.
static TSTRIPPED TFLOAT ADoomsdayTrooper_StrippedConstant10() { return 10.0f; }

void ADoomsdayTrooper::KnockDown()
{
    AEnemy::KnockDown();
    m_fShieldUpDelay = 0.0f;
}

// The last function constant, -1.0f, is read by no code either.
TFLOAT ADoomsdayTrooper::UnkStrippedMinusOne() { return -1.0f; }

TBOOL RefDiffers(TINT a_iUnk, TRef<AModelInstance> *a_pRef)
{
    return *(void **)a_pRef != (void *)a_iUnk;
}

// The original's inline virtual functions, after the static initialiser, in
// the order in which its compiler emitted them.
inline TINT ADoomsdayTrooper::GetEnemyType() { return 6; }

inline TFLOAT ADoomsdayTrooper::GetChargeTime() { return -1.0f; }

inline TBOOL ADoomsdayTrooper::CanBeKnockedDown() { return IsKnockedDown() ^ 1; }

inline TBOOL ADoomsdayTrooper::CanBeLaunched() { return IsKnockedDown() ^ 1; }

inline TINT ADoomsdayTrooper::IsShieldedType() { return 0; }

inline TFLOAT ADoomsdayTrooper::GetGroundCheckRadius() { return 0.5f; }

inline TFLOAT ADoomsdayTrooper::GetDeceleration()
{
    if (m_fRecoil2 == 0.0f)
        return ANTCharEntity::GetDeceleration();
    return m_fRecoil2;
}
