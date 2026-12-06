// Unit 0x7F238680-0x7F23A0D8: ASSeq, as in OpenBarnyard's
// Source/Units/ASSeq.cpp, with the game's own commands and no UI.
#include <new>
#include <string.h>
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TPString8.h"
#include "game/ASSeq.h"
#include "game/ASSeqController.h"
#include "game/ANTWorldEntity.h"

#include "game/ANTWorldEntity.h"
#include "game/ASSeqFade.h"
#include "game/AApplication.h"
#include "game/ASSeqState.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/TUnk80195958.h"
#include "game/TUnk80195960.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195F00.h"
#include "game/TUnk80195F28.h"
#include "toshi/T2Locale.h"


TDEFINE_CLASS(ASSeq, TObject, 0x10000, 4);

TINT ASSeq::ms_aInstructionSizes[NUM_TRACKS_TABLE] = {
    0x1c, 0x14, 0x1c, 0x14, 0x1c, 0x24, 0x18, 0x18, 0x10, 0x10, 0x1c, 0x50, 0xc,
};

ASSeq::StartFunction ASSeq::ms_apfnStart[NUM_TRACKS_TABLE] = {
    &ASSeq::Unk7F239364, &ASSeq::Unk7F2392F4, &ASSeq::Unk7F2393D0, &ASSeq::Unk7F239360,
    &ASSeq::Unk7F2392F4, &ASSeq::StartVoice,  &ASSeq::Unk7F239590,  &ASSeq::StartFade,
    &ASSeq::StartActorFlag, &ASSeq::Unk7F2396B8, &ASSeq::StartCommand, &ASSeq::Unk7F2399A0,
    &ASSeq::StartEnd,
};

ASSeq::UpdateFunction ASSeq::ms_apfnUpdate[NUM_TRACKS_TABLE] = {
    &ASSeq::Unk7F239B8C, &ASSeq::Unk7F239AB4, &ASSeq::Unk7F239C10, &ASSeq::UpdateWait,
    &ASSeq::Unk7F239AB4, &ASSeq::UpdateVoice, &ASSeq::Unk7F239B40, &ASSeq::Unk7F239D1C,
    &ASSeq::UpdateReturnTrue, &ASSeq::Unk7F239DE0, &ASSeq::Unk7F239E34, &ASSeq::Unk7F239F24,
    &ASSeq::UpdateReturnFalse,
};

static const TCHAR *s_apASSeqCommands[] = { "StartMiniGame", TNULL };

TINT ASSeq::Unk7F238680(const TCHAR *a_szName)
{
    TINT i = 0;
    const TCHAR **pName = s_apASSeqCommands;
    for (;;) {
        const TCHAR *szName = *pName++;
        if (TStringManager::String8CompareNoCase(szName, a_szName, -1) != 0) {
            if (++i > 0)
                return 2;
        } else {
            return i;
        }
    }
}

ASSeq::ASSeq()
    : m_szFileName(TNULL), m_pData(TNULL), m_pScript(TNULL),
      m_pScriptHeader(TNULL), m_bPlaying(TFALSE), m_oFlags(256),
      m_pController(TNULL),
      m_bStarted(TFALSE), m_bUnk3C(TFALSE), m_fUnk40(0.0f),
      m_pUnk44(TNULL), m_bUnk48(TFALSE), m_bUnk4C(TFALSE), m_pFinishedCallback(TNULL),
      m_pOnFinishedUserData(TNULL), m_iSound(-1)
{
}

ASSeq::ASSeq(ASSeqController *a_pController)
    : m_szFileName(TNULL), m_pData(TNULL), m_pScript(TNULL),
      m_pScriptHeader(TNULL), m_bPlaying(TFALSE), m_oFlags(256),
      m_pController(a_pController),
      m_bStarted(TFALSE), m_bUnk3C(TFALSE), m_fUnk40(0.0f),
      m_pUnk44(TNULL), m_bUnk48(TFALSE), m_bUnk4C(TFALSE), m_pFinishedCallback(TNULL),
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
        TFree(m_ppTracks);
    }
    if (m_pTrackTimes)
        TFree(m_pTrackTimes);
}

