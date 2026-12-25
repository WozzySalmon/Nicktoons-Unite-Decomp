// Unit 0x7F0F73B0-0x7F0F81E8: AGhostRat (include/game/AGhostRat.h), an enemy
// that chases a character until its timer runs out. It owns a behaviour and
// a schedule, and asks its motor to play turn animations when the character
// is outside a narrow forward cone.
#include <new>
// Nothing here uses these, but the original's .rodata has TRenderName.h's
// "[ERROR]" message and TTextureFactory.h's two HAL names after
// "bad_alloc", so the file includes a header that brings them in.
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"
#include "toshi/TMath.h"
#include "game/AGhostRat.h"
#include "game/AMotorComponent.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AEntityParams.h"
#include "game/AGhostRatBehaviour.h"
#include "game/AGhostRatSchedule.h"
#include "game/AAIPathFinder.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ASoundManager.h"
#include "game/AGhostRatData.h"
#include "game/AShadowManagerView.h"

// The pooled strings are this unit's TPString8Statics at 0x801292A8,
// 0x801292B4, 0x801292C0, 0x801292CC, 0x801292D8, 0x801292E4 and
// 0x801292F0.
static TPString8Static s_strAGhostRatName = "ghostrat";

static TPString8Static s_strAGhostRatIdle = "idle_lp";

static TPString8Static s_strAGhostRatWalk = "walk_lp";

static TPString8Static s_strAGhostRatRun = "run_lp";

static TPString8Static s_strAGhostRatDeath = "death";

static TPString8Static s_strAGhostRatTurnLeft = "turn_left";

static TPString8Static s_strAGhostRatTurnRight = "turn_right";

TDEFINE_CLASS(AGhostRat, AEnemy, 0x10000, 16);

// Sets a component slot on the character: the list at 0xAC holds the motor,
// behaviour, move probe and navigator in that order.

// The character-state tests in game/ANTCharEntity.cpp.
TBOOL IsPlayerAttack(TINT a_iUnk) __asm__("IsPlayerAttack__Fi");

TBOOL IsPropAttack(TINT a_iUnk) __asm__("IsPropAttack__Fi");

// Collision group masks (the world state holds the other one).
extern const TINT g_uiCharacterCollisionFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");

AGhostRat::AGhostRat()
    : AEnemy(s_strAGhostRatName.m_oString), m_pChased(TNULL)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    pChar->CreateBaseComponents();
    pChar->CreateAIComponents();
    pChar->ResetComponents();
    pChar->ANTWorldEntityAnimated::SetVisible(1);
    pChar->SetPlayerControlled(0);
    pChar->ANTCharEntity::SetHalfSize(TVector4(0.35f, 0.25f, 0.35f, 1.0f));
    pChar->m_iMoveProbeFlags |= 2;

    FindComponent<AAIPathFinder>()->m_iMoveMask = 4;

    GetChar().m_fSpeed = g_pGhostRatData->m_fSpeed;
    GetChar().m_fMoveSpeed = g_pGhostRatData->m_fMoveSpeed;
    GetChar().GetAnimatable()->GetModelRef()->SetPhase1();
    ANTCharEntity *pChar2 = static_cast<ANTCharEntity *>(this);
    AShadowManagerView::ms_pSingleton->AddShadow(pChar2, 0.85f);
    m_iHealth = pChar2->m_iMaxHealth = g_pGhostRatData->m_iUnk0;
}

AGhostRat::~AGhostRat()
{
}

void AGhostRat::Tick(TFLOAT a_fDeltaTime)
{
    if (IsDead() != 0 && GetState() != 0x83) {
        OnDeath();
        FindComponent<AGhostRatSchedule>()->StartSchedule(0x5E);
    }

    if (m_fChaseTime > 0.0f)
        m_fChaseTime -= a_fDeltaTime;

    TVector4 oDirection = m_oComponents.m_pMotor->GetFacing();
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    oDirection.NormaliseXZ();

    if (GetState() == 1) {
        TVector4 oForward = pChar->GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
        TFLOAT fAngle = TMath::AngleBetweenXZ(oForward, oDirection);
        if (fAngle > 0.05f)
            PlayLoopingAnimation(s_strAGhostRatTurnRight.m_oString);
        else if (fAngle < -0.05f)
            PlayLoopingAnimation(s_strAGhostRatTurnLeft.m_oString);
        else {
            pChar->m_pAnimatable->StopAnimation(s_strAGhostRatTurnRight.m_oString);
            pChar->m_pAnimatable->StopAnimation(s_strAGhostRatTurnLeft.m_oString);
        }
    }

    AEnemy::Tick(a_fDeltaTime);
}

