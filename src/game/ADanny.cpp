// Unit 0x7F090440-0x7F0958F0: ADanny (include/game/ADanny.cpp).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x80056AF8) and then the two HAL
// names, so the file includes this header or one that does.
#include "toshi/TTextureFactory.h"
#include "game/ADanny.h"
#include "game/AAIMoveProbe.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/APlayerInputComponent.h"
#include "game/AGndMotorComponent.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ASoundManager.h"
#include "game/AShieldDanny.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponPhaseShift.h"
#include "game/AGameplayData.h"
#include "game/AWeaponManager.h"
#include "game/AShadowManagerView.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMath.h"
#include "game/AEntityHash.h"
#include "game/ACollisionManager2.h"
#include "game/ADannyBehaviour.h"
#include "game/APlayerSchedule.h"
#include "game/AMotorComponentView.h"
#include "toshi/T2SList.h"
#include "game/AVoiceData.h"
#include "game/AConsoleVar.h"

extern TBOOL IsMoveState(TINT);

// The pooled animation names of this unit, in the order of its static
// initialiser (their addresses are in config/GNOE78/symbols.txt).


extern TINT g_iUseCutsceneModels __asm__("g_iUseCutsceneModels");
extern TPString8 g_strDanny __asm__("g_strDanny");
extern TPString8 g_strDannycs __asm__("g_strDannycs");
extern TPString8 g_strImpactStart __asm__("g_strImpactStart");
extern TPString8 g_strReleaseGhostFist __asm__("g_strReleaseGhostFist");
extern TPString8 g_strIdleLp __asm__("g_strIdleLp");
extern TPString8 g_strRunLp __asm__("g_strRunLp");
extern TPString8 g_strDustRing __asm__("g_strDustRing");
extern TPString8 g_strJumpSlam __asm__("g_strJumpSlam");

extern TFLOAT g_fPossessRadius __asm__("g_fPossessRadius");
extern TFLOAT g_fPossessFlySpeed __asm__("g_fPossessFlySpeed");
extern const TFLOAT g_fSpecialReadyTime __asm__("g_fSpecialReadyTime");
extern const TUINT32 g_uiSolidCollisionFlags __asm__("g_uiSolidCollisionFlags");
extern const TUINT32 g_uiCharacterCollisionFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");
extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");
// A .bss object whose first float OnActionButton reads. ProDG reaches it with
// lis/addi, not through r13, so it is bigger than 8 bytes; a vector is a guess.

// The one-slot callback used when Danny looks for nearby enemies. Its vtable
// is _vt.20APossessableCallback; the slot is APossessableCallback::Accept, so the class and its
// function are named after that address. GCC writes the inline function out of line
// after this unit's static initialiser. Defined here, after ADanny's class,
// so its vtable comes first in .rodata (vtables come out in the reverse of
// the classes' order).
class APossessableCallback : public AEntityHashCallback {
public:
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
};

inline TBOOL APossessableCallback::Accept(ANTWorldEntity *a_pEntity)
{
    if (a_pEntity->IsA(&AEnemy::ms_oClass)) {
        AEnemy *pEnemy = (AEnemy *)((TUINT8 *)a_pEntity - 0x10);
        if (pEnemy->IsKnockedDown() && pEnemy->CanBeControlled() && !pEnemy->IsDead())
            return TTRUE;
    } else if (a_pEntity->IsA(&AFriendEntity::ms_oClass)) {
        if (((AFriendEntity *)a_pEntity)->CanBeControlled())
            return TTRUE;
    } else if (a_pEntity->IsA(&AZombieBase::ms_oClass)) {
        return ((AZombieBase *)a_pEntity)->CanBeControlled();
    }
    return TFALSE;
}

TDEFINE_CLASS(ADanny, APlayerEntity, 0x10000, 16);

static TPString8Static s_strGhostFistCharging = "ghostfist_CHARGING";
static TPString8Static s_strGhostFistChargingO = "ghostfist_CHARGINGo";
static TPString8Static s_strGhostFistCharged = "ghostfist_CHARGED";
static TPString8Static s_strGhostFistChargedO = "ghostfist_CHARGEDo";
static TPString8Static s_strGhostFist2Charging = "ghostfist2_CHARGING";
static TPString8Static s_strGhostFist2ChargingO = "ghostfist2_CHARGINGo";
static TPString8Static s_strGhostFist2Charged = "ghostfist2_CHARGED";
static TPString8Static s_strGhostFist2ChargedO = "ghostfist2_CHARGEDo";
static TPString8Static s_strGhostWailAttack = "ghostwail_ATTACK";
static TPString8Static s_strGhostWailAttackStart = "ghostwail_ATTACK_START";
static TPString8Static s_strGhostWailAttackEnd = "ghostwail_ATTACK_END";
static TPString8Static s_strOvershadow = "overshadow";
static TPString8Static s_strOvershadowStartMove = "OvershadowStartMove";
static TPString8Static s_strThermosStart = "thermos_START";
static TPString8Static s_strThermosLoop = "thermos_LOOP";
static TPString8Static s_strThermosEnd = "thermos_END";
static TPString8Static s_strJumpAttackApex = "jumpAttack_Apex";
static TPString8Static s_strJumpAttackDown = "jumpAttack_Down";
static TPString8Static s_strJumpAttackEnd = "jumpAttack_End";
static TPString8Static s_strEndGhostFist = "EndGhostFist";
static TPString8Static s_strEndGhostFistOverlay = "EndGhostFistOverlay";
static TPString8Static s_strComboRight = "combo_right";
static TPString8Static s_strComboRight2 = "combo_right2";
static TPString8Static s_strComboRight2O = "combo_right2_o";
static TPString8Static s_strComboLeft = "combo_left";
static TPString8Static s_strComboKick = "combo_kick";
static TPString8Static s_strComboKick2 = "combo_kick2";
static TPString8Static s_strCanCombo2 = "CanCombo2";
static TPString8Static s_strCanCombo3 = "CanCombo3";
static TPString8Static s_strComboKickEnd = "ComboKickEnd";
static TPString8Static s_strDannyAmusing01 = "amusing_01";
static TPString8Static s_strDannyAmusing02 = "amusing_02";
static TPString8Static s_strReleaseGhostRight = "ReleaseGhostRight";
static TPString8Static s_strReleaseGhostLeft = "ReleaseGhostLeft";
static TPString8Static s_strReleaseGhostKick = "ReleaseGhostKick";
static TPString8Static s_strReleaseGhostKick2 = "ReleaseGhostKick2";
static TPString8Static s_strPhaseJump = "phasejump";

// Stand-in for a function the linker removed: its only trace is the pool
// (1.0f, 0.0f) before the constructor's strings.
TSTRIPPED void ADanny_Stripped(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 1.0f;
    a_pfOut[1] = 0.0f;
}

