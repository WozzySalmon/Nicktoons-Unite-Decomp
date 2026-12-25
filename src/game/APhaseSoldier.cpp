// Unit 0x7F0EB888-0x7F0ED2B0 (was game/APhaseSoldier.cpp): APhaseSoldier,
// an AEnemy with two locator bones and a summon helper.
#include <new>
// The original's .rodata has TRenderName.h's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/APhaseSoldier.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/ARandom.h"
#include "game/APhaseSoldierData.h"
#include "game/APhaseSoldierBehaviour.h"
#include "game/APhaseSoldierSchedule.h"
#include "game/APhaseSoldierSummon.h"
#include "game/AAIPathFinder.h"
#include "game/AGndMotorComponent.h"
#include "game/AAISchedule.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/AEntityParams.h"
#include "game/AEnemyManager.h"
#include "game/AExplosionManager.h"
#include "game/AShadowManagerView.h"
#include "game/AProjectileManager.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRandom.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

extern TINT g_pExplosionManager __asm__("_t10TSingleton1Z17AExplosionManager.ms_pSingleton");

extern TPString8 g_strPhaseSoldierExplodeDark __asm__("g_strPhaseSoldierExplodeDark");

extern TPString8 g_strPhaseSoldierExplodeLight __asm__("g_strPhaseSoldierExplodeLight");

TFLOAT acosf(TFLOAT a_fAngle) __asm__("__ieee754_acosf");

static TPString8Static s_strPhaseSoldier = "phasesoldier";

static TPString8Static s_strIdleLP = "idle_lp";

static TPString8Static s_strIdle1 = "idle1";

static TPString8Static s_strWalkLP = "walk_lp";

static TPString8Static s_strRunLP = "run_lp";

static TPString8Static s_strFlinch = "flinch";

static TPString8Static s_strWave = "phasesoldier_wave";

static TPString8Static s_strStrike = "phasesoldier_strike";

static TPString8Static s_strSummon1 = "phasesoldier_summon1";

static TPString8Static s_strSummon2 = "phasesoldier_summon2";

static TPString8Static s_strSummon3 = "phasesoldier_summon3";

static TPString8Static s_strImpactStartPS = "ImpactStart";

static TPString8Static s_strImpactEnd = "ImpactEnd";

static TPString8Static s_strPunchImpact = "PunchImpact";

static TPString8Static s_strShockwave = "shockwave";

static TPString8Static s_strSoundImpactPS = "SoundImpact";

TDEFINE_CLASS(APhaseSoldier, AEnemy, 0x10000, 16);

// The characters CanSummon tries as targets, in order (external: the
// original writes it here, before the functions' constants).
extern const TINT g_aiPhaseSoldierTargets[4] __asm__("g_aiPhaseSoldierTargets");
const TINT g_aiPhaseSoldierTargets[4] = {0, 2, 1, 3};

// The model of the entity's animation object (an inline the original's
// units share; it takes the entity as ANTWorldEntityAnimated).
static inline TRef<AModelInstance> GetModelRef(ANTWorldEntityAnimated *a_pEntity)
{
    return a_pEntity->m_pAnimatable->GetModelRef();
}

APhaseSoldier::APhaseSoldier()
    : AEnemy(s_strPhaseSoldier.m_oString), m_iAttackHit(0), m_oSummon(this)
{
    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();

    AAIPathFinder *pPath = FindComponent<AAIPathFinder>();
    pPath->m_iMoveMask = 4;

    AGndMotorComponent *pMotor = FindComponent<AGndMotorComponent>();
    pMotor->SetGroundFriction(1.0f);
    ANTCharEntity *pChar = this;
    SetPlayerControlled(0);
    SetHalfSize(TVector4(0.2f, 0.6f, 0.2f, 1.0f));

    pChar->m_fSpeed = g_pPhaseSoldierData->m_pTuning->m_fCloseDistance;
    pChar->m_fMoveSpeed = g_pPhaseSoldierData->m_pTuning->m_fUnkC;

    TRef<AModelInstance> oModelRef = pChar->m_pAnimatable->GetModelRef();
    m_iLeftHandBone = oModelRef->GetBone(TString8("ch_l_locator"));
    m_iRightHandBone = oModelRef->GetBone(TString8("ch_r_locator"));
    oModelRef->SetPhase1();
    m_oEnemyFlags.Set(1, TFALSE);
    m_oEnemyFlags.Set(2, TFALSE);
    AShadowManagerView::ms_pSingleton->AddShadow(pChar, 0.85f);
    m_iHealth = pChar->m_iMaxHealth = g_pPhaseSoldierData->m_pTuning->m_iMaxAttacks;
    SetIdleMode(0);
    oModelRef->SetCallback(UpdateAttachmentsCallback, this);
}

