// Unit 0x7F2386E0-0x7F23A0D8: ASSeq, a cutscene script.
#include <new>
#include <string.h>
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TPString8.h"
#include "game/ASSeq.h"
#include "game/ASSeqController.h"
#include "game/ANTWorldEntity.h"

#include "game/ASSeqFade.h"
#include "game/AApplication.h"
#include "game/ASSeqState.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/ACameraController.h"
#include "game/ANTEntityManager.h"
#include "game/ALocaleEnumMap.h"
#include "toshi/T2Locale.h"
#include "game/ACamera.h"
#include "game/AGameStateController.h"

TDEFINE_CLASS(ASSeq, TObject, 0x10000, 4);

TINT ASSeq::ms_aCommandSizes[NUM_COMMANDS] = {
    0x1c, 0x14, 0x1c, 0x14, 0x1c, 0x24, 0x18, 0x18, 0x10, 0x10, 0x1c, 0x50, 0xc,
};

ASSeq::StartFunction ASSeq::ms_apfnStart[NUM_COMMANDS] = {
    &ASSeq::StartSpawn, &ASSeq::StartActorCommand, &ASSeq::StartGoto, &ASSeq::StartWaitForEvent,
    &ASSeq::StartActorCommand, &ASSeq::StartPlaySound,  &ASSeq::StartDisplayText,  &ASSeq::StartFade,
    &ASSeq::StartSetActorFlag, &ASSeq::StartSetFlag, &ASSeq::StartCustom, &ASSeq::StartSubtitle,
    &ASSeq::StartEnd,
};

ASSeq::UpdateFunction ASSeq::ms_apfnUpdate[NUM_COMMANDS] = {
    &ASSeq::UpdateSpawn, &ASSeq::UpdateActorCommand, &ASSeq::UpdateGoto, &ASSeq::UpdateWaitForEvent,
    &ASSeq::UpdateActorCommand, &ASSeq::UpdatePlaySound, &ASSeq::UpdateDisplayText, &ASSeq::UpdateFade,
    &ASSeq::UpdateSetActorFlag, &ASSeq::SetFlag, &ASSeq::UpdateCustom, &ASSeq::UpdateSubtitle,
    &ASSeq::UpdateEnd,
};

// A stripped function's 0.0 comes before the constructors' (both
// unreferenced: they store it as an integer zero).
static TSTRIPPED TFLOAT ASSeq_StrippedZero() { return 0.0f; }

ASSeq::ASSeq()
    : m_szFileName(TNULL), m_pData(TNULL), m_pScript(TNULL),
      m_pScriptHeader(TNULL), m_bPlaying(TFALSE), m_oFlags(256),
      m_pController(TNULL),
      m_bStarted(TFALSE), m_bWasPlayed(TFALSE), m_fPlayTime(0.0f),
      m_pUnk44(TNULL), m_bEndsLevel(TFALSE), m_bStopping(TFALSE), m_pFinishedCallback(TNULL),
      m_pOnFinishedUserData(TNULL), m_iSound(-1)
{
}

ASSeq::ASSeq(ASSeqController *a_pController)
    : m_szFileName(TNULL), m_pData(TNULL), m_pScript(TNULL),
      m_pScriptHeader(TNULL), m_bPlaying(TFALSE), m_oFlags(256),
      m_pController(a_pController),
      m_bStarted(TFALSE), m_bWasPlayed(TFALSE), m_fPlayTime(0.0f),
      m_pUnk44(TNULL), m_bEndsLevel(TFALSE), m_bStopping(TFALSE), m_pFinishedCallback(TNULL),
      m_pOnFinishedUserData(TNULL), m_iSound(-1)
{
}

ASSeq::~ASSeq()
{
    if (m_szFileName)
        TFree(m_szFileName);
    if (m_pData) {
        TFree(m_pData);
        m_pData = TNULL;
        if (m_ppTracks)
            TFree(m_ppTracks);
        if (m_pTrackTimes)
            TFree(m_pTrackTimes);
    }
}