ADanny::ADanny()
    : APlayerEntity(3, g_iUseCutsceneModels != 0 ? g_strDannycs : g_strDanny)
    , m_iUnk540(0)
    , m_iRightHandBone(-1)
    , m_iLeftHandBone(-1)
    , m_iOverlayHandBone(-1)
    , m_iHeadBone(-1)
    , m_iUnk560(0)
    , m_iCharged(0)
    , m_iUnk568(0)
    , m_iChargeState(0)
    , m_iComboStep(0)
    , m_fPhaseHitTime(0.0f)
    , m_pSpecialTarget(TNULL)
    , m_fSpecialTime(0.0f)
    , m_iPossessAnimationDone(0)
    , m_pMissileEffect(TNULL)
    , m_iPlaysPhaseSound(1)
{
    m_iMaxHealth = AGameplayData::ms_pSingleton->m_pHealth->m_iDanny;
    m_iHealth = m_iMaxHealth;
    CreateBaseComponents();
    CreateInputComponent();
    CreateAIComponents();
    ResetComponents();
    ADanny::SetHumanControlled(0);
    m_oComponents.m_pMotor->SetMaxSpeed(2.0f);
    {
        m_fEntityRadius = 0.4f;
        TVector4 vColour(0.15f, 0.6f, 0.15f, 1.0f);
        ANTCharEntity::SetHalfSize(vColour);
    }
    m_pGhostFist = new AWeaponGhostFist;
    m_pGhostFist->SetOwner(this);
    m_pPhaseShift = new AWeaponPhaseShift;
    m_pPhaseShift->SetOwner(this);
    m_pGhostWail = new AWeaponGhostWail;
    m_pGhostWail->SetOwner(this);
    m_pRibbonEffect = new AMissileEffect(this, 0x2A, &g_strJumpSlam, &g_strDustRing, -0xB1, 1.0f);
    m_pMissileEffect = new AMissileEffect(this, 0x18, &g_strJumpSlam, &g_strDustRing, -0xB1, 1.0f);
    m_pPlayerDizzyStars = new ADizzyStars(this, -0.4f);
    m_pShield = new AShieldDanny(this);
    m_iRightHandBone = m_pAnimatable->GetModelRef()->GetBone(TString8("ch_r_locator"));
    m_iLeftHandBone = m_pAnimatable->GetModelRef()->GetBone(TString8("ch_l_locator"));
    m_iOverlayHandBone = m_pAnimatable->GetModelRef()->GetBone(TString8("ch_r_locator01"));
    m_iHeadBone = m_pAnimatable->GetModelRef()->GetBone(TString8("c_head"));
    m_iPlaysPhaseSound = 0;
    ADanny::SetWeapon(0);
    m_iPlaysPhaseSound = 1;
    AWeaponManager::ms_pSingleton->SelectFirst(3);
    APlayerEntity::SetVisible(1);
    m_pAnimatable->GetModelRef()->SetCallback(ANTWorldEntity::UpdateAttachmentsCallback, this);
    m_strActorName = "danny";
    m_pAnimatable->GetModelRef()->SetPhase0();
    m_pAnimatable->GetModelRef()->m_iFlags &= ~8;
    AShadowManagerView::ms_pSingleton->AddShadow(this, 0.85f);
    m_iOutOfEnergyCue = 0x83;
    m_iVoiceCue = 0x8C;
}

ADanny::~ADanny()
{
    if (m_pShield)
        delete m_pShield;
    if (m_pPlayerDizzyStars)
        delete m_pPlayerDizzyStars;
    if (m_pRibbonEffect)
        delete m_pRibbonEffect;
    if (m_pMissileEffect)
        delete m_pMissileEffect;
    if (m_pGhostFist)
        delete m_pGhostFist;
    if (m_pPhaseShift)
        delete m_pPhaseShift;
    if (m_pGhostWail)
        delete m_pGhostWail;
}

void *ADanny::CreateBehaviour()
{
    ADannyBehaviour *pBehaviour = (ADannyBehaviour *)ADannyBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(this);
    pBehaviour->m_pOwner = this;
    pBehaviour->InsertAfter((T2GenericSList::Node *)((TUINT8 *)this + 0x28));
    ((AEntityComponentList *)((TUINT8 *)this + 0x9C))->AddComponent(pBehaviour);
    return pBehaviour;
}

void ADanny::CreateSchedule()
{
    APlayerSchedule *pSchedule = (APlayerSchedule *)APlayerSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(this);
    pSchedule->m_pOwner = this;
    pSchedule->InsertAfter((T2GenericSList::Node *)((TUINT8 *)this + 0x28));
    ((AEntityComponentList *)((TUINT8 *)this + 0x9C))->AddComponent(pSchedule);
}