APhaseSoldier::~APhaseSoldier()
{
}

APhaseSoldierBehaviour *APhaseSoldier::CreateBehaviour()
{
    APhaseSoldierBehaviour *pBehaviour = (APhaseSoldierBehaviour *)APhaseSoldierBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(static_cast<ANTCharEntity *>(this));
    pBehaviour->m_pOwner = static_cast<ANTCharEntity *>(this);
    pBehaviour->InsertAfter(&this->m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void APhaseSoldier::CreateSchedule()
{
    APhaseSoldierSchedule *pSchedule = (APhaseSoldierSchedule *)APhaseSoldierSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(static_cast<ANTCharEntity *>(this));
    pSchedule->m_pOwner = static_cast<ANTCharEntity *>(this);
    pSchedule->InsertAfter(&this->m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

void APhaseSoldier::Reset(TINT a_iUnk)
{
    AEnemy::Reset(a_iUnk);
    m_iAttackHit = 0;
    APhaseSoldierBehaviour *pBehaviour = GetSoldierBehaviour();
    pBehaviour->ClearClones();
    if (a_iUnk != 0)
        SetIdleMode(0);
}

APhaseSoldierBehaviour *APhaseSoldier::GetSoldierBehaviour()
{
    return (APhaseSoldierBehaviour *)m_oComponents.m_pBehaviour;
}

void APhaseSoldier::Tick(TFLOAT a_fDeltaTime)
{
    AEnemy::Tick(a_fDeltaTime);
    ANTCharEntity *pChar = this;
    AEnemy *pEnemy = this;
    if (pEnemy->GetState() == 0x41) {
        pEnemy->MeleeAttack(GetFacing(), g_pPhaseSoldierData->m_pAttack->m_fMeleeRange, acosf(g_pPhaseSoldierData->m_pAttack->m_fMeleeAngle), 0x4C, 1, TVector4::VEC_ZERO);
    }
    APhaseSoldierSummon *pSummon = &m_oSummon;
    TBOOL bActive = pSummon->m_iPhase != 0;
    if (bActive)
        pSummon->APhaseSoldierSummon::Tick(a_fDeltaTime);
}

void APhaseSoldier::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    switch (a_iUnk) {
    case 6:
    case 7:
        if (m_iIdleMode != 3) {
            SetIdleMode(3);
            AAISchedule *pSchedule = this->FindComponent<AAISchedule>();
            pSchedule->StartSchedule(4);
        }
        return;
    case 0x68:
        AEnemy::HandleMessage(a_pUnk, 0x68, a_pOut);
        break;
    }
    if (m_iIdleMode == 3
        || (a_pUnk != TNULL && ((TObject *)a_pUnk)->IsA(&ANTCharEntity::ms_oClass)
            && (static_cast<ANTCharEntity *>(static_cast<TObject *>(a_pUnk)))->GetPhasedOut())) {
        AEnemy::HandleMessage(a_pUnk, a_iUnk, a_pOut);
    }
}

void APhaseSoldier::OnDeath()
{
    CancelSummon();
    SetIdleMode(3);
    static_cast<AEnemy *>(this)->SetVisible(0);
    {
        AExplosionManager *pEffects = AExplosionManager::ms_pSingleton;
        TVector4 vTransform = static_cast<AEnemy *>(this)->GetCentre();
        TString8 sEffect1("fx_phasesoldierexplosion");
        TString8 sEffect2("fx_phasesoldierexplosionadd");
        TVector4 oColour(0.607843f, 0.607843f, 1.0f, 1.0f);
        pEffects->StartExplosion(vTransform, g_strPhaseSoldierExplodeLight, g_strPhaseSoldierExplodeDark, sEffect1, sEffect2, 0, oColour, 1, 0.6f);
    }
    AEnemy::OnDeath();
}

void APhaseSoldier::StartSummon()
{
    if (!CanSummon())
        return;
    ANTCharEntity *pChar = this;
    TVector4 vDir = GetFacing();
    vDir.NormaliseXZ();
    vDir.y = 0.0f;
    vDir.Multiply(pChar->m_fEntityRadius);
    TQuaternion oQuat;
    oQuat.MatToQuat(pChar->GetTransform());
    TINT iTarget = m_aiTargets604[ARandom::GetSingleton()->m_oRandom.GetInt(m_iTargetCount600)];
    APhaseSoldierBehaviour *pBehaviour = GetSoldierBehaviour();
    ASpawnedEnemyView *pSummoned = AEnemyManager::GetSingleton()->SpawnEnemy(
        iTarget, GetTranslation() + vDir, oQuat, 0, 0, TNULL, 2, 0, 1);
    pBehaviour->AddClone(static_cast<APhaseSoldier *>(static_cast<void *>(pSummoned)));
}

void APhaseSoldier::CancelSummon()
{
    APhaseSoldierSummon *pSummon = &m_oSummon;
    TBOOL bActive = pSummon->m_iPhase != 0;
    if (bActive)
        pSummon->APhaseSoldierSummon::StopSummon();
}

TBOOL APhaseSoldier::CanSummon()
{
    m_iTargetCount600 = 0;
    for (TUINT i = 0; i < 4; i++) {
        m_aiTargets604[i] = -1;
        if (AEnemyManager::ms_pSingleton->GetNumWaiting(g_aiPhaseSoldierTargets[i]) > 0) {
            m_aiTargets604[m_iTargetCount600] = g_aiPhaseSoldierTargets[i];
            m_iTargetCount600 = m_iTargetCount600 + 1;
        }
    }
    TBOOL bResult = 0;
    if (m_iTargetCount600 != 0)
        bResult = 1;
    return bResult;
}

void APhaseSoldier::PlayStateAnimation(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x1B: PlayLoopingAnimation(s_strIdleLP.m_oString); break;
    case 0x41: PlayLoopingAnimation(s_strStrike.m_oString); break;
    case 0x43: PlayLoopingAnimation(s_strSummon1.m_oString); break;
    case 0x44: PlayLoopingAnimation(s_strSummon2.m_oString); break;
    case 0x45: PlayLoopingAnimation(s_strSummon3.m_oString); break;
    case 0x42: PlayLoopingAnimation(s_strWave.m_oString); break;
    case 0x83: PlayLoopingAnimation(s_strIdle1.m_oString); break;
    default: ANTCharEntity::PlayStateAnimation(a_iUnk); break;
    }
}

void APhaseSoldier::SetState(TINT a_iState, TFLOAT a_fTime)
{
    if (a_iState != static_cast<AEnemy *>(this)->GetState()) {
        switch (a_iState) {
        case 0x44:
            StartSummon();
            m_oSummon.StartSummon();
            break;
        case 0x45: {
            APhaseSoldierSummon *pSummon = &m_oSummon;
            if ((TUINT)(pSummon->m_iPhase - 1) <= 1U)
                pSummon->APhaseSoldierSummon::StopSummon();
            break;
        }
        }
        AEnemy::SetState(a_iState, a_fTime);
    }
}

void APhaseSoldier::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = (AAnimationBreakpointFrame *)a_pUnk;
    if (pFrame->IsExactly(&AAnimationBreakpointFrame::ms_oClass)) {
        if (pFrame->m_strName == s_strPunchImpact.m_oString) {
            TMatrix44 oMatrix;
            TVector4 oDir;
            GetModelRef(this)->GetBoneMatrix(m_iRightHandBone, oMatrix);
            ANTCharEntity *pChar = this;
            oDir = oMatrix.AsBasisVector3(BASISVECTOR_RIGHT);
            oDir.NormaliseXZ();
            oDir.Multiply(-5.0f);
            AProjectileShotView *pProjectile = AProjectileManager::ms_pSingleton->Fire(5, oMatrix.GetTranslation(), oDir);
            if (pProjectile != TNULL)
                pProjectile->m_pSummoner = pChar;
            pChar->m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iLeftHandBone, oMatrix);
            oDir = oMatrix.AsBasisVector3(BASISVECTOR_RIGHT);
            oDir.NormaliseXZ();
            oDir.Multiply(5.0f);
            pProjectile = AProjectileManager::ms_pSingleton->Fire(5, oMatrix.GetTranslation(), oDir);
            if (pProjectile != TNULL)
                pProjectile->m_pSummoner = pChar;
        }
        if (pFrame->m_strName == s_strImpactStartPS.m_oString) {
            m_iAttackHit = 1;
        } else if (pFrame->m_strName == s_strImpactEnd.m_oString) {
            m_iAttackHit = 0;
        } else if (pFrame->m_strName == s_strShockwave.m_oString) {
            AShockwaveManager::ms_pSingleton->StartShockwave(this, 0x4E, &m_vTranslation, 1, 1.0f, 16.0f, -90.0f, 0.35f);
        } else if (pFrame->m_strName == s_strSoundImpactPS.m_oString) {
            PlayHitSound(-1);
        }
    }
}

