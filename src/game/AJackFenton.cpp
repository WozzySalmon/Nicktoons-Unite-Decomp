// Unit 0x7F0F8F28-0x7F0FA87C: AJackFenton (include/game/AJackFenton.h).
// The enemy's two gloves are model instances whose hand bones are animated
// by a pair of value objects; its MotorComponent, pathfinder, behaviour and
// schedule are created in the constructor, and its virtual functions react
// to animation events and to the entity's state.
#include <new>
// The original's .rodata has TRenderName.h's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/AJackFenton.h"
#include "game/AJackFentonBehaviour.h"
#include "game/AAIPathFinder.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AEnemySchedule.h"
#include "game/AGndMotorComponent.h"
#include "game/AAnimatableObject.h"
#include "game/AModelManager.h"
#include "game/AMotorComponentView.h"
#include "game/AGameplayData.h"
#include "game/ANTEntityManager.h"
#include "game/AEntityHash.h"
#include "game/AExcludeEntityCallback.h"
#include "game/AShadowManagerView.h"
#include "game/ADizzyStars.h"
#include "game/AWeaponGhostFist.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TMatrix44.h"

extern TPString8 g_strJackfenton __asm__("g_strJackfenton");

extern AModelManager *g_pModelManager __asm__("g_pModelManager");

extern TPString8 g_strFentonpunch1 __asm__("g_strFentonpunch1");

extern TPString8 g_strFentonpunch2 __asm__("g_strFentonpunch2");

extern TPString8 g_strFentonpunch3 __asm__("g_strFentonpunch3");

extern TPString8 g_strImpactEnd __asm__("g_strImpactEnd");

extern TPString8 g_strImpactStart __asm__("g_strImpactStart");

extern TPString8 g_strRecoil __asm__("g_strRecoil");

extern TPString8 g_strStunnedLp __asm__("g_strStunnedLp");

extern TPString8 g_strStunnedWalk __asm__("g_strStunnedWalk");

extern TFLOAT g_fFentonAttackCos __asm__("g_fFentonAttackCos");

extern TINT g_iFentonAttackCosReady __asm__("g_iFentonAttackCosReady");

TDEFINE_CLASS(AJackFenton, AEnemy, 0x10000, 16);

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

AJackFenton::AJackFenton()
    : AEnemy(g_strJackfenton), m_iGloveState(0),
      m_oGloveScroll1(0.0f, 1.5f), m_oGloveScroll2(0.0f, 1.5f)
{
    static_cast<ANTCharEntity *>(this)->CreateBaseComponents();
    static_cast<ANTCharEntity *>(this)->CreateAIComponents();
    static_cast<ANTWorldEntity *>(this)->ResetComponents();
    static_cast<ANTCharEntity *>(this)->SetPlayerControlled(0);
    static_cast<ANTCharEntity *>(this)->ANTCharEntity::SetHalfSize(TVector4(0.5f, 1.0f, 0.5f, 1.0f));

    AAIPathFinder *pPath = FindComponent<AAIPathFinder>();
    ANTWorldEntity *pEntity = this;
    ANTCharEntity *pChar = this;
    pPath->m_iMoveMask = 4;
    pChar->m_fSpeed = 1.0f;
    pChar->m_fMoveSpeed = 1.0f;

    void *pGlobal = AGameplayData::ms_pSingleton->m_pHealth->m_pJackFenton;
    pChar->m_iMaxHealth = (TINT)pGlobal;
    m_iHealth = (TINT)pGlobal;

    FindComponent<AGndMotorComponent>()->SetGroundFriction(1.0f);
    pChar->m_iInDeathZone = 1;

    m_pDizzyStars = new ADizzyStars(pEntity, -1.0f);

    ANTWorldEntity *pJack = ANTWorldEntity::FindEntity(
        TPString8::Create(TStringPools::GetTPString8Pool(), TString8("Jack01", TNULL), TNULL));
    ((AAIBehaviour *)m_oComponents.GetBehaviour())->SetPathNode(pJack);

    AShadowManagerView::ms_pSingleton->AddShadow(pEntity, 1.5f);

    m_aGloves[0] = g_pModelManager->CreateInstance(TString8("fx_jackfentongloveleft", TNULL));
    m_aGloves[0]->SetVisible(0);
    m_aGloves[0]->SetMatrix(TMatrix44::IDENTITY);
    m_aGloves[0]->SetBlendModeAlpha();
    m_aGloves[0]->SetUVWrap(0, 0);
    m_aGloves[0]->SetFXMaterialFlag(1);
    m_afGloveTimes[0] = 0.0f;
    {
        TRef<AModelInstance> ref = pChar->m_pAnimatable->GetModelRef();
        m_iLeftGloveBone = ref->GetBone(TString8("c_l_hand", TNULL));
    }
    m_aGloves[1] = g_pModelManager->CreateInstance(TString8("fx_jackfentongloveright", TNULL));
    m_aGloves[1]->SetVisible(0);
    m_aGloves[1]->SetMatrix(TMatrix44::IDENTITY);
    m_aGloves[1]->SetBlendModeAlpha();
    m_aGloves[1]->SetUVWrap(0, 0);
    m_aGloves[1]->SetFXMaterialFlag(1);
    m_afGloveTimes[1] = 0.0f;
    {
        TRef<AModelInstance> ref = pChar->m_pAnimatable->GetModelRef();
        m_iRightGloveBone = ref->GetBone(TString8("c_r_hand", TNULL));
    }
    SetVisible(1);
}