void ADanny::Tick(TFLOAT a_fDeltaTime)
{
    if (IsAttacking())
        TurnTowardsTarget();
    APlayerEntity::Tick(a_fDeltaTime);
    m_pPhaseShift->Update(a_fDeltaTime);

    switch (m_iWeapon) {
    case 0:
    case 1: {
        // The combo window closes after m_fUnk574 seconds.
        if (m_fPhaseHitTime > 0.0f) {
            m_fPhaseHitTime -= a_fDeltaTime;
            if (m_fPhaseHitTime <= 0.0f)
                m_iComboStep = 0;
        }
        TMatrix44 oMatrix;
        TVector4 vRight;
        TVector4 vLeft;
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_iRightHandBone, oMatrix);
        }
        oMatrix.GetTranslation(vRight);
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_iLeftHandBone, oMatrix);
        }
        oMatrix.GetTranslation(vLeft);
        m_pGhostFist->MoveFistEffects(vRight, vLeft);
        m_pGhostFist->Update(a_fDeltaTime);
        if (m_iComboStep == 3 && !m_pAnimatable->IsPlayingAnimation(s_strComboKick.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(s_strComboKick2.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(s_strComboRight.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(s_strComboRight2.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(s_strComboRight2O.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(s_strComboLeft.m_oString))
            m_iComboStep = 0;
        break;
    }
    case 2:
        m_iComboStep = 0;
        if (IsEmpty() == TTRUE)
            StopGhostWail();
        m_pGhostWail->Update(a_fDeltaTime);
        break;
    }

    if (GetState() == 0x13 && m_pSpecialTarget != TNULL) {
        // Overshadowing: Danny flies into the enemy at m_pUnk578.
        m_fSpecialTime += a_fDeltaTime;
        if (m_fSpecialTime >= g_fSpecialReadyTime)
            ShowPhased(1);
        if (m_iPossessAnimationDone == 1) {
            if (m_fSpecialTime > 3.0f || m_pSpecialTarget->IsDead() == 1) {
                m_pSpecialTarget = TNULL;
                m_pAnimatable->GetModelRef()->SetOpacity(1.0f);
                SetState(2, -1.0f);
                FindComponent<APlayerInputComponent>()->SetEnabled(1);
            } else if (!(TVector4::DistanceXZ(m_vTranslation, m_pSpecialTarget->m_vTranslation) >=
                         m_fEntityRadius + m_pSpecialTarget->m_fEntityRadius)) {
                FindComponent<APlayerInputComponent>()->SetEnabled(1);
                TINT iResult = TryPossess(m_pSpecialTarget);
                m_pSpecialTarget = TNULL;
                m_pAnimatable->GetModelRef()->SetOpacity(1.0f);
                if (iResult == 0)
                    SetState(2, -1.0f);
            } else {
                TVector4 vDirection = m_pSpecialTarget->m_vTranslation - m_vTranslation;
                TFLOAT fDistance = vDirection.NormaliseXZ();
                SetState(1, -1.0f);
                m_oComponents.m_pMotor->SetStick(TVector2(vDirection.x, vDirection.z) * 40.0f, a_fDeltaTime);
                TFLOAT fScale = fDistance * 0.5f / (m_fEntityRadius + m_pSpecialTarget->m_fEntityRadius);
                TMath::Clip(fScale, 0.0f, 1.0f);
                m_pAnimatable->GetModelRef()->SetOpacity(fScale);
            }
        }
    }
    m_pMissileEffect->Update(a_fDeltaTime);
}

void ADanny::UpdateJumpStates(TFLOAT a_fDeltaTime)
{
    APlayerEntity::UpdateJumpStates(a_fDeltaTime);
}

void ADanny::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    TBOOL bHandled = TFALSE;

    if (pFrame->GetClass() == pClass) {
        if (!GetPhasedOut())
            bHandled = pFrame->m_strName == g_strReleaseGhostFist;
        if (pFrame->m_strName == g_strImpactStart) {
            m_pMissileEffect->StartShot(m_vTranslation, 0, 1.0f);
        } else if (pFrame->m_strName == s_strReleaseGhostRight.m_oString ||
                   pFrame->m_strName == s_strReleaseGhostLeft.m_oString ||
                   pFrame->m_strName == s_strReleaseGhostKick.m_oString ||
                   pFrame->m_strName == s_strReleaseGhostKick2.m_oString) {
            // The ghost fist leaves from the hands (or the feet for the kicks).
            if (m_iCharged != 0) {
                m_iCharged = 0;
                m_pGhostFist->m_iStrike = 1;
            }
            TVector4 vDirection = GetFacing();
            vDirection.Normalise();
            vDirection.w = 1.0f;
            TMatrix44 oMatrix;
            TVector4 vFist;
            {
                TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
                oModel->GetBoneMatrix(m_iOverlayHandBone, oMatrix);
            }
            oMatrix.GetTranslation(vFist);
            TVector4 vRight;
            {
                TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
                oModel->GetBoneMatrix(m_iRightHandBone, oMatrix);
            }
            oMatrix.GetTranslation(vRight);
            TVector4 vLeft;
            {
                TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
                oModel->GetBoneMatrix(m_iLeftHandBone, oMatrix);
            }
            oMatrix.GetTranslation(vLeft);
            m_pGhostFist->MoveFistEffectsFrom(vFist, vRight, vLeft);
            if (pFrame->m_strName == s_strReleaseGhostRight.m_oString) {
                m_pGhostFist->SetStrike(0);
                m_pGhostFist->FireFist(vDirection);
            } else if (pFrame->m_strName == s_strReleaseGhostLeft.m_oString) {
                m_pGhostFist->SetStrike(1);
                m_pGhostFist->FireFist(vDirection);
            } else if (pFrame->m_strName == s_strReleaseGhostKick.m_oString) {
                m_pGhostFist->SetStrike(2);
                m_pGhostFist->FireFist(vDirection);
            } else if (pFrame->m_strName == s_strReleaseGhostKick2.m_oString) {
                m_pGhostFist->SetStrike(3);
                m_pGhostFist->FireFist(vDirection);
            }
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strEndGhostFist.m_oString) {
            m_iAttackState = 0;
            m_iChargeState = 0;
            SetState(2, -1.0f);
            bHandled = TTRUE;
            m_oComponents.m_pMotor->SetMaxSpeed(GetRunSpeed());
        } else if (pFrame->m_strName == s_strCanCombo2.m_oString) {
            m_iAttackState = 0;
            m_iChargeState = 0;
            m_iComboStep = 1;
            m_fPhaseHitTime = 0.25f;
            SetState(2, -1.0f);
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strCanCombo3.m_oString) {
            m_iAttackState = 0;
            m_iComboStep = 2;
            m_fPhaseHitTime = 0.25f;
            SetState(2, -1.0f);
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strComboKickEnd.m_oString) {
            m_iAttackState = 0;
            SetState(2, -1.0f);
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strOvershadowStartMove.m_oString) {
            m_iPossessAnimationDone = 1;
            bHandled = TTRUE;
        } else if (s_strGhostWailAttackStart.m_oString == pFrame->m_strName) {
            bHandled = TTRUE;
        } else if (s_strGhostWailAttackEnd.m_oString == pFrame->m_strName) {
            m_pGhostWail->EndWail();
            bHandled = TTRUE;
        }
    }

    if (!bHandled)
        APlayerEntity::OnAnimationBreakpoint(a_pBreakpoint, a_pUnk);
}

void ADanny::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pEntry = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    TBOOL bHandled = TFALSE;

    if (s_strGhostFistCharging.m_oString == pEntry->m_strName ||
        s_strGhostFistChargingO.m_oString == pEntry->m_strName ||
        s_strGhostFist2Charging.m_oString == pEntry->m_strName ||
        s_strGhostFist2ChargingO.m_oString == pEntry->m_strName) {
        if (m_iCharging == 0) {
            SetState(0x84, -1.0f);
            m_iAttackState = 1;
            if (GetWeapon() == 0 || GetWeapon() == 1) {
                TVector4 vDirection = GetAimDirection(this, m_vTranslation);
                if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) <= 1) {
                    m_pAnimatable->PlayAnimation(s_strComboRight.m_oString);
                } else {
                    const TFLOAT fMinSpeed = 0.1f;
                    if (m_oComponents.m_pMotor->GetCurrentSpeed() > fMinSpeed)
                        m_pAnimatable->PlayAnimation(s_strComboRight2O.m_oString);
                    else
                        m_pAnimatable->PlayAnimation(s_strComboRight2.m_oString);
                }
                vDirection.Multiply(3.0f);
                TVector4 vTarget = GetCentre() + vDirection * 0.15f;
                if (m_oComponents.GetMoveProbe()->IsStandablePosition(vTarget, GetGroundCheckRadius(), 2, 1.0f) == TTRUE)
                    m_oComponents.m_pMotor->Push(vDirection, 0.15f, -15.0f);
                m_iComboStep = 3;
            }
        } else {
            OnFistCharged();
        }
        bHandled = TTRUE;
    } else if (s_strGhostFistChargedO.m_oString == pEntry->m_strName ||
               s_strGhostFistCharged.m_oString == pEntry->m_strName ||
               s_strGhostFist2ChargedO.m_oString == pEntry->m_strName ||
               s_strGhostFist2Charged.m_oString == pEntry->m_strName) {
        if (m_iAttackState == 1) {
            SetState(0x84, -1.0f);
            if (GetWeapon() == 0 || GetWeapon() == 1) {
                TVector4 vDirection = GetAimDirection(this, m_vTranslation);
                if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) <= 1) {
                    m_pAnimatable->PlayAnimation(s_strComboRight.m_oString);
                } else {
                    const TFLOAT fMinSpeed = 0.1f;
                    if (m_oComponents.m_pMotor->GetCurrentSpeed() > fMinSpeed)
                        m_pAnimatable->PlayAnimation(s_strComboRight2O.m_oString);
                    else
                        m_pAnimatable->PlayAnimation(s_strComboRight2.m_oString);
                }
                vDirection.Multiply(3.0f);
                TVector4 vTarget = GetCentre() + vDirection * 0.15f;
                if (m_oComponents.GetMoveProbe()->IsStandablePosition(vTarget, GetGroundCheckRadius(), 2, 1.0f) == TTRUE)
                    m_oComponents.m_pMotor->Push(vDirection, 0.15f, -15.0f);
                m_iComboStep = 3;
            }
        }
        bHandled = TTRUE;
    } else if (s_strThermosStart.m_oString == pEntry->m_strName) {
        bHandled = TTRUE;
        m_iUnk568 = bHandled;
        m_pAnimatable->PlayAnimation(s_strThermosLoop.m_oString);
    } else if (s_strThermosLoop.m_oString == pEntry->m_strName) {
        m_pAnimatable->PlayAnimation(s_strThermosEnd.m_oString);
        bHandled = TTRUE;
    } else if (s_strThermosEnd.m_oString == pEntry->m_strName) {
        m_oComponents.m_pMotor->SetMovementLocked(0);
        bHandled = TTRUE;
        SetState(2, -1.0f);
    } else if (s_strJumpAttackApex.m_oString == pEntry->m_strName) {
        if (!m_pAnimatable->IsPlayingAnimation(s_strJumpAttackEnd.m_oString))
            m_pAnimatable->PlayAnimation(s_strJumpAttackDown.m_oString);
        bHandled = TTRUE;
    } else if (s_strComboKick.m_oString == pEntry->m_strName) {
        m_iComboStep = 0;
        if (GetState() == 0x84)
            SetState(2, -1.0f);
        bHandled = TTRUE;
    } else if (s_strComboKick2.m_oString == pEntry->m_strName) {
        m_iComboStep = 0;
        if (GetState() == 0x84)
            SetState(2, -1.0f);
        bHandled = TTRUE;
    } else if (s_strComboRight.m_oString == pEntry->m_strName ||
               s_strComboRight2.m_oString == pEntry->m_strName) {
        bHandled = TTRUE;
    } else if (s_strComboRight2O.m_oString == pEntry->m_strName) {
        m_iAttackState = 0;
        m_iChargeState = 0;
        m_iComboStep = 0;
        m_fPhaseHitTime = 0.25f;
        if (m_oComponents.m_pMotor->GetCurrentSpeed() > 0.0f)
            SetState(1, -1.0f);
        else
            SetState(2, -1.0f);
        bHandled = TTRUE;
        m_oComponents.m_pMotor->SetMaxSpeed(GetRunSpeed());
    } else if (s_strComboLeft.m_oString == pEntry->m_strName) {
        bHandled = TTRUE;
    } else if (s_strGhostWailAttackStart.m_oString == pEntry->m_strName) {
        if (m_pGhostWail->m_iWailState == 1) {
            m_pAnimatable->PlayAnimation(s_strGhostWailAttack.m_oString);
            m_pGhostWail->StartWail();
        }
        bHandled = TTRUE;
    } else if (s_strGhostWailAttack.m_oString == pEntry->m_strName) {
        if (m_pGhostWail->m_iWailState == 1) {
            m_pAnimatable->PlayAnimation(s_strGhostWailAttackEnd.m_oString);
            m_pGhostWail->EndWail();
        }
        bHandled = TTRUE;
    } else if (s_strGhostWailAttackEnd.m_oString == pEntry->m_strName) {
        bHandled = TTRUE;
    } else if (s_strDannyAmusing01.m_oString == pEntry->m_strName ||
               s_strDannyAmusing02.m_oString == pEntry->m_strName) {
        m_iPlayingIdle = 0;
        bHandled = TTRUE;
    } else if (s_strOvershadow.m_oString == pEntry->m_strName) {
        m_iPossessAnimationDone = 1;
        bHandled = TTRUE;
    }

    if (!bHandled)
        APlayerEntity::OnAnimationEnd(a_pBreakpoint, a_pEntry);
}