void ASSeq::Update(TFLOAT a_fDeltaTime)
{
    if (m_bPlaying == TFALSE)
        return;
    if (m_bUnk4C == 0) {
        if (m_bStarted == TFALSE) {
            m_bStarted = TTRUE;
            ActivateActors(1);
            Unk7F239244(1);
            for (TINT i = 0; i < m_pScriptHeader->m_iNumTracks; i++) {
                m_pTrackTimes[i] = 0.0f;
                (this->*ms_apfnStart[m_ppTracks[i]->m_iType])(i);
            }
            return;
        }
        m_fUnk40 += a_fDeltaTime;
        m_fUnk5C -= a_fDeltaTime;
        for (TINT i = 0; i < m_pScriptHeader->m_iNumTracks; i++) {
            Instruction *pInst = m_ppTracks[i];
            if (pInst->m_uiFlags & 2)
                m_oFlags.Set(pInst->m_iFlag);
            if ((this->*ms_apfnUpdate[pInst->m_iType])(i, a_fDeltaTime) == TFALSE)
                continue;
            if (pInst->m_uiFlags & 4)
                m_oFlags.Set(pInst->m_iFlag);
            m_ppTracks[i] = (Instruction *)((TUINT)pInst + ms_aInstructionSizes[pInst->m_iType]);
            m_pTrackTimes[i] = 0.0f;
            (this->*ms_apfnStart[m_ppTracks[i]->m_iType])(i);
        }
        if (m_iNumFinishedTracks == m_pScriptHeader->m_iNumTracks) {
            OnFinished();
            m_bPlaying = TFALSE;
        }
    } else {
        if (m_pController->m_pFade->m_fTime < m_pController->m_pFade->m_fDuration)
            return;
        OnFinished();
        m_bUnk4C = TFALSE;
        m_bPlaying = TFALSE;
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
    m_ppTracks = (Instruction **)TMalloc(m_pScriptHeader->m_iNumTracks * 4);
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
    m_bUnk3C = TTRUE;
    m_fUnk40 = 0.0f;

    bResult = TTRUE;
    return bResult;
}

void ASSeq::Stop(TBOOL a_bUnk)
{
    if (m_bPlaying == TFALSE || m_bUnk4C != 0)
        return;
    m_bUnk4C = TTRUE;
    TUnk7F0115C4::ms_pSingleton->GetCurrentState()->HideMessage();
    m_pController->m_pFade->FadeOut(TTRUE, 1.0f, 0.0f);
    if (ASoundManager::ms_pSingleton->Unk7F03E3D0(m_iSound) == 1) {
        m_fUnk5C = 1.0f;
        ASoundManager::ms_pSingleton->Unk7F03DA64(m_iSound, 1.0f, TTRUE, ASoundManager::ms_fVolume3);
    }
    if (a_bUnk)
        m_bUnk48 = TTRUE;
}

void ASSeq::ResetTracks()
{
    if (m_pScriptHeader != TNULL) {
        for (TINT i = 0; i < m_pScriptHeader->m_iNumTracks; i++) {
            m_ppTracks[i] = (Instruction *)m_pScript;
            m_ppTracks[i] = (Instruction *)((TUINT)m_ppTracks[i] + m_pScriptHeader->m_aTrackOffsets[i]);
        }
    }
    m_pController->Unk7F23B018();
}

void ASSeq::DeactivateActors()
{
    for (TINT i = 0; i < m_pScriptHeader->m_iNumTracks; i++) {
        ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[i]);
        if (pActor != TNULL)
            pActor->Unk6(TFALSE, this, m_pScriptHeader->m_apTrackActors[i]);
    }
}

TBOOL ASSeq::ActivateActors(TINT a_iUnk)
{
    for (TINT i = 0; i < m_pScriptHeader->m_iNumTracks; i++)
        Unk7F2391D0(m_pScriptHeader->m_apTrackActors[i]);
    return TTRUE;
}

