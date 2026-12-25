// Unit 0x7F1A43FC-0x7F1A6730 (was game/Unk7F1A43FC.cpp): AZombieBase
// (include/game/AZombieBase.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AZombieBase.h"
#include "game/AAIPathFinder.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AGhost.h"
#include "game/AGhostSchedule.h"
#include "game/AModelInstance.h"
#include "game/ANTEntityManager.h"
#include "game/ARandom.h"
#include "game/AZombieBehaviour.h"
#include "game/AZombieSchedule.h"
#include "game/AEntityParams.h"
#include "game/AEntityParamList.h"
#include "game/APickupKinds.h"
#include "game/ADizzyStars.h"
#include "game/AEnemyManager.h"
#include "game/AZombieData.h"
#include "game/AShadowManagerView.h"
#include "game/AFollowerEffectManager.h"
#include "game/ACollisionManager2.h"
#include "game/AGameplayData.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPString8Static.h"
#include "toshi/TQuaternion.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"
#include "toshi/TVector4.h"

static TPString8Static s_strIdleZombie __asm__("s_strIdleZombie") = "idle_zombie";
static TPString8Static s_strWalkZombie __asm__("s_strWalkZombie") = "walk_zombie";
static TPString8Static s_strFlinchZombie __asm__("s_strFlinchZombie") = "flinch_zombie";
static TPString8Static s_strZombieIdleLp __asm__("s_strZombieIdleLp") = "idle_lp";
static TPString8Static s_strWalkLp __asm__("s_strWalkLp") = "walk_lp";
static TPString8Static s_strRunLp __asm__("s_strRunLp") = "run_lp";
static TPString8Static s_strZombieFlinch __asm__("s_strZombieFlinch") = "flinch";
static TPString8Static s_strFidget1 __asm__("s_strFidget1") = "fidget1";
static TPString8Static s_strFidget2 __asm__("s_strFidget2") = "fidget2";
static TPString8Static s_strCower __asm__("s_strCower") = "cower";
static TPString8Static s_strSummon __asm__("s_strSummon") = "summon";
static TPString8Static s_strSummonStart __asm__("s_strSummonStart") = "summon_start";
static TPString8Static s_strZombieMaleName __asm__("s_strZombieMaleName") = "zombie_male";

// The zombies' tuning file (game/ATRBLoad.cpp's helpers load it).
extern TTRB *g_pZombieDataTRB __asm__("g_pZombieDataTRB");
extern const TCHAR *g_szZombieDataFile __asm__("g_szZombieDataFile");
void LoadTRB(TTRB **a_ppTRB, void **a_ppSymbol, const TCHAR *a_szName) __asm__("LoadTRB__FPP4TTRBPPvPCc");
void UnloadTRB(TTRB **a_ppTRB, void **a_ppSymbol) __asm__("UnloadTRB__FPP4TTRBPPv");

extern const TINT g_uiSolidCollisionFlags __asm__("g_uiSolidCollisionFlags");
extern const TINT g_uiCharacterCollisionFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");

TClass *AZombieBase::GetClass() const { return &ms_oClass; }
TObject *AZombieBase::CreateTObject() { return new AZombieBase(); }
TObject *AZombieBase::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AZombieBase(); }

AZombieBase::AZombieBase(const TPString8 &a_rName)
    : ANTCharEntity(a_rName), m_pReservedFor(TNULL), m_fFidgetTime(0.0f), m_fSummonTime(0.0f), m_fPossessDelay(0.0f),
      m_pGhost(TNULL), m_iNumGhosts(0),
      m_bTargetTold(TFALSE), m_pTarget(TNULL), m_iStunned(TFALSE), m_fStunTime(0.0f), m_fStunTimeLeft(0.0f)
{
    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();
    ANTWorldEntityAnimated::SetVisible(1);
    SetPlayerControlled(0);
    ANTCharEntity::SetHalfSize(TVector4(0.15f, 0.6f, 0.15f, 1.0f));
    m_oEntityFlags.SetBit(2, TFALSE);
    FindComponent<AAIPathFinder>()->m_iMoveMask = 2;
    m_fSpeed = AZombieData::ms_pSingleton->m_fSpeed;
    m_fMoveSpeed = AZombieData::ms_pSingleton->m_fPossessedSpeed;
    m_pCollision->m_iFlags = g_uiSolidCollisionFlags;
    m_iCollisionFlags = g_uiCharacterCollisionFlags | 0xC1;
    {
        TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
        ref->BlendToState(0, 0.0f);
    }
    AShadowManagerView::ms_pSingleton->AddShadow(this, 0.85f);
    for (TINT i = 3; i >= 0; i--)
        m_apGhosts[i] = TNULL;
    m_pDizzyStars = new ADizzyStars(this, -0.7f);
}