void ASSeq::Update(TFLOAT a_fDeltaTime)
{
    if (m_bPlaying == TFALSE)
        return;
    if (m_bStopping == 0) {
        if (m_bStarted == TFALSE) {
            m_bStarted = TTRUE;
            ActivateActors();
            Unk7F239244(1);
            for (TINT i = 0; i < m_pScriptHeader->m_iNumTracks; i++) {
                m_pTrackTimes[i] = 0.0f;
                (this->*ms_apfnStart[m_ppTracks[i]->m_iType])(i);
            }
            return;
        }
        m_fPlayTime += a_fDeltaTime;
        m_fSoundTime -= a_fDeltaTime;
        for (TINT i = 0; i < m_pScriptHeader->m_iNumTracks; i++) {
            Command *pInst = m_ppTracks[i];
            if ((pInst->m_uiFlags & COMMANDFLAG_EVENTALERT_BEG) && !m_oFlags.IsSet(pInst->m_iGenerateEventID))
                m_oFlags.Set(pInst->m_iGenerateEventID);
            TBOOL bFinished = (this->*ms_apfnUpdate[pInst->m_iType])(i, a_fDeltaTime);
            m_pTrackTimes[i] += a_fDeltaTime;
            if (bFinished) {
                if ((pInst->m_uiFlags & COMMANDFLAG_EVENTALERT_END) && !m_oFlags.IsSet(pInst->m_iGenerateEventID))
                    m_oFlags.Set(pInst->m_iGenerateEventID);
                m_ppTracks[i] = (Command *)((TUINT)m_ppTracks[i] + ms_aCommandSizes[pInst->m_iType]);
                m_pTrackTimes[i] = 0.0f;
                (this->*ms_apfnStart[m_ppTracks[i]->m_iType])(i);
            }
        }
        if (m_iNumFinishedTracks == m_pScriptHeader->m_iNumTracks) {
            OnFinished();
            m_bPlaying = TFALSE;
        }
    } else {
        if (m_pController->m_pFade->m_fTime < m_pController->m_pFade->m_fDuration)
            return;
        OnFinished();
        m_bPlaying = TFALSE;
        m_bStopping = TFALSE;
    }
}

TBOOL ASSeq::Load(const TCHAR *a_szFileName, const void *a_pData, TUINT a_uiSize)
{
    if (m_pData != TNULL)
        return TFALSE;

    m_pData = (TUINT8 *)TMalloc(a_uiSize);
    TUtil::MemCopy(m_pData, a_pData, a_uiSize);
    m_szFileName = (TCHAR *)TMalloc(strlen(a_szFileName) + 1);
    strcpy(m_szFileName, a_szFileName);
    RelocateStrings();
    RelocatePointers();

    m_pScript = (Script *)(m_pData + 0x18);
    m_pScriptHeader = m_pScript;
    m_ppTracks = (Command **)TMalloc(m_pScriptHeader->m_iNumTracks * 4);
    for (TINT i = 0; i < m_pScriptHeader->m_iNumTracks; i++)
        m_ppTracks[i] = TNULL;
    m_pTrackTimes = (TFLOAT *)TMalloc(m_pScriptHeader->m_iNumTracks * 4);
    return TTRUE;
}

TBOOL ASSeq::RelocateStrings()
{
    FileHeader *pHeader = (FileHeader *)m_pData;
    TUINT8 *pBase = m_pData + 0x18;
    TUINT32 *pRelocs = (TUINT32 *)(pBase + pHeader->m_iStringRelocsOffset);
    TINT iNumRelocs = pHeader->m_iStringRelocsSize / 4;

    for (TINT i = 0; i < iNumRelocs; i++) {
        TUINT32 uiReloc = pRelocs[i];
        TUINT32 *pReloc = (TUINT32 *)(pBase + uiReloc);
        TUINT32 uiValue = *pReloc;
        uiValue = uiValue + (TUINT32)pHeader->m_iStringsOffset;
        uiValue = uiValue + (TUINT32)pBase;
        *pReloc = uiValue;
    }
    return TTRUE;
}

TBOOL ASSeq::RelocatePointers()
{
    FileHeader *pHeader = (FileHeader *)m_pData;
    TUINT8 *pBase = m_pData + 0x18;
    TUINT32 *pRelocs = (TUINT32 *)(pBase + pHeader->m_iPointerRelocsOffset);
    TINT iNumRelocs = pHeader->m_iPointerRelocsSize / 4;

    for (TINT i = 0; i < iNumRelocs; i++) {
        TUINT32 uiReloc = pRelocs[i];
        TUINT32 *pReloc = (TUINT32 *)(pBase + uiReloc);
        TUINT32 uiValue = *pReloc;
        uiValue = uiValue + (TUINT32)pHeader->m_iPointersOffset;
        uiValue = uiValue + (TUINT32)pBase;
        *pReloc = uiValue;
    }
    return TTRUE;
}

TBOOL ASSeq::Start()
{
    TBOOL bPlaying = m_bPlaying;
    TBOOL bResult = TFALSE;
    if (bPlaying)
        return bResult;
    ResetTracks();
    m_iNumFinishedTracks = 0;
    m_oFlags.Clear();
    m_bStarted = bPlaying;
    m_bPlaying = TTRUE;
    m_bWasPlayed = TTRUE;
    m_fPlayTime = 0.0f;

    bResult = TTRUE;
    return bResult;
}