void ADanny::OnFistCharged()
{
    switch (m_iWeapon) {
    case 0:
    case 1:
        m_iChargeState = 2;
        if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) <= 1) {
            if (GetState() == 2)
                m_pAnimatable->PlayAnimation(s_strGhostFistCharged.m_oString);
            else
                m_pAnimatable->PlayAnimation(s_strGhostFistChargedO.m_oString);
        } else {
            if (GetState() == 2)
                m_pAnimatable->PlayAnimation(s_strGhostFist2Charged.m_oString);
            else
                m_pAnimatable->PlayAnimation(s_strGhostFist2ChargedO.m_oString);
        }
        break;
    }
}

void ADanny::PlayChargeAnimation()
{
    switch (m_iWeapon) {
    case 0:
    case 1: {
        TMatrix44 oMatrix;
        TVector4 vRight;
        TVector4 vLeft;
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_iRightHandBone, oMatrix);
        }
        oMatrix.GetTranslation(vRight);
        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_iLeftHandBone, oMatrix);
        }
        oMatrix.GetTranslation(vLeft);
        m_pGhostFist->StartFistEffects(vRight, vLeft);
        m_iAttackState = 2;
        m_iChargeState = 1;
        if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) <= 1) {
            if (GetState() == 2)
                m_pAnimatable->PlayAnimation(s_strGhostFistCharging.m_oString);
            else
                m_pAnimatable->PlayAnimation(s_strGhostFistChargingO.m_oString);
        } else {
            if (GetState() == 2)
                m_pAnimatable->PlayAnimation(s_strGhostFist2Charging.m_oString);
            else
                m_pAnimatable->PlayAnimation(s_strGhostFist2ChargingO.m_oString);
        }
        break;
    }
    }
}

TBOOL ADanny::CanAttack(TINT a_iUnk)
{
    if ((m_iWeapon == 0 && m_iComboStep != 3) || m_iWeapon == 2 ||
        (m_iWeapon == 1 && m_iComboStep != 3))
        return APlayerEntity::CanAttack(a_iUnk);
    return 0;
}