AZombieBase::~AZombieBase()
{
    delete m_pDizzyStars;
}

void AZombieBase::InitialiseClass()
{
    LoadTRB(&g_pZombieDataTRB, (void **)&AZombieData::ms_pSingleton, g_szZombieDataFile);
}

void AZombieBase::DeinitialiseClass()
{
    UnloadTRB(&g_pZombieDataTRB, (void **)&AZombieData::ms_pSingleton);
}

void *AZombieBase::CreateBehaviour()
{
    AZombieBehaviour *pBehaviour = (AZombieBehaviour *)AZombieBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(this);
    pBehaviour->m_pOwner = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void AZombieBase::CreateSchedule()
{
    AZombieSchedule *pSchedule = (AZombieSchedule *)AZombieSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(this);
    pSchedule->m_pOwner = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.AddComponent(pSchedule);
}

void AZombieBase::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntityAnimated::ProcessParams(a_pProperties);
    LoadSpawnParams(a_pProperties);
}

void AZombieBase::LoadSpawnParams(AEntityParams *a_pProperties)
{
    AEntityParamList *pList = a_pProperties->GetList();
    if (pList == TNULL)
        return;

    AEntityParams *pDesc = pList->m_pEntries;
    {
        // The original builds an empty pooled string here and never uses
        // it: the constructor's folded increment test ends a CSE block, so
        // the pickup pointer below is set up with its own `li r0,0` rather
        // than reusing an earlier zero.
        TPString8 strUnused(TNULL);
        m_oSpawn.m_iType = GetEnemyType(TClass::Find(pDesc->m_szClassName, &ANTWorldEntity::ms_oClass));
        pDesc->GetInt(m_oSpawn.m_iMinPickups, "MinPickups");
        pDesc->GetInt(m_oSpawn.m_iMaxPickups, "MaxPickups");
        pDesc->GetString(m_strTarget, "Target");
        const TCHAR *szPickupType = 0;
        pDesc->GetString(szPickupType, "PickupType");
        if (szPickupType != TNULL) {
            m_oSpawn.m_cPickupType = PickRandomPickup(GetPickupKind(szPickupType));
        }
    }
    if (IsPossessed() == TTRUE)
        AFollowerEffectManager::ms_pSingleton->AddFollower(this, GetFollowerSize());
    ANTEntityManager::ms_pSingleton->ReserveEnemyType(m_oSpawn.m_iType, 4, TTRUE);
}

void AZombieBase::PostCreate()
{
    if (!m_strTarget.IsEmpty()) {
        m_iUnk308 = 0;
        TPString8 strTarget = TPString8::Create(TStringPools::GetTPString8Pool(), m_strTarget.GetString(), 0);
        m_pTarget = ANTWorldEntity::FindEntity(strTarget);
    }
    ANTWorldEntityAnimated::PostCreate();
}

void AZombieBase::Tick(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::Tick(a_fDeltaTime);
    for (TINT i = 0; i < 4; i++) {
        if (m_apGhosts[i] != TNULL && !m_apGhosts[i]->IsSpawned()) {
            m_apGhosts[i] = TNULL;
            m_iNumGhosts--;
        }
    }
    if (m_fSummonTime > 0.0f)
        m_fSummonTime -= a_fDeltaTime;
    if (m_fPossessDelay > 0.0f)
        m_fPossessDelay -= a_fDeltaTime;
    if (m_iStunned) {
        m_pDizzyStars->Update(a_fDeltaTime);
        if (m_fStunTime == 0.0f) {
            m_fStunTimeLeft -= a_fDeltaTime;
            if (m_fStunTimeLeft <= 0.0f)
                SetStunned(TFALSE);
        }
    }
    if (m_pGhost != TNULL)
        m_pGhost->SetPosition(m_vTranslation);
    if (m_iNumGhosts == 0 && !IsPossessed() && !m_bTargetTold) {
        m_bTargetTold = TTRUE;
        if (m_pTarget != TNULL)
            m_pTarget->OnTriggered(this, TNULL);
    }
}

