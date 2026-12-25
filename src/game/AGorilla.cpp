// Unit 0x7F1A8090-0x7F1A938C (to be game/AGorilla.cpp): AGorilla
// (include/game/AGorilla.h), a friend character with an AI behaviour and
// schedule of its own.

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc"
// (the [ERROR] message and the two HAL names), so this file includes the
// headers that emit them. The string-manager and TPString8Static headers
// below are used by the code, not just for their strings.
#include "toshi/TTextureFactory.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8Static.h"
#include "game/AGorilla.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/AShadowManagerView.h"
#include "game/ACameraController.h"
#include "game/AEntityHash.h"
#include "game/AGorillaBehaviour.h"
#include "game/AGorillaSchedule.h"

// Free helpers in units that are still the original's code.
TBOOL IsPickupMessage(TINT a_iType) __asm__("IsPickupMessage__Fi");
TFLOAT cosf(TFLOAT a_fValue) __asm__("cosf");

// Set by AWeaponGhostFist's cached-angle code in .sbss.
extern TFLOAT g_fGorillaGroundRadius;

// The TClass is built first, then the pooled animation and breakpoint
// names (the bss block at 0x8012C7AC), as in the original's static
// initialiser.
TDEFINE_CLASS(AGorilla, AFriendEntity, 0x10000, 16);

static TPString8Static s_strAGorillaSmash = "smash";
static TPString8Static s_strAGorillaIdle = "idle_lp";
static TPString8Static s_strAGorillaFidget1 = "fidget1";
static TPString8Static s_strAGorillaFidget2 = "fidget2";
static TPString8Static s_strAGorillaFidget3 = "fidget3";
static TPString8Static s_strAGorillaFidget4 = "fidget4";
static TPString8Static s_strAGorillaRecoil = "recoil";
static TPString8Static s_strAGorillaTrigger = "Trigger";
static TPString8Static s_strAGorillaShakeCamera = "ShakeCamera";
static TPString8Static s_strAGorillaSmashImpact = "smashImpact";

AGorilla::AGorilla()
    : AFriendEntity(TPString8::Create(TStringPools::GetTPString8Pool(), "gorilla"))
{
    m_fCountdown = 0.0f;
    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();
    SetVisible(1);
    SetPlayerControlled(0);
    SetHalfSize(TVector4(0.6f, 0.6f, 0.6f, 1.0f));
    m_fSpeed = 2.0f;
    m_fMoveSpeed = 4.5f;
    m_oEntityFlags.Set(2, TFALSE);
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        m_iLeftHandBone = oModel->GetBone(TString8("c_l_hand"));
    }
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        m_iRightHandBone = oModel->GetBone(TString8("c_r_hand"));
    }
    AShadowManagerView::ms_pSingleton->AddShadow(this, 1.0f);
}

AGorilla::~AGorilla() {}

void AGorilla::HandleMessage(void *a_pUnk, TINT a_iId, TVector4 *a_pOut)
{
    if (IsPickupMessage(a_iId) && m_iPossessed != 0)
        reinterpret_cast<ANTCharEntity *>(m_pPossessor)->HandleMessage(a_pUnk, a_iId, a_pOut);
    ANTCharEntity::HandleMessage(a_pUnk, a_iId, a_pOut);
    AddLife(m_iMaxHealth);
}

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

void AGorilla::SmashGround()
{
    // The value and its guard are the unit's two words at 0x80197460.
    static TFLOAT s_fSin = cosf(DegreesToRadians(45.0f));
    HitCharactersInFront(GetFacing(), 3.5f, s_fSin, 0x36);
}

TINT AGorilla::HitCharactersInFront(const TVector4 &a_rcDirection, TFLOAT a_f1, TFLOAT a_f2, TINT a_iUnk)
{
    TUINT32 uiCount = 0;
    TINT iHits = 0;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, a_f1, &uiCount,
                                                                          TNULL, 0, 500, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ANTCharEntity *pEntity = (ANTCharEntity *)AEntityHashResultAt(pResults, i).m_pEntity;
        if (pEntity->m_pCollision != TNULL && pEntity->m_pCollision->HasCollisionFlags(0xC1)) {
            if (TVector4::Distance(m_vTranslation, pEntity->m_vTranslation) - pEntity->m_fEntityRadius < a_f1) {
                TVector4 vDirection = pEntity->m_vTranslation - m_vTranslation;
                vDirection.Normalise();
                if (TVector4::DotProduct3(a_rcDirection, vDirection) > a_f2) {
                    iHits++;
                    TVector4 vHit = pEntity->m_vTranslation - vDirection * pEntity->m_fEntityRadius;
                    pEntity->HandleMessage(static_cast<TObject *>(this), a_iUnk, &vHit);
                }
            }
        }
    }
    return iHits;
}