void ADanny::Attack(TINT a_iUnk)
{
    switch (m_iWeapon) {
    case 0:
    case 1: {
        if (m_iChargeState == 1 && !m_pAnimatable->IsPlayingAnimation(s_strGhostFistCharging.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(s_strGhostFistChargingO.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(s_strGhostFist2Charging.m_oString) &&
            !m_pAnimatable->IsPlayingAnimation(s_strGhostFist2ChargingO.m_oString))
            m_iChargeState = 0;
        if (m_iComboStep == 0) {
            m_pAnimatable->StopAnimation(s_strGhostFistCharging.m_oString);
            m_pAnimatable->StopAnimation(s_strGhostFistChargingO.m_oString);
            m_pAnimatable->StopAnimation(s_strGhostFistChargedO.m_oString);
            m_pAnimatable->StopAnimation(s_strGhostFistCharged.m_oString);
            m_pAnimatable->StopAnimation(s_strGhostFist2Charging.m_oString);
            m_pAnimatable->StopAnimation(s_strGhostFist2ChargingO.m_oString);
            m_pAnimatable->StopAnimation(s_strGhostFist2ChargedO.m_oString);
            m_pAnimatable->StopAnimation(s_strGhostFist2Charged.m_oString);
            m_iCharged = a_iUnk;
            m_iAttackState = 1;
        }
        if (IsPlayerControlled() && m_iChargeState != 0)
            return;

        TBOOL bStarted = TTRUE;
        TVector4 vDirection = GetAimDirection(this, m_vTranslation);
        TFLOAT fDistance = 0.0f;
        switch (m_iComboStep) {
        case 0:
            if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) == 2 && a_iUnk != 0) {
                const TFLOAT fMinSpeed = 0.1f;
                if (m_oComponents.m_pMotor->GetCurrentSpeed() > fMinSpeed)
                    m_pAnimatable->PlayAnimation(s_strComboRight2O.m_oString);
                else
                    m_pAnimatable->PlayAnimation(s_strComboRight2.m_oString);
            } else {
                m_pAnimatable->PlayAnimation(s_strComboRight.m_oString);
            }
            vDirection.Multiply(3.0f);
            fDistance = 0.15f;
            m_iComboStep = 3;
            break;
        case 1:
            m_pAnimatable->PlayAnimation(s_strComboLeft.m_oString);
            vDirection.Multiply(3.0f);
            fDistance = 0.15f;
            m_iComboStep = 3;
            break;
        case 2:
            if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) <= 1)
                m_pAnimatable->PlayAnimation(s_strComboKick.m_oString);
            else
                m_pAnimatable->PlayAnimation(s_strComboKick2.m_oString);
            vDirection.Multiply(5.0f);
            fDistance = 0.25f;
            m_iComboStep = 3;
            break;
        default:
            bStarted = TFALSE;
            break;
        }

        TVector4 vTarget = GetCentre() + vDirection * fDistance;
        if (m_oComponents.GetMoveProbe()->IsStandablePosition(vTarget, GetGroundCheckRadius(), 2, 1.0f) == TTRUE)
            m_oComponents.m_pMotor->Push(vDirection, fDistance, -15.0f);
        if (bStarted) {
            SetState(0x84, -1.0f);
            m_iAttackState = 1;
        }
        break;
    }
    case 2:
        break;
    case 3:
        m_iAttackState = 1;
        break;
    }
}

TBOOL ADanny::SetWeapon(TINT a_iState)
{
    ClearQueuedVoice();
    if (m_pPossessedCharacter)
        EndPossession();
    switch (a_iState) {
    case 1:
        m_pWeaponInUse = m_pGhostFist;
        TrySetPhased(1);
        QueueVoice(0x86, AVoiceData::ms_pSingleton->m_pPlayers->m_fDannyWeaponDelay);
        break;
    case 0:
    case 2:
        m_pWeaponInUse = m_pGhostFist;
        TrySetPhased(0);
        break;
    default:
        m_pWeaponInUse = m_pGhostFist;
        TrySetPhased(0);
        break;
    }
    return APlayerEntity::SetWeapon(a_iState);
}

void ADanny::StopActions(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    if (IsDead() != 0)
        return;
    if (IsShielding() != 0)
        return;
    m_pGhostFist->StopCharge();
    m_iCharging = 0;
    m_iChargeState = 0;
    m_iComboStep = 0;
    m_iAttackState = 0;
    m_fChargeTime = 0.0f;
    m_pAnimatable->StopAnimation(s_strGhostFistCharging.m_oString);
    m_pAnimatable->StopAnimation(s_strGhostFistChargingO.m_oString);
    m_pAnimatable->StopAnimation(s_strGhostFistChargedO.m_oString);
    m_pAnimatable->StopAnimation(s_strGhostFistCharged.m_oString);
    m_pAnimatable->StopAnimation(s_strGhostFist2Charging.m_oString);
    m_pAnimatable->StopAnimation(s_strGhostFist2ChargingO.m_oString);
    m_pAnimatable->StopAnimation(s_strGhostFist2ChargedO.m_oString);
    m_pAnimatable->StopAnimation(s_strGhostFist2Charged.m_oString);
    StopGhostWail();
    APlayerEntity::StopActions(a_iUnk1, a_iUnk2, a_iUnk3);
}

