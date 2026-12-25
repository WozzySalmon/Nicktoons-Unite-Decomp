// Unit 0x7F03AE0C-END: ASoundManager.
#include <new>
#include "game/ASoundManager.h"
#include "game/AApplication.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TStringManager.h"
#include "game/AMusicManager.h"
#include "game/ARandom.h"
#include "game/T2GUIElement.h"
#include "game/A2GUIRenderer.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TUtil.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ASoundBankLoader.h"
#include "game/ASoundBank.h"
#include "game/AGUIAnimatedPicture.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "game/T2GUIFont.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TMaterial.h"
#include "game/ASpriteMaterial.h"
#include "game/T2GUIPolygon.h"
#include "game/ASpriteShader.h"
#include "game/AGUIDisplayContext.h"
#include "game/AFreeCamera.h"
#include "game/AGUITextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TTRB.h"
#include "toshi/PBProperties.h"
#include "toshi/TFile.h"
#include "game/AVoiceData.h"
#include "game/TLoadingCallback.h"
#include "game/T2GUIRectangle.h"

// FMOD and the OS, which this unit calls (their names are unknown).
extern "C" {
TINT fn_80028688(TINT);
void fn_800286F0(TINT);
void fn_8001A088(TINT);
void fn_7F2D7938(TINT);
void fn_7F2D75BC(void);
void fn_7F2DA7A0(TINT, TINT);
void fn_7F2D4C64(void *, TINT, TINT, TINT, TINT);
TINT fn_7F2D6EB0(TINT, TINT, TINT);
void fn_7F2DA7D8(void);
void fn_7F2E0BFC(TINT);
void fn_7F2D7CA4(TFLOAT);
void fn_7F2D7D34(TFLOAT);
void fn_7F2D7C44(TFLOAT);
}

TDEFINE_CLASS(ASoundManager, TTask, 0x10000, 16);


// FMOD's memory statistics (current and highest use).
extern "C" void fn_7F2D4DA8(TUINT *a_pCurrent, TUINT *a_pMax);

// The "Voice" group's name (set in game/APooledStrings.cpp).
extern TPString8 g_strVoice;

extern "C" TBOOL fn_7F2D8F24(TINT);

// The sound manager's memory blocks (the sound block is the second).
extern TMemory::MemBlock *g_apPoolBlocks[3] __asm__("g_apPoolBlocks");

inline ASoundVoiceBuffer::ASoundVoiceBuffer()
{
    m_pCommands = new (g_apPoolBlocks[1]) ASoundCommandList();
}

// FMOD: pauses (1) or unpauses (0) a channel.
// FMOD's FSOUND_SetPaused.
extern "C" signed char fn_7F2D9A88(TINT a_iChannel, signed char a_bPause);

extern "C" TINT fn_7F2E085C(TINT a_iStream);

// FMOD: TTRUE while a channel plays.
extern "C" TBOOL fn_7F2DA198(TINT a_iChannel);

// FMOD: a channel's priority.
extern "C" TINT fn_7F2D9CFC(TINT a_iChannel);

// INT_MAX in .sdata2, read as a small-data word (AAIBehaviour declares the
// eight words there as an array).
extern const TINT g_iMaxInt;

// A position as FMOD takes it: FMOD's z axis points the other way.
static inline void ToFMODVector(TVector3 &a_rOut, const TVector4 &a_rcVec)
{
    a_rOut.x = a_rcVec.x;
    a_rOut.y = a_rcVec.y;
    a_rOut.z = -a_rcVec.z;
}

// FMOD: a channel's 3D position, frequency and volume.
extern "C" signed char fn_7F2D7DC0(TINT, const TFLOAT *, const TFLOAT *);

extern "C" signed char fn_7F2D9040(TINT, TINT);

extern "C" signed char fn_7F2D91B4(TINT, TINT);

// FMOD: the sample's loop mode, play a sample, the channel's priority and
// its 3D minimum and maximum distances.
extern "C" signed char fn_7F2DBDB4(TINT a_iSample, TINT a_iMode);

extern "C" TINT fn_7F2D8D10(TINT a_iChannel, TINT a_iSample, void *a_pDsp, TBOOL a_bPaused);

// FMOD's FSOUND_SetPriority.
extern "C" signed char fn_7F2D9C20(TINT a_iChannel, TUINT8 a_uiPriority);

extern "C" signed char fn_7F2DA224(TINT a_iChannel, TFLOAT a_fMin, TFLOAT a_fMax);

extern "C" void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize, ...);

// FMOD's FSOUND_SetReserved.
extern "C" signed char fn_7F2D9D7C(TINT a_iChannel, signed char a_bReserved);

void LoadTRB(TTRB **a_ppTRB, void **a_ppSymbol, const TCHAR *a_szName) __asm__("LoadTRB__FPP4TTRBPPvPCc");

void UnloadTRB(TTRB **a_ppTRB, void **a_ppSymbol) __asm__("UnloadTRB__FPP4TTRBPPv");

// The TRB file whose "Main" symbol AVoiceData::ms_pSingleton points to,
// and its name ("data/Sound/Sound..."; an `@sda21` load, so a single
// pointer: the words after it are other objects).
extern TTRB *g_pVoiceDataTRB __asm__("g_pVoiceDataTRB");

extern const TCHAR *g_szVoiceDataFile __asm__("g_szVoiceDataFile");

// This unit's .sdata: the singleton, the "local" file system and its name,
// the counter that IsCuePaused steps, and the sound folder (read by
// game/ASoundBank.cpp).
template <> ASoundManager *TSingleton<ASoundManager>::ms_pSingleton = TNULL;
TFileSystem *ASoundManager::ms_pFileSystem = TNULL;
TINT ASoundManager::ms_iPauseCount = 0;
const TCHAR *g_szLocalFileSystem __asm__("g_szLocalFileSystem") = "local";
const TCHAR *g_szSoundPath __asm__("g_szSoundPath") = "Data/Sound/";

inline ASoundManager::CommandHandlers::CommandHandlers()
{
    memset(m_aHandlers, 0, sizeof(m_aHandlers));
}

// FMOD's stream functions: FSOUND_Stream_GetNumSubStreams,
// FSOUND_Stream_SetSubStream, FSOUND_Stream_GetOpenState,
// FSOUND_Stream_PlayEx and FSOUND_Stream_SetMode; fn_7F2D7A48 takes no
// arguments (its name is unknown).
extern "C" TINT fn_7F2E0560(TINT a_iStream);

extern "C" signed char fn_7F2E0538(TINT a_iStream, TINT a_iIndex);

extern "C" TINT fn_7F2E0AE0(TINT a_iStream);

extern "C" TINT fn_7F2DF9A0(TINT a_iChannel, TINT a_iStream, void *a_pDsp, TBOOL a_bPaused);

extern "C" signed char fn_7F2E0980(TINT a_iStream, TUINT a_uiMode);

extern "C" void fn_7F2D7A48();

// FMOD's FSOUND_3D_Listener_SetAttributes and FSOUND_Update.
extern "C" void fn_7F2D7A50(const TFLOAT *a_pPosition, const TFLOAT *a_pVelocity, TFLOAT a_fForwardX,
                            TFLOAT a_fForwardY, TFLOAT a_fForwardZ, TFLOAT a_fUpX, TFLOAT a_fUpY, TFLOAT a_fUpZ);

extern "C" void fn_7F2D77C0();

extern "C" void fn_7F2D6DE4(TINT);

// As OpenBarnyard's: FMOD channels 10 and 11 are reserved for the manager
// (with the highest priority) while it exists.
ASoundManager::ASoundManager()
    : m_oCommandPool(&g_aPoolAllocators[1], 0x100), m_oStreamPool(&g_aPoolAllocators[1], 0x40),
      m_oPartPool(&g_aPoolAllocators[1], 0x100), m_oCallbackPool(&g_aPoolAllocators[1], 0x100, sizeof(ASoundCallback)),
      m_oNameMap(&g_aPoolAllocators[1]), m_oGroupMap(&g_aPoolAllocators[1]), m_oFreeSounds(&m_oFreeSoundsPool),
      m_iLastVoice(-1), m_fTime(0.0f), m_iMuted(0), m_iUseMinHardwareChannels(1), m_iMinHWChannels(0x20), m_iNumChannels(0x20),
      m_iGlobalFrequency(22050), m_iMusicMode(4)
{
    ms_pFileSystem = TFileManager::GetSingleton()->FindFileSystem(TString8(g_szLocalFileSystem));
    m_oHandlers.Set(COMMAND_PlaySound, &ASoundManager::EventHandler_PlayAudio);
    m_oHandlers.Set(COMMAND_PlayStream, &ASoundManager::EventHandler_PlayStream);
    m_oHandlers.Set(COMMAND_Stop, &ASoundManager::EventHandler_StopAudio);
    m_oHandlers.Set(COMMAND_Volume, &ASoundManager::EventHandler_Volume);
    m_oHandlers.Set(COMMAND_Frequency, &ASoundManager::EventHandler_Frequency);
    m_oHandlers.Set(COMMAND_Position, &ASoundManager::EventHandler_Position);
    LoadSoundData();
    fn_7F2D9D7C(10, 1);
    fn_7F2D9C20(10, 0xFF);
    fn_7F2D9D7C(11, 1);
    fn_7F2D9C20(11, 0xFF);
}

ASoundManager::~ASoundManager()
{
    fn_7F2D9D7C(10, 0);
    fn_7F2D9D7C(11, 0);
    UnloadSoundData();
    Reset();
    m_oNameMap.Clear();
    m_oGroupMap.Clear();
    for (TINT i = 0; i < 16; i++) {
        m_aGroups[i].m_oVoices.ClearList();
    }
    m_oFreeSounds.Clear();
    ASoundBank::DestroyAll();
    ShutdownFMOD();
}

// Stops every voice, drops all commands and streams, empties the music
// sounds' samples and starts the clock again (OpenBarnyard's Reset).
TBOOL ASoundManager::Reset()
{
    StopAllCues();
    for (T2DList<ASoundVoiceBuffer>::Iterator it = m_oCommandVoices.Begin(); it != m_oCommandVoices.End(); ++it)
        it->m_pCommands->DeleteAll(&m_oCommandPool);
    for (TINT i = 0; i < 128; i++)
        GetVoice(i)->Reset();
    m_oStreams.DeleteAll(&m_oStreamPool);
    m_oFreeSounds.Clear();
    TINT iEnd = 0x2B3;
    for (TINT iSound = 0x293; iSound < iEnd; iSound++) {
        ASoundDef *pSounds = m_oSounds.m_aSounds;
        pSounds[iSound].m_oSamples.Clear();
        pSounds[iSound].m_oSamples.SetCapacity(0);
        m_oFreeSounds.Push(iSound);
    }
    m_fTime = 0.0f;
    m_oTimer.Reset();
    return TTRUE;
}

// The music sounds' end is held in a local: a literal bound gives
// `cmpwi 690; ble` where the original has `cmpwi 0x2B3; blt`.
TBOOL ASoundManager::OnCreate()
{
    if (InitialiseFMOD() == 1) {
        TINT iEnd = 0x2B3;
        for (TINT iSound = 0x293; iSound < iEnd; iSound++)
            m_oFreeSounds.Push(iSound);
    }
    m_oListener.Connect(&g_pKernel->m_oEmitter, this, OnSystemPause, 0);
    return TTRUE;
}