TINT ASSeq::Unk7F2391D0(TINT a_iActor)
{
    ANTWorldEntity *pActor = m_pController->GetActor(a_iActor);
    TINT iResult = 1;
    if (pActor != TNULL) {
        m_pController->Unk7F23B098(a_iActor, 1);
        iResult = pActor->Unk6(TTRUE, this, a_iActor);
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
    ANTEntityManager::ms_pSingleton->Unk7F081A64(0);
    {
        ASSeqController *pController = m_pController;
        pController->m_iUnk7C = 0;
        pController->m_fUnk80 = 0.0f;
        pController->m_fUnk84 = 0.0f;
        m_pController->Unk7F23B018();
    }
    if (m_pFinishedCallback)
        m_pFinishedCallback(this, m_pOnFinishedUserData);
    if (m_bUnk48) {
        m_bUnk48 = 0;
        TUnk80195958::ms_pSingleton->Unk7F06EFE8(1);
    }
    m_pController->Unk7F23BFB0(this);
}

void ASSeq::Unk7F2392F4(TINT a_iTrack)
{
    Instruction *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor != TNULL)
        pActor->Unk5(pInst->m_iType, pInst);
}

void ASSeq::Unk7F239360(TINT a_iUnk)
{
}

void ASSeq::Unk7F239364(TINT a_iTrack)
{
    Instruction *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor != TNULL)
        pActor->Unk5(pInst->m_iType, pInst);
}

void ASSeq::Unk7F2393D0(TINT a_iTrack)
{
    Instruction *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor != TNULL)
        pActor->Unk5(pInst->m_iType, pInst);
}

void ASSeq::StartVoice(TINT a_iTrack)
{
    VoiceInstruction *pVoice = (VoiceInstruction *)m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);

    if (pVoice->m_iUnk18 == 0)
        return;
    if (pVoice->m_iSoundType == 1) {
        if (pActor != TNULL) {
            TVector4 v;
            v = pActor->m_vTranslation;
            ASoundManager::ms_pSingleton->Unk7F03CE84(pVoice->m_iSound, v.AsVector3(), -1.0f);
        } else {
            ASoundManager::ms_pSingleton->Unk7F040FB4(pVoice->m_iSound);
        }
    } else if (pVoice->m_iSoundType == 0) {
        m_iSound = ASoundManager::ms_pSingleton->Unk7F040FB4(pVoice->m_iSound);
        m_fUnk5C = ASoundManager::ms_pSingleton->Unk7F03CAC4(pVoice->m_iSound);
        if (pVoice->m_iUnk1C != 0 && pVoice->m_szName != TNULL) {
            AGameState *pState = TUnk7F0115C4::ms_pSingleton->GetCurrentState();
            pState->ShowMessage(T2Locale::ms_pSingleton->GetString(
                                    TUnk80195F28::ms_pSingleton->Unk7F245634(pVoice->m_szName)),
                                50.0f, -1000);
        }
    }
}

void ASSeq::Unk7F239590(TINT a_iTrack)
{
    MessageInstruction *pMsg = (MessageInstruction *)m_ppTracks[a_iTrack];
    AGameState *pState = TUnk7F0115C4::ms_pSingleton->GetCurrentState();
    pState->ShowMessage(T2Locale::ms_pSingleton->GetString(
                            TUnk80195F28::ms_pSingleton->Unk7F245634(pMsg->m_szName)),
                        pMsg->m_fTime, -1000);
}

void ASSeq::StartFade(TINT a_iTrack)
{
    FadeInstruction *pFade = (FadeInstruction *)m_ppTracks[a_iTrack];
    if (pFade->m_iFlag == 0)
        m_pController->m_pFade->FadeIn(pFade->m_fDuration, pFade->m_fUnk);
    else
        m_pController->m_pFade->FadeOut(TTRUE, pFade->m_fDuration, pFade->m_fUnk);
}

void ASSeq::StartActorFlag(TINT a_iTrack)
{
    Instruction *pInst = m_ppTracks[a_iTrack];
    m_pController->Unk7F23B078(m_pScriptHeader->m_apTrackActors[a_iTrack], pInst->m_iFlag);
}