void ADanny::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    TBOOL bHandled = TFALSE;
    if (m_pAnimatable->IsPlayingAnimation(s_strComboRight2O.m_oString)) {
        const TFLOAT fMinSpeed = 0.0f;
        if (m_oComponents.m_pMotor->GetCurrentSpeed() > fMinSpeed) {
            if (!m_pAnimatable->IsPlayingAnimation(g_strRunLp))
                m_pAnimatable->PlayAnimation(g_strRunLp);
        } else {
            if (!m_pAnimatable->IsPlayingAnimation(g_strIdleLp))
                m_pAnimatable->PlayAnimation(g_strIdleLp);
        }
        bHandled = TTRUE;
    }

    if (m_iChargeAnimation == 1) {
        if (GetState() == 2) {
            if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) <= 1) {
                if (m_iChargeState == 1) {
                    if (m_pAnimatable->IsAnimationDone(s_strGhostFistCharging.m_oString)) {
                        m_pAnimatable->PlayAnimation(s_strGhostFistCharging.m_oString);
                        m_pAnimatable->StopAnimation(s_strGhostFistChargingO.m_oString);
                    }
                } else if (m_iChargeState == 2) {
                    if (m_pAnimatable->IsAnimationDone(s_strGhostFistCharged.m_oString)) {
                        m_pAnimatable->PlayAnimation(s_strGhostFistCharged.m_oString);
                        m_pAnimatable->StopAnimation(s_strGhostFistChargedO.m_oString);
                    }
                }
            } else {
                if (m_iChargeState == 1) {
                    if (m_pAnimatable->IsAnimationDone(s_strGhostFist2Charging.m_oString)) {
                        m_pAnimatable->PlayAnimation(s_strGhostFist2Charging.m_oString);
                        m_pAnimatable->StopAnimation(s_strGhostFist2ChargingO.m_oString);
                    }
                } else if (m_iChargeState == 2) {
                    if (m_pAnimatable->IsAnimationDone(s_strGhostFist2Charged.m_oString)) {
                        m_pAnimatable->PlayAnimation(s_strGhostFist2Charged.m_oString);
                        m_pAnimatable->StopAnimation(s_strGhostFist2ChargedO.m_oString);
                    }
                }
            }
            bHandled = TTRUE;
        } else {
            if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) <= 1) {
                if (m_iChargeState == 1) {
                    if (m_pAnimatable->IsAnimationDone(s_strGhostFistChargingO.m_oString)) {
                        m_pAnimatable->PlayAnimation(s_strGhostFistChargingO.m_oString);
                        m_pAnimatable->StopAnimation(s_strGhostFistCharging.m_oString);
                    }
                } else if (m_iChargeState == 2) {
                    if (m_pAnimatable->IsAnimationDone(s_strGhostFistChargedO.m_oString)) {
                        m_pAnimatable->PlayAnimation(s_strGhostFistChargedO.m_oString);
                        m_pAnimatable->StopAnimation(s_strGhostFistCharged.m_oString);
                    }
                }
            } else {
                if (m_iChargeState == 1) {
                    if (m_pAnimatable->IsAnimationDone(s_strGhostFist2ChargingO.m_oString)) {
                        m_pAnimatable->PlayAnimation(s_strGhostFist2ChargingO.m_oString);
                        m_pAnimatable->StopAnimation(s_strGhostFist2Charging.m_oString);
                    }
                } else if (m_iChargeState == 2) {
                    if (m_pAnimatable->IsAnimationDone(s_strGhostFist2ChargedO.m_oString)) {
                        m_pAnimatable->PlayAnimation(s_strGhostFist2ChargedO.m_oString);
                        m_pAnimatable->StopAnimation(s_strGhostFist2Charged.m_oString);
                    }
                }
            }
        }
    } else if (m_iAttackState == 1) {
        bHandled = TTRUE;
    }

    if (!bHandled)
        APlayerEntity::UpdateStateAnimation(a_fDeltaTime);
}

void ADanny::UpdateAttackState()
{
    if (m_iAttackState != 1)
        return;
    if (m_iWeapon == 2 && !m_pAnimatable->IsPlayingAnimation(s_strGhostWailAttack.m_oString)
        && !m_pAnimatable->IsPlayingAnimation(s_strGhostWailAttackStart.m_oString)) {
        if (!m_pAnimatable->IsPlayingAnimation(s_strGhostWailAttackEnd.m_oString))
            m_iAttackState = 0;
    }
    if ((GetWeapon() == 0 || GetWeapon() == 1)
        && !m_pAnimatable->IsPlayingAnimation(s_strComboRight.m_oString)
        && !m_pAnimatable->IsPlayingAnimation(s_strComboRight2.m_oString)
        && !m_pAnimatable->IsPlayingAnimation(s_strComboRight2O.m_oString)
        && !m_pAnimatable->IsPlayingAnimation(s_strComboLeft.m_oString)
        && !m_pAnimatable->IsPlayingAnimation(s_strComboKick.m_oString)) {
        if (!m_pAnimatable->IsPlayingAnimation(s_strComboKick2.m_oString))
            m_iAttackState = 0;
    }
}

void ADanny::OnDeath()
{
    m_pAnimatable->KillAllAnimations();
    m_iAttackState = 0;
    m_iComboStep = 0;
    m_iCharging = 0;
    m_fChargeTime = 0.0f;
    if (m_pGhostWail)
        StopGhostWail();
    APlayerEntity::OnDeath();
}

void ADanny::StopAttack()
{
    m_iChargeState = 0;
    switch (m_iWeapon) {
    case 0:
    case 1:
    case 2:
        m_pGhostFist->StopCharge();
        m_pGhostWail->StopCharge();
        m_pAnimatable->StopAnimation(s_strGhostFistCharging.m_oString);
        m_pAnimatable->StopAnimation(s_strGhostFistChargingO.m_oString);
        m_pAnimatable->StopAnimation(s_strGhostFistChargedO.m_oString);
        m_pAnimatable->StopAnimation(s_strGhostFistCharged.m_oString);
        m_pAnimatable->StopAnimation(s_strGhostFist2Charging.m_oString);
        m_pAnimatable->StopAnimation(s_strGhostFist2ChargingO.m_oString);
        m_pAnimatable->StopAnimation(s_strGhostFist2ChargedO.m_oString);
        m_pAnimatable->StopAnimation(s_strGhostFist2Charged.m_oString);
        break;
    }
    APlayerEntity::StopAttack();
}

void ADanny::OnActionButton(TINT a_iUnk)
{
    if (m_pPossessedCharacter != TNULL && a_iUnk == 0) {
    TVector4 vPos = m_pPossessedCharacter->m_vTranslation;
    TVector4 *pOther = m_pPossessedCharacter->GetHalfSize();
    vPos.y -= pOther->y + pOther->y + GetHalfSize()->y + g_cvCollisionVerticalPushback.m_fValue;
    if (ACollisionManager2::ms_pSingleton->CollideAABB(vPos, GetHalfSize(), m_pCollision, TNULL, 0, -0xB1, 0x27) == TNULL) {
        if (m_pPossessedCharacter == TNULL || m_iPossessionLocked == 0)
            EndPossession();
    }
    } else {
        APlayerEntity::OnActionButton(a_iUnk);
    }
}

void ADanny::OnCommandButton(TINT a_iUnk)
{
    if (!m_pPossessedCharacter)
        APlayerEntity::OnCommandButton(a_iUnk);
}

TINT ADanny::OnShieldButton(TINT a_iOn, TINT a_iRetry)
{
    if (m_pPossessedCharacter)
        return 0;
    return APlayerEntity::OnShieldButton(a_iOn, a_iRetry);
}

void ADanny::UpdateAttackButton(TINT a_iUnk)
{
    if (m_pPossessedCharacter == TNULL) {
        if ((m_iComboStep == 1 || m_iComboStep == 2) && a_iUnk == 1) {
            m_iCharging = 0;
            if (m_iChargeAnimation == 1)
                StopAttack();
            PickTarget(0);
        } else {
            APlayerEntity::UpdateAttackButton(a_iUnk);
        }
        TINT iCharging = CanGhostWail();
        if (iCharging == 1) {
            if (a_iUnk == 0 && HasEnergy(AWeaponManager::ms_pSingleton->GetEnergyCost(3, 1))) {
                m_iAttackState = iCharging;
                m_pAttackTarget = FindTarget(10, 0);
                m_pAnimatable->PlayAnimation(s_strGhostWailAttackStart.m_oString);
                SetState(0x8A, -1.0f);
                m_pGhostWail->SetWailState(1);
                m_oComponents.m_pMotor->SetMovementLocked(1);
                m_oComponents.m_pMotor->SetFaceVelocity(0);
            }
        } else if (a_iUnk == 1 && m_iWeapon == 2) {
            StopGhostWail();
        }
    } else {
        APlayerEntity::UpdateAttackButton(a_iUnk);
    }
}