void ASoundManager::OnDestroy()
{
    m_oListener.Disconnect();
}

void ASoundManager::SetPlaying(TBOOL a_bUnk)
{
    PauseAllCues(a_bUnk ^ 1);
}

void ASoundManager::OnDeactivate()
{
}

TBOOL ASoundManager::OnSystemPause(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    static_cast<ASoundManager *>(a_pCaller)->PauseAllCues(*static_cast<TINT *>(a_pData));
    return TTRUE;
}

// A camera axis with w = 1 (copied whole, then w set through the reference).
static inline void CopyAxis(TVector4 &a_rDst, const TVector4 &a_rAxis)
{
    a_rDst = a_rAxis;
    a_rDst.w = 1.0f;
}

// Runs the commands that are due, drops the streams that are done with,
// frees the voices that stopped, and moves FMOD's listener to the camera
// (OpenBarnyard's OnUpdate).
TBOOL ASoundManager::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (ms_iPauseCount == 0) {
        TFLOAT fTime = GetDelta();
        ASoundVoiceBuffer *pBuffer;
        while (!m_oCommandVoices.IsEmpty() && (pBuffer = m_oCommandVoices.Front())->m_pCommands->Front()->m_fEndTime <= fTime) {
            while (TTRUE) {
                ASoundCommand *pCommand = pBuffer->m_pCommands->PopFront();
                m_oHandlers.Execute(pCommand->m_iType, this, pCommand);
                m_oCommandPool.Delete(pCommand);
                if (pBuffer->IsLinked() != TTRUE)
                    break;
                if (pBuffer->m_pCommands->IsEmpty()) {
                    pBuffer->Remove();
                    break;
                }
                if (pBuffer->m_pCommands->Front()->m_fEndTime <= fTime)
                    continue;
                pBuffer->Remove();
                m_oCommandVoices.Push(pBuffer);
                break;
            }
        }
        T2DList<ASoundStream>::Iterator it = m_oStreams.Begin();
        while (it != m_oStreams.End()) {
            if (UpdateStreamCue(it, -1) == 1) {
                T2DList<ASoundStream>::Iterator itStream = it;
                ++it;
                itStream->Remove();
                m_oStreamPool.Delete<ASoundStream>(itStream);
            } else
                ++it;
        }
        for (TINT i = 0; i < 128; i++) {
            ASoundVoice *pVoice = GetVoice(i);
            if (pVoice->m_fStartTime <= 0.0f || IsCuePlaying(i))
                continue;
            TINT iSound = pVoice->m_pSound - m_oSounds.m_aSounds;
            if (iSound < 0x293)
                pVoice->Reset();
            else
                FreeRuntimeSound(iSound, i);
        }
    }
    if (ACameraManager::IsSingletonCreated() == TTRUE && ACameraManager::GetSingleton()->GetCurrentCamera() != TNULL) {
        AFreeCamera *pCamera = ACameraManager::GetSingleton()->GetCurrentCamera();
        TVector4 &rUp = m_oCameraData.m_vUp;
        m_oCameraData.m_vPosition = pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_TRANSLATION);
        CopyAxis(m_oCameraData.m_vForward, pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD));
        CopyAxis(rUp, pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_UP));
        rUp.x = -rUp.x;
        rUp.y = -rUp.y;
        rUp.z = -rUp.z;
    } else {
        m_oCameraData.m_vPosition.Set(0.0f, 0.0f, 0.0f, 1.0f);
        m_oCameraData.m_vForward.Set(0.0f, 0.0f, 1.0f, 1.0f);
        m_oCameraData.m_vUp.Set(0.0f, 1.0f, 0.0f, 1.0f);
    }
    const TVector4 &rPosition = m_oCameraData.m_vPosition;
    const TVector4 &rVelocity = m_oCameraData.m_vVelocity;
    const TVector4 &rForward = m_oCameraData.m_vForward;
    const TVector4 &rUp = m_oCameraData.m_vUp;
    TFLOAT aPosition[3];
    aPosition[0] = rPosition.x;
    aPosition[1] = rPosition.y;
    aPosition[2] = -rPosition.z;
    TFLOAT aVelocity[3];
    aVelocity[0] = rVelocity.x;
    aVelocity[1] = rVelocity.y;
    aVelocity[2] = -rVelocity.z;
    fn_7F2D7A50(aPosition, aVelocity, rForward.x, rForward.y, -rForward.z, rUp.x, rUp.y, -rUp.z);
    fn_7F2D77C0();
    return TTRUE;
}

void ASoundManager::OnChildDied(TClass *a_pClass, TTask *a_pDeletedTask)
{
}

// The used size of the pools: the original has the three pools' GetUsedSize
// before their other virtual functions, so a function of this file called
// them directly, in this order.
static TSTRIPPED TUINT ASoundManager_StrippedPoolUsage(ASoundManager *a_pManager)
{
    return a_pManager->m_oCommandPool.GetUsedSize() + a_pManager->m_oStreamPool.GetUsedSize() +
           a_pManager->m_oPartPool.GetUsedSize();
}

// A 1.0f follows OnUpdate's constants in the original's .rodata, read by no
// code: a constant of a function the linker removed (TSTRIPPED,
// include/toshi/Defines.h). This stand-in gives it.
static TSTRIPPED TFLOAT ASoundManager_StrippedConstant()
{
    return 1.0f;
}

// The sound definition file's block and key names (.sdata pointers).
const TCHAR *g_szSoundKeySounds __asm__("g_szSoundKeySounds") = "Sounds";
const TCHAR *g_szSoundKeySound __asm__("g_szSoundKeySound") = "Sound";
const TCHAR *g_szSoundKeyVersion __asm__("g_szSoundKeyVersion") = "version";
const TCHAR *g_szSoundKeyCategory __asm__("g_szSoundKeyCategory") = "category";
const TCHAR *g_szSoundKeyFlags __asm__("g_szSoundKeyFlags") = "flags";
const TCHAR *g_szSoundKeyBanks __asm__("g_szSoundKeyBanks") = "banks";
const TCHAR *g_szSoundKeyWaves __asm__("g_szSoundKeyWaves") = "waves";
const TCHAR *g_szSoundKeyVolumes __asm__("g_szSoundKeyVolumes") = "volumes";
const TCHAR *g_szSoundKeyPitches __asm__("g_szSoundKeyPitches") = "pitches";
const TCHAR *g_szSoundKeyStarts __asm__("g_szSoundKeyStarts") = "starts";
const TCHAR *g_szSoundKeyMinDist __asm__("g_szSoundKeyMinDist") = "mindist";
const TCHAR *g_szSoundKeyPriority __asm__("g_szSoundKeyPriority") = "priority";
const TCHAR *g_szSoundKeyVolRand __asm__("g_szSoundKeyVolRand") = "volrand";
const TCHAR *g_szSoundKeyPitchRand __asm__("g_szSoundKeyPitchRand") = "pitchrand";
const TCHAR *g_szSoundKeyPlaylistType __asm__("g_szSoundKeyPlaylistType") = "playlisttype";
const TCHAR *g_szSoundKeyVarDelays __asm__("g_szSoundKeyVarDelays") = "vardelays";
const TCHAR *g_szSoundKeyTracks __asm__("g_szSoundKeyTracks") = "tracks";
const TCHAR *g_szSoundKeyWeights __asm__("g_szSoundKeyWeights") = "weights";
const TCHAR *g_szSoundKeyTrackLoop __asm__("g_szSoundKeyTrackLoop") = "trackloop";
const TCHAR *g_szSoundKeyLoopStarts __asm__("g_szSoundKeyLoopStarts") = "loopstarts";
const TCHAR *g_szSoundKeyId __asm__("g_szSoundKeyId") = "id";