void AZombieBase::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    if (IsPossessed() || GetState() != 2)
        return;
    m_fFidgetTime -= a_fDeltaTime;
    if (m_fFidgetTime <= 0.0f && !m_pAnimatable->IsPlayingAnimation(s_strFidget1.m_oString) &&
        !m_pAnimatable->IsPlayingAnimation(s_strFidget2.m_oString)) {
        if (ARandom::GetSingleton()->m_oRandom.GetInt(10) <= 5)
            m_pAnimatable->PlayAnimation(s_strFidget1.m_oString);
        else
            m_pAnimatable->PlayAnimation(s_strFidget2.m_oString);
        m_fFidgetTime = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(4.0f, 7.0f);
        return;
    }
    if (!m_pAnimatable->IsPlayingAnimation(s_strFidget1.m_oString) && !m_pAnimatable->IsPlayingAnimation(s_strFidget2.m_oString))
        PlayZombieAnimation(s_strZombieIdleLp.m_oString, TFALSE);
}

void AZombieBase::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (!IsPossessed())
        return;
    if (a_iUnk == 0x8B && m_iStunned) {
        ANTCharEntity *pGhost = m_pGhost;
        if (pGhost != TNULL) {
            if (pGhost->IsA(&AGhost::ms_oClass)) {
                ANTCharEntity &rGhost = *m_pGhost;
                AGhost &rG = static_cast<AGhost &>(rGhost);
                rG.OnShieldHit((TINT)a_pUnk, 0x8B, a_pOut);
                SetGhost(TNULL);
            }
        } else {
            TQuaternion qRotation;
            qRotation.MatToQuat(GetTransform());
            AGhost *pSpawned = (AGhost *)AEnemyManager::ms_pSingleton->SpawnEnemy(
                m_oSpawn.m_iType, m_vTranslation, qRotation, m_oSpawn.m_iMinPickups, m_oSpawn.m_iMinPickups,
                TNULL, m_oSpawn.m_cPickupType, (void *)m_iUnk308, (TINT)pGhost);
            if (pSpawned != TNULL) {
                AddGhost(pSpawned);
                pSpawned->AcceptsTarget(this);
                pSpawned->SetGhostState(4);
                pSpawned->OnShieldHit((TINT)a_pUnk, 0x8B, a_pOut);
                pSpawned->m_oEnemyFlags2.Set(7, TTRUE);
                pSpawned->ClearEntityBit6();
                pSpawned->FindComponent<AGhostSchedule>()->StartSchedule(0x35);
            }
            m_oSpawn.m_iType = -1;
            SetGhost(TNULL);
        }
        ResetComponents();
        m_fPossessDelay = AZombieData::ms_pSingleton->m_fStunTime;
        SetStunned(TFALSE);
        FindComponent<AZombieSchedule>()->StartSchedule(0x80);
    } else if (StartStun(a_iUnk)) {
        FindComponent<AZombieSchedule>()->StartSchedule(0x86);
    } else {
        FindComponent<AZombieSchedule>()->StartSchedule(0x7F);
    }
}

void AZombieBase::SetGhost(ANTCharEntity *a_pGhost)
{
    m_pGhost = a_pGhost;
    if (a_pGhost != TNULL) {
        m_fMoveSpeed = AZombieData::ms_pSingleton->m_fPossessedSpeed;
        m_pAnimatable->StopAnimation(s_strWalkLp.m_oString);
        {
            TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
            ref->BlendToState(0, 0.0f);
        }
        FindComponent<AZombieSchedule>()->StartSchedule(0x7F);
        AFollowerEffectManager::ms_pSingleton->AddFollower(this, GetFollowerSize());
        return;
    }
    m_fMoveSpeed = AZombieData::ms_pSingleton->m_fMoveSpeed;
    {
        TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
        ref->BlendToState(1, 0.0f);
    }
    AFollowerEffectManager::ms_pSingleton->RemoveFollower(this);
}