TINT ADanny::CanGhostWail()
{
    TINT iState = GetState();
    if (m_iWeapon == 2 && (IsMoveState(iState) != 0 || iState == 2))
        return 1;
    return 0;
}

void ADanny::StopGhostWail()
{
    if (m_pGhostWail->m_iWailState != 0) {
        m_pGhostWail->EndWail();
        if (m_pAnimatable->IsPlayingAnimation(s_strGhostWailAttack.m_oString) == 1) {
            m_pAnimatable->StopAnimation(s_strGhostWailAttack.m_oString);
            m_pAnimatable->PlayAnimation(s_strGhostWailAttackEnd.m_oString);
            m_pGhostWail->CancelWail();
            m_oComponents.m_pMotor->SetMovementLocked(0);
            m_oComponents.m_pMotor->SetFaceVelocity(1);
            SetState(2, -1.0f);
            m_iAttackState = 0;
        } else {
            m_pAnimatable->StopAnimation(s_strGhostWailAttackStart.m_oString);
            if (GetState() == 0x8A)
                SetState(2, -1.0f);
            m_pGhostWail->SetWailState(0);
            m_oComponents.m_pMotor->SetMovementLocked(0);
            m_oComponents.m_pMotor->SetFaceVelocity(1);
        }
        m_iAttackState = 0;
    }
}

TFLOAT ADanny::GetRunSpeed()
{
    if (m_pPossessedCharacter)
        return m_pPossessedCharacter->m_fMoveSpeed + m_pPossessedCharacter->m_fMoveSpeed * m_pPossessedCharacter->m_fSpeedBoost;
    return m_fMoveSpeed + m_fMoveSpeed * m_fSpeedBoost;
}

TFLOAT ADanny::GetWalkSpeed()
{
    if (m_pPossessedCharacter)
        return m_pPossessedCharacter->m_fSpeed + m_pPossessedCharacter->m_fSpeed * m_pPossessedCharacter->m_fSpeedBoost;
    return m_fSpeed + m_fSpeed * m_fSpeedBoost;
}

TINT ADanny::GetState()
{
    if (m_pPossessedCharacter)
        return m_pPossessedCharacter->GetState();
    return m_iEntityState;
}

void ADanny::SetState(TINT a_iState, TFLOAT a_fTime)
{
    if (SetPossessedState(a_iState, a_fTime))
        return;

    if (GetState() == 0x13) {
        if (m_pSpecialTarget != TNULL)
            return;
        ShowPhased(0);
        m_pCollision->m_iFlags = g_uiSolidCollisionFlags;
        m_iCollisionFlags = g_uiCharacterCollisionFlags | 8;
        SetPhasedOut(0);
        m_oComponents.m_pMotor->SetMaxSpeed(GetRunSpeed());
        FindComponent<APlayerInputComponent>()->SetEnabled(1);
        FindComponent<AGndMotorComponent>()->SetSkiddingDisabled(0);
    }

    if (a_iState == 0x13) {
        FindComponent<APlayerInputComponent>()->SetEnabled(0);
        m_pCollision->m_iFlags = 0x10;
        m_iCollisionFlags = 0x50;
        SetPhasedOut(1);
        m_oComponents.m_pMotor->SetMaxSpeed(g_fPossessFlySpeed);
        TVector4 vDirection = m_pSpecialTarget->m_vTranslation - m_vTranslation;
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->StopImmediate();
        FindComponent<AGndMotorComponent>()->SetSkiddingDisabled(1);
        TFLOAT fZero = 0.0f;
        m_oComponents.m_pMotor->SetStick(TVector2(fZero, fZero), fZero);
        m_oComponents.m_pMotor->SetFacing(vDirection);
        m_fSpecialTime = fZero;
        m_iPossessAnimationDone = 0;
    }

    if (a_iState != 0xF || GetState() != 0x84)
        APlayerEntity::SetState(a_iState, a_fTime);
}

void ADanny::PlayStateAnimation(TINT a_iUnk)
{
    TBOOL bHandled = TFALSE;
    switch (a_iUnk) {
    case 19:
        if (!m_pAnimatable->IsPlayingAnimation(s_strOvershadow.m_oString))
            m_pAnimatable->PlayAnimation(s_strOvershadow.m_oString);
        bHandled = TTRUE;
        break;
    case 22:
        if (m_pPhaseShift->m_iSecondMode != 0) {
            if (!m_pAnimatable->IsPlayingAnimation(s_strPhaseJump.m_oString))
                m_pAnimatable->PlayAnimation(s_strPhaseJump.m_oString);
            bHandled = TTRUE;
        }
        break;
    }
    if (!bHandled)
        APlayerEntity::PlayStateAnimation(a_iUnk);
}

TINT ADanny::TrySetPhased(TINT a_iUnk)
{
    if (m_pPhaseShift->SetPhased(a_iUnk) == 0)
        return 0;
    SetPhasedOut(a_iUnk);
    return 1;
}

TBOOL ADanny::CanSwitchWeapon()
{
    TBOOL bPhased = TFALSE;
    if (m_iWeapon == 1 && IsInsideObstacle() != 0)
        bPhased = TTRUE;
    TBOOL bResult = TFALSE;
    if (APlayerEntity::CanSwitchWeapon() && !bPhased)
        bResult = m_uiFlags528 == 0;
    return bResult;
}

void ADanny::OnJumpPressed()
{
    // Slot 85 is declared as returning a pointer (other units test it for
    // null); here the original compares it with 1.
    if ((TINT)GetPhasedOut() == 1 && m_oComponents.m_pMotor->CanJump() == 1)
        m_pPhaseShift->ResetHoverTime();
    APlayerEntity::OnJumpPressed();
}

void ADanny::OnJumpButton(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        if ((TINT)GetPhasedOut() == 1) {
            TVector4 vVelocity;
            m_oComponents.m_pMotor->GetVelocity(vVelocity);
            if (vVelocity.y >= 0.001f) {
                if (m_pPhaseShift->HasHoveredLongEnough() == 0)
                    m_pPhaseShift->SetHovering(1);
            } else {
                m_pPhaseShift->SetHovering(0);
            }
        }
    } else if (GetState() != 0x85) {
        m_pPhaseShift->SetHovering(0);
    }
    APlayerEntity::OnJumpButton(a_iUnk);
}