AJackFenton::~AJackFenton()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_aGloves[i]) {
            AModelInstance *pGlove = m_aGloves[i].Get();
            m_aGloves[i] = TNULL;
            g_pModelManager->DestroyInstance(pGlove);
        }
    }
    if (m_pDizzyStars != TNULL)
        delete m_pDizzyStars;
}

void *AJackFenton::CreateBehaviour()
{
    ANTWorldEntity *pEntity = this;
    AJackFentonBehaviour *pBehaviour = static_cast<AJackFentonBehaviour *>(AJackFentonBehaviour::ms_oClass.CreateObject());
    pBehaviour->SetOwner(pEntity);
    pBehaviour->m_pOwner = pEntity;
    pBehaviour->InsertAfter(&pEntity->m_oComponentList.m_oRoot);
    pEntity->m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void AJackFenton::CreateSchedule()
{
    ANTWorldEntity *pEntity = this;
    AEnemySchedule *pSchedule = static_cast<AEnemySchedule *>(AEnemySchedule::ms_oClass.CreateObject());
    pSchedule->SetOwner(pEntity);
    pSchedule->m_pOwner = pEntity;
    pSchedule->InsertAfter(&pEntity->m_oComponentList.m_oRoot);
    pEntity->m_oComponents.AddComponent(pSchedule);
}

void AJackFenton::Reset(TINT a_iUnk)
{
    ANTWorldEntity *pEntity = this;
    AEnemy::Reset(a_iUnk);
    AEnemySchedule *pSchedule = pEntity->FindComponent<AEnemySchedule>();
    pSchedule->StartSchedule(1);
}

void AJackFenton::Tick(TFLOAT a_fDeltaTime)
{
    AEnemy::Tick(a_fDeltaTime);
    if (m_iFrozen != 0)
        return;

    // Each glove grows in over a quarter of a second, stays for one,
    // shrinks away over the next and is gone for the last; after three
    // seconds its timer starts again.
    for (TINT i = 0; i < 2; i++) {
        TFLOAT fScale = 1.0f;
        TFLOAT fTime = (m_afGloveTimes[i] += a_fDeltaTime);
        if (fTime <= 0.25f)
            fScale = fTime * 4.0f;
        else if (fTime > 1.0f) {
            if (fTime <= 2.0f)
                fScale = 1.0f - (fTime - 1.0f);
            else if (fTime <= 3.0f)
                fScale = 0.0f;
            else {
                fScale = 0.0f;
                m_afGloveTimes[i] = 0.0f;
            }
        }
        m_aGloves[i]->SetOpacity(fScale);
    }
    m_oGloveScroll1.Update(a_fDeltaTime);
    m_aGloves[0]->SetFXMeshValues(m_oGloveScroll1.GetValue1(), 0, m_oGloveScroll1.GetValue2(), 0);
    m_oGloveScroll2.Update(a_fDeltaTime);
    m_aGloves[1]->SetFXMeshValues(m_oGloveScroll2.GetValue1(), 0, m_oGloveScroll2.GetValue2(), 0);

    if (IsAttacking() != 0) {
        AExcludeEntityCallback oCallback(this);
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, 1.0f, &uiCount,
                                                                              &oCallback, 0, 0x1F4, 0);
        m_pAttackTarget = TNULL;
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (pResults[i].m_pEntity->GetClass()->IsA(&AEnemy::ms_oClass))
                m_pAttackTarget = pResults[i].m_pEntity;
        }
        TurnTowardsTarget();
    }
    if (IsKnockedDown() != 0 && m_pDizzyStars->m_iShown == 0)
        m_pDizzyStars->Start();
    else if (IsKnockedDown() == 0 && m_pDizzyStars->m_iShown != 0)
        m_pDizzyStars->Stop();
    m_pDizzyStars->Update(a_fDeltaTime);
}

