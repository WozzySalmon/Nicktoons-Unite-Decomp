// Unit 0x7F1A1360-0x7F1A22EC (was game/AActorTokenMiniGame.cpp): AActorTokenMiniGame
// (include/game/AActorTokenMiniGame.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x800913D4), so the file includes
// it or a header that does.
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8Static.h"
#include "game/AActorTokenMiniGame.h"
#include "game/AAnimatableObject.h"
#include "game/APlayerEntity.h"
#include "game/ATriggerCounter.h"
#include "game/AEntityParams.h"
#include "game/AInGameMainMenuState.h"
#include "game/AHudData.h"
#include "game/ANickToonsWorldState.h"
#include "game/ANTEntityManager.h"
#include "game/AShadowManager.h"
#include "game/ASSeqController.h"
#include "game/ALocaleEnumMap.h"
#include "toshi/T2Locale.h"
#include "game/AApplication.h"
#include "game/AGameStateController.h"
#include "game/AInGameMessageScreen.h"

// The two pooled animation names are this unit's own TPString8Statics at
// 0x8012C354 and 0x8012C360.
static TPString8Static s_strIdleActorToken = "idle_lp";
static TPString8Static s_strTalkActorToken = "talk";

TDEFINE_CLASS(AActorTokenMiniGame, AWorldPropAnimated, 0x10000, 16);

AActorTokenMiniGame::AActorTokenMiniGame()
    : AWorldPropAnimated()
{
    ResetTalk();
}

AActorTokenMiniGame::AActorTokenMiniGame(const TPString8 &a_rName)
    : AWorldPropAnimated(a_rName)
{
    ResetTalk();
}

void AActorTokenMiniGame::ResetTalk()
{
    m_fDelay = -1.0f;
    m_iTalkState = 0;
    m_fStartTargetTimeDelay = 0.0f;
    m_fCompletionTargetTimeDelay = 0.0f;
    m_pTokenCounter = TNULL;
    ClearTalkingPlayer();
    SetVisible(1);
    AShadowManager::ms_pSingleton->AddShadow(this, 0.85f);
}
AActorTokenMiniGame::~AActorTokenMiniGame()
{
}

void AActorTokenMiniGame::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    AEntityParam *pTargets = a_pProperties->FindParam("StartTargets");
    if (pTargets && pTargets->m_iType == 7) {
        const char **ppNames = pTargets->m_pNames;
        for (TINT i = 0; i < pTargets->m_iCount && i + 1 <= 0x20; i++)
            m_aStr294[i] = ppNames[i];
    }

    a_pProperties->GetFloat(m_fStartTargetTimeDelay, "StartTargetTimeDelay");
    a_pProperties->GetFloat(m_fCompletionTargetTimeDelay, "CompletionTargetTimeDelay");

    const char *szName;
    a_pProperties->GetString(szName, "BumpLinesStart");
    m_iIntroDialog = ALocaleEnumMap::ms_pSingleton->FindName(szName);
    a_pProperties->GetString(szName, "BumpLinesIncomplete");
    m_iInProgressDialog = ALocaleEnumMap::ms_pSingleton->FindName(szName);
    a_pProperties->GetString(szName, "BumpLinesUponCompletion");
    m_iCompleteDialog = ALocaleEnumMap::ms_pSingleton->FindName(szName);
    a_pProperties->GetString(szName, "BumpLinesJustCompleted");
    m_iFinishedDialog = ALocaleEnumMap::ms_pSingleton->FindName(szName);
    a_pProperties->GetString(szName, "BumpLinesMoveOn");
    m_iAfterwardsDialog = ALocaleEnumMap::ms_pSingleton->FindName(szName);
}

void AActorTokenMiniGame::PostCreate()
{
    ANTWorldEntity **ppEntity = m_apTokens;
    TString8 *pStr = m_aStr294.GetArray();
    for (TINT i = 0; i < 0x21; i++) {
        if (*pStr && pStr->Length()) {
            ANTEntityManager *pSingleton = ANTEntityManager::ms_pSingleton;
            TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), *pStr, TNULL);
            *ppEntity = pSingleton->FindEntity(oName);
        } else {
            *ppEntity = TNULL;
        }
        ppEntity++;
        pStr++;
    }
    AWorldPropAnimated::PostCreate();
}

void AActorTokenMiniGame::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (ASSeqController::ms_pSingleton->IsPlaying() == 1) {
        if (m_iSeqAction != SEQACTION_ANIM)
            PlayIdleAnimation();
    } else {
        if (HasTalkFinished(a_fDeltaTime))
            PlayIdleAnimation();

        if (m_fDelay >= 0.0f) {
            m_fDelay -= a_fDeltaTime;
            if (m_fDelay < 0.0f) {
                if (m_iTalkState == 0)
                    TriggerStartTargets();
                else if (m_iTalkState == 3)
                    TriggerCompleteTargets();
            }
        }

        if (m_pTalkingPlayer && m_iDialogActive == 1) {
            m_fTalkTime -= a_fDeltaTime;
            if (TVector4::DistanceSq(m_vTranslation, m_pTalkingPlayer->m_vTranslation) > 25.0f) {
                ANickToonsWorldState::ms_pSingleton->HideMessage();
                ClearTalkingPlayer();
            } else if (m_fTalkTime <= 0.0f) {
                ClearTalkingPlayer();
            }
        }
    }
}

void AActorTokenMiniGame::PlayTalkAnimation()
{
    m_pAnimatable->PlayAnimation(s_strTalkActorToken.m_oString);
}