// Reads every "Sound" block of the TRB file's properties into the next
// sound definition (OpenBarnyard's LoadSoundBank, which looks the keys up
// instead of walking them).
void ASoundManager::LoadSoundBank(TTRB *a_pTRB)
{
    TINT iSound = 0;
    PBProperties *pMain = (PBProperties *)a_pTRB->GetSymbolAddress("Main");
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    for (TINT i = 0; i < pMain->m_iCount; i++) {
        PBProperties *pGroup = pMain->m_pProperties[i].m_pValue->GetProperties();
        for (TINT j = 0; j < pGroup->m_iCount; j++) {
            if (TStringManager::String8Compare(pGroup->m_pProperties[j].m_pName->m_szName, g_szSoundKeySound, -1) != 0)
                continue;
            ASoundDef *pSounds = m_oSounds.m_aSounds;
            ASoundDef *pSound = &pSounds[iSound];
            PBPropertyValueArray *pBanks = TNULL;
            PBProperties *pProperties = pGroup->m_pProperties[j].m_pValue->GetProperties();
            for (TINT k = 0; k < pProperties->m_iCount; k++) {
                const TCHAR *szName = pProperties->m_pProperties[k].m_pName->m_szName;
                PBPropertyValue *pValue = pProperties->m_pProperties[k].m_pValue;
                if (TStringManager::String8Compare(szName, g_szSoundKeyId, -1) == 0) {
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyCategory, -1) == 0) {
                    TPString8 strCategory = TPString8::Create(pPool, pValue->GetString(), TNULL);
                    NameMap::Iterator it = m_oGroupMap.Find(strCategory);
                    if (it != m_oGroupMap.End()) {
                        pSound->m_iGroup = it->GetSecond();
                    } else {
                        pSound->m_iGroup = m_oGroupMap.GetNumElements();
                        m_oGroupMap.Insert(strCategory, m_oGroupMap.GetNumElements());
                    }
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyFlags, -1) == 0) {
                    pSound->m_uiFlags = pValue->GetInteger();
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyBanks, -1) == 0) {
                    pBanks = pValue->GetArray();
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyWaves, -1) == 0) {
                    PBPropertyValueArray *pWaves = pValue->GetArray();
                    pSound->m_oSamples.Reserve(pBanks->GetSize());
                    for (TUINT n = 0; n < pBanks->GetSize(); n++) {
                        ASoundSample oSample;
                        TPString8 strBank = TPString8::Create(pPool, pBanks->m_pValues[n].GetString(), TNULL);
                        ASoundBank *pBank = ASoundBank::Find(strBank);
                        if (pBank == TNULL)
                            pBank = ASoundBank::LoadBank(*(const TString8 *)strBank, 0);
                        if (pBank != TNULL) {
                            oSample.m_pBank = pBank;
                            TPString8 strWave = TPString8::Create(pPool, pWaves->m_pValues[n].GetString(), TNULL);
                            TINT iIndex = pBank->FindIndex(strWave);
                            if (iIndex != -1) {
                                oSample.m_iIndex = iIndex;
                                pSound->m_oSamples.PushBack(oSample);
                                if (pSound->m_uiFlags & 4)
                                    pBank->SetStream(iIndex);
                                else
                                    pBank->SetMemory(iIndex);
                            }
                        }
                    }
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyVolumes, -1) == 0) {
                    PBPropertyValueArray *pArray = pValue->GetArray();
                    for (TUINT n = 0; n < pArray->GetSize(); n++) {
                        ASoundSample *pSamples = &pSound->m_oSamples[0];
                        TFLOAT fVolume = pArray->m_pValues[n].GetFloat();
                        pSamples[n].m_fVolume = fVolume;
                    }
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyPitches, -1) == 0) {
                    PBPropertyValueArray *pArray = pValue->GetArray();
                    for (TUINT n = 0; n < pArray->GetSize(); n++) {
                        ASoundSample *pSamples = &pSound->m_oSamples[0];
                        TFLOAT fPitch = pArray->m_pValues[n].GetFloat();
                        pSamples[n].m_fPitch = fPitch;
                    }
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyStarts, -1) == 0) {
                    PBPropertyValueArray *pArray = pValue->GetArray();
                    for (TUINT n = 0; n < pArray->GetSize(); n++) {
                        ASoundSample *pSamples = &pSound->m_oSamples[0];
                        TFLOAT fStart = pArray->m_pValues[n].GetFloat();
                        pSamples[n].m_fStart = fStart;
                    }
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyMinDist, -1) == 0) {
                    pSound->m_fMinDistance = pValue->GetFloat();
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyPriority, -1) == 0) {
                    pSound->m_ui8Priority = pValue->GetInteger();
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyVolRand, -1) == 0) {
                    PBPropertyValueArray *pArray = pValue->GetArray();
                    TINT iSample = 0;
                    for (TUINT n = 0; n < pArray->GetSize(); n++) {
                        if ((n & 1) == 0) {
                            ASoundSample *pSamples = &pSound->m_oSamples[0];
                            TFLOAT fMin = pArray->m_pValues[n].GetFloat();
                            pSamples[iSample].m_fMinVolume = fMin;
                            pSamples = &pSound->m_oSamples[0];
                            TFLOAT fMax = pArray->m_pValues[n + 1].GetFloat();
                            pSamples[iSample].m_fMaxVolume = fMax;
                            iSample++;
                        }
                    }
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyPitchRand, -1) == 0) {
                    PBPropertyValueArray *pArray = pValue->GetArray();
                    TINT iSample = 0;
                    for (TUINT n = 0; n < pArray->GetSize(); n++) {
                        if ((n & 1) == 0) {
                            ASoundSample *pSamples = &pSound->m_oSamples[0];
                            TFLOAT fMin = pArray->m_pValues[n].GetFloat();
                            pSamples[iSample].m_fMinPitch = fMin;
                            pSamples = &pSound->m_oSamples[0];
                            TFLOAT fMax = pArray->m_pValues[n + 1].GetFloat();
                            pSamples[iSample].m_fMaxPitch = fMax;
                            iSample++;
                        }
                    }
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyPlaylistType, -1) == 0) {
                    PBPropertyValueArray *pArray = pValue->GetArray();
                    for (TUINT n = 0; n < pArray->GetSize(); n++) {
                        ASoundTrack oTrack;
                        oTrack.m_iPlaylistType = pArray->m_pValues[n].GetInteger();
                        pSound->m_oTracks.PushBack(oTrack);
                    }
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyVarDelays, -1) == 0) {
                    PBPropertyValueArray *pArray = pValue->GetArray();
                    for (TUINT n = 0; n < pArray->GetSize(); n++) {
                        ASoundSample *pSamples = &pSound->m_oSamples[0];
                        TFLOAT fVarDelay = pArray->m_pValues[n].GetFloat();
                        pSamples[n].m_fVarDelay = fVarDelay;
                    }
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyTracks, -1) == 0) {
                    PBPropertyValueArray *pArray = pValue->GetArray();
                    for (TUINT n = 0; n < pArray->GetSize(); n++)
                        pSound->m_oTrackSizes.PushBack(pArray->m_pValues[n].GetInteger());
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyWeights, -1) == 0) {
                    PBPropertyValueArray *pArray = pValue->GetArray();
                    for (TUINT n = 0; n < pArray->GetSize(); n++) {
                        ASoundSample *pSamples = &pSound->m_oSamples[0];
                        TFLOAT fWeight = pArray->m_pValues[n].GetFloat();
                        pSamples[n].m_iWeight = TMath::Round(fWeight);
                    }
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyTrackLoop, -1) == 0) {
                    PBPropertyValueArray *pArray = pValue->GetArray();
                    for (TUINT n = 0; n < pArray->GetSize(); n++) {
                        if (pArray->m_pValues[n].GetInteger() != 0)
                            pSound->m_oTrackBits.SetBit(n, 1);
                    }
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyLoopStarts, -1) == 0) {
                    PBPropertyValueArray *pArray = pValue->GetArray();
                    for (TUINT n = 0; n < pArray->GetSize(); n++)
                        pSound->m_oLoops.PushBack(pArray->m_pValues[n].GetInteger());
                }
            }
            iSound++;
        }
    }
}

TBOOL ASoundManager::Load(const TCHAR *a_szFile)
{
    TTRB oTRB;
    if (oTRB.Load(a_szFile, 0) != TTRB::ERROR_OK)
        return TFALSE;
    LoadSoundBank(&oTRB);
    oTRB.Close();
    m_oGroupMap.Insert(g_strVoice, m_oGroupMap.GetNumElements());
    TUINT uiCurrent, uiMax;
    fn_7F2D4DA8(&uiCurrent, &uiMax);
    return TTRUE;
}

// The index of the sound called a_rName, or -1.
TINT ASoundManager::FindSound(const TPString8 &a_rName)
{
    TINT iSound = -1;
    NameMap::Iterator it = m_oNameMap.Find(a_rName);
    NameMap::Iterator oEnd = m_oNameMap.End();
    if (it != oEnd)
        iSound = it->m_Second;
    return iSound;
}

TFLOAT ASoundManager::GetSoundLength(TINT a_iSound)
{
    TFLOAT fLength = 0.0f;
    if (a_iSound != -1) {
        ASoundDef *pSounds = m_oSounds.m_aSounds;
        ASoundDef *pSound = &pSounds[a_iSound];
        if (pSound->m_uiFlags & 8) {
            ASoundSample &rSample = pSound->m_oSamples[0];
            fLength = rSample.m_pBank->GetLength(rSample.m_iIndex);
        } else {
            for (TINT i = 0; i < pSound->m_oSamples.Size(); i++) {
                ASoundSample &rSample = pSound->m_oSamples.At(i);
                fLength += rSample.m_pBank->GetLength(rSample.m_iIndex);
            }
        }
    }
    return fLength;
}

void ASoundManager::FreeRuntimeSound(TINT a_iSound, TINT a_iVoice)
{
    if ((TUINT)(a_iSound - 0x293) <= 0x1F) {
        if (a_iVoice != -1) {
            ASoundVoice *pVoices = m_oVoices.m_aVoices;
            pVoices[a_iVoice].Reset();
        }
        m_oFreeSounds.Push(a_iSound);
        ASoundDef *pSounds = m_oSounds.m_aSounds;
        pSounds[a_iSound].m_oSamples.Clear();
    }
}

// Plays front-end sound a_iSound at full volume.
// The original's .rodata has five more functions' constants here (1, 0; 0,
// the int-to-float double; the double, 0, 1; 0; 0, the double): functions
// the linker stripped.
static TSTRIPPED TFLOAT ASoundManager_StrippedFlag(TBOOL a_bFlag)
{
    return a_bFlag ? 1.0f : 0.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedToFloat(TINT a_iValue)
{
    if (a_iValue < 0)
        return 0.0f;
    return (TFLOAT)a_iValue;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedToFloatOrOne(TINT a_iValue)
{
    TFLOAT fValue = (TFLOAT)a_iValue;
    if (fValue > 0.0f)
        return fValue;
    return 1.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero()
{
    return 0.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedToFloat2(TINT a_iValue)
{
    if (a_iValue < 0)
        return 0.0f;
    return (TFLOAT)a_iValue;
}

TINT ASoundManager::PlayCue(TINT a_iSound)
{
    return PlayCueEx(a_iSound, 1.0f, 0, 0.0f, -1, -2, -1);
}

TINT ASoundManager::PlayCueEx(TINT a_iSound, TSoundExtra a_oExtra)
{
    return PlayCueEx(a_iSound, 0, a_oExtra, 1.0f, 0.0f);
}

TINT ASoundManager::PlayCueEx(TINT a_iSound, TINT a_i0, TSoundExtra a_oExtra, TFLOAT a_fVolume, TFLOAT a_fPitch)
{
    return PlayCueEx(a_iSound, a_fVolume, a_i0, a_fPitch, a_oExtra.m_i1, a_oExtra.m_i2, a_oExtra.m_i3);
}

TINT ASoundManager::PlayCueEx(TINT a_iSound, TFLOAT a_fVolume, TINT a_i0, TFLOAT a_fPitch, TINT a_i1, TINT a_i2, TINT a_i3)
{
    TINT iVoice = -1;
    if (a_iSound != -1) {
        ASoundDef *pSounds = m_oSounds.m_aSounds;
        ASoundDef *pSound = &pSounds[a_iSound];
        if (pSound->m_oSamples.Size() != 0) {
            iVoice = GetFreeCue();
            if (iVoice == -1)
                return -1;
            ASoundVoice *pVoices = m_oVoices.m_aVoices;
            ASoundVoice *pVoice = &pVoices[iVoice];
            pVoice->m_iNextStream = a_i1;
            pVoice->m_iSample = a_i2;
            pVoice->m_iStream = a_i3;
            pVoice->m_fStartTime = GetDelta();
            m_aGroups[pSound->m_iGroup].m_oVoices.PushBack(pVoice);
            TUINT32 uiFlags = pSound->m_uiFlags;
            if (a_i0 == 1) {
                uiFlags |= 1;
                pVoice->m_fPausedTime = GetDelta();
            }
            if (a_fVolume > 1.0f)
                a_fVolume = 1.0f;
            pVoice->m_fVolume = a_fVolume;
            pVoice->m_pSound = pSound;
            pVoice->m_fPitch = 1.0f;
            TINT iCount = pSound->m_oTrackSizes.Size();
            pVoice->m_oLoops = pSound->m_oLoops;
            pVoice->m_oTracks = pSound->m_oTracks;
            TINT iStart = 0;
            for (TINT i = 0; i < iCount; i++) {
                TINT iEnd = iStart + pSound->m_oTrackSizes.m_aItems[i];
                if (pSound->m_oTrackBits.GetBit(i))
                    uiFlags |= 2;
                else
                    uiFlags &= ~2;
                CreatePlaySoundEvent(pVoice, i, iStart, iEnd, uiFlags, a_fPitch, 1);
                iStart += pSound->m_oTrackSizes.m_aItems[i];
            }
            pVoice->m_iInUse = 1;
        }
    }
    return iVoice;
}

// Plays sound a_iSound at a position at full volume (the last argument
// goes to PlayCue3DEx's distance).
// A stripped function's constants (1, 0) sit here in the original's .rodata.
static TSTRIPPED TFLOAT ASoundManager_StrippedFlag2(TBOOL a_bFlag)
{
    return a_bFlag ? 1.0f : 0.0f;
}

TINT ASoundManager::PlayCue3D(TINT a_iSound, const TVector3 &a_rcPosition, TFLOAT a_fVolume)
{
    return PlayCue3DEx(a_iSound, (const TVector4 &)a_rcPosition, 1.0f, 0, 0.0f, a_fVolume);
}

TINT ASoundManager::PlayCue3DEx(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fUnk1, TINT a_iUnk, TFLOAT a_fUnk2, TFLOAT a_fDistanceSq)
{
    AFreeCamera *pCamera = ACameraManager::ms_pSingleton->GetCurrentCamera();
    if (a_fDistanceSq != -1.0f && a_fDistanceSq < TVector4::DistanceSq(pCamera->GetMatrix().GetTranslation(), a_rcPosition))
        return -1;
    TINT iVoice = PlayCueEx(a_iSound, a_fUnk1, a_iUnk, a_fUnk2, -1, -2, -1);
    if (iVoice == -1)
        return -1;
    ASoundDef *pSounds = m_oSounds.m_aSounds;
    if (!(pSounds[a_iSound].m_uiFlags & 4))
        return iVoice;
    SetCuePosition(iVoice, a_rcPosition, a_fUnk2);
    return iVoice;
}

void ASoundManager::SetCueCallback(TINT a_iSound, TINT a_iFlag, void (*a_pCallback)(void *, TINT, void *), void *a_pData)
{
    if (a_iSound == -1)
        return;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iSound];
    if (pVoice->m_fStartTime <= 0.0f)
        return;
    if (!m_oCallbackPool.HasFreeObjects())
        return;
    ASoundCallback *pCallback = m_oCallbackPool.New<ASoundCallback>();
    pCallback->m_pfnCallback = a_pCallback;
    pCallback->m_pData = a_pData;
    T2DList<ASoundCallback> *pLists = pVoice->m_aCallbacks;
    pLists[a_iFlag].PushBack(pCallback);
}

void ASoundManager::StopCue(TINT a_iSound)
{
    StopCue(a_iSound, 0.0f);
}

void ASoundManager::StopCue(TINT a_iSound, TFLOAT a_fTime)
{
    if (a_iSound == -1)
        return;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iSound];
    if (pVoice->m_fStartTime <= 0.0f)
        return;
    if (pVoice->m_oParts.Size() == 0 && a_fTime == 0.0f) {
        pVoice->Reset();
        return;
    }
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        if (it->m_iChannel != -1) {
            if (pVoice->m_pSound->m_uiFlags & 0x10)
                CancelCueEvents(pVoice, 1);
            else
                CancelCueEvents(pVoice, 0);
            CreateSoundEvent(2, a_fTime, pVoice, it->m_pSample, it, 0, -1);
        }
    }
}

void ASoundManager::StopAllCues()
{
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    for (TINT i = 0; i < 128; i++) {
        ASoundVoice *pVoice = &pVoices[i];
        if (pVoice->m_fStartTime <= 0.0f)
            continue;
        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
            if (it->m_iChannel != -1)
                fn_7F2D8F24(it->m_iChannel);
            it->m_pSample->m_pBank->Release(it->m_pSample->m_iIndex);
        }
        pVoice->Reset();
    }
}