void APhaseSoldier::SetIdleMode(TINT a_iState)
{
    {
        TRef<AModelInstance> oRef(m_pAnimatable->GetModelRef());
        oRef->SetOpacity(1.0f);
    }
    m_iIdleMode = a_iState;
    switch (a_iState) {
    case 1:
        if (m_pAnimatable->IsPlayingAnimation(s_strIdle1.m_oString) == 0 && m_pAnimatable->IsPlayingAnimation(s_strIdleLP.m_oString) == 1) {
            if (ARandom::GetSingleton()->m_oRandom.GetFloatRange(0.0f, 10.0f) < 3.0f)
                m_pAnimatable->PlayAnimation(s_strIdle1.m_oString);
        }
        // fallthrough
    case 0: {
        ANTCharEntity *pChar = this;
        pChar->m_iMoveProbeFlags = 3;
        ShowPhased(1);
        pChar->m_pCollision->m_iFlags = 0x10;
        pChar->m_iCollisionFlags = 0x50;
        SetPhasedOut(1);
        break;
    }
    case 3: {
        ANTCharEntity *pChar = this;
        pChar->m_iMoveProbeFlags = 1;
        ShowPhased(0);
        pChar->m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
        pChar->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 8;
        SetPhasedOut(0);
        break;
    }
    }
}