TBOOL AZombieBase::StartStun(TINT a_iType)
{
    AStunTuning *pTimes = AGameplayData::ms_pSingleton->m_pStunTimes;
    switch (a_iType) {
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
        m_fStunTime = pTimes->m_fUnk04;
        break;
    case 0x1B:
        m_fStunTime = pTimes->m_fUnk10;
        break;
    case 0x1C:
        m_fStunTime = pTimes->m_fUnk10;
        break;
    case 0x27:
        m_fStunTime = pTimes->m_fUnk18;
        break;
    case 0x21:
        m_fStunTime = pTimes->m_fUnk1C;
        break;
    case 3:
        m_fStunTime = pTimes->m_fUnk20;
        break;
    case 6:
        m_fStunTime = pTimes->m_fUnk24;
        break;
    case 7:
        m_fStunTime = pTimes->m_fUnk28;
        break;
    case 12:
        m_fStunTime = pTimes->m_fUnk2C;
        break;
    case 13:
        m_fStunTime = pTimes->m_fUnk30;
        break;
    default:
        return m_iStunned;
    }
    m_iStunned = TTRUE;
    return TTRUE;
}

TBOOL AZombieBase::CanSummonNow()
{
    TBOOL bResult = TFALSE;
    if (m_fSummonTime <= 0.0f) {
        if (IsPossessed() && HasRoomForGhosts())
            bResult = TTRUE;
    }
    return bResult;
}

TBOOL AZombieBase::HasRoomForGhosts()
{
    if (m_oSpawn.m_iType != -1)
        return m_iNumGhosts + 2 <= 4;
    return m_iNumGhosts + 1 <= 4;
}

void AZombieBase::SummonGhosts()
{
    m_fSummonTime = AZombieData::ms_pSingleton->m_fSummonTime;
    TVector4 vForward = GetFacing();
    vForward.NormaliseXZ();
    vForward.y = 0.0f;
    TQuaternion qRotation;
    qRotation.MatToQuat(GetTransform());
    TVector4 vSide = TVector4::GetPerpendicular(vForward);
    vSide.Multiply(0.5f);

    AGhost *pGhost = (AGhost *)AEnemyManager::GetSingleton()->SpawnEnemy(
        0x10, GetTranslation() + vForward + vSide, qRotation, 0, 0, TNULL, 2, TNULL, 1);
    if (pGhost != TNULL) {
        pGhost->m_pPossessed = this;
        AddGhost(pGhost);
    }
    if (HasRoomForGhosts()) {
        pGhost = (AGhost *)AEnemyManager::GetSingleton()->SpawnEnemy(
            0x10, GetTranslation() + vForward - vSide, qRotation, 0, 0, TNULL, 2, TNULL, 1);
        if (pGhost != TNULL) {
            pGhost->m_pPossessed = this;
            AddGhost(pGhost);
        }
    }
}

TBOOL AZombieBase::IsSummonSpaceFree()
{
    TVector4 vForward = m_oComponents.m_pMotor->GetFacing();
    vForward.NormaliseXZ();
    TVector4 vHit;
    TVector4 avPoints[2];
    avPoints[0] = GetCentre() + vForward + TVector4::GetPerpendicular(vForward) * 0.5f;
    avPoints[1] = GetCentre() + vForward - TVector4::GetPerpendicular(vForward) * 0.5f;
    for (TINT i = 0; i < 2; i++) {
        // The store through avPoints + i and the call's &avPoints[i] are
        // two loop pointers in the original (`stfs f30,0(r28)`).
        (avPoints + i)->w = 0.5f;
        TFLOAT fValue;
        if (ACollisionManager2::ms_pSingleton->CollideSphere(&avPoints[i], &fValue, &vHit, m_pCollision, TNULL, 0, -0xB1, 0x27))
            return TFALSE;
    }
    return TTRUE;
}

void AZombieBase::AddGhost(AGhost *a_pGhost)
{
    if (a_pGhost == TNULL)
        return;
    m_iNumGhosts++;
    TINT i = 0;
    TINT iFree = -1;
    for (; i < 4; i++) {
        if (m_apGhosts[i] == a_pGhost)
            return;
        if (m_apGhosts[i] == TNULL && iFree == -1)
            iFree = i;
    }
    if (iFree != -1) {
        m_apGhosts[iFree] = a_pGhost;
        a_pGhost->m_oEnemyFlags2.Set(7, TTRUE);
        m_apGhosts[iFree]->ClearEntityBit6();
    }
}

