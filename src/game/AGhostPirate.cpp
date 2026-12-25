// Unit 0x7F0DCBC4-0x7F0DE2B8: AGhostPirate (include/game/AGhostPirate.h).
// The sword-wielding ghost: a mace-like cutlass, a homing swing attack and a
// rage projectile aimed at the nearest shield or player.

#include <new>
void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize, ...);

// The original's .rodata has TTextureFactory.h's strings after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"
#include "toshi/TVector2.h"
#include "game/AGhostPirate.h"
#include "game/AGhostPirateBehaviour.h"
#include "game/AGhostPirateSchedule.h"
#include "game/AGhostSchedule.h"
#include "game/AAISchedule.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/AMotorComponent.h"
#include "game/TModelSceneObjectView.h"
#include "game/AProjectileGhostRageVortex.h"
#include "game/AShield.h"
#include "game/ATriggerCounter.h"
#include "game/AEntityParams.h"
#include "game/AGhostPirateData.h"
#include "game/AProjectileManager.h"
#include "game/ACameraCollisionEdge.h"

// The pooled strings of this unit, in the order of the static initialiser.
static TPString8Static s_strGhostPirateName = "ghostpirate";
static TPString8Static s_strGhostSwing = "ghost_swing";
static TPString8Static s_strTrailStart = "TrailStart";
static TPString8Static s_strGhostRageStart = "ghost_rage_start";
static TPString8Static s_strGhostRageLoop = "ghost_rage_loop";
static TPString8Static s_strGhostRageEnd = "ghost_rage_end";
static TPString8Static s_strStunnedFlinch = "stunned_flinch";
static TPString8Static s_strStunnedLp = "stunned_lp";
static TPString8Static s_strStunnedAwaken = "stunned_awaken";


TFLOAT cosf(TFLOAT a_fValue) __asm__("cosf");

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }
extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");
extern const TINT g_uiCharacterCollisionFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");

TDEFINE_CLASS(AGhostPirate, AGhost, 0x10000, 16);

AGhostPirate::AGhostPirate()
    : AGhost(s_strGhostPirateName.m_oString), m_iTouchedCounter(0), m_fAttackTime(0.0f),
      m_pRageProjectile(TNULL)
{
    CreateComponents();
    ResetGhost();

    m_iWeaponBone = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_pAnimatable->GetModelRef()->GetBone(TString8("ch_r_locator"));

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    m_pWeapon = new AWeaponGhostCutlass();
    m_pWeapon->SetOwner(pChar);

    m_pWeapon->SetGhostly(m_iGhostState != 3);
    UpdateAttachments();

    AModelInstance *pModel = m_pWeapon->GetModel();
    {
        TString8 sSecondLocator("locator_01");
        m_iWeaponBone2 = pModel->GetBone(sSecondLocator);
    }

    m_iUnk410 = 0;
    m_uiRibbonColour = 0xBED5E4FF;
    m_iCanPossess = 1;
    m_fRibbonScale = 0.4f;

    TINT iTuning = AGhostPirateData::ms_pSingleton->m_iHealth;
    pChar->m_iHealth = iTuning;
    m_iMaxHealth = iTuning;

    pChar->m_pAnimatable->GetModelRef()->SetCallback(&AGhostPirate::UpdateAttachmentsCallback, this);

    m_oComponents.m_pMotor->SetMaxSpeed(GetMotorSpeed());
}

AGhostPirate::~AGhostPirate()
{
    delete m_pWeapon;
}

void AGhostPirate::CreateComponents()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));

    pChar->CreateBaseComponents();
    pChar->CreateAIComponents();
    pChar->ResetComponents();
}

AGhostPirateBehaviour *AGhostPirate::CreateBehaviour()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    AGhostPirateBehaviour *pBehaviour =
        (AGhostPirateBehaviour *)AGhostPirateBehaviour::ms_oClass.CreateObject();

    pBehaviour->SetOwner(pChar);
    pBehaviour->m_pOwner = pChar;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void AGhostPirate::CreateSchedule()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    AGhostPirateSchedule *pSchedule =
        (AGhostPirateSchedule *)AGhostPirateSchedule::ms_oClass.CreateObject();

    pSchedule->SetOwner(pChar);
    pSchedule->m_pOwner = pChar;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.AddComponent(pSchedule);
}

void AGhostPirate::Reset(TINT a_iUnk)
{
    AGhost::Reset(a_iUnk);
    SetGhostly(0);
}