void AJackFenton::PreRenderUpdate()
{
    ANTCharEntity::PreRenderUpdate();
    TMatrix44 m;
    ANTCharEntity *pChar = this;
    pChar->m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iLeftGloveBone, m);
    m_aGloves[0]->SetMatrix(m);
    m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iRightGloveBone, m);
    m_aGloves[1]->SetMatrix(m);
}

void AJackFenton::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    const TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    AAnimationBreakpointFrame *pEvent = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    if (pEvent->GetClass() != pClass)
        return;
    if (pEvent->m_strName == g_strImpactStart) {
        m_oComponents.m_pMotor->SetSlidingDisabled(0);
        TINT iType = 0x1D;
        TVector4 vUp = GetFacing();
        if (GetState() == 0x5C)
            iType = 0x1E;
        else if (GetState() == 0x5D)
            iType = 0x1F;
        vUp.Multiply(3.0f);
        m_oComponents.m_pMotor->Push(vUp, 0.15f, -15.0f);
        if (g_iFentonAttackCosReady == 0) {
            g_fFentonAttackCos = cosf(DegreesToRadians(35.0f));
            g_iFentonAttackCosReady = 1;
        }
        MeleeAttack(GetFacing(), 2.0f, g_fFentonAttackCos, iType, 1, TVector4::VEC_ZERO);
    } else if (pEvent->m_strName == g_strImpactEnd) {
        m_oComponents.m_pMotor->SetSlidingDisabled(1);
    }
}

void AJackFenton::OnDeath() {}

void AJackFenton::PossessedAttack()
{
    AEnemy *pEnemy = this;
    switch (pEnemy->GetState()) {
    case 0x5B:
    case 0x5C:
        m_iGloveState = 1;
        break;
    case 0x5D:
        m_iGloveState = 0;
        break;
    default:
        pEnemy->SetState(0x5B, -1.0f);
        break;
    }
    if (pEnemy->IsPlayerControlled() != 0) {
        pEnemy->m_oComponents.m_pMotor->ResetComponent();
        pEnemy->m_oComponents.m_pMotor->SetSlidingDisabled(1);
    }
}

void AJackFenton::PossessedChargeAttack(TINT a_iUnk)
{
    static_cast<AEnemy *>(this)->PossessedAttack();
}

void AJackFenton::PlayStateAnimation(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x5B:
        if (m_pAnimatable->IsPlayingAnimation(g_strFentonpunch1) == 0)
            m_pAnimatable->PlayAnimation(g_strFentonpunch1);
        m_iGloveState = 0;
        break;
    case 0x5C:
        if (m_pAnimatable->IsPlayingAnimation(g_strFentonpunch2) == 0)
            m_pAnimatable->PlayAnimation(g_strFentonpunch2);
        m_iGloveState = 0;
        break;
    case 0x5D:
        if (m_pAnimatable->IsPlayingAnimation(g_strFentonpunch3) == 0)
            m_pAnimatable->PlayAnimation(g_strFentonpunch3);
        m_iGloveState = 0;
        break;
    case 3:
    case 0xB:
    case 0x81: {
        ANTCharEntity *pChar = this;
        if (pChar->m_pAnimatable->IsPlayingAnimation(g_strRecoil) == 0) {
            pChar->m_pAnimatable->PlayAnimation(g_strRecoil);
            SetStateTimeOut(pChar->m_pAnimatable->GetAnimationDuration(g_strRecoil));
        }
        break;
    }
    default:
        m_oComponents.m_pMotor->SetSlidingDisabled(0);
        AEnemy::PlayStateAnimation(a_iUnk);
        break;
    }
}

void AJackFenton::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pChar = this;
    AEnemy *pEnemy = this;
    if (pChar->GetPossessed() == 0) {
        if (pEnemy->GetState() == 1) {
            if (pEnemy->m_pAnimatable->IsPlayingAnimation(g_strStunnedWalk) == 0)
                pEnemy->m_pAnimatable->PlayAnimation(g_strStunnedWalk);
        } else if (pEnemy->GetState() == 2) {
            if (pEnemy->m_pAnimatable->IsPlayingAnimation(g_strStunnedLp) == 0)
                pEnemy->m_pAnimatable->PlayAnimation(g_strStunnedLp);
        }
    } else {
        AEnemy::UpdateStateAnimation(a_fDeltaTime);
    }
}

