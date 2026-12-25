// Unit 0x7F1216B8-0x7F122540 (was game/ABikiniBottomRebelEntity.cpp): the Bikini Bottom
// rebel, a friend entity that walks between waypoints and salutes players.

#include <new>
#include "game/ABikiniBottomRebelEntity.h"
#include "game/ABikiniBottomRebelBehaviour.h"
#include "game/ABikiniBottomRebelSchedule.h"
#include "game/AAnimatableObject.h"
#include "game/AMotorComponent.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/AEntityParams.h"
#include "game/AEntityComponentList.h"
#include "game/APlayerBehaviour.h"
#include "game/AAINavigator.h"
#include "toshi/T2Locale.h"
#include "game/AShadowManager.h"
#include "game/ALocaleEnumMap.h"
#include "game/ANTEntityManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AHudData.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"

// The names of the animations and the three animation states, in the order
// the static initialiser builds them (the strings in this unit's .rodata).
static TPString8Static s_strABikiniBottomRebelEntityBikiniRebel = "bikini_rebel";
static TPString8Static s_strABikiniBottomRebelEntityIdleLP = "idle_lp";
static TPString8Static s_strABikiniBottomRebelEntityIdle2 = "idle2";
static TPString8Static s_strABikiniBottomRebelEntityIdle3 = "idle3";
static TPString8Static s_strABikiniBottomRebelEntitySalute = "salute";
static TPString8Static s_strABikiniBottomRebelEntityRunLP = "run_lp";
static TPString8Static s_strABikiniBottomRebelEntityWalkLP = "walk_lp";

TDEFINE_CLASS(ABikiniBottomRebelEntity, AFriendEntity, 0x10000, 16);

ABikiniBottomRebelEntity::ABikiniBottomRebelEntity()
    : AFriendEntity(s_strABikiniBottomRebelEntityBikiniRebel.m_oString), m_iFound(0), m_pPathStart(TNULL)
{
    // -1: no message (ShowBumpMessage skips negative ids).
    m_iBumpLineJustFound = -1;
    m_iBumpLineMoveOn = -1;
    m_fAnimationTime = 0.0f;
    m_iUnk400 = 0;

    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();
    SetPlayerControlled(0);

    m_oComponents.m_pMotor->SetMaxSpeed(2.0f);

    TVector4 oUnk(0.15f, 0.6f, 0.15f, 1.0f);
    SetHalfSize(oUnk);

    SetVisible(1);
    AShadowManager::ms_pSingleton->AddShadow(this, 0.85f);

    m_fMoveSpeed = 2.0f;
    m_fSpeed = 0.8f;
    for (TINT i = 0; i < 16; i++)
        m_apTargets[i] = TNULL;
}

ABikiniBottomRebelEntity::~ABikiniBottomRebelEntity()
{
}

AAIBehaviour *ABikiniBottomRebelEntity::CreateBehaviour()
{
    ABikiniBottomRebelBehaviour *pBehaviour =
        (ABikiniBottomRebelBehaviour *)ABikiniBottomRebelBehaviour::ms_oClass.CreateObject();
    pBehaviour->SetOwner(this);
    pBehaviour->m_pOwner = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    // The six component pointers start at m_pMotor (AEntityComponentList.h).
    m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void ABikiniBottomRebelEntity::CreateSchedule()
{
    ABikiniBottomRebelSchedule *pSchedule =
        (ABikiniBottomRebelSchedule *)ABikiniBottomRebelSchedule::ms_oClass.CreateObject();
    pSchedule->SetOwner(this);
    pSchedule->m_pOwner = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    // The six component pointers start at m_pMotor (AEntityComponentList.h).
    m_oComponents.AddComponent(pSchedule);
}

void ABikiniBottomRebelEntity::ProcessParams(AEntityParams *a_pProperties)
{
    AEntityParams *pProps = a_pProperties;
    ANTWorldEntity::ProcessParams(a_pProperties);

    pProps->GetString(m_strTargetPath, "TargetPath");

    AEntityParam *pFound = pProps->FindParam("Targets");
    if (pFound != TNULL && pFound->m_iType == 7) {
        const char **p = pFound->m_pNames;
        for (TINT i = 0; i < pFound->m_iCount; i++) {
            if (i + 1 > 15) break;
            m_aAnimationNames[i] = p[i];
        }
    }

    const char *pValue;
    pProps->GetString(pValue, "BumpLineJustFound");
    m_iBumpLineJustFound = ALocaleEnumMap::ms_pSingleton->FindName(pValue);
    pProps->GetString(pValue, "BumpLineMoveOn");
    m_iBumpLineMoveOn = ALocaleEnumMap::ms_pSingleton->FindName(pValue);
}

void ABikiniBottomRebelEntity::PostCreate()
{
    m_pPathStart = ANTWorldEntity::FindEntity(m_strTargetPath);
    m_oComponents.m_pBehaviour->SetPathNode(m_pPathStart);

    for (TINT i = 0; i < 16; i++) {
        TString8 &rString = m_aAnimationNames[i];
        if (rString != TNULL && (TUINT)rString.m_iStrLen > 0) {
            m_apTargets[i] = ANTEntityManager::ms_pSingleton->FindEntity(
                TPString8::Create(TStringPools::GetTPString8Pool(), rString, TNULL));
        } else {
            m_apTargets[i] = TNULL;
        }
    }
    ANTWorldEntityAnimated::PostCreate();
}

void ABikiniBottomRebelEntity::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    if (a_pSender == TNULL)
        return;

    // a_pSender points at the entity's TObject base (0x18 into it).
    TObject &rOther = *(TObject *)a_pSender;
    if (!rOther.IsA(&APlayerEntity::ms_oClass))
        return;

    ShowBumpMessage();

    ANTWorldEntity &rPlayer = static_cast<ANTWorldEntity &>(rOther);
    TVector4 oDir = rPlayer.GetTranslation() - GetTranslation();
    oDir.NormaliseXZ();
    m_oComponents.GetNavigator()->Stop(1);
    m_oComponents.GetNavigator()->FaceDirection(oDir);

    // Starts the salute schedule (0x7B).
    FindComponent<ABikiniBottomRebelSchedule>()->StartSchedule(0x7B);
    if (m_iFound == 0) {
        m_iFound = 1;
        TriggerTargets();
    }
}