void ASoundManager::SetCueVolume(TINT a_iSound, TFLOAT a_fVolume)
{
    SetCueVolume(a_iSound, a_fVolume, 0.0f);
}

void ASoundManager::SetCueVolume(TINT a_iSound, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    if (a_iSound == -1)
        return;
    a_fVolume = TMath::Max(0.0f, a_fVolume);
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iSound];
    ASoundDef *pSound = pVoice->m_pSound;
    if (pVoice->m_fStartTime <= 0.0f)
        return;
    if (a_fVolume > 1.0f)
        a_fVolume = 1.0f;
    pVoice->m_fVolume = a_fVolume;
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        TFLOAT fVolume = it->m_pSample->m_fVolume * m_aGroups[pSound->m_iGroup].m_fVolume;
        if (it->m_iChannel != -1)
            CreateSoundEvent(3, a_fTime, pVoice, it->m_pSample, fVolume, it, 0, -1);
        else
            it->m_fVolume = fVolume;
        if (pSound->m_uiFlags & 0x10)
            SetCommandValues(pVoice, 1, fVolume);
    }
}

void ASoundManager::SetCategoryVolume(const TPString8 &a_rName, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    TINT iGroup;
    NameMap::Iterator it = m_oGroupMap.Find(a_rName);
    if (it == m_oGroupMap.End()) {
        iGroup = m_oGroupMap.GetNumElements();
        m_oGroupMap.Insert(a_rName, iGroup);
    } else {
        iGroup = it->m_Second;
    }
    SetCategoryVolume(iGroup, a_fVolume, a_fTime);
}

void ASoundManager::SetCategoryVolume(TINT a_iGroup, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    if (a_iGroup == -1)
        return;
    ASoundGroup *pGroup = &m_aGroups[a_iGroup];
    pGroup->m_fSavedVolume = pGroup->m_fVolume;
    pGroup->m_fVolume = a_fVolume;
    T2DList<ASoundVoice> &rVoices = pGroup->m_oVoices;
    for (T2DList<ASoundVoice>::Iterator it = rVoices.Begin(); it != rVoices.End(); ++it) {
        ASoundVoice *pVoices = m_oVoices.m_aVoices;
        SetCueVolume(it - pVoices, 1.0f, a_fTime);
    }
}

// Four stripped functions' constants (0; 0, 2, 3; 0, 2, 1, 3; 0) sit here in
// the original's .rodata.
static TSTRIPPED TFLOAT ASoundManager_StrippedZero2()
{
    return 0.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedScale(TINT a_iIndex)
{
    if (a_iIndex < 0)
        return 0.0f;
    if (a_iIndex == 1)
        return 2.0f;
    return 3.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedScale2(TINT a_iIndex)
{
    if (a_iIndex < 0)
        return 0.0f;
    if (a_iIndex == 1)
        return 2.0f;
    if (a_iIndex == 2)
        return 1.0f;
    return 3.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero3()
{
    return 0.0f;
}

TFLOAT ASoundManager::GetCategoryVolume(const TPString8 &a_rName)
{
    TFLOAT fVolume = 0.0f;
    NameMap::Iterator it = m_oGroupMap.Find(a_rName);
    NameMap::Iterator oEnd = m_oGroupMap.End();
    if (it != oEnd) {
        fVolume = m_aGroups[it->m_Second].m_fVolume;
    }
    return fVolume;
}

void ASoundManager::SetCuePitch(TINT a_iSound, TFLOAT a_fPitch)
{
    SetCuePitch(a_iSound, a_fPitch, 0.0f);
}

void ASoundManager::SetCuePitch(TINT a_iSound, TFLOAT a_fPitch, TFLOAT a_fTime)
{
    if (a_iSound == -1)
        return;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iSound];
    if (pVoice->m_fStartTime <= 0.0f)
        return;
    if (pVoice->m_fPitch == a_fPitch)
        return;
    pVoice->m_fPitch = a_fPitch;
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        if (it->m_iChannel != -1)
            CreateSoundEvent(4, a_fTime, pVoice, it->m_pSample, 1.0f, it, 0, -1);
        else
            it->m_iFrequency = it->m_pSample->m_iFrequency * a_fPitch;
    }
}

TFLOAT ASoundManager::GetCuePitch(TINT a_iId)
{
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iId];
    TFLOAT fPitch = 1.0f;
    if (a_iId == -1)
        return fPitch;
    if (pVoice->m_fStartTime <= 0.0f)
        return fPitch;
    return pVoice->m_fPitch;
}

// Two stripped functions' constants (1, 0; 0) sit here in the original.
static TSTRIPPED TFLOAT ASoundManager_StrippedFlag3(TBOOL a_bFlag)
{
    return a_bFlag ? 1.0f : 0.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero4()
{
    return 0.0f;
}

void ASoundManager::SetCuePosition(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fTime)
{
    if (a_iSound == -1)
        return;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iSound];
    if (pVoice->m_fStartTime <= 0.0f)
        return;
    pVoice->m_vPosition = a_rcPosition;
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        if (it->m_iChannel != -1) {
            TVector3 vPosition(a_rcPosition.x, a_rcPosition.y, -a_rcPosition.z);
            CreateSoundEvent(6, a_fTime, pVoice, it->m_pSample, vPosition, it, 0, -1);
        }
    }
}

// Two stripped functions' 0.0f constants sit here in the original.
static TSTRIPPED TFLOAT ASoundManager_StrippedZero5()
{
    return 0.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero6()
{
    return 0.0f;
}

void ASoundManager::FadeOutCue(TINT a_iVoice, TFLOAT a_fDuration, TBOOL a_bStop, TFLOAT a_fRate)
{
    if (a_iVoice == -1)
        return;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_iFadedOut == 1)
        CancelCueEvents(pVoice, 3);
    pVoice->m_iFadingOut = 1;
    pVoice->m_iFadedOut = 0;
    if (pVoice->m_fStartTime <= 0.0f)
        return;
    TINT iSteps = a_fDuration * a_fRate;
    for (TINT i = 1; i <= iSteps; i++) {
        TFLOAT fVolume = pVoice->m_fVolume * (1.0f - (TFLOAT)i / (TFLOAT)iSteps);
        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
            ASoundVoicePart *pPart = it;
            TFLOAT fTime = (TFLOAT)i * (a_fDuration / (TFLOAT)iSteps);
            ASoundGroup *pGroup = &m_aGroups[pVoice->m_pSound->m_iGroup];
            fVolume *= pPart->m_pSample->m_fVolume;
            fVolume *= pGroup->m_fVolume;
            if (pPart->m_iChannel != -1)
                CreateSoundEvent(3, fTime, pVoice, pPart->m_pSample, fVolume, pPart, 0, -1);
        }
    }
    if (a_bStop == TTRUE)
        StopCue(a_iVoice, a_fDuration + 1.0f);
}

// A stripped function's int-to-float double sits here in the original.
static TSTRIPPED TFLOAT ASoundManager_StrippedToFloat3(TINT a_iValue)
{
    return (TFLOAT)a_iValue;
}

void ASoundManager::SetMuted(TBOOL a_bOn)
{
    m_iMuted = a_bOn;
    if (a_bOn == 0) {
        for (TINT i = 0; i < 128; i++)
            SetCueVolume(i, 1.0f);
    }
}