void ASSeq::Stop(TBOOL a_bUnk)
{
    if (m_bPlaying == TFALSE || m_bStopping != 0)
        return;
    m_bStopping = TTRUE;
    AGameStateController::ms_pSingleton->GetCurrentState()->HideMessage();
    m_pController->m_pFade->FadeOut(TTRUE, 1.0f, 0.0f);
    if (ASoundManager::ms_pSingleton->IsCueActive(m_iSound) == 1) {
        m_fSoundTime = 1.0f;
        ASoundManager::ms_pSingleton->FadeOutCue(m_iSound, 1.0f, TTRUE, ASoundManager::ms_fVolume3);
    }
    if (a_bUnk)
        m_bEndsLevel = TTRUE;
}

void ASSeq::ResetTracks()
{
    if (m_pScriptHeader != TNULL) {
        for (TINT i = 0; i < m_pScriptHeader->m_iNumTracks; i++) {
            m_ppTracks[i] = (Command *)m_pScript;
            m_ppTracks[i] = (Command *)((TUINT)m_ppTracks[i] + m_pScriptHeader->m_aTrackOffsets[i]);
        }
    }
    m_pController->ClearActorFlags();
}

void ASSeq::DeactivateActors()
{
    for (TINT i = 0; i < m_pScriptHeader->m_iNumTracks; i++) {
        ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[i]);
        if (pActor != TNULL)
            pActor->SetInSequence(TFALSE, this, m_pScriptHeader->m_apTrackActors[i]);
    }
}

TBOOL ASSeq::ActivateActors()
{
    for (TINT i = 0; i < m_pScriptHeader->m_iNumTracks; i++)
        TakeActor(m_pScriptHeader->m_apTrackActors[i]);
    return TTRUE;
}

TINT ASSeq::TakeActor(TINT a_iActor)
{
    ANTWorldEntity *pActor = m_pController->GetActor(a_iActor);
    TINT iResult = 1;
    if (pActor != TNULL) {
        m_pController->TakeActor(a_iActor, 1);
        iResult = pActor->SetInSequence(TTRUE, this, a_iActor);
    }
    return iResult;
}

void ASSeq::Unk7F239244(TINT a_iUnk)
{
}

const TCHAR *ASSeq::GetName() const
{
    return m_pScriptHeader->m_szName;
}

void ASSeq::OnFinished()
{
    DeactivateActors();
    ANTEntityManager::ms_pSingleton->SetPickupsFrozen(0);
    {
        ASSeqController *pController = m_pController;
        pController->m_iOverridesFog = 0;
        pController->m_fFogStart = 0.0f;
        pController->m_fFogEnd = 0.0f;
        m_pController->ClearActorFlags();
    }
    if (m_pFinishedCallback)
        m_pFinishedCallback(this, m_pOnFinishedUserData);
    if (m_bEndsLevel) {
        m_bEndsLevel = 0;
        ANickToonsWorldState::ms_pSingleton->FinishLevel(1);
    }
    m_pController->OnScriptEnded(this);
}

void ASSeq::StartActorCommand(TINT a_iTrack)
{
    Command *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor != TNULL)
        pActor->StartSeqCommand(pInst->m_iType, pInst);
}

void ASSeq::StartWaitForEvent(TINT a_iUnk)
{
}

void ASSeq::StartSpawn(TINT a_iTrack)
{
    Command *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor != TNULL)
        pActor->StartSeqCommand(pInst->m_iType, pInst);
}

void ASSeq::StartGoto(TINT a_iTrack)
{
    Command *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor != TNULL)
        pActor->StartSeqCommand(pInst->m_iType, pInst);
}

void ASSeq::StartPlaySound(TINT a_iTrack)
{
    PlaySoundCommand *pVoice = (PlaySoundCommand *)m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);

    if (pVoice->m_iEnabled == 0)
        return;
    if (pVoice->m_iSoundType == 1) {
        if (pActor != TNULL) {
            TVector4 v;
            v = pActor->m_vTranslation;
            ASoundManager::ms_pSingleton->PlayCue3D(pVoice->m_iSoundID, v.AsVector3(), -1.0f);
        } else {
            ASoundManager::ms_pSingleton->PlayMusicLooped(pVoice->m_iSoundID);
        }
    } else if (pVoice->m_iSoundType == 0) {
        m_iSound = ASoundManager::ms_pSingleton->PlayMusicLooped(pVoice->m_iSoundID);
        m_fSoundTime = ASoundManager::ms_pSingleton->GetSoundLength(pVoice->m_iSoundID);
        if (pVoice->m_iShowsText != 0 && pVoice->m_szTextID != TNULL) {
            AGameState *pState = AGameStateController::ms_pSingleton->GetCurrentState();
            pState->ShowMessage(T2Locale::ms_pSingleton->GetString(
                                    ALocaleEnumMap::ms_pSingleton->FindName(pVoice->m_szTextID)),
                                50.0f, -1000);
        }
    }
}