void AZombieBase::SetStunned(TBOOL a_bStunned)
{
    m_iStunned = a_bStunned;
    if (a_bStunned) {
        if (m_fStunTime > 0.0f) {
            m_fStunTimeLeft = m_fStunTime;
            m_fStunTime = 0.0f;
        }
        if (m_pDizzyStars->m_iShown == 0)
            m_pDizzyStars->Start();
    } else {
        m_fStunTime = 0.0f;
        m_fStunTimeLeft = 0.0f;
        if (m_pDizzyStars->m_iShown == 1)
            m_pDizzyStars->Stop();
    }
}

void AZombieBase::SetState(TINT a_iState, TFLOAT a_fTime)
{
    if (a_iState == 3) {
        ANTWorldEntity::SetState(a_iState, a_fTime);
        PlayStateAnimation(3);
        return;
    }
    ANTCharEntity::SetState(a_iState, a_fTime);
}

TFLOAT AZombieBase::StrippedNegOne() { return -1.0f; }

void AZombieBase::PlayStateAnimation(TINT a_iUnk)
{
    if (IsPossessed()) {
        switch (a_iUnk) {
        case 2:
            PlayZombieAnimation(s_strIdleZombie.m_oString, TFALSE);
            break;
        case 0:
        case 1:
            PlayZombieAnimation(s_strWalkZombie.m_oString, TFALSE);
            break;
        case 3:
            PlayZombieAnimation(s_strFlinchZombie.m_oString, TTRUE);
            break;
        case 0x4E:
            PlayZombieAnimation(s_strSummon.m_oString, TFALSE);
            break;
        default:
            PlayStateAnimation(a_iUnk);
            break;
        }
    } else {
        switch (a_iUnk) {
        case 0:
            PlayZombieAnimation(s_strWalkLp.m_oString, TFALSE);
            break;
        case 1:
            PlayZombieAnimation(s_strRunLp.m_oString, TFALSE);
            break;
        case 3:
            PlayZombieAnimation(s_strZombieFlinch.m_oString, TFALSE);
            break;
        case 0x71:
            PlayZombieAnimation(s_strFidget1.m_oString, TFALSE);
            break;
        case 0x72:
            PlayZombieAnimation(s_strFidget2.m_oString, TFALSE);
            break;
        case 0x73:
            PlayZombieAnimation(s_strCower.m_oString, TFALSE);
            break;
        case 2:
            m_pAnimatable->StopAnimation(s_strRunLp.m_oString);
            m_pAnimatable->StopAnimation(s_strWalkLp.m_oString);
            PlayZombieAnimation(s_strZombieIdleLp.m_oString, TFALSE);
            break;
        default:
            PlayStateAnimation(a_iUnk);
            break;
        }
    }
}

void AZombieBase::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() == pClass &&
        pFrame->m_strName == s_strSummonStart.m_oString)
        SummonGhosts();
}

TBOOL AZombieBase::PlayZombieAnimation(const TPString8 &a_rName, TBOOL a_bRestart)
{
    if (m_pAnimatable->IsPlayingAnimation(a_rName)) {
        if (a_bRestart == TTRUE) {
            m_pAnimatable->KillAllAnimations();
            m_pAnimatable->PlayAnimation(a_rName);
            return TFALSE;
        }
        return TTRUE;
    }
    m_pAnimatable->PlayAnimation(a_rName);
    return TFALSE;
}

TBOOL AZombieBase::Reserve(ANTCharEntity *a_pGhost)
{
    TBOOL bFound = TFALSE;
    if (a_pGhost != TNULL) {
        for (TINT i = 0; i < 4; i++) {
            if (m_apGhosts[i] == a_pGhost)
                bFound = TTRUE;
        }
    }
    if (m_pReservedFor == TNULL && bFound == TTRUE) {
        m_pReservedFor = a_pGhost;
        return TTRUE;
    }
    return a_pGhost == m_pReservedFor;
}

void AZombieBase::Unreserve(ANTCharEntity *a_pGhost)
{
    if (a_pGhost == m_pReservedFor)
        m_pReservedFor = TNULL;
}

TClass AZombieBase::ms_oClass("AZombieBase", &ANTCharEntity::ms_oClass, AZombieBase::CreateTObject,
                              AZombieBase::CreateTObjectInPlace, AZombieBase::InitialiseClass,
                              AZombieBase::DeinitialiseClass, 0x10000, sizeof(AZombieBase), 16);