void ABikiniBottomRebelEntity::PlayStateAnimation(TINT a_iState)
{
    switch (a_iState) {
    case 0x6D:
        PlayIfNotPlaying(s_strABikiniBottomRebelEntitySalute.m_oString);
        return;
    case 1:
        PlayIfNotPlaying(s_strABikiniBottomRebelEntityRunLP.m_oString);
        return;
    case 0:
        PlayIfNotPlaying(s_strABikiniBottomRebelEntityWalkLP.m_oString);
        return;
    case 2: {
        TFLOAT fRand = ARandom::ms_pSingleton->m_oRandom.GetFloatRange(0.0f, 5.0f);
        if (fRand < 3.0f)
            PlayIfNotPlaying(s_strABikiniBottomRebelEntityIdleLP.m_oString);
        else if (fRand < 4.0f)
            PlayIfNotPlaying(s_strABikiniBottomRebelEntityIdle2.m_oString);
        else
            PlayIfNotPlaying(s_strABikiniBottomRebelEntityIdle3.m_oString);
        return;
    }
    default:
        ANTCharEntity::PlayStateAnimation(a_iState);
        return;
    }
}

void ABikiniBottomRebelEntity::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    if (GetState() == 2) {
        // After idle_lp has looped for the timer's 7 to 11 seconds, idle2 or
        // idle3 plays once. When it ends (or the timer passes -7), idle_lp
        // starts again with the timer at 7.
        m_fAnimationTime -= a_fDeltaTime;
        if (m_fAnimationTime <= 0.0f && m_pAnimatable->IsPlayingAnimation(s_strABikiniBottomRebelEntityIdleLP.m_oString)) {
            TINT iTime = ARandom::ms_pSingleton->m_oRandom.GetInt(5) + 7;
            m_pAnimatable->StopAnimation(s_strABikiniBottomRebelEntityIdleLP.m_oString);
            m_pAnimatable->PlayAnimation(iTime <= 9 ? s_strABikiniBottomRebelEntityIdle2.m_oString
                                                : s_strABikiniBottomRebelEntityIdle3.m_oString);
            m_fAnimationTime = iTime;
            return;
        }

        if (m_pAnimatable->IsPlayingAnimation(s_strABikiniBottomRebelEntityIdleLP.m_oString))
            return;

        TBOOL bDone = TFALSE;
        if (m_fAnimationTime <= -7.0f) {
            bDone = TTRUE;
            m_fAnimationTime = 7.0f;
        }
        if (!bDone)
            bDone = IsAnimationEnding(s_strABikiniBottomRebelEntityIdle2.m_oString, a_fDeltaTime) ||
                    IsAnimationEnding(s_strABikiniBottomRebelEntityIdle3.m_oString, a_fDeltaTime);
        if (bDone) {
            m_pAnimatable->StopAnimation(s_strABikiniBottomRebelEntityIdle2.m_oString);
            m_pAnimatable->StopAnimation(s_strABikiniBottomRebelEntityIdle3.m_oString);
            m_pAnimatable->PlayAnimation(s_strABikiniBottomRebelEntityIdleLP.m_oString);
        }
    } else {
        ANTCharEntity::UpdateStateAnimation(a_fDeltaTime);
    }
}

bool ABikiniBottomRebelEntity::IsAnimationEnding(const TPString8 &a_rName, TFLOAT a_fDeltaTime)
{
    if (!m_pAnimatable->IsPlayingAnimation(a_rName))
        return false;
    TFLOAT fTime = m_pAnimatable->GetAnimationTime(a_rName);
    return fTime + a_fDeltaTime >= m_pAnimatable->GetAnimationDuration(a_rName);
}

TBOOL ABikiniBottomRebelEntity::PlayIfNotPlaying(const TPString8 &a_rName)
{
    if (m_pAnimatable->IsPlayingAnimation(a_rName) == TFALSE) {
        m_pAnimatable->PlayAnimation(a_rName);
        return TFALSE;
    }
    return TTRUE;
}

void ABikiniBottomRebelEntity::TriggerTargets()
{
    for (TINT i = 0; i < 16 && m_apTargets[i] != TNULL; i++) {
        m_apTargets[i]->OnTriggered(this, TNULL);
    }
}

void ABikiniBottomRebelEntity::ShowBumpMessage()
{
    TINT iUnk = m_iFound ? m_iBumpLineMoveOn : m_iBumpLineJustFound;
    if (iUnk < 0)
        return;

    ANickToonsWorldState::ms_pSingleton->ShowMessage(
        T2Locale::ms_pSingleton->GetString(iUnk),
        AHudData::ms_pSingleton->m_pMessageBox->m_fBoxGhostTime,
        400);
}