void ASSeq::StartDisplayText(TINT a_iTrack)
{
    DisplayTextCommand *pMsg = (DisplayTextCommand *)m_ppTracks[a_iTrack];
    AGameState *pState = AGameStateController::ms_pSingleton->GetCurrentState();
    pState->ShowMessage(T2Locale::ms_pSingleton->GetString(
                            ALocaleEnumMap::ms_pSingleton->FindName(pMsg->m_szTextID)),
                        pMsg->m_fDuration, -1000);
}

void ASSeq::StartFade(TINT a_iTrack)
{
    FadeCommand *pFade = (FadeCommand *)m_ppTracks[a_iTrack];
    if (pFade->m_iFlag == 0)
        m_pController->m_pFade->FadeIn(pFade->m_fDuration, pFade->m_fUnk);
    else
        m_pController->m_pFade->FadeOut(TTRUE, pFade->m_fDuration, pFade->m_fUnk);
}

void ASSeq::StartSetActorFlag(TINT a_iTrack)
{
    Command *pInst = m_ppTracks[a_iTrack];
    m_pController->SetActorFlag(m_pScriptHeader->m_apTrackActors[a_iTrack], pInst->m_iFlag);
}

void ASSeq::StartSetFlag(TINT a_iUnk)
{
}

void ASSeq::StartCustom(TINT a_iTrack)
{
    CustomCommand *pInst = (CustomCommand *)m_ppTracks[a_iTrack];

    if (pInst->m_szCommand == TNULL)
        return;

    if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "changeFOV", -1) == 0) {
        TFLOAT fValue = TStringManager::String8ToFloat(pInst->m_szData1);
        if (!(fValue >= 180.0f || fValue <= 0.0f))
            ACameraController::ms_pSingleton->m_pCamera->m_oMatrix.m_fFOV = fValue * 0.017453294f;
    } else if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "endLevel", -1) == 0) {
        m_bEndsLevel = TTRUE;
    } else if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "camShake", -1) == 0) {
        TFLOAT f1 = TStringManager::String8ToFloat(pInst->m_szData1);
        TFLOAT f2 = TStringManager::String8ToFloat(pInst->m_szData2);
        ACameraController::ms_pSingleton->AddShake(1, f1, f2);
    } else if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "popUp", -1) == 0) {
        ((ASSeqState *)AGameStateController::ms_pSingleton->GetCurrentState())->SetMode(1);
    } else if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "fog", -1) == 0) {
        TFLOAT fStart = TStringManager::String8ToFloat(pInst->m_szData1);
        TFLOAT fEnd = TStringManager::String8ToFloat(pInst->m_szData2);
        ASSeqController *pController = m_pController;
        pController->m_iOverridesFog = 1;
        pController->m_fFogStart = fStart;
        pController->m_fFogEnd = fEnd;
    } else if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "hidePickup", -1) == 0) {
        ANTEntityManager::ms_pSingleton->SetPickupsFrozen(1);
    } else if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "TriggerProp", -1) == 0) {
        ANTWorldEntity *pEntity = ANTEntityManager::ms_pSingleton->FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), pInst->m_szData1, TNULL));
        if (pEntity)
            pEntity->OnTriggered(TNULL, TNULL);
    } else {
        ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
        if (pActor != TNULL) {
            if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "norepos", -1) == 0) {
                ASSeqController::ms_pSingleton->SetActorFlag(m_pScriptHeader->m_apTrackActors[a_iTrack], ACTOR_FLAG_NORESTOREPOS);
                return;
            }
            pActor->StartSeqCommand(pInst->m_iType, pInst);
        }
    }
}

void ASSeq::StartEnd(TINT a_iUnk)
{
    m_iNumFinishedTracks++;
}