void ASoundManager::PauseCue(TINT a_iVoice, TINT a_bPause)
{
    if (a_iVoice == -1)
        return;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_fStartTime <= 0.0f)
        return;
    ASoundDef *pSound = pVoice->m_pSound;
    if (a_bPause == TTRUE) {
        if (pVoice->m_fPausedTime >= 0.0f)
            return;
        pVoice->m_fPausedTime = GetDelta();
        if (pVoice->m_oBuffer.IsLinked() == TTRUE)
            pVoice->m_oBuffer.Remove();
        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
            ASoundVoicePart *pPart = it;
            pPart->m_iFlags |= 1;
            fn_7F2D9A88(pPart->m_iChannel, 1);
            if ((pSound->m_uiFlags & 0x10) && pPart->m_iChannel != -1) {
                TINT iHandle = pPart->m_pSample->m_pBank->LoadHandle(pPart->m_pSample->m_iIndex, 0);
                GetVoice(a_iVoice)->m_iStreamPosition = fn_7F2E085C(iHandle);
            }
        }
    } else {
        if (pVoice->m_fPausedTime <= 0.0f)
            return;
        ASoundVoiceBuffer *pBuffer = &pVoice->m_oBuffer;
        TFLOAT fPaused = GetDelta() - pVoice->m_fPausedTime;
        pVoice->m_fPausedTime = -1.0f;
        pVoice->m_fStartTime += fPaused;
        if (!pBuffer->IsLinked() && !pBuffer->m_pCommands->IsEmpty())
            m_oCommandVoices.Push(pBuffer);
        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
            ASoundVoicePart *pPart = it;
            pPart->m_iFlags &= ~1;
            fn_7F2D9A88(pPart->m_iChannel, 0);
        }
    }
}

void ASoundManager::PauseCategory(const TPString8 &a_rName, TINT a_bPause)
{
    NameMap::Iterator it = m_oGroupMap.Find(a_rName);
    if (it != m_oGroupMap.End()) {
        T2DList<ASoundVoice> *pVoices = &m_aGroups[it->m_Second].m_oVoices;
        for (T2DList<ASoundVoice>::Iterator itVoice = pVoices->Begin(); itVoice != pVoices->End(); ++itVoice) {
            ASoundVoice *pAll = m_oVoices.m_aVoices;
            PauseCue(itVoice - pAll, a_bPause);
        }
    }
}

// FMOD: pauses (1) or unpauses (0) a channel.

// Four instructions off: the original loads the group index into r9 and the
// group's word into r0; this gives the reverse (tried a sound local, nested
// tests, declaration orders and casts).
void ASoundManager::PauseAllCues(TINT a_bPause)
{
    if (a_bPause == 1) {
        if (ms_iPauseCount == 0) {
            for (TINT i = 0; i < 128; i++) {
                ASoundVoice *pVoices = m_oVoices.m_aVoices;
                ASoundVoice *pVoice = &pVoices[i];
                if (pVoice->m_pSound && m_aGroups[pVoice->m_pSound->m_iGroup].m_iPausesWithGame == 1) {
                    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it)
                        fn_7F2D9A88(it->m_iChannel, 1);
                }
            }
        }
        ms_iPauseCount++;
    } else if (ms_iPauseCount > 0) {
        if (--ms_iPauseCount == 0) {
            for (TINT i = 0; i < 128; i++) {
                ASoundVoice *pVoices = m_oVoices.m_aVoices;
                ASoundVoice *pVoice = &pVoices[i];
                if (pVoice->m_pSound) {
                    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                        if (!(it->m_iFlags & 1))
                            fn_7F2D9A88(it->m_iChannel, 0);
                    }
                }
            }
            GetDelta();
        }
    }
}

TINT ASoundManager::IsCuePaused(TINT a_iSound)
{
    TINT iResult = 0;
    if (a_iSound != -1) {
        ASoundVoice *pVoices = m_oVoices.m_aVoices;
        ASoundVoice *pVoice = &pVoices[a_iSound];
        if (pVoice->m_pSound != 0)
            iResult = pVoice->m_fPausedTime > 0.0f;
    }
    return iResult;
}

TBOOL ASoundManager::IsPaused()
{
    return ms_iPauseCount > 0;
}

TINT ASoundManager::IsCueActive(TINT a_iSound)
{
    if (a_iSound == -1)
        return 0;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    return pVoices[a_iSound].m_iInUse;
}

void ASoundManager::UpdateSampleFrequencies(ASoundBank *a_pBank)
{
    ASoundDef *pSounds = m_oSounds.m_aSounds;
    for (TINT i = 0; i < 0x293; i++) {
        ASoundDef *pSound = &pSounds[i];
        for (TINT j = 0; j < pSound->m_oSamples.Size(); j++) {
            ASoundSample &rSample = pSound->m_oSamples[j];
            if (a_pBank == rSample.m_pBank)
                rSample.m_iFrequency = rSample.m_fPitch * a_pBank->GetFrequency(rSample.m_iIndex);
        }
    }
}

TBOOL ASoundManager::IsCuePlaying(TINT a_iVoice)
{
    TBOOL bResult = TFALSE;
    if (a_iVoice == -1)
        return TFALSE;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_fPausedTime > 0.0f || !pVoice->m_oBuffer.m_pCommands->IsEmpty()) {
        bResult = TTRUE;
    } else if (pVoice->m_fStartTime > 0.0f && pVoice->m_pSound != TNULL) {
        if (pVoice->m_pSound->m_uiFlags & 0x10) {
            for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                TBOOL bPlaying = fn_7F2DA198(it->m_iChannel);
                if (!(it->m_iFlags & 0x20) || bPlaying == TTRUE) {
                    bResult = TTRUE;
                    break;
                }
            }
        } else {
            for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                if (fn_7F2DA198(it->m_iChannel) == TTRUE) {
                    bResult = TTRUE;
                    break;
                }
            }
        }
    }
    return bResult;
}

ASoundCommand *ASoundManager::CreateSoundEvent(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, ASoundSample *a_pSample,
                                          ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2)
{
    ASoundCommand *pCommand = TNULL;
    if (m_oCommandPool.HasFreeObjects()) {
        pCommand = m_oCommandPool.New<ASoundCommand>();
        pCommand->m_iType = a_iType;
        pCommand->m_pSample = a_pSample;
        pCommand->m_pPart = a_pPart;
        pCommand->m_iUnk10 = a_iUnk1;
        pCommand->m_pVoice = a_pVoice;
        pCommand->m_fEndTime = GetDelta() + a_fTime;
        pCommand->m_iUnk2C = a_iUnk2;
        AddEventToCue(a_pVoice, pCommand);
    }
    return pCommand;
}

ASoundCommand *ASoundManager::CreateSoundEvent(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, ASoundSample *a_pSample,
                                          TFLOAT a_fValue, ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2)
{
    ASoundCommand *pCommand = TNULL;
    if (m_oCommandPool.HasFreeObjects()) {
        pCommand = m_oCommandPool.New<ASoundCommand>();
        pCommand->m_iType = a_iType;
        pCommand->m_pSample = a_pSample;
        pCommand->m_pPart = a_pPart;
        pCommand->m_iUnk10 = a_iUnk1;
        pCommand->m_vValue.x = a_fValue;
        pCommand->m_pVoice = a_pVoice;
        pCommand->m_fEndTime = GetDelta() + a_fTime;
        pCommand->m_iUnk2C = a_iUnk2;
        AddEventToCue(a_pVoice, pCommand);
    }
    return pCommand;
}

ASoundCommand *ASoundManager::CreateSoundEvent(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, ASoundSample *a_pSample,
                                          const TVector3 &a_rcPosition, ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2)
{
    ASoundCommand *pCommand = TNULL;
    if (m_oCommandPool.HasFreeObjects()) {
        pCommand = m_oCommandPool.New<ASoundCommand>();
        pCommand->m_iType = a_iType;
        pCommand->m_pSample = a_pSample;
        pCommand->m_pPart = a_pPart;
        pCommand->m_iUnk10 = a_iUnk1;
        pCommand->m_pVoice = a_pVoice;
        pCommand->m_vValue.x = a_rcPosition.x;
        pCommand->m_vValue.y = a_rcPosition.y;
        pCommand->m_vValue.z = a_rcPosition.z;
        pCommand->m_fEndTime = GetDelta() + a_fTime;
        pCommand->m_iUnk2C = a_iUnk2;
        AddEventToCue(a_pVoice, pCommand);
    }
    return pCommand;
}

void ASoundManager::AddEventToCue(ASoundVoice *a_pVoice, ASoundCommand *a_pCommand)
{
    ASoundCommand *pFirst = TNULL;
    if (!a_pVoice->m_oBuffer.m_pCommands->IsEmpty())
        pFirst = a_pVoice->m_oBuffer.m_pCommands->Front();
    a_pVoice->m_oBuffer.m_pCommands->Push(a_pCommand);
    if (pFirst != a_pVoice->m_oBuffer.m_pCommands->Front()) {
        if (a_pVoice->m_oBuffer.IsLinked() == TTRUE)
            a_pVoice->m_oBuffer.Remove();
        m_oCommandVoices.Push(&a_pVoice->m_oBuffer);
    }
}

// Starts a stream once FMOD has opened it (OpenBarnyard's UpdateStreamCue),
// on channel a_iChannel (-1: the voice's reserved channel, any free one, or
// one taken from another voice). Then queues the next sample of each of the
// sound's tracks that loops. Returns 0 while the stream is still opening.
// A stripped function's 0.0f, then the names of FMOD 3's error codes (in
// FMOD_ERRORS order) from a stripped error-name function.
static TSTRIPPED TFLOAT ASoundManager_StrippedZero7()
{
    return 0.0f;
}

static TSTRIPPED const TCHAR *ASoundManager_FMODErrorName(TINT a_iError)
{
    switch (a_iError) {
    case 0:
        return "FMOD_ERR_NONE";
    case 1:
        return "FMOD_ERR_BUSY";
    case 2:
        return "FMOD_ERR_UNINITIALIZED";
    case 3:
        return "FMOD_ERR_INIT";
    case 4:
        return "FMOD_ERR_ALLOCATED";
    case 5:
        return "FMOD_ERR_PLAY";
    case 6:
        return "FMOD_ERR_OUTPUT_FORMAT";
    case 7:
        return "FMOD_ERR_COOPERATIVELEVEL";
    case 8:
        return "FMOD_ERR_CREATEBUFFER";
    case 9:
        return "FMOD_ERR_FILE_NOTFOUND";
    case 10:
        return "FMOD_ERR_FILE_FORMAT";
    case 11:
        return "FMOD_ERR_FILE_BAD";
    case 12:
        return "FMOD_ERR_MEMORY";
    case 13:
        return "FMOD_ERR_VERSION";
    case 14:
        return "FMOD_ERR_INVALID_PARAM";
    case 15:
        return "FMOD_ERR_NO_EAX";
    case 16:
        return "FMOD_ERR_CHANNEL_ALLOC";
    case 17:
        return "FMOD_ERR_RECORD";
    case 18:
        return "FMOD_ERR_MEDIAPLAYER";
    case 19:
        return "FMOD_ERR_CDDEVICE";
    default:
        return "Unknown FMOD Error";
    }
}