AGhostRatBehaviour *AGhostRat::CreateBehaviour()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AGhostRatBehaviour *pBehaviour = (AGhostRatBehaviour *)AGhostRatBehaviour::ms_oClass.CreateObject();

    pBehaviour->SetOwner(pChar);
    pBehaviour->m_pOwner = pChar;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    // The six component pointers start at m_pMotor (AMotorComponentView.h).
    pChar->m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void AGhostRat::CreateSchedule()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AGhostRatSchedule *pSchedule = (AGhostRatSchedule *)AGhostRatSchedule::ms_oClass.CreateObject();

    pSchedule->SetOwner(pChar);
    pSchedule->m_pOwner = pChar;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    // The six component pointers start at m_pMotor (AMotorComponentView.h).
    pChar->m_oComponents.AddComponent(pSchedule);
}

void AGhostRat::Reset(TINT a_iUnk)
{
    AEnemy::Reset(a_iUnk);
    static_cast<ANTCharEntity *>(this)->SetPhasedOut(a_iUnk);
    if (a_iUnk != 0) {
        m_fChaseTime = g_pGhostRatData->m_fChaseTime;
        m_pChased = TNULL;
    }
    FindComponent<AGhostRatSchedule>()->StartSchedule(0x5C);
}

void AGhostRat::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    (void)a_pUnk;
    (void)a_pOut;

    if (IsPlayerAttack((TINT)a_iUnk) || IsPropAttack((TINT)a_iUnk)) {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        if (pChar->m_iPossessed == 0 && IsInHitCooldown(-1) == TFALSE) {
            OnDeath();
            AGhostRatSchedule *pSchedule = ((ANTWorldEntity *)pChar)->FindComponent<AGhostRatSchedule>();
            pSchedule->StartSchedule(0x5E);
        }
    }
}

void AGhostRat::OnDeath()
{
    m_iMinPickups = 0;
    m_iMaxPickups = 0;
    ShowPhased(0);
    SetPhasedOut(0);
    AEnemy::OnDeath();
}

void AGhostRat::SetPhasedOut(TINT a_iUnk)
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);

    ANTCharEntity::SetPhasedOut(a_iUnk);
    ShowPhased(a_iUnk);

    if (a_iUnk != 0) {
        pChar->m_pCollision->m_iFlags = 0;
        pChar->m_iCollisionFlags = 0x40;
        return;
    }

    TBOOL bHasSoundManager = ASoundManager::ms_pSingleton != TNULL ? TTRUE : TFALSE;
    if (bHasSoundManager == 1)
        ASoundManager::ms_pSingleton->PlayCue3D(0x3B, m_vTranslation.AsVector3(), -1.0f);

    pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
    pChar->m_iCollisionFlags = g_uiCharacterCollisionFlags | 8;
}

void AGhostRat::PlayStateAnimation(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0:
    case 1:
    case 2:
    case 0x83: {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        pChar->m_pAnimatable->StopAnimation(s_strAGhostRatTurnRight.m_oString);
        pChar->m_pAnimatable->StopAnimation(s_strAGhostRatTurnLeft.m_oString);
        AEnemy::PlayStateAnimation(a_iUnk);
        break;
    }
    }
}

TBOOL AGhostRat::CanSteal()
{
    TBOOL bResult = TFALSE;
    if (m_fChaseTime <= 0.0f) {
        if (m_pChased != TNULL) {
            TFLOAT fDistance = TVector4::DistanceXZ(m_vTranslation, m_pChased->m_vTranslation);
            bResult = fDistance <= g_pGhostRatData->m_fStealRange * g_pGhostRatData->m_fStealRange;
        }
    }
    return bResult;
}

void AGhostRat::Disappear()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    SetPhasedOut(0);
    pChar->m_iMoveProbeFlags = GetMoveProbeFlags() & ~4;
    NotifyRemoved();

    m_pChased->m_iChasers -= (m_pChased->m_iChasers > 0 ? 1 : 0);
}

void AGhostRat::StartChase()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);

    m_fChaseTime = g_pGhostRatData->m_fChaseTime;
    pChar->m_iMoveProbeFlags = GetMoveProbeFlags() & ~4;
}

// Inline virtual functions are written after the static initialiser.
inline TINT AGhostRat::GetEnemyType() { return 0x13; }

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AGhostRat_StrippedConstant()
{
    return -1.0f;
}