void ASSeq::StartSubtitle(TINT a_iTrack)
{
    SubtitleCommand *pSub = (SubtitleCommand *)m_ppTracks[a_iTrack];
    AGameState *pState = AGameStateController::ms_pSingleton->GetCurrentState();
    pState->ShowMessage(T2Locale::ms_pSingleton->GetString(
                            ALocaleEnumMap::ms_pSingleton->FindName(pSub->m_szName)),
                        pSub->m_iTimedBySound == 0 ? pSub->m_fTime : 500.0f, -1000);
    if (pSub->m_iTimedBySound != 0) {
        m_iSound = ASoundManager::ms_pSingleton->PlayMusicLooped(pSub->m_iVoice);
        m_fSoundTime = ASoundManager::ms_pSingleton->GetSoundLength(pSub->m_iVoice);
    }
    ASSeqState *pSeqState = (ASSeqState *)AGameStateController::ms_pSingleton->GetCurrentState();
    for (TINT i = 0; i < 4; i++) {
        if (pSub->m_aCharacters[i] != 0)
            pSeqState->AddCharacter(pSub->m_aCharacters[i], (TINT)pSub->m_apCharacterArgs[i]);
    }
}

TBOOL ASSeq::UpdateActorCommand(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    Command *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor != TNULL)
        return pActor->UpdateSeqCommand(pInst->m_iType, pInst, a_fDeltaTime);
    return TTRUE;
}

TBOOL ASSeq::UpdateSetActorFlag(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    return TTRUE;
}

TBOOL ASSeq::UpdateDisplayText(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    if (AGameStateController::ms_pSingleton->GetCurrentState()->IsMessageShown() == TTRUE)
        return TFALSE;
    return TTRUE;
}

TBOOL ASSeq::UpdateSpawn(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    Command *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor != TNULL)
        return pActor->UpdateSeqCommand(pInst->m_iType, pInst, a_fDeltaTime);
    return TTRUE;
}

TBOOL ASSeq::UpdateGoto(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    Command *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor != TNULL)
        return pActor->UpdateSeqCommand(pInst->m_iType, pInst, a_fDeltaTime);
    return TTRUE;
}

TBOOL ASSeq::UpdateWaitForEvent(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    WaitForEventCommand *pWait = (WaitForEventCommand *)m_ppTracks[a_iTrack];
    if (pWait->m_iFlag != 0) {
        if (m_oFlags.IsSet(pWait->m_iFlag))
            return TTRUE;
    } else if (m_pTrackTimes[a_iTrack] > pWait->m_fDuration) {
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ASSeq::UpdateFade(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    return m_pController->m_pFade->m_fTime >= m_pController->m_pFade->m_fDuration;
}

TBOOL ASSeq::UpdatePlaySound(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    PlaySoundUpdateCommand *pVoice = (PlaySoundUpdateCommand *)m_ppTracks[a_iTrack];
    if (pVoice->m_iSoundType == 0) {
        if (m_fSoundTime <= 0.0f && ASoundManager::ms_pSingleton->IsCueActive(m_iSound) == 0) {
            if (pVoice->m_iShowsText != 0)
                AGameStateController::ms_pSingleton->GetCurrentState()->HideMessage();
            return TTRUE;
        }
        return TFALSE;
    }
    return TTRUE;
}

TBOOL ASSeq::SetFlag(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    m_oFlags.Set(m_ppTracks[a_iTrack]->m_iGenerateEventID);
    return TTRUE;
}

TBOOL ASSeq::UpdateCustom(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    Command *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor != TNULL) {
        return pActor->UpdateSeqCommand(pInst->m_iType, pInst, a_fDeltaTime);
    }

    MiniGameCommand *pMiniGame = (MiniGameCommand *)pInst;
    if (pInst->m_iType == COMMAND_CUSTOM && GetCommand(pMiniGame->m_szCommand) == 0 &&
        pMiniGame->m_szData1 != TNULL) {
        const TClass *pClass = TClass::Find(pMiniGame->m_szData1, TNULL);
        if (pClass != TNULL) {
            if (ANickToonsWorldState::IsSingletonCreated())
                ANickToonsWorldState::ms_pSingleton->AddChildState((AGameState *)pClass->CreateObject());
        }
    }
    return TTRUE;
}

TBOOL ASSeq::UpdateEnd(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    return TFALSE;
}

TBOOL ASSeq::UpdateSubtitle(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    PlaySoundUpdateCommand *pVoice = (PlaySoundUpdateCommand *)m_ppTracks[a_iTrack];
    if (pVoice->m_iTimedBySound != 0) {
        if (m_fSoundTime <= 0.0f && ASoundManager::ms_pSingleton->IsCueActive(m_iSound) == 0 &&
            ASoundManager::ms_pSingleton->IsCuePaused(m_iSound) == 0)
            AGameStateController::ms_pSingleton->GetCurrentState()->HideMessage();
    }
    return !AGameStateController::ms_pSingleton->GetCurrentState()->IsMessageShown();
}