TINT ASoundManager::UpdateStreamCue(ASoundStream *a_pStream, TINT a_iChannel)
{
    ASoundVoice *pVoice = a_pStream->m_pVoice;
    TINT iResult = 1;
    ASoundDef *pSound = pVoice->m_pSound;
    if (pSound) {
        ASoundVoicePart *pPart = a_pStream->m_pPart;
        TINT iStream = pPart->m_pSample->m_pBank->LoadHandle(pPart->m_pSample->m_iIndex, 0);
        if (!(pSound->m_uiFlags & 0x40)) {
            fn_7F2E0560(iStream);
            fn_7F2E0538(iStream, pPart->m_pSample->m_pBank->GetIndex(pPart->m_pSample->m_iIndex));
            pSound->m_uiFlags |= 0x40;
        }
        TINT iState = fn_7F2E0AE0(iStream);
        TLoadingCallback::ms_pInstance->RunCallback();
        if (iState == -1) {
            pSound->m_uiFlags &= ~0x40;
            pVoice->Reset();
        } else if (iState == -2) {
            iResult = 0;
        } else if (iState == -3) {
            pSound->m_uiFlags &= ~0x40;
            pVoice->Reset();
        } else if (iState == 0) {
            pSound->m_uiFlags &= ~0x40;
            if (a_iChannel == -1) {
                if (pVoice->m_iStream != -1) {
                    if (fn_7F2DA198(pVoice->m_iStream) && !fn_7F2D8F24(pVoice->m_iStream))
                        fn_7F2D7A48();
                    pPart->m_iChannel = fn_7F2DF9A0(pVoice->m_iStream, iStream, TNULL, TTRUE);
                    if (pPart->m_iChannel != -1)
                        pPart->m_iChannel = pVoice->m_iStream;
                    else
                        fn_7F2D7A48();
                } else {
                    pPart->m_iChannel = fn_7F2DF9A0(-1, iStream, TNULL, TTRUE);
                }
                if (pPart->m_iChannel == -1)
                    pPart->m_iChannel = fn_7F2DF9A0(FreeChannel(), iStream, TNULL, TTRUE);
            } else {
                pPart->m_iChannel = fn_7F2DF9A0(a_iChannel, iStream, TNULL, TTRUE);
            }
            if (pPart->m_iChannel != -1) {
                fn_7F2D9C20(pPart->m_iChannel, 0xFF);
                pPart->m_iFlags |= 0x20;
                pSound->m_uiFlags |= 0x20;
                TUINT uiFlags = pPart->m_iFlags;
                TINT iVolume;
                if (m_iMuted == 1)
                    iVolume = 0;
                else
                    iVolume = pPart->m_fVolume * 255.0f;
                fn_7F2D91B4(pPart->m_iChannel, iVolume);
                fn_7F2D9040(pPart->m_iChannel, pPart->m_iFrequency);
                fn_7F2D9C20(pPart->m_iChannel, 0xFF);
                TUINT uiMode = (uiFlags & 2) ? 2 : 1;
                if (!(uiFlags & 4))
                    uiMode |= 0x2000;
                fn_7F2E0980(iStream, uiMode);
                if (uiFlags & 4) {
                    TVector3 vPosition;
                    ToFMODVector(vPosition, pVoice->m_vPosition);
                    fn_7F2DA224(pPart->m_iChannel, pSound->m_fMinDistance, 10000.0f);
                    fn_7F2D7DC0(pPart->m_iChannel, &vPosition.x, TNULL);
                }
                if (pPart->m_iFlags & 1) {
                    if (pVoice->m_oBuffer.IsLinked() == TTRUE)
                        pVoice->m_oBuffer.Remove();
                } else {
                    TINT iPaused = fn_7F2D9A88(pPart->m_iChannel, 0);
                    if (pPart->m_iChannel == pVoice->m_iStream && iPaused == 0)
                        fn_7F2D7A48();
                }
                if (pVoice->m_iNextStream != -1) {
                    pVoice->m_iNextStream = -1;
                    pVoice->m_iSample = -2;
                }
                pVoice->m_iStream = -1;
                for (T2DList<ASoundCallback>::Iterator it = pVoice->m_aCallbacks[0].Begin(); it != pVoice->m_aCallbacks[0].End(); ++it)
                    it->m_pfnCallback(TNULL, pVoice - m_oVoices.m_aVoices, it->m_pData);
                for (TINT i = 0; i < pSound->m_oTrackSizes.Size(); i++) {
                    TINT *aLoops = pVoice->m_oLoops.m_aItems;
                    if (aLoops[i] == -1) {
                        TINT *aCounts = pSound->m_oTrackSizes.m_aItems;
                        TINT iStart = 0;
                        for (TINT j = 0; j < i; j++)
                            iStart += aCounts[j];
                        TINT iEnd = iStart + aCounts[i];
                        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                            if (!fn_7F2DA198(it->m_iChannel)) {
                                ASoundVoicePart *pDone = it;
                                T2DList<ASoundVoicePart>::Iterator itErase(pDone);
                                it = pVoice->m_oParts.Erase(itErase);
                                m_oPartPool.Delete(pDone);
                            }
                        }
                        CreatePlaySoundEvent(pVoice, i, iStart, iEnd, 0x10, 0.1f, 0);
                    } else if (aLoops[i] > 0) {
                        aLoops[i]--;
                        TINT *aCounts = pSound->m_oTrackSizes.m_aItems;
                        TINT iStart = 0;
                        for (TINT j = 0; j < i; j++)
                            iStart += aCounts[j];
                        CreatePlaySoundEvent(pVoice, i, iStart, iStart + aCounts[i], 0x10, -1.0f, 0);
                    }
                }
            }
        }
    }
    return iResult;
}

TINT ASoundManager::FreeChannel()
{
    TINT iChannel = -1;
    ASoundVoice *pBest = TNULL;
    TINT iBestPriority = g_iMaxInt;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    for (TINT i = 0; i < 128; i++) {
        for (T2DList<ASoundVoicePart>::Iterator it = pVoices[i].m_oParts.Begin(); it != pVoices[i].m_oParts.End(); ++it) {
            if (it->m_iChannel != -1 && pVoices[i].m_fStartTime > 0.0f) {
                TINT iPriority = fn_7F2D9CFC(it->m_iChannel);
                if (iPriority <= iBestPriority) {
                    iBestPriority = iPriority;
                    pBest = &pVoices[i];
                    iChannel = it->m_iChannel;
                }
            }
        }
    }
    if (pBest->m_oParts.Size() == 0) {
        pBest->Reset();
    } else {
        for (T2DList<ASoundVoicePart>::Iterator it = pBest->m_oParts.Begin(); it != pBest->m_oParts.End(); ++it) {
            if (it->m_iChannel != -1) {
                if (pBest->m_pSound->m_uiFlags & 0x10)
                    CancelCueEvents(pBest, 1);
                else
                    CancelCueEvents(pBest, 0);
                CancelCueEvents(pBest, 2);
                CancelCueEvents(pBest, 3);
                CancelCueEvents(pBest, 4);
                CancelCueEvents(pBest, 6);
                CancelCueEvents(pBest, 7);
                StopPart(pBest, it);
            }
        }
    }
    return iChannel;
}

// Not matching yet: the original's loop enters at the wrap-around test and
// walks a pointer to the voices' start times.
// Finds the next voice after the last one found (wrapping at 128) whose
// start time (0x14) is not positive and for which IsCueActive isn't 1; -1
// if none. The found case jumps past the -1: only then is the `i == iLast`
// test the loop's own exit, which GCC moves to the bottom of the loop.
TINT ASoundManager::GetFreeCue()
{
    TINT iLast = m_iLastVoice;
    TINT i;
    for (i = iLast + 1;; i++) {
        if (i == 128)
            i = 0;
        if (i == iLast)
            break;
        if (m_oVoices.m_aVoices[i].m_fStartTime <= 0.0f && IsCueActive(i) != 1)
            goto found;
    }
    i = -1;
found:
    if (i != -1)
        m_iLastVoice = i;
    return i;
}

// Not matching yet (303 of 304 instructions): the original passes the
// clamped priority through `clrlwi` (a byte conversion this lacks) and keeps
// the part in r31 and the sample handle in r30 (here the other way round).
void ASoundManager::EventHandler_PlayAudio(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    ASoundDef *pSound = pVoice->m_pSound;
    if (pSound && m_oPartPool.HasFreeObjects()) {
        ASoundVoicePart *pPart = m_oPartPool.New<ASoundVoicePart>();
        pVoice->m_iNumPlaying++;
        pVoice->m_oParts.PushBack(pPart);
        pPart->m_pSample = a_pCommand->m_pSample;
        pPart->m_fVolume = a_pCommand->m_vValue.x * pVoice->m_fVolume;
        TMath::Clip(pPart->m_fVolume, 0.0f, 1.0f);
        ASoundSample *pSample = pPart->m_pSample;
        pPart->m_iFlags = a_pCommand->m_iUnk10;
        pPart->m_iFrequency = pSample->m_iFrequency * a_pCommand->m_vValue.y;
        TINT iHandle = pSample->m_pBank->GetRawHandle(pSample->m_iIndex);
        fn_7F2DBDB4(iHandle, (pPart->m_iFlags & 2) ? 2 : 1);
        TINT iChannel = fn_7F2D8D10(-1, iHandle, TNULL, TTRUE);
        pPart->m_iChannel = iChannel;
        if (iChannel != -1) {
            TINT iVolume;
            if (m_iMuted == 1)
                iVolume = 0;
            else
                iVolume = pPart->m_fVolume * 255.0f;
            fn_7F2D91B4(pPart->m_iChannel, iVolume);
            fn_7F2D9040(pPart->m_iChannel, pPart->m_iFrequency);
            TUINT8 uiPriority = pSound->m_ui8Priority > 128 ? 128 : pSound->m_ui8Priority;
            fn_7F2D9C20(pPart->m_iChannel, uiPriority);
            if (pPart->m_iFlags & 4) {
                TVector3 vPosition;
                ToFMODVector(vPosition, pVoice->m_vPosition);
                fn_7F2DA224(pPart->m_iChannel, pSound->m_fMinDistance, 10000.0f);
                fn_7F2D7DC0(pPart->m_iChannel, &vPosition.x, TNULL);
            }
            if (pPart->m_iFlags & 1) {
                if (pVoice->m_oBuffer.IsLinked() == TTRUE)
                    pVoice->m_oBuffer.Remove();
            } else {
                fn_7F2D9A88(pPart->m_iChannel, TFALSE);
            }
            for (T2DList<ASoundCallback>::Iterator it = pVoice->m_aCallbacks[0].Begin(); it != pVoice->m_aCallbacks[0].End(); ++it)
                it->m_pfnCallback(TNULL, pVoice - m_oVoices.m_aVoices, it->m_pData);
            if (a_pCommand->m_iUnk2C != -1) {
                TINT *pLoops = pVoice->m_oLoops.m_aItems;
                TINT iLoops = pLoops[a_pCommand->m_iUnk2C];
                if (iLoops == -1) {
                    TINT iFirst = 0;
                    for (TINT i = 0; a_pCommand->m_iUnk2C > i; i++)
                        iFirst += pSound->m_oTrackSizes.m_aItems[i];
                    TINT iEnd = iFirst + pSound->m_oTrackSizes.m_aItems[a_pCommand->m_iUnk2C];
                    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                        if (!fn_7F2DA198(it->m_iChannel)) {
                            ASoundVoicePart *pDone = it;
                            T2DList<ASoundVoicePart>::Iterator itErase(pDone);
                            it = pVoice->m_oParts.Erase(itErase);
                            m_oPartPool.Delete(pDone);
                        }
                    }
                    CreatePlaySoundEvent(pVoice, a_pCommand->m_iUnk2C, iFirst, iEnd, a_pCommand->m_iUnk10, 0.1f, 0);
                } else if (iLoops > 0) {
                    pLoops[a_pCommand->m_iUnk2C] = iLoops - 1;
                    TINT iFirst = 0;
                    for (TINT i = 0; a_pCommand->m_iUnk2C > i; i++)
                        iFirst += pSound->m_oTrackSizes.m_aItems[i];
                    CreatePlaySoundEvent(pVoice, a_pCommand->m_iUnk2C, iFirst, iFirst + pSound->m_oTrackSizes.m_aItems[a_pCommand->m_iUnk2C], a_pCommand->m_iUnk10, -1.0f, 0);
                }
            }
        } else {
            pVoice->Reset();
        }
    }
}