void AGorilla::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    switch (GetState()) {
    case 0x6F:
        if (m_pAnimatable->IsPlayingAnimation(s_strAGorillaSmash.m_oString) == TFALSE)
            m_pAnimatable->PlayAnimation(s_strAGorillaSmash.m_oString);
        m_oComponents.m_pMotor->SetMovementLocked(1);
        break;
    case 0x70:
        if (m_pAnimatable->IsPlayingAnimation(s_strAGorillaSmash.m_oString) == TFALSE)
            m_pAnimatable->PlayAnimation(s_strAGorillaSmash.m_oString);
        m_oComponents.m_pMotor->SetMovementLocked(1);
        break;
    case 3:
        if (m_pAnimatable->IsPlayingAnimation(s_strAGorillaRecoil.m_oString) == TFALSE) {
            m_pAnimatable->PlayAnimation(s_strAGorillaRecoil.m_oString);
            SetStateTimeOut(m_pAnimatable->GetAnimationDuration(s_strAGorillaRecoil.m_oString));
        } else if (!(m_pAnimatable->GetAnimationTime(s_strAGorillaRecoil.m_oString) + a_fDeltaTime <
                     m_pAnimatable->GetAnimationDuration(s_strAGorillaRecoil.m_oString))) {
            SetState(2, -1.0f);
        }
        break;
    case 2:
        m_fCountdown -= a_fDeltaTime;
        if (m_fCountdown <= 0.0f) {
            switch (ARandom::GetSingleton()->m_oRandom.GetInt(4)) {
            case 0:
                if (m_pAnimatable->IsPlayingAnimation(s_strAGorillaIdle.m_oString) == TTRUE || !m_pAnimatable->m_oAnimations.HasMainAnim())
                    m_pAnimatable->PlayAnimation(s_strAGorillaFidget1.m_oString);
                break;
            case 1:
                if (m_pAnimatable->IsPlayingAnimation(s_strAGorillaIdle.m_oString) == TTRUE || !m_pAnimatable->m_oAnimations.HasMainAnim())
                    m_pAnimatable->PlayAnimation(s_strAGorillaFidget2.m_oString);
                break;
            case 2:
                if (m_pAnimatable->IsPlayingAnimation(s_strAGorillaIdle.m_oString) == TTRUE || !m_pAnimatable->m_oAnimations.HasMainAnim())
                    m_pAnimatable->PlayAnimation(s_strAGorillaFidget3.m_oString);
                break;
            case 3:
                if (m_pAnimatable->IsPlayingAnimation(s_strAGorillaIdle.m_oString) == TTRUE || !m_pAnimatable->m_oAnimations.HasMainAnim())
                    m_pAnimatable->PlayAnimation(s_strAGorillaFidget4.m_oString);
                break;
            }
            m_fCountdown = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(3.0f, 5.0f);
        }
        break;
    }
    ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
}

void AGorilla::PossessedAttack()
{
    SetWeapon(0x16);
    SetState(0x6F, -1.0f);
}

void AGorilla::PossessedChargeAttack(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        SetWeapon(0x16);
        SetState(0x6F, -1.0f);
    }
}

void AGorilla::PlayStateAnimation(TINT a_iState)
{
    switch (a_iState) {
    case 0x6F:
        PlayIfNotPlaying(s_strAGorillaSmash.m_oString);
        break;
    case 0x70:
        PlayIfNotPlaying(s_strAGorillaSmash.m_oString);
        break;
    case 3:
        PlayIfNotPlaying(s_strAGorillaRecoil.m_oString);
        break;
    default:
        ANTCharEntity::PlayStateAnimation(a_iState);
        break;
    }
}

void AGorilla::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName == s_strAGorillaSmash.m_oString) {
        m_oComponents.m_pMotor->SetMovementLocked(0);
        if (m_iPossessed != 0)
            SetState(2, -1.0f);
    } else if (pFrame->m_strName == s_strAGorillaRecoil.m_oString) {
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        if (m_iPossessed != 0)
            SetState(2, -1.0f);
    }
}

void AGorilla::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() == pClass) {
        if (pFrame->m_strName == s_strAGorillaShakeCamera.m_oString) {
            if (m_ucEntityBits & 0x10)
                ACameraController::ms_pSingleton->AddShake(2, 0.1f, 0.4f);
            TMatrix44 oLeft;
            TMatrix44 oRight;
            {
                TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
                oModel->GetBoneMatrix(m_iLeftHandBone, oLeft);
            }
            {
                TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
                oModel->GetBoneMatrix(m_iRightHandBone, oRight);
            }
            TVector4 avHands[2];
            avHands[0] = oLeft.GetTranslation();
            avHands[1] = oRight.GetTranslation();
            AShockwaveManager::ms_pSingleton->StartShockwave(this, 0x37, &avHands[0], 0, 1.0f, 16.0f, -90.0f, 0.35f);
            AShockwaveManager::ms_pSingleton->StartShockwave(this, 0x37, &avHands[1], 0, 1.0f, 16.0f, -90.0f, 0.35f);
        } else if (pFrame->m_strName == s_strAGorillaSmashImpact.m_oString) {
            SmashGround();
        }
    }
}

// A stand-in for a stripped member: the original's .rodata has an
// unreferenced -1.0f after OnAnimationBreakpoint's constants. The real body is unknown.
TSTRIPPED TFLOAT AGorilla::UnkStripped()
{
    return -1.0f;
}

TFLOAT AGorilla::GetGroundCheckRadius()
{
    return g_fGorillaGroundRadius;
}

void *AGorilla::CreateBehaviour()
{
    AGorillaBehaviour *pBehaviour = (AGorillaBehaviour *)AGorillaBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(this);
    pBehaviour->m_pOwner = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    // The six component pointers start at m_pMotor (AMotorComponentView.h).
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void AGorilla::CreateSchedule()
{
    AGorillaSchedule *pSchedule = (AGorillaSchedule *)AGorillaSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(this);
    pSchedule->m_pOwner = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    // The six component pointers start at m_pMotor (AMotorComponentView.h).
    m_oComponents.AddComponent(pSchedule);
}