TBOOL AActorTokenMiniGame::HasTalkFinished(TFLOAT a_fUnk)
{
    if (m_pAnimatable->IsPlayingAnimation(s_strTalkActorToken.m_oString)) {
        TFLOAT fDuration = m_pAnimatable->GetAnimationTime(s_strTalkActorToken.m_oString);
        TFLOAT fCurrent = m_pAnimatable->GetAnimationDuration(s_strTalkActorToken.m_oString);
        return fDuration + a_fUnk >= fCurrent;
    }
    return 1;
}

void AActorTokenMiniGame::PlayIdleAnimation()
{
    if (!m_pAnimatable->IsPlayingAnimation(s_strIdleActorToken.m_oString))
        m_pAnimatable->PlayAnimation(s_strIdleActorToken.m_oString);
}

void AActorTokenMiniGame::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    if (a_iMessage != 0x8D)
        return;

    SetTalkingPlayer((TObject *)a_pSender);
    switch (m_iTalkState) {
    case 0:
        OnTalkIntro(a_pSender, a_iMessage, a_pPosition);
        break;
    case 1:
        OnTalkInProgress(a_pSender, a_iMessage, a_pPosition);
        break;
    case 2:
        OnTalkComplete(a_pSender, a_iMessage, a_pPosition);
        break;
    case 3:
        OnTalkFinished(a_pSender, a_iMessage, a_pPosition);
        break;
    case 4:
        OnTalkAfterwards(a_pSender, a_iMessage, a_pPosition);
        break;
    }

}

void AActorTokenMiniGame::OnTalkIntro(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut)
{
    ShowDialog(m_iIntroDialog, 1);
    m_fDelay = m_fStartTargetTimeDelay;
}

void AActorTokenMiniGame::OnTalkInProgress(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    ShowDialog(m_iInProgressDialog, 1);
}

void AActorTokenMiniGame::OnTalkComplete(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut)
{
    ShowDialog(m_iCompleteDialog, 0);
    m_iTalkState = 3;
}

void AActorTokenMiniGame::OnTalkFinished(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut)
{
    ShowDialog(m_iFinishedDialog, 1);
    m_fDelay = m_fCompletionTargetTimeDelay;
    if (m_pTokenCounter)
        m_pTokenCounter->ShowCounterHud(0);
}

void AActorTokenMiniGame::OnTalkAfterwards(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    ShowDialog(m_iAfterwardsDialog, 1);
}

void AActorTokenMiniGame::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (a_pData) {
        ATokenGameMessage *pArg = static_cast<ATokenGameMessage *>(a_pData);
        if (pArg->m_iCommand == 2) {
            SetPosition(pArg->m_pTarget->m_vTranslation);
            ResetComponents();
        }
    } else if (m_iTalkState == 0) {
        Unk7F1A2284(a_pActivator, a_pData);
        TriggerStartTargets();
        SetTalkingPlayer(TNULL);
        OnTalkIntro(TNULL, -1, TNULL);
    } else if (m_iTalkState == 1) {
        Unk7F1A2288(a_pActivator, a_pData);
        SetTalkingPlayer(TNULL);
        OnTalkComplete(TNULL, -1, TNULL);
    }
}

void AActorTokenMiniGame::TriggerStartTargets()
{
    for (TINT i = 0; i < 0x21; i++) {
        if (!m_apTokens[i])
            break;
        if (!m_pTokenCounter && m_apTokens[i]->GetClass()->IsA(&ATriggerCounter::ms_oClass))
            m_pTokenCounter = static_cast<ATriggerCounter *>(m_apTokens[i]);
        m_apTokens[i]->OnTriggered(this, TNULL);
    }
    m_iTalkState = 1;
}

void AActorTokenMiniGame::TriggerCompleteTargets()
{
    TriggerAllTargets(this);
    m_iTalkState = 4;
}

TVector4 AActorTokenMiniGame::GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    if (a_rcVec.y > 0.0f) {
        ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(a_pMotor->m_pOwner);
        TVector4 oVec = pEntity->GetTranslation() - GetTranslation();
        oVec.NormaliseXZ();
        return oVec;
    }
    return TVector4::VEC_ZERO;
}

void AActorTokenMiniGame::ShowDialog(TINT a_iString, TINT a_iUnk)
{
    if (a_iString < 0)
        return;

    m_iDialogActive = 0;
    AInGameMainMenuState *pState = new AInGameMainMenuState(8);
    AGameStateController::ms_pSingleton->PushState(pState);
    AInGameCharacterScreen *pScreen = (AInGameCharacterScreen *)pState->m_pMenu;
    TWCHAR *pText = T2Locale::ms_pSingleton->GetString(a_iString);
    TINT iPortrait = a_iUnk == 1 ? GetPortrait() : 0;
    pScreen->ShowCharacterMessage(pText, iPortrait);
}

void AActorTokenMiniGame::SetTalkingPlayer(TObject *a_pObject)
{
    if (a_pObject) {
        TClass *pClass = &APlayerEntity::ms_oClass;
        if (a_pObject->GetClass()->IsA(pClass)) {
            TFLOAT fTime = AHudData::ms_pSingleton->m_pMessageBox->m_fBoxGhostTime;
            m_pTalkingPlayer = static_cast<ANTWorldEntity *>(a_pObject);
            m_fTalkTime = fTime;
            return;
        }
    }
    ClearTalkingPlayer();
}

void AActorTokenMiniGame::ClearTalkingPlayer()
{
    m_pTalkingPlayer = TNULL;
    m_fTalkTime = 0.0f;
    m_iDialogActive = -1;
}