// Starts a streamed part of the command's voice: the stream is opened later
// (OpenBarnyard's EventHandler_PlayStream).
void ASoundManager::EventHandler_PlayStream(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    if (pVoice->m_pSound && m_oPartPool.HasFreeObjects()) {
        ASoundVoicePart *pPart = m_oPartPool.New<ASoundVoicePart>();
        pVoice->m_iNumPlaying++;
        pVoice->m_oParts.PushBack(pPart);
        pPart->m_pSample = a_pCommand->m_pSample;
        pPart->m_fVolume = a_pCommand->m_vValue.x * pVoice->m_fVolume;
        TMath::Clip(pPart->m_fVolume, 0.0f, 1.0f);
        pPart->m_iFrequency = pPart->m_pSample->m_iFrequency;
        pPart->m_iFlags = a_pCommand->m_iUnk10 & ~0x20;
        if (m_oStreamPool.HasFreeObjects()) {
            ASoundStream *pStream = m_oStreamPool.New<ASoundStream>();
            pPart->m_iChannel = -1;
            pStream->m_pPart = pPart;
            pStream->m_pVoice = pVoice;
            m_oStreams.PushBack(pStream);
        }
    }
}

void ASoundManager::EventHandler_StopAudio(ASoundCommand *a_pCommand)
{
    StopPart(a_pCommand->m_pVoice, a_pCommand->m_pPart);
}

void ASoundManager::StopPart(ASoundVoice *a_pVoice, ASoundVoicePart *a_pPart)
{
    if (a_pVoice->m_pSound == TNULL)
        return;
    fn_7F2D8F24(a_pPart->m_iChannel);
    a_pPart->m_pSample->m_pBank->Release(a_pPart->m_pSample->m_iIndex);
    a_pVoice->m_iNumPlaying--;
    a_pPart->Remove();
    m_oPartPool.Delete(a_pPart);
}

void ASoundManager::EventHandler_Volume(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    if (pVoice->m_pSound == TNULL)
        return;
    ASoundVoicePart *pPart = a_pCommand->m_pPart;
    pPart->m_fVolume = a_pCommand->m_vValue.x * pVoice->m_fVolume;
    TMath::Clip(pPart->m_fVolume, 0.0f, 1.0f);
    TINT iVolume;
    if (m_iMuted == 1)
        iVolume = 0;
    else
        iVolume = pPart->m_fVolume * 255.0f;
    if (pVoice->m_iFadedOut == 1 && a_pCommand->m_vValue.x == pPart->m_fVolume) {
        pVoice->m_iFadedOut = 0;
        pVoice->m_iFadingOut = 0;
    } else if (pVoice->m_iFadingOut == 1 && pPart->m_fVolume == 0.0f) {
        pVoice->m_iFadingOut = 0;
        pVoice->m_iFadedOut = 0;
    }
    fn_7F2D91B4(pPart->m_iChannel, iVolume);
}

void ASoundManager::EventHandler_Frequency(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    if (pVoice->m_pSound == TNULL)
        return;
    ASoundVoicePart *pPart = a_pCommand->m_pPart;
    pPart->m_iFrequency = a_pCommand->m_pSample->m_iFrequency * a_pCommand->m_vValue.x * pVoice->m_fPitch;
    fn_7F2D9040(pPart->m_iChannel, pPart->m_iFrequency);
}

void ASoundManager::EventHandler_Position(ASoundCommand *a_pCommand)
{
    if (a_pCommand->m_pVoice->m_pSound == TNULL)
        return;
    fn_7F2D7DC0(a_pCommand->m_pPart->m_iChannel, &a_pCommand->m_vValue.x, TNULL);
}

// Sets FMOD up with its buffers. The result goes through a local (as with
// FMOD's other calls): with a plain `if (...) { ...; return TTRUE; } return
// TFALSE;` the scheduler puts the TFALSE block first.
TBOOL ASoundManager::InitialiseFMOD()
{
    m_iAuxMemorySize = 0x300000;
    m_iAuxMemory = fn_80028688(m_iAuxMemorySize);
    fn_7F2DA7A0(m_iAuxMemory, m_iAuxMemorySize);
    m_iSoundBufferSize = 0xBE000;
    m_pSoundBuffer = TMalloc(m_iSoundBufferSize, TNULL, TNULL, -1);
    fn_7F2D4C64(m_pSoundBuffer, m_iSoundBufferSize, 0, 0, 0);
    TINT iInit = fn_7F2D6EB0(0x7D1C, 0, 0);
    TBOOL bResult = TFALSE;
    if (iInit != 0) {
        fn_7F2DA7D8();
        fn_7F2E0BFC(0x5DC);
        fn_7F2D7CA4(1.0f);
        fn_7F2D7D34(1.0f);
        fn_7F2D7C44(1.0f);
        bResult = TTRUE;
    }
    return bResult;
}

// Sets the music mode (2 is the menu music).
void ASoundManager::SetSpeakerMode(TINT a_iMode)
{
    m_iMusicMode = a_iMode;
    fn_7F2D7938(a_iMode);
    g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings.SetSpeakerMode(a_iMode);
    if (a_iMode == 2)
        fn_8001A088(0);
    else
        fn_8001A088(1);
}

void ASoundManager::ShutdownFMOD()
{
    fn_7F2D75BC();
    TFree(m_pSoundBuffer);
    fn_800286F0(0);
}

ASoundCommand::ASoundCommand()
    : m_iType(0), m_fEndTime(0.0f), m_iUnk10(0), m_pVoice(TNULL), m_pSample(TNULL), m_pPart(TNULL), m_iUnk2C(-1)
{
}

ASoundCommand::~ASoundCommand()
{
}

ASoundVoice::ASoundVoice()
    : m_iInUse(0), m_iFadedOut(0), m_iFadingOut(0), m_fStartTime(-1.0f), m_pSound(TNULL), m_fPausedTime(-1.0f), m_iStreamPosition(-1),
      m_vPosition(TVector4::VEC_ZERO), m_fVolume(1.0f), m_fPitch(1.0f), m_iNumPlaying(0)
{
}

ASoundVoice::~ASoundVoice()
{
}

void ASoundVoice::Reset()
{
    T2DList<ASoundCallback> *pEndCallbacks = &m_aCallbacks[1];
    for (T2DList<ASoundCallback>::Iterator it = pEndCallbacks->Begin(); it != pEndCallbacks->End(); ++it)
        it->m_pfnCallback((void *)1, this - ASoundManager::ms_pSingleton->m_oVoices.m_aVoices, it->m_pData);
    m_iInUse = 0;
    m_fStartTime = -1.0f;
    m_pSound = TNULL;
    m_fPausedTime = -1.0f;
    m_iFadedOut = 0;
    m_iFadingOut = 0;
    for (T2DList<ASoundVoicePart>::Iterator it2 = m_oParts.Begin(); it2 != m_oParts.End(); ++it2)
        it2->m_pSample->m_pBank->Release(it2->m_pSample->m_iIndex);
    m_oBuffer.m_pCommands->DeleteAll(&ASoundManager::ms_pSingleton->m_oCommandPool);
    if (m_oBuffer.IsLinked() == TTRUE)
        m_oBuffer.Remove();
    T2DList<ASoundCallback> *pCallbacks = m_aCallbacks;
    for (TINT i = 0; i < 2; i++)
        pCallbacks[i].DeleteAll(&ASoundManager::ms_pSingleton->m_oCallbackPool);
    m_iNumPlaying = 0;
    m_oParts.DeleteAll(&ASoundManager::ms_pSingleton->m_oPartPool);
    if (IsLinked() == TTRUE)
        Remove();
}

void ASoundManager::CancelCueEvents(ASoundVoice *a_pVoice, TINT a_iType)
{
    T2DList<ASoundCommand>::Iterator it, itEnd;
    it = a_pVoice->m_oBuffer.m_pCommands->Begin();
    itEnd = a_pVoice->m_oBuffer.m_pCommands->End();
    for (T2DList<ASoundCommand>::Iterator itCur = it; itCur != itEnd;) {
        ASoundCommand *pCommand = itCur;
        if (pCommand->m_iType == a_iType) {
            T2DList<ASoundCommand>::Iterator itErase(pCommand);
            itCur = a_pVoice->m_oBuffer.m_pCommands->Erase(itErase);
            m_oCommandPool.Delete(pCommand);
        } else {
            ++itCur;
        }
    }
}

void ASoundManager::SetCommandValues(ASoundVoice *a_pVoice, TINT a_iType, TFLOAT a_fValue)
{
    T2DList<ASoundCommand>::Iterator it, itEnd;
    it = a_pVoice->m_oBuffer.m_pCommands->Begin();
    itEnd = a_pVoice->m_oBuffer.m_pCommands->End();
    for (T2DList<ASoundCommand>::Iterator itCur = it; itCur != itEnd; ++itCur) {
        if (itCur->m_iType == a_iType)
            itCur->m_vValue.x = a_fValue;
    }
}

TINT ASoundManager::PickSampleByWeight(ASoundDef *a_pSound, TINT a_iTrack, TINT a_iStart, TINT a_iEnd)
{
    TINT *pCounts = a_pSound->m_oTrackSizes.m_aItems;
    TINT *pWeights = (TINT *)TMalloc(pCounts[a_iTrack] * sizeof(TINT), g_apPoolBlocks[0], TNULL, -1);
    TINT iTotal = 0;
    TINT n = 0;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        pWeights[n] = a_pSound->m_oSamples.At(i).m_iWeight;
        iTotal += pWeights[n];
        n++;
    }
    TINT *pTable = (TINT *)TMalloc(iTotal * sizeof(TINT), g_apPoolBlocks[0], TNULL, -1);
    TINT iEntry = 0;
    TINT j = 0;
    for (TINT i = a_iStart; i < a_iEnd; i++, j++) {
        for (TINT k = 0; k < pWeights[j]; k++)
            pTable[iEntry++] = i;
    }
    TINT iResult = pTable[ARandom::ms_pSingleton->m_oRandom.GetInt(iTotal)];
    if (pWeights)
        TFree(pWeights);
    if (pTable)
        TFree(pTable);
    return iResult;
}

// A stripped function's format string sits here in the original's .rodata.
static TSTRIPPED const TCHAR *ASoundManager_StrippedIniFormat()
{
    return "data/%s.ini";
}