TINT ADanny::GetTouchAttack(TINT a_iMode)
{
    switch (a_iMode) {
    case 0x85:
    case 0x86:
        return 0x2A;
    default:
        return -1;
    }
}

TFLOAT ADanny::GetEffectHeight()
{
    return AGameplayData::ms_pSingleton->m_pEffects->m_fDannyEffectHeight;
}

void ADanny::OnKilledEnemy() {}

void ADanny::UpdateAttachments()
{
    APlayerEntity::UpdateAttachments();
}

TINT ADanny::CanPossess()
{
    if (!IsPlayerControlled() || m_pPossessedCharacter != TNULL)
        return 0;
    TINT iState = GetState();
    if ((iState != 2 && !IsMoveState(iState)) || m_iCharging == 1)
        return 0;
    TINT iValue = m_iEnergy;
    TBOOL bReady = iValue > GetPossessionCost();
    if (!bReady)
        SayOutOfEnergy();
    TINT iResult = 0;
    if (AWeaponManager::ms_pSingleton->IsUnlocked(AWeaponManager::GetWeaponOwner(1), 1) != 0 && bReady)
        iResult = 1;
    return iResult;
}

extern TFLOAT g_fPossessCheckRadius;
TBOOL ADanny::CanUseSpecial()
{
    if (CanPossess() == 1) {
        APossessableCallback oCallback;
        TUINT32 uiCount;
        AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, g_fPossessCheckRadius, &uiCount, &oCallback, 0, 500, 0);
        return uiCount != 0;
    }
    return TFALSE;
}

void ADanny::UseSpecial(TINT a_iUnk)
{
    if (a_iUnk == 1)
        return;
    if (CanPossess() == 0)
        return;
    APossessableCallback oCallback;
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, g_fPossessRadius, &uiCount,
                                                                          &oCallback, 0, 500, 0);
    if (uiCount == 0)
        return;
    ANTWorldEntity *pClosest = TNULL;
    TFLOAT fClosest = g_fMaxFloat;
    for (TUINT32 i = 0; i < uiCount; i++) {
        TFLOAT fDistSq = TVector4::DistanceSq(m_vTranslation, pResults[i].m_pEntity->m_vTranslation);
        if (fDistSq < fClosest) {
            pClosest = pResults[i].m_pEntity;
            fClosest = fDistSq;
        }
    }
    if (TVector4::Distance(m_vTranslation, pClosest->m_vTranslation) > m_fEntityRadius + pClosest->m_fEntityRadius + 0.75f)
        return;
    m_pSpecialTarget = pClosest;
    SetState(0x13, -1.0f);
}

TBOOL ADanny::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    if (a_iStart != 0 && m_pPossessedCharacter != TNULL) {
        // Let go of the possessed entity: put Danny back beside it.
        m_pCollision->m_iFlags = g_uiCharacterCollisionFlags;
        {
            ANTCharEntity *pPossessed = m_pPossessedCharacter;
            const TVector4 &rPosition = pPossessed->m_vTranslation;
            SetPosition(rPosition - *pPossessed->GetHalfSize() * TVector4(0.0f, 2.0f, 0.0f, 1.0f));
        }
        m_pPossessedCharacter->HandleMessage(static_cast<TObject *>(this), 0x8C, &m_vTranslation);
        const TClass *pClass = &AEnemy::ms_oClass;
        if (m_pPossessedCharacter->GetClass()->IsA(pClass))
        {
            // The possessed entity is AEnemy's entity part, 0x10 into it.
            AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pPossessedCharacter - 0x10);
            pEnemy->NotifyRemoved();
        }
        FindComponent<APlayerInputComponent>()->m_pMotor = m_oComponents.m_pMotor;
        m_oComponents.m_pMotor->SetEnabled(1);
        m_oComponents.m_pMotor->SetMovementLocked(0);
        m_oComponents.m_pMotor->SetGravityDisabled(0);
        m_oComponents.m_pMotor->SetSlidingDisabled(0);
        m_oComponents.m_pMotor->SetFaceVelocity(1);
        m_oComponents.m_pMotor->SetSteeringEnabled(1);
        m_oComponents.GetBehaviour()->SetEnabled(1);
        ANTCharEntity::ResetComponents();
        SetVisible(1);
        m_pPossessedCharacter = TNULL;
        SetState(2, -1.0f);
        SetHumanControlled(IsPlayerControlled());
    }

    if (m_pSpecialTarget != TNULL) {
        m_pSpecialTarget = TNULL;
        m_pAnimatable->GetModelRef()->SetOpacity(1.0f);
        FindComponent<APlayerInputComponent>()->SetEnabled(1);
    }
    if (m_pGhostFist != TNULL)
        m_pGhostFist->StopCharge();
    if (m_iWeapon == 1)
        m_pPhaseShift->SetPhased(a_iStart ^ 1);
    return APlayerEntity::SetInSequence(a_iStart, a_pSeq, a_iActor);
}

TFLOAT ADanny::GetFollowerSize()
{
    return AGameplayData::ms_pSingleton->m_pEffects->m_fDannyFollowerSize;
}

TFLOAT ADanny::GetEyeHeight() { return 1.0f; }

TINT ADanny::IsAttacking()
{
    TINT iRet = 0;
    if (m_iAttackState != 0 || GetState() == 0x84 || GetState() == 0x8A)
        iRet = 1;
    return iRet;
}

TINT ADanny::TryPossess(void *a_pUnk)
{
    TINT iValue = m_iEnergy;
    if (iValue <= GetPossessionCost())
        return 0;
    TINT iRet = StartPossession((ANTCharEntity *)a_pUnk);
    if (iRet == 1)
        m_fHoldTime = -1.0f;
    return iRet;
}

const TCHAR *ADanny::GetCharacterName()
{
    return "Danny";
}

TINT ADanny::GetNumIdleAnimations()
{
    return 2;
}

TINT ADanny::PlayIdleAnimation(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0:
        m_pAnimatable->PlayAnimation(s_strDannyAmusing01.m_oString);
        return TTRUE;
    case 1:
        m_pAnimatable->PlayAnimation(s_strDannyAmusing02.m_oString);
        return TTRUE;
    }
    return TFALSE;
}

void ADanny::SetHumanControlled(TINT a_iUnk)
{
    if (a_iUnk == 0 && m_iWeapon == 1) {
        SetWeapon(0);
        AWeaponManager::ms_pSingleton->SelectFirst(3);
    }
    APlayerEntity::SetHumanControlled(a_iUnk);
}

void ADanny::PlaySpecialSound()
{
    ASoundManager::ms_pSingleton->PlayCue3D(0xAF, *(TVector3 *)&m_vTranslation, -1.0f);
}

// Stand-in for a function the linker removed after PlaySpecialSound: its only
// trace is a second -1.0f at the end of the unit's constants.
TSTRIPPED TFLOAT ADanny_Stripped2()
{
    return -1.0f;
}