void ASSeq::Unk7F2396B8(TINT a_iUnk)
{
}

void ASSeq::StartCommand(TINT a_iTrack)
{
    CommandInstruction *pInst = (CommandInstruction *)m_ppTracks[a_iTrack];

    if (pInst->m_szCommand == TNULL)
        return;

    if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "changeFOV", -1) == 0) {
        TFLOAT fValue = TStringManager::String8ToFloat(pInst->m_szArg1);
        if (!(fValue >= 180.0f || fValue <= 0.0f))
            TUnk80195960::ms_pSingleton->m_pUnk164->m_fUnk98 = fValue * 0.017453294f;
    } else if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "endLevel", -1) == 0) {
        m_bUnk48 = TTRUE;
    } else if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "camShake", -1) == 0) {
        TFLOAT f1 = TStringManager::String8ToFloat(pInst->m_szArg1);
        TFLOAT f2 = TStringManager::String8ToFloat(pInst->m_szArg2);
        TUnk80195960::ms_pSingleton->Unk7F071F60(1, f1, f2);
    } else if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "popUp", -1) == 0) {
        ((ASSeqState *)TUnk7F0115C4::ms_pSingleton->GetCurrentState())->Unk7F23E46C(1);
    } else if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "fog", -1) == 0) {
        ASSeqController *pController = m_pController;
        pController->m_iUnk7C = 1;
        pController->m_fUnk84 = TStringManager::String8ToFloat(pInst->m_szArg2);
        pController->m_fUnk80 = TStringManager::String8ToFloat(pInst->m_szArg1);
    } else if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "hidePickup", -1) == 0) {
        ANTEntityManager::ms_pSingleton->Unk7F081A64(1);
    } else if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "TriggerProp", -1) == 0) {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(),
                                            pInst->m_szArg1, TNULL);
        ANTWorldEntity *pEntity = ANTEntityManager::ms_pSingleton->Unk7F081A3C(oName);
        oName.Release(TNULL);
        if (pEntity)
            pEntity->Unk7F08467C(TNULL, TNULL);
    } else {
        ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
        if (pActor != TNULL) {
            if (TStringManager::String8CompareNoCase(pInst->m_szCommand, "norepos", -1) == 0) {
                ASSeqController::ms_pSingleton->Unk7F23B078(m_pScriptHeader->m_apTrackActors[a_iTrack], 0);
                return;
            }
            pActor->Unk5(pInst->m_iType, pInst);
        }
    }
}

void ASSeq::StartEnd(TINT a_iUnk)
{
    m_iNumFinishedTracks++;
}

void ASSeq::Unk7F2399A0(TINT a_iTrack)
{
    SubtitleInstruction *pSub = (SubtitleInstruction *)m_ppTracks[a_iTrack];
    AGameState *pState = TUnk7F0115C4::ms_pSingleton->GetCurrentState();
    const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(
        TUnk80195F28::ms_pSingleton->Unk7F245634(pSub->m_szName));

    if (pSub->m_iUnk48 == 0)
        pState->ShowMessage(wszText, pSub->m_fTime, -1000);
    else
        pState->ShowMessage(wszText, 250.0f, -1000);
    if (pSub->m_iUnk48 != 0) {
        m_iSound = ASoundManager::ms_pSingleton->Unk7F040FB4(pSub->m_iUnk4C);
        m_fUnk5C = ASoundManager::ms_pSingleton->Unk7F03CAC4(pSub->m_iUnk4C);
    }

    TUnk7F011E50Object *pObject = TUnk7F0115C4::ms_pSingleton->GetUnk();
    for (TINT i = 0; i < 4; i++) {
        if (pSub->m_aUnk18[i] != 0) {
            pObject = TUnk7F0115C4::ms_pSingleton->GetUnk();
            ((ASSeqState *)pObject)->Unk7F23E474(pSub->m_aUnk18[i], (TINT)pSub->m_apUnk30[i]);
        }
    }
}