void AGhostPirate::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fAttackTime > 0.0f)
        m_fAttackTime -= a_fDeltaTime;

    if (GetState() == 0x39) {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
        TVector4 vDirection = pChar->GetFacing();

        TFLOAT fTurn = a_fDeltaTime / 0.27f;
        vDirection.RotateY(2.0f * -g_fPi * fTurn);
        static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_oComponents.m_pMotor->SetFacing(vDirection);
        MeleeSwing();

        if (m_pRageProjectile == TNULL) {
            if (m_bCanRage) {
                m_bCanRage = TFALSE;
                m_pRageProjectile = (AProjectile *)AProjectileManager::ms_pSingleton->Fire(
                    0x17, pChar->m_vTranslation, TVector4::VEC_ZERO);
                if (m_pRageProjectile != TNULL)
                    ((AProjectileGhostRageVortex *)m_pRageProjectile)->StartRage(
                        pChar, 0.5f, 3.24f, 0.5f);
            }
        }
    }

    if (m_pRageProjectile != TNULL) {
        if (m_pRageProjectile->m_iActive == 0)
            m_pRageProjectile = TNULL;
    }

    AGhost::Tick(a_fDeltaTime);
}

// The colour table is a function-local static with a dynamic initialiser
// (g_fPi is an extern constant), so ProDG zero-fills each entry and
// then stores the fields, behind a first-use guard.
struct TColour4 {
    TFLOAT x, y, z, w;
};

void AGhostPirate::GetTurnSettings(TINT a_iUnk, TVector4 &a_rOut)
{
    static TColour4 s_aColours[2] = {
        { g_fPi, 0.1f, 9.0f, 18.0f },
        { g_fPi * 4.0f, 0.1f, 118.0f, 18.0f },
    };

    if (a_iUnk == 0x39)
        a_rOut = *(const TVector4 *)&s_aColours[1];
    else
        a_rOut = *(const TVector4 *)&s_aColours[0];
}

void AGhostPirate::MeleeSwing()
{
    m_fLastTargetDistanceSq = g_fMaxFloat;
    m_vLastTargetPosition = TVector4::VEC_ZERO;
    m_iTargetIsShield = 0;

    TBOOL bHit = MeleeAttack(static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->GetFacing(),
                             AGhostPirateData::ms_pSingleton->m_fMeleeRange, cosf(DegreesToRadians(180.0f)),
                             0x45, 1, TVector4::VEC_ZERO);
    if (bHit) {
        if (m_iTargetIsShield != 0)
            ((AGhostPirateBehaviour *)static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_oComponents.m_pBehaviour)->SwitchEnemy();

        if (m_vLastTargetPosition.IsEqual(TVector4::VEC_ZERO) != TTRUE) {
            ((AZombieMotorView *)static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_oComponents.m_pMotor)->SetVelocity(TVector4::VEC_ZERO);
            TVector4 vDelta = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->GetTranslation() - m_vLastTargetPosition;
            vDelta.NormaliseXZ();
            ((AZombieMotorView *)static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_oComponents.m_pMotor)
                ->Push(vDelta * AGhostPirateData::ms_pSingleton->m_fPushScale, 0.5f, -15.0f);
            TVector2 vScale(0.2f, 0.2f);
            ((AZombieMotorView *)static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_oComponents.m_pMotor)->SetStick(vScale, 0.7f);
            AZombieMotorView *pMotor = (AZombieMotorView *)static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_oComponents.m_pMotor;
            pMotor->m_fSpeed = pMotor->m_vVelocity.MagnitudeXZ();
        }
    }
}

void AGhostPirate::OnHitBy(ANTWorldEntity *a_pEntity, TINT a_iUnk)
{
    (void)a_iUnk;

    if (a_pEntity == TNULL)
        return;

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    TVector4 *pTargetPos = &a_pEntity->m_vTranslation;
    TFLOAT fDistance = TVector4::DistanceSq(pChar->m_vTranslation, *pTargetPos);
    TFLOAT fThreshold = fDistance - a_pEntity->m_fEntityRadius;

    if (m_fLastTargetDistanceSq > fThreshold) {
        m_vLastTargetPosition = a_pEntity->m_vTranslation;
        m_fLastTargetDistanceSq = fDistance;
    }

    if (m_iTargetIsShield == 0) {
        AEntityComponentList *pComponents = &pChar->m_oComponents;

        if (a_pEntity == ((AAIBehaviour *)pComponents->m_pBehaviour)->GetSelectedEnemy()) {
            m_iTargetIsShield = 1;
        } else {
            const TClass *pClass = &AShield::ms_oClass;
            if (a_pEntity->GetClass()->IsA(pClass)) {
                void *pOwner = ((AGhostPirateTargetView *)a_pEntity)->m_pUnk160;
                if (pOwner == ((AAIBehaviour *)pComponents->m_pBehaviour)->GetSelectedEnemy())
                    m_iTargetIsShield = 1;
            }
        }
    }
}

// The product comes back by value: the original copies it to a temporary
// and then into mOut.
static inline TMatrix44 Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight)
{
    TMatrix44 mResult;
    mResult.Multiply(a_rcLeft, a_rcRight);
    return mResult;
}

void AGhostPirate::UpdateAttachments()
{
    TMatrix44 mBone, mLocal, mOut;

    static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_pAnimatable->GetModelRef()->GetBoneLocalMatrix(m_iWeaponBone, mBone);
    static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_pAnimatable->GetModelRef()->m_pSceneObject->GetLocalMatrixImp(mLocal);

    mOut = Multiply(mLocal, mBone);

    m_pWeapon->GetModel()->SetMatrix(mOut);
}