void AJackFenton::HandleMessage(void *a_pUnk, TINT a_iState, TVector4 *a_pOut)
{
    void *pArg = a_pUnk;
    TVector4 *pOut = a_pOut;
    if (a_iState == 0x10)
        return;
    if (a_iState == 0x8B) {
        ANTCharEntity *pChar = this;
        pChar->m_fSpeed = 3.0f;
        pChar->m_fMoveSpeed = 3.0f;
        AEnemy::HandleMessage(pArg, 0x8B, pOut);
        return;
    }
    if (a_iState == 0x8C) {
        ANTCharEntity *pChar = this;
        pChar->m_fSpeed = 1.0f;
        pChar->m_fMoveSpeed = 1.0f;
        static_cast<ANTWorldEntity *>(this)->SetState(2, -1.0f);
        AEnemy::HandleMessage(pArg, 0x8C, pOut);
        return;
    }
    if (static_cast<ANTCharEntity *>(this)->m_iPossessed != 0)
        AEnemy::HandleMessage(pArg, a_iState, pOut);
}

void AJackFenton::SetVisible(TINT a_iUnk)
{
    AEnemy::SetVisible(a_iUnk);
    for (TINT i = 0; i < 2; i++)
        m_aGloves[i]->SetVisible(a_iUnk);
}

void AJackFenton::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pEvent = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    // The last two names are joined with `|`, not `||`: the original
    // computes both bool results (one by xor/subfic/adde, one by
    // li 1/beq/li 0) and tests them with or.
    if (m_iPossessed == 1 && (pEvent->m_strName == g_strFentonpunch1 ||
                           (pEvent->m_strName == g_strFentonpunch2) | (pEvent->m_strName == g_strFentonpunch3))) {
        ANTCharEntity *pChar = this;
        if (m_iGloveState != 0) {
            if (pEvent->m_strName == g_strFentonpunch1) {
                SetState(0x5C, -1.0f);
                return;
            }
            if (pEvent->m_strName == g_strFentonpunch2) {
                SetState(0x5D, -1.0f);
                return;
            }
            if (pEvent->m_strName == g_strRecoil) {
                if (pChar->m_iPossessed != 0)
                    m_oComponents.m_pMotor->ResetComponent();
                m_iLastAttack = -1;
                pChar->m_iKnockbackKind = 0;
            }
        }
        m_oComponents.m_pMotor->SetSlidingDisabled(0);
        SetState(2, -1.0f);
    } else {
        AEnemy::OnAnimationEnd(a_pBreakpoint, a_pEntry);
    }
}

void AJackFenton::SetFrozen(TINT a_iUnk)
{
    AEnemy::SetFrozen(a_iUnk);
    ADizzyStars *pEffect = m_pDizzyStars;
    if (pEffect->m_iShown != 0)
        pEffect->Stop();
    static_cast<ANTWorldEntity *>(this)->SetVisible(a_iUnk ^ 1);
}

// The rest are the original's inline virtual functions: GCC writes them
// after the static initialiser, in the order of these definitions.
inline TINT AJackFenton::GetEnemyType() { return 0x14; }

inline TBOOL AJackFenton::CanBeKnockedDown() { return TFALSE; }

inline TBOOL AJackFenton::CanBeLaunched() { return TFALSE; }

inline TINT AJackFenton::CanBeShrunk() { return 0; }

inline TINT AJackFenton::IsKnockedDown() { return static_cast<ANTCharEntity *>(this)->m_iPossessed ^ 1; }

inline void AJackFenton::JumpAwayFrom(const TVector4 &a_rcFrom) {}

inline TINT AJackFenton::IsAttacking()
{
    AEnemy *pEnemy = this;
    TINT iResult = 0;
    if (pEnemy->GetState() == 0x5B || pEnemy->GetState() == 0x5C ||
        pEnemy->GetState() == 0x5D)
        iResult = 1;
    return iResult;
}

inline TBOOL AJackFenton::IsPlayerControlled() { return static_cast<ANTCharEntity *>(this)->m_iPossessed; }

inline TFLOAT AJackFenton::GetChargeTime() { return 0.1f; }

inline void AJackFenton::StartKnockback1() { ANTCharEntity::StartKnockback1(); }

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AJackFenton_StrippedConstant()
{
    return -1.0f;
}