TBOOL ASSeq::Unk7F239AB4(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    Instruction *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor == TNULL)
        return TTRUE;
    pActor->Unk7(pInst->m_iType, pInst, a_fDeltaTime);
    return TTRUE;
}

TBOOL ASSeq::UpdateReturnTrue(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    return TTRUE;
}

TBOOL ASSeq::Unk7F239B40(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    if (TUnk7F0115C4::ms_pSingleton->GetCurrentState()->IsMessageShown() == TTRUE)
        return TFALSE;
    return TTRUE;
}

TBOOL ASSeq::Unk7F239B8C(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    Instruction *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor == TNULL)
        return TTRUE;
    pActor->Unk7(pInst->m_iType, pInst, a_fDeltaTime);
    return TTRUE;
}

TBOOL ASSeq::Unk7F239C10(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    Instruction *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor == TNULL)
        return TTRUE;
    pActor->Unk7(pInst->m_iType, pInst, a_fDeltaTime);
    return TTRUE;
}

TBOOL ASSeq::UpdateWait(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    WaitInstruction *pWait = (WaitInstruction *)m_ppTracks[a_iTrack];
    if (pWait->m_iFlag != 0) {
        if (m_oFlags.IsSet(pWait->m_iFlag) != 0)
            return TTRUE;
    } else if (m_pTrackTimes[a_iTrack] > pWait->m_fDuration) {
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ASSeq::Unk7F239D1C(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    return m_pController->m_pFade->m_fTime >= m_pController->m_pFade->m_fDuration;
}

TBOOL ASSeq::UpdateVoice(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    VoiceUpdateInstruction *pVoice = (VoiceUpdateInstruction *)m_ppTracks[a_iTrack];
    if (pVoice->m_iSoundType == 0) {
        if (!(m_fUnk5C > 0.0f) && ASoundManager::ms_pSingleton->Unk7F03E3D0(m_iSound) == 0) {
            if (pVoice->m_iUnk18 != 0)
                TUnk7F0115C4::ms_pSingleton->GetCurrentState()->HideMessage();
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL ASSeq::Unk7F239DE0(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    TINT iRet = 1;
    m_oFlags.Set(m_ppTracks[a_iTrack]->m_aUnk08);
    return iRet;
}

TBOOL ASSeq::Unk7F239E34(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    Instruction *pInst = m_ppTracks[a_iTrack];
    ANTWorldEntity *pActor = m_pController->GetActor(m_pScriptHeader->m_apTrackActors[a_iTrack]);
    if (pActor != TNULL) {
        return pActor->Unk7(pInst->m_iType, pInst, a_fDeltaTime);
    }

    MiniGameInstruction *pMiniGame = (MiniGameInstruction *)pInst;
    if (pInst->m_iType == 10 && Unk7F238680(pMiniGame->m_szCommand) == 0 &&
        pMiniGame->m_szClass != TNULL) {
        const TClass *pClass = TClass::Find(pMiniGame->m_szClass, TNULL);
        if (pClass != TNULL) {
            if (TUnk80195958::IsSingletonCreated())
                TUnk80195958::ms_pSingleton->AddChildState((AGameState *)pClass->CreateObject());
        }
    }
    return TTRUE;
}

TBOOL ASSeq::UpdateReturnFalse(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    return TFALSE;
}

TBOOL ASSeq::Unk7F239F24(TINT a_iTrack, TFLOAT a_fDeltaTime)
{
    VoiceUpdateInstruction *pVoice = (VoiceUpdateInstruction *)m_ppTracks[a_iTrack];
    if (pVoice->m_iUnk48 != 0) {
        if (!(m_fUnk5C > 0.0f) && ASoundManager::ms_pSingleton->Unk7F03E3D0(m_iSound) == 0 &&
            ASoundManager::ms_pSingleton->Unk7F03E370(m_iSound) == 0)
            TUnk7F0115C4::ms_pSingleton->GetCurrentState()->HideMessage();
    }
    return !TUnk7F0115C4::ms_pSingleton->GetCurrentState()->IsMessageShown();
}