void ASoundManager::CreatePlaySoundEvent(ASoundVoice *a_pVoice, TINT a_iTrack, TINT a_iStart, TINT a_iEnd, TUINT32 a_uiFlags,
                                TFLOAT a_fDelay, TINT a_iUnk)
{
    ASoundDef *pSound = a_pVoice->m_pSound;
    TINT iLoop = pSound->m_oLoops.m_aItems[a_iTrack];
    if (iLoop > 0 || iLoop == -1)
        a_uiFlags &= ~2;
    TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
    if (a_uiFlags & 8) {
        TINT iSample;
        if ((a_uiFlags & 0x80) && pSound->m_oTrackSizes.At(a_iTrack) > 1)
            iSample = PickSampleByWeight(pSound, a_iTrack, a_iStart, a_iEnd);
        else
            iSample = pRandom->GetInt(a_iEnd - a_iStart) + a_iStart;
        if ((a_uiFlags & 0x10) && a_pVoice->m_iNextStream != -1) {
            if (a_pVoice->m_iSample == -1)
                iSample = a_iStart;
            else
                iSample = FindSample(pSound, a_pVoice->m_iSample);
        }
                ASoundTrack *aTracks = GetVoice(a_pVoice - m_oVoices.m_aVoices)->m_pSound->m_oTracks.m_aItems;
        if (aTracks[a_iTrack].m_iPlaylistType != -1)
            iSample = PickNextSample(pSound, a_iTrack, a_uiFlags, &aTracks[a_iTrack], a_iStart, a_iEnd);
        if (iSample == -1)
            iSample = a_iStart;
        ASoundSample *pSample = &pSound->m_oSamples[iSample];
        TFLOAT fVolume = pSample->m_fVolume * pRandom->GetFloatMinMax(pSample->m_fMinVolume, pSample->m_fMaxVolume);
        TMath::Clip(fVolume, 0.0f, 1.0f);
        TFLOAT fPitch = pRandom->GetFloatMinMax(pSample->m_fMinPitch, pSample->m_fMaxPitch);
        TFLOAT fGroupVolume = fVolume * m_aGroups[pSound->m_iGroup].m_fVolume;
        TFLOAT fDelay = 0.0f;
        if (!(a_uiFlags & 0x10) && a_pVoice->m_iNextStream == -1) {
            TFLOAT fVarDelay = pSample->m_fVarDelay;
            fDelay = fVarDelay * pRandom->GetFloat();
        }
        TFLOAT fStart = pSample->m_fStart + fDelay;
        if (a_fDelay != -1.0f || !a_iUnk) {
            fStart += a_fDelay;
            if (!a_iUnk) {
                if (fStart < 0.0f)
                    fStart = 0.0f;
                fStart += pSound->m_oSamples.At(iSample).m_pBank->GetLength(pSound->m_oSamples.At(iSample).m_iIndex);
            }
        }
        TINT iStream = 0;
        if (a_uiFlags & 0x10)
            iStream = 1;
        TVector3 vParams;
        vParams.x = fGroupVolume;
        vParams.y = fPitch;
        vParams.z = 0.0f;
        CreateSoundEvent(iStream, fStart, a_pVoice, pSample, vParams, TNULL, a_uiFlags, a_iTrack);
    } else {
        if (pSound->m_oTrackSizes.At(a_iTrack) > 1 && !(a_uiFlags & 0x10))
            return;
                ASoundTrack *aTracks = GetVoice(a_pVoice - m_oVoices.m_aVoices)->m_pSound->m_oTracks.m_aItems;
        if (aTracks[a_iTrack].m_iPlaylistType != -1) {
            TINT iSample = PickNextSample(pSound, a_iTrack, a_uiFlags, &aTracks[a_iTrack], a_iStart, a_iEnd);
            if (iSample == -1)
                iSample = a_iStart;
            QueueSample(a_pVoice, iSample, a_iTrack, a_iStart, a_iEnd, a_uiFlags, a_fDelay, a_iUnk);
        } else if (a_uiFlags & 0x10) {
            TINT iSample;
            if ((a_uiFlags & 0x80) && pSound->m_oTrackSizes.At(a_iTrack) > 1)
                iSample = PickSampleByWeight(pSound, a_iTrack, a_iStart, a_iEnd);
            else
                iSample = pRandom->GetInt(a_iEnd - a_iStart) + a_iStart;
            QueueSample(a_pVoice, iSample, a_iTrack, a_iStart, a_iEnd, a_uiFlags, a_fDelay, a_iUnk);
        } else {
            for (TINT i = a_iStart; i < a_iEnd; i++)
                QueueSample(a_pVoice, i, a_iTrack, a_iStart, a_iEnd, a_uiFlags, a_fDelay, a_iUnk);
        }
    }
}

TINT ASoundManager::PickNextSample(ASoundDef *a_pSound, TINT a_iTrack, TUINT32 a_uiFlags,
                                ASoundTrack *a_pTrack, TINT a_iStart, TINT a_iEnd)
{
    TINT iSample = -1;
    switch (a_pTrack->m_iPlaylistType) {
    case 1:
    case 2:
    case 3:
        if (a_pTrack->m_oSamples.IsEmpty() == TTRUE) {
            iSample = a_iStart;
        } else {
            TSoundIntArray::Iterator it = a_pTrack->m_oSamples.Begin();
            TINT iLast = -1;
            for (TSoundIntArray::Iterator itEnd = a_pTrack->m_oSamples.End(); it != itEnd; ++it) {
                if (it.Value() > iLast)
                    iLast = it.Value();
            }
            iSample = iLast + 1;
            TMath::Wrap(iSample, a_iStart, a_iEnd - 1);
        }
        break;
    case 4:
    case 5:
    case 6:
        TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
        if ((a_uiFlags & 0x80) && a_pSound->m_oTrackSizes.At(a_iTrack) > 1)
            iSample = PickSampleByWeight(a_pSound, a_iTrack, a_iStart, a_iEnd);
        else
            iSample = pRandom->GetInt(a_iEnd - a_iStart) + a_iStart;
        break;
    }
    if (iSample == -1)
        iSample = a_iStart;
    if (a_iEnd - a_iStart == a_pTrack->m_oSamples.Size())
        a_pTrack->m_oSamples.Clear();
    a_pTrack->m_oSamples.PushBack(iSample);
    return iSample;
}

// With a timed start (a_iUnk 0), the sample starts after the previous one in
// the range (streamed) or the longest one in it.
void ASoundManager::QueueSample(ASoundVoice *a_pVoice, TINT a_iSample, TINT a_iTrack, TINT a_iStart, TINT a_iEnd,
                                TUINT32 a_uiFlags, TFLOAT a_fDelay, TINT a_iUnk)
{
    TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
    ASoundDef *pSound = a_pVoice->m_pSound;
    ASoundSample *pSample = &pSound->m_oSamples[a_iSample];
    TFLOAT fVolume = pSample->m_fVolume * pRandom->GetFloatMinMax(pSample->m_fMinVolume, pSample->m_fMaxVolume);
    TMath::Clip(fVolume, 0.0f, 1.0f);
    TFLOAT fPitch = pRandom->GetFloatMinMax(pSample->m_fMinPitch, pSample->m_fMaxPitch);
    TVector3 vParams;
    vParams.x = fVolume * m_aGroups[pSound->m_iGroup].m_fVolume;
    vParams.y = fPitch;
    vParams.z = 0.0f;
    TFLOAT fVarDelay = pSample->m_fVarDelay;
    TFLOAT fStart = pSample->m_fStart + fVarDelay * pRandom->GetFloat();
    if (a_fDelay != -1.0f || !a_iUnk) {
        fStart += a_fDelay;
        if (!a_iUnk) {
            if (fStart < 0.0f)
                fStart = 0.0f;
            TFLOAT fLength = 0.0f;
            if (a_uiFlags & 0x10) {
                TINT iRange = a_iEnd - a_iStart;
                TINT iPrev = a_iSample - 1;
                if (iPrev < 0)
                    iPrev += iRange;
                iPrev = iPrev % iRange + a_iStart;
                fLength = pSound->m_oSamples.At(iPrev).m_pBank->GetLength(pSound->m_oSamples.At(iPrev).m_iIndex);
            } else {
                for (TINT i = a_iStart; i < a_iEnd; i++) {
                    TFLOAT fSampleLength =
                        pSound->m_oSamples.At(i).m_pBank->GetLength(pSound->m_oSamples.At(i).m_iIndex);
                    if (fLength < fSampleLength)
                        fLength = fSampleLength;
                }
            }
            fStart += fLength;
        }
    }
    TINT iStream = 0;
    if (a_uiFlags & 0x10)
        iStream = 1;
    CreateSoundEvent(iStream, fStart, a_pVoice, &pSound->m_oSamples[a_iSample], vParams, TNULL, a_uiFlags, a_iTrack);
}

void ASoundManager::SetMasterVolume(TINT a_iUnk)
{
    fn_7F2D6DE4(a_iUnk);
}

TINT ASoundManager::PlayMusic(TINT a_iSound)
{
    if (a_iSound == -1)
        return -1;
    TSoundExtra oExtra;
    oExtra.m_i0 = 1;
    oExtra.SetUnk3(0xB);
    return PlayCueEx(a_iSound, oExtra);
}

TINT ASoundManager::PlayMusicLooped(TINT a_iSound)
{
    if (a_iSound == -1)
        return -1;
    TSoundExtra oExtra;
    oExtra.m_i0 = 1;
    oExtra.SetUnk3(0xA);
    return PlayCueEx(a_iSound, oExtra);
}

TINT ASoundManager::PlayCueWithOptions(TINT a_iSound, TINT a_i1, TINT a_i2)
{
    if (a_iSound == -1)
        return -1;
    TSoundExtra oExtra;
    oExtra.m_i0 = 1;
    oExtra.SetUnk1(a_i1);
    oExtra.SetUnk2(a_i2);
    return PlayCueEx(a_iSound, oExtra);
}

TINT ASoundManager::FindSample(ASoundDef *a_pSound, TINT a_iIndex)
{
    ASoundSampleVector oSamples(a_pSound->m_oSamples);
    TINT iFound = -1;
    ASoundSampleVector::Iterator it = oSamples.Begin();
    ASoundSampleVector::Iterator itEnd = oSamples.End();
    TPString8 strName = *it->m_pBank->GetName(a_iIndex);
    for (TINT i = 0; it != itEnd; ++it, i++) {
        if (it->m_pBank->GetName(it->m_iIndex)->CompareStrings(strName) == 0) {
            iFound = i;
            break;
        }
    }
    return iFound;
}

void ASoundManager::LoadSoundData()
{
    LoadTRB(&g_pVoiceDataTRB, (void **)&AVoiceData::ms_pSingleton, g_szVoiceDataFile);
}

void ASoundManager::UnloadSoundData()
{
    UnloadTRB(&g_pVoiceDataTRB, (void **)&AVoiceData::ms_pSingleton);
}

TFLOAT ASoundManager::GetDelta()
{
    m_oTimer.Update();
    m_fTime += m_oTimer.GetDelta();
    return m_fTime;
}