void *APhaseSoldier::GetPhasedOut()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    if (static_cast<AEnemy *>(this)->GetState() != 0x42)
        return pChar->m_pPhasedOut;
    return TNULL;
}

TINT APhaseSoldier::CanBeFrozen()
{
    if (static_cast<AEnemy *>(this)->GetState() == 0x42)
        return 0;
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    (void)pChar;
    TINT iResult = 0;
    if (!static_cast<AEnemy *>(this)->GetPhasedOut() && AEnemy::CanBeFrozen())
        iResult = 1;
    return iResult;
}

void APhaseSoldier::PutInPoofer()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    if (static_cast<AEnemy *>(this)->GetPhasedOut() == TNULL)
        AEnemy::PutInPoofer();
}

void APhaseSoldier::UpdateAttachments()
{
    if (m_oSummon.IsActive()) {
        if (m_oSummon.IsSummoning()) {
            ANTCharEntity *pChar = this;
            if (GetState() == 0x44) {
                TRef<AModelInstance> oRef = pChar->m_pAnimatable->GetModelRef();
                TVector4 vPos = TVector4::VEC_ZERO;
                TMatrix44 oMatrix;
                oRef->GetBoneMatrix(m_iLeftHandBone, oMatrix);
                vPos.Add(oMatrix.GetTranslation());
                oRef->GetBoneMatrix(m_iRightHandBone, oMatrix);
                vPos.Add(oMatrix.GetTranslation());
                vPos /= 2.0f;
                m_oSummon.SetPosition(vPos);
            } else {
                CancelSummon();
                return;
            }
        }
        m_oSummon.PreRenderUpdate();
    }
}

void APhaseSoldier::UpdateAttachmentsCallback(void *a_pArg)
{
    static_cast<APhaseSoldier *>(a_pArg)->UpdateAttachments();
}

inline TINT APhaseSoldier::GetEnemyType() { return 0xD; }

inline TBOOL APhaseSoldier::CanBeKnockedDown() { return TTRUE; }

inline TBOOL APhaseSoldier::CanBeLaunched() { return TTRUE; }

inline void APhaseSoldier::StartHitCooldown()
{
    m_fHitCooldown = g_pPhaseSoldierData->m_pTuning->m_fHitCooldown;
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT APhaseSoldier_StrippedConstant()
{
    return -1.0f;
}