void AGhostPirate::UpdateAttachmentsCallback(void *a_pArg)
{
    static_cast<AGhostPirate *>(a_pArg)->UpdateAttachments();
}

void AGhostPirate::SetGhostly(TINT a_iUnk)
{
    if (a_iUnk != 0) {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));

        pChar->m_iMoveProbeFlags = 0xF;
        pChar->m_pCollision->m_iFlags = 0x10;
        pChar->m_iCollisionFlags = 0x50;
        return;
    }

    if (GetPhasedOut() != TNULL) {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));

        pChar->m_iMoveProbeFlags = 7;
        pChar->m_pCollision->m_iFlags = 0x10;
        pChar->m_iCollisionFlags = 0x50;
        return;
    }

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));

    pChar->m_iMoveProbeFlags = 1;
    pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
    pChar->m_iCollisionFlags = g_uiCharacterCollisionFlags | 8;
}

void AGhostPirate::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    (void)a_iUnk;
    (void)a_pOut;

    if (a_iUnk == 0x68) {
        AGhost::HandleMessage(a_pUnk, 0x68, a_pOut);
        return;
    }

    if (GetState() != 0x39) {
        if (m_fAttackTime > 0.0f)
            SetStunned(0);
        AGhost::HandleMessage(a_pUnk, a_iUnk, a_pOut);
    }
}

void AGhostPirate::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    (void)a_pUnk2;

    if (a_pUnk != TNULL) {
        const TClass *pClass = &ATriggerCounter::ms_oClass;
        if (a_pUnk->GetClass()->IsA(pClass))
            m_iTouchedCounter = 1;
    }
}

void AGhostPirate::Die()
{
    if (m_iTouchedCounter != 0) {
        ATriggerUtil *pList = static_cast<ATriggerUtil *>(static_cast<AEnemy *>(this));
        if (pList->GetFirstTarget() != TNULL) {
            pList->GetFirstTarget()->OnTriggered(TNULL, TNULL);
            FindComponent<AGhostSchedule>()->StartSchedule(0x37);
            return;
        }
    }

    FindComponent<AGhostSchedule>()->StartSchedule(0x38);
}

void AGhostPirate::PlayStateAnimation(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x38:
        PlayLoopingAnimation(s_strGhostRageStart.m_oString);
        break;
    case 0x39:
        PlayLoopingAnimation(s_strGhostRageLoop.m_oString);
        break;
    case 0x3A:
        PlayLoopingAnimation(s_strGhostRageEnd.m_oString);
        break;
    case 0x1E:
        PlayLoopingAnimation(s_strStunnedFlinch.m_oString);
        break;
    case 0x3B:
    case 0x1F:
        PlayLoopingAnimation(s_strStunnedLp.m_oString);
        break;
    case 0x20:
        PlayLoopingAnimation(s_strStunnedAwaken.m_oString);
        break;
    default:
        AGhost::PlayStateAnimation(a_iUnk);
        break;
    }
}

void AGhostPirate::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));

    TINT iState = GetState();

    switch (iState) {
    case 0x39:
        PlayLoopingAnimation(s_strGhostRageLoop.m_oString);
        break;
    case 0x1F:
        PlayLoopingAnimation(s_strStunnedLp.m_oString);
        break;
    default:
        pChar->ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
        break;
    }
}

void AGhostPirate::SetStunned(TINT a_iUnk)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));

    if (a_iUnk != 0) {
        m_fAttackTime = AGhostPirateData::ms_pSingleton->m_fStunnedAttackTime;
        ((AEnemy *)this)->SetStunEffect(1);
        return;
    }
    m_fAttackTime = 0.0f;
    ((AEnemy *)this)->SetStunEffect(0);
}

void AGhostPirate::EndStun()
{
    AEnemy::EndStun();

    TINT iState = (TINT)GetPhasedOut();
    TINT iUnk = 3;

    if (iState != 0)
        iUnk = 0;
    SetGhostState(iUnk);
}

TINT AGhostPirate::CanBeFrozen()
{
    TINT iResult = 0;

    if (GetState() != 0x39) {
        TBOOL bUnk = TFALSE;
        if (GetPhasedOut() == 0 && AEnemy::CanBeFrozen() != 0)
            bUnk = TTRUE;
        if (bUnk != 0)
            iResult = 1;
    }
    return iResult;
}

// Inline in the original: emitted after the static initialiser.
inline TINT AGhostPirate::GetEnemyType() { return 0xA; }
inline TINT AGhostPirate::CanBeControlled() { return 0; }
inline void AGhostPirate::StartHitCooldown()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    pChar->m_fHitCooldown = AGhostPirateData::ms_pSingleton->m_fHitCooldown;
}

// A stripped function's constant (-1.0) after SetStunned's.
static TSTRIPPED TFLOAT AGhostPirate_StrippedMinusOne() { return -1.0f; }
