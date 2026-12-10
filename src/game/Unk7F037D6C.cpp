// Unit 0x7F037D6C-0x7F042AD0: the sound manager, ASoundManager
// (include/game/ASoundManager.h), after some GUI elements that have no
// constructor of their own. The GUI elements and the functions not
// written yet are still the original's code.
#include <new>
#include "game/ASoundManager.h"
#include "game/AApplication.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195710.h"
#include "game/ARandom.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk7F038FFC.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TUtil.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/TUnk8019570C.h"
#include "game/ASoundBank.h"
#include "game/TUnk7F037D6C.h"
#include "game/TUnk7F038C88.h"
#include "game/TUnk7F038DD8.h"
#include "game/T2GUIFont.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TMaterial.h"
#include "game/ASpriteMaterial.h"
#include "game/TUnk7F2AE338.h"
#include "game/ASpriteShader.h"
#include "game/AGUIDisplayContext.h"
#include "game/TUnk7F20EFA4.h"
#include "game/AFreeCamera.h"
#include "game/AGUITextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TTRB.h"
#include "toshi/PBProperties.h"
#include "toshi/TFile.h"
#include "game/TUnk80195718.h"
#include "game/Unk7F28E5DC.h"
#include "game/TUnk7F2AE5C0.h"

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

// ---- TUnk7F037D6C: an animated picture ----

TUnk7F037D6C::TUnk7F037D6C(TINT a_iNumFrames, TFLOAT a_fFrameTime)
    : m_ppFrames(TNULL), m_iNumFrames(a_iNumFrames), m_iFrame(0), m_fFrameTime(a_fFrameTime),
      m_fTimeLeft(a_fFrameTime)
{
    m_ppFrames = new TUnk7F2AECAC *[a_iNumFrames];
}

TUnk7F037D6C::~TUnk7F037D6C()
{
    if (m_ppFrames)
        delete[] m_ppFrames;
}

void TUnk7F037D6C::Unk7F037E50(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oPicture.Unk7F2AE640(a_fWidth, a_fHeight);
}

void TUnk7F037D6C::Unk7F037E74(TINT a_iIndex, TUnk7F2AECAC *a_pEntry)
{
    if (a_iIndex == 0)
        m_oPicture.Unk7F2AE710(a_pEntry);
    m_ppFrames[a_iIndex] = a_pEntry;
}

void TUnk7F037D6C::Unk11()
{
    m_oPicture.SetColour(0xFFFF8080);
}

void TUnk7F037D6C::Unk12()
{
    m_oPicture.SetColour(0xFFFFFFFF);
}

void TUnk7F037D6C::Render()
{
    m_oPicture.Render();
    TUnkGUIElement::Render();
}

void TUnk7F037D6C::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oPicture.GetDimensions(a_rfWidth, a_rfHeight);
}

void TUnk7F037D6C::Unk13(TFLOAT a_fDeltaTime)
{
    m_fTimeLeft -= a_fDeltaTime;
    if (!(m_fTimeLeft > 0.0f)) {
        m_fTimeLeft = m_fFrameTime;
        m_oPicture.Unk7F2AE710(m_ppFrames[m_iFrame++]);
        if (m_iFrame >= m_iNumFrames)
            m_iFrame = 0;
    }
}

void TUnk7F037D6C::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    TUnkGUIElement::SetDimensions(a_fWidth, a_fHeight);
    m_oPicture.SetDimensions(a_fWidth, a_fHeight);
}

// Plays front-end sound a_iSound at full volume.
TINT ASoundManager::Unk7F03CBE8(TINT a_iSound)
{
    return Unk7F03CCBC(a_iSound, 1.0f, 0, 0.0f, -1, -2, -1);
}

TINT ASoundManager::Unk7F03CC28(TINT a_iSound, TSoundExtra a_oExtra)
{
    return Unk7F03CC8C(a_iSound, 0, a_oExtra, 1.0f, 0.0f);
}

TINT ASoundManager::Unk7F03CC8C(TINT a_iSound, TINT a_i0, TSoundExtra a_oExtra, TFLOAT a_fVolume, TFLOAT a_fPitch)
{
    return Unk7F03CCBC(a_iSound, a_fVolume, a_i0, a_fPitch, a_oExtra.m_i1, a_oExtra.m_i2, a_oExtra.m_i3);
}

// The keys of the sound definitions (.sdata pointers to the strings).
extern const TCHAR *g_szSoundKeySound __asm__("lbl_80195748");
extern const TCHAR *g_szSoundKeyCategory __asm__("lbl_80195750");
extern const TCHAR *g_szSoundKeyFlags __asm__("lbl_80195754");
extern const TCHAR *g_szSoundKeyBanks __asm__("lbl_80195758");
extern const TCHAR *g_szSoundKeyWaves __asm__("lbl_8019575C");
extern const TCHAR *g_szSoundKeyVolumes __asm__("lbl_80195760");
extern const TCHAR *g_szSoundKeyPitches __asm__("lbl_80195764");
extern const TCHAR *g_szSoundKeyStarts __asm__("lbl_80195768");
extern const TCHAR *g_szSoundKeyMinDist __asm__("lbl_8019576C");
extern const TCHAR *g_szSoundKeyPriority __asm__("lbl_80195770");
extern const TCHAR *g_szSoundKeyVolRand __asm__("lbl_80195774");
extern const TCHAR *g_szSoundKeyPitchRand __asm__("lbl_80195778");
extern const TCHAR *g_szSoundKeyPlaylistType __asm__("lbl_8019577C");
extern const TCHAR *g_szSoundKeyVarDelays __asm__("lbl_80195780");
extern const TCHAR *g_szSoundKeyTracks __asm__("lbl_80195784");
extern const TCHAR *g_szSoundKeyWeights __asm__("lbl_80195788");
extern const TCHAR *g_szSoundKeyTrackLoop __asm__("lbl_8019578C");
extern const TCHAR *g_szSoundKeyLoopStarts __asm__("lbl_80195790");
extern const TCHAR *g_szSoundKeyId __asm__("lbl_80195794");

// Reads every "Sound" block of the TRB file's properties into the next
// sound definition (OpenBarnyard's LoadSoundBank, which looks the keys up
// instead of walking them).
void ASoundManager::Unk7F03BD28(TTRB *a_pTRB)
{
    TINT iSound = 0;
    PBProperties *pMain = (PBProperties *)a_pTRB->GetSymbolAddress("Main");
    TPString8Pool *pPool = TUnk80196050::GetTPString8Pool();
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
                        oTrack.m_iUnk0 = pArray->m_pValues[n].GetInteger();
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
                        pSound->m_oUnk30.PushBack(pArray->m_pValues[n].GetInteger());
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
                            pSound->m_oUnk308.SetBit(n, 1);
                    }
                } else if (TStringManager::String8Compare(szName, g_szSoundKeyLoopStarts, -1) == 0) {
                    PBPropertyValueArray *pArray = pValue->GetArray();
                    for (TUINT n = 0; n < pArray->GetSize(); n++)
                        pSound->m_oUnk314.PushBack(pArray->m_pValues[n].GetInteger());
                }
            }
            iSound++;
        }
    }
}

// FMOD's memory statistics (current and highest use).
extern "C" void fn_7F2D4DA8(TUINT *a_pCurrent, TUINT *a_pMax);
// The "Voice" group's name (set in game/Unk7F045B60.cpp).
extern TPString8 lbl_80196DE4;

TBOOL ASoundManager::Load(const TCHAR *a_szFile)
{
    TTRB oTRB;
    if (oTRB.Load(a_szFile, 0) != TTRB::ERROR_OK)
        return TFALSE;
    Unk7F03BD28(&oTRB);
    oTRB.Close();
    m_oGroupMap.Insert(lbl_80196DE4, m_oGroupMap.GetNumElements());
    TUINT uiCurrent, uiMax;
    fn_7F2D4DA8(&uiCurrent, &uiMax);
    return TTRUE;
}

TFLOAT ASoundManager::Unk7F03CAC4(TINT a_iSound)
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

void ASoundManager::Unk7F03CB70(TINT a_iSound, TINT a_iVoice)
{
    if ((TUINT)(a_iSound - 0x293) <= 0x1F) {
        if (a_iVoice != -1) {
            ASoundVoice *pVoices = m_oVoices.m_aVoices;
            pVoices[a_iVoice].Unk7F03FFC8();
        }
        m_oUnkA8E18.Push(a_iSound);
        ASoundDef *pSounds = m_oSounds.m_aSounds;
        pSounds[a_iSound].m_oSamples.Clear();
    }
}

void ASoundManager::Unk7F03CFA8(TINT a_iSound, TINT a_iFlag, void (*a_pCallback)(void *, TINT, void *), void *a_pData)
{
    if (a_iSound == -1)
        return;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iSound];
    if (pVoice->m_fUnk14 <= 0.0f)
        return;
    if (!m_oCallbackPool.CanAllocate(sizeof(ASoundCallback)))
        return;
    ASoundCallback *pCallback = m_oCallbackPool.New<ASoundCallback>();
    pCallback->m_pfnCallback = a_pCallback;
    pCallback->m_pData = a_pData;
    T2DList<ASoundCallback> *pLists = pVoice->m_aCallbacks;
    pLists[a_iFlag].PushBack(pCallback);
}

extern "C" TBOOL fn_7F2D8F24(TINT);

void ASoundManager::Unk7F03D1EC()
{
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    for (TINT i = 0; i < 128; i++) {
        ASoundVoice *pVoice = &pVoices[i];
        if (pVoice->m_fUnk14 <= 0.0f)
            continue;
        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
            if (it->m_iChannel != -1)
                fn_7F2D8F24(it->m_iChannel);
            it->m_pSample->m_pBank->Release(it->m_pSample->m_iIndex);
        }
        pVoice->Unk7F03FFC8();
    }
}

void ASoundManager::Unk7F03D0A0(TINT a_iSound, TFLOAT a_fTime)
{
    if (a_iSound == -1)
        return;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iSound];
    if (pVoice->m_fUnk14 <= 0.0f)
        return;
    if (pVoice->m_oParts.Size() == 0 && a_fTime == 0.0f) {
        pVoice->Unk7F03FFC8();
        return;
    }
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        if (it->m_iChannel != -1) {
            if (pVoice->m_pSound->m_uiFlags & 0x10)
                Unk7F0401BC(pVoice, 1);
            else
                Unk7F0401BC(pVoice, 0);
            Unk7F03E650(2, a_fTime, pVoice, it->m_pSample, it, 0, -1);
        }
    }
}

void ASoundManager::Unk7F03D31C(TINT a_iSound, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    if (a_iSound == -1)
        return;
    a_fVolume = TMath::Max(0.0f, a_fVolume);
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iSound];
    ASoundDef *pSound = pVoice->m_pSound;
    if (pVoice->m_fUnk14 <= 0.0f)
        return;
    if (!(a_fVolume <= 1.0f))
        a_fVolume = 1.0f;
    pVoice->m_fVolume = a_fVolume;
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        ASoundGroup *pGroups = m_aGroups;
        TFLOAT fVolume = it->m_pSample->m_fVolume * pGroups[pSound->m_iGroup].m_fVolume;
        if (it->m_iChannel != -1)
            Unk7F03E728(3, a_fTime, pVoice, it->m_pSample, fVolume, it, 0, -1);
        else
            it->m_fVolume = fVolume;
        if (pSound->m_uiFlags & 0x10)
            Unk7F0402B8(pVoice, 1, fVolume);
    }
}

void ASoundManager::Unk7F03D790(TINT a_iSound, TFLOAT a_fPitch, TFLOAT a_fTime)
{
    if (a_iSound == -1)
        return;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iSound];
    if (pVoice->m_fUnk14 <= 0.0f)
        return;
    if (pVoice->m_fPitch == a_fPitch)
        return;
    pVoice->m_fPitch = a_fPitch;
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        if (it->m_iChannel != -1)
            Unk7F03E728(4, a_fTime, pVoice, it->m_pSample, 1.0f, it, 0, -1);
        else
            it->m_iFrequency = it->m_pSample->m_iFrequency * a_fPitch;
    }
}

void ASoundManager::Unk7F03D4A4(const TPString8 &a_rName, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    TINT iGroup;
    NameMap::Iterator it = m_oGroupMap.Find(a_rName);
    if (it == m_oGroupMap.End()) {
        iGroup = m_oGroupMap.GetNumElements();
        m_oGroupMap.Insert(a_rName, iGroup);
    } else {
        iGroup = it->m_Second;
    }
    Unk7F03D5A8(iGroup, a_fVolume, a_fTime);
}

void ASoundManager::Unk7F03D5A8(TINT a_iGroup, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    if (a_iGroup == -1)
        return;
    ASoundGroup *pGroups = m_aGroups;
    ASoundGroup *pGroup = &pGroups[a_iGroup];
    pGroup->m_fUnk10 = pGroup->m_fVolume;
    pGroup->m_fVolume = a_fVolume;
    T2DList<ASoundVoice> &rVoices = pGroup->m_oVoices;
    for (T2DList<ASoundVoice>::Iterator it = rVoices.Begin(); it != rVoices.End(); ++it) {
        ASoundVoice *pVoices = m_oVoices.m_aVoices;
        Unk7F03D31C(it - pVoices, 1.0f, a_fTime);
    }
}

TINT ASoundManager::Unk7F03CEBC(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fUnk1, TINT a_iUnk, TFLOAT a_fUnk2, TFLOAT a_fDistanceSq)
{
    AFreeCamera *pCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4();
    if (a_fDistanceSq != -1.0f && a_fDistanceSq < TVector4::DistanceSq(pCamera->GetMatrix().GetTranslation(), a_rcPosition))
        return -1;
    TINT iVoice = Unk7F03CCBC(a_iSound, a_fUnk1, a_iUnk, a_fUnk2, -1, -2, -1);
    if (iVoice == -1)
        return -1;
    ASoundDef *pSounds = m_oSounds.m_aSounds;
    if (!(pSounds[a_iSound].m_uiFlags & 4))
        return iVoice;
    Unk7F03D92C(iVoice, a_rcPosition, a_fUnk2);
    return iVoice;
}

void ASoundManager::Unk7F03D92C(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fTime)
{
    if (a_iSound == -1)
        return;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iSound];
    if (pVoice->m_fUnk14 <= 0.0f)
        return;
    pVoice->m_vPosition = a_rcPosition;
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        if (it->m_iChannel != -1) {
            TVector3 vPosition(a_rcPosition.x, a_rcPosition.y, -a_rcPosition.z);
            Unk7F03E810(6, a_fTime, pVoice, it->m_pSample, vPosition, it, 0, -1);
        }
    }
}

TINT ASoundManager::Unk7F03CCBC(TINT a_iSound, TFLOAT a_fVolume, TINT a_i0, TFLOAT a_fPitch, TINT a_i1, TINT a_i2, TINT a_i3)
{
    TINT iVoice = -1;
    if (a_iSound != -1) {
        ASoundDef *pSounds = m_oSounds.m_aSounds;
        ASoundDef *pSound = &pSounds[a_iSound];
        if (pSound->m_oSamples.Size() != 0) {
            iVoice = Unk7F03F2BC();
            if (iVoice == -1)
                return -1;
            ASoundVoice *pVoices = m_oVoices.m_aVoices;
            ASoundVoice *pVoice = &pVoices[iVoice];
            pVoice->m_iUnk348 = a_i1;
            pVoice->m_iUnk34C = a_i2;
            pVoice->m_iUnk350 = a_i3;
            pVoice->m_fUnk14 = Unk7F0412B0();
            ASoundGroup *pGroups = m_aGroups;
            pGroups[pSound->m_iGroup].m_oVoices.PushBack(pVoice);
            TUINT32 uiFlags = pSound->m_uiFlags;
            if (a_i0 == 1) {
                uiFlags |= 1;
                pVoice->m_fUnk1C = Unk7F0412B0();
            }
            if (!(a_fVolume <= 1.0f))
                a_fVolume = 1.0f;
            pVoice->m_fVolume = a_fVolume;
            pVoice->m_pSound = pSound;
            pVoice->m_fPitch = 1.0f;
            TINT iCount = pSound->m_oUnk30.Size();
            pVoice->m_oUnk70 = pSound->m_oUnk314;
            pVoice->m_oTracks = pSound->m_oTracks;
            TINT iStart = 0;
            for (TINT i = 0; i < iCount; i++) {
                TINT iEnd = iStart + pSound->m_oUnk30.m_aItems[i];
                if (pSound->m_oUnk308.GetBit(i))
                    uiFlags |= 2;
                else
                    uiFlags &= ~2;
                Unk7F0404D4(pVoice, i, iStart, iEnd, uiFlags, a_fPitch, 1);
                iStart += pSound->m_oUnk30.m_aItems[i];
            }
            pVoice->m_iUnk8 = 1;
        }
    }
    return iVoice;
}

// Not matching yet: the original's loop enters at the wrap-around test and
// walks a pointer to the voices' start times.
// Finds the next voice after the last one found (wrapping at 128) whose
// start time (0x14) is not positive and for which Unk7F03E3D0 isn't 1; -1
// if none. The found case jumps past the -1: only then is the `i == iLast`
// test the loop's own exit, which GCC moves to the bottom of the loop.
TINT ASoundManager::Unk7F03F2BC()
{
    TINT iLast = m_iUnkAAEB0;
    TINT i;
    for (i = iLast + 1;; i++) {
        if (i == 128)
            i = 0;
        if (i == iLast)
            break;
        if (!(m_oVoices.m_aVoices[i].m_fUnk14 > 0.0f) && Unk7F03E3D0(i) != 1)
            goto found;
    }
    i = -1;
found:
    if (i != -1)
        m_iUnkAAEB0 = i;
    return i;
}

TFLOAT ASoundManager::Unk7F0412B0()
{
    m_oTimer.Update();
    m_fTime += m_oTimer.GetDelta();
    return m_fTime;
}

ASoundCommand *ASoundManager::Unk7F03E650(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, ASoundSample *a_pSample,
                                          ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2)
{
    ASoundCommand *pCommand = TNULL;
    if (m_oCommandPool.CanAllocate(sizeof(ASoundCommand))) {
        pCommand = m_oCommandPool.New<ASoundCommand>();
        pCommand->m_iType = a_iType;
        pCommand->m_pSample = a_pSample;
        pCommand->m_pPart = a_pPart;
        pCommand->m_iUnk10 = a_iUnk1;
        pCommand->m_pVoice = a_pVoice;
        pCommand->m_fEndTime = Unk7F0412B0() + a_fTime;
        pCommand->m_iUnk2C = a_iUnk2;
        Unk7F03E904(a_pVoice, pCommand);
    }
    return pCommand;
}

ASoundCommand *ASoundManager::Unk7F03E728(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, ASoundSample *a_pSample,
                                          TFLOAT a_fValue, ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2)
{
    ASoundCommand *pCommand = TNULL;
    if (m_oCommandPool.CanAllocate(sizeof(ASoundCommand))) {
        pCommand = m_oCommandPool.New<ASoundCommand>();
        pCommand->m_iType = a_iType;
        pCommand->m_pSample = a_pSample;
        pCommand->m_pPart = a_pPart;
        pCommand->m_iUnk10 = a_iUnk1;
        pCommand->m_vValue.x = a_fValue;
        pCommand->m_pVoice = a_pVoice;
        pCommand->m_fEndTime = Unk7F0412B0() + a_fTime;
        pCommand->m_iUnk2C = a_iUnk2;
        Unk7F03E904(a_pVoice, pCommand);
    }
    return pCommand;
}

ASoundCommand *ASoundManager::Unk7F03E810(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, ASoundSample *a_pSample,
                                          const TVector3 &a_rcPosition, ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2)
{
    ASoundCommand *pCommand = TNULL;
    if (m_oCommandPool.CanAllocate(sizeof(ASoundCommand))) {
        pCommand = m_oCommandPool.New<ASoundCommand>();
        pCommand->m_iType = a_iType;
        pCommand->m_pSample = a_pSample;
        pCommand->m_pPart = a_pPart;
        pCommand->m_iUnk10 = a_iUnk1;
        pCommand->m_pVoice = a_pVoice;
        pCommand->m_vValue.x = a_rcPosition.x;
        pCommand->m_vValue.y = a_rcPosition.y;
        pCommand->m_vValue.z = a_rcPosition.z;
        pCommand->m_fEndTime = Unk7F0412B0() + a_fTime;
        pCommand->m_iUnk2C = a_iUnk2;
        Unk7F03E904(a_pVoice, pCommand);
    }
    return pCommand;
}

ASoundCommand::ASoundCommand()
    : m_iType(0), m_fEndTime(0.0f), m_iUnk10(0), m_pVoice(TNULL), m_pSample(TNULL), m_pPart(TNULL), m_iUnk2C(-1)
{
}

// The sound manager's memory blocks (the sound block is the second).
extern TMemory::MemBlock *g_pUnk800E86D0[3] __asm__("lbl_800E86D0");

inline ASoundVoiceBuffer::ASoundVoiceBuffer()
{
    m_pCommands = new (g_pUnk800E86D0[1]) ASoundCommandList();
}

ASoundVoice::ASoundVoice()
    : m_iUnk8(0), m_iUnkC(0), m_iUnk10(0), m_fUnk14(-1.0f), m_pSound(TNULL), m_fUnk1C(-1.0f), m_iUnk20(-1),
      m_vPosition(TVector4::VEC_ZERO), m_fVolume(1.0f), m_fPitch(1.0f), m_iUnk48(0)
{
}

void ASoundManager::Unk7F03E3F4(ASoundBank *a_pBank)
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

TINT ASoundManager::Unk7F040374(ASoundDef *a_pSound, TINT a_iTrack, TINT a_iStart, TINT a_iEnd)
{
    TINT *pCounts = a_pSound->m_oUnk30.m_aItems;
    TINT *pWeights = (TINT *)TMalloc(pCounts[a_iTrack] * sizeof(TINT), g_pUnk800E86D0[0], TNULL, -1);
    TINT iTotal = 0;
    TINT n = 0;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        pWeights[n] = a_pSound->m_oSamples.At(i).m_iWeight;
        iTotal += pWeights[n];
        n++;
    }
    TINT *pTable = (TINT *)TMalloc(iTotal * sizeof(TINT), g_pUnk800E86D0[0], TNULL, -1);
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

// FMOD: pauses (1) or unpauses (0) a channel.
// FMOD's FSOUND_SetPaused.
extern "C" signed char fn_7F2D9A88(TINT a_iChannel, signed char a_bPause);
extern "C" TINT fn_7F2E085C(TINT a_iStream);

void ASoundManager::Unk7F03DA64(TINT a_iVoice, TFLOAT a_fDuration, TBOOL a_bStop, TFLOAT a_fRate)
{
    if (a_iVoice == -1)
        return;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_iUnkC == 1)
        Unk7F0401BC(pVoice, 3);
    pVoice->m_iUnk10 = 1;
    pVoice->m_iUnkC = 0;
    if (pVoice->m_fUnk14 <= 0.0f)
        return;
    TINT iSteps = a_fDuration * a_fRate;
    for (TINT i = 1; i <= iSteps; i++) {
        TFLOAT fVolume = pVoice->m_fVolume * (1.0f - (TFLOAT)i / (TFLOAT)iSteps);
        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
            ASoundVoicePart *pPart = it;
            TFLOAT fTime = (TFLOAT)i * (a_fDuration / (TFLOAT)iSteps);
            ASoundGroup *pGroups = m_aGroups;
            ASoundGroup *pGroup = &pGroups[pVoice->m_pSound->m_iGroup];
            fVolume *= pPart->m_pSample->m_fVolume;
            fVolume *= pGroup->m_fVolume;
            if (pPart->m_iChannel != -1)
                Unk7F03E728(3, fTime, pVoice, pPart->m_pSample, fVolume, pPart, 0, -1);
        }
    }
    if (a_bStop == TTRUE)
        Unk7F03D0A0(a_iVoice, a_fDuration + 1.0f);
}

void ASoundManager::Unk7F03DD14(TINT a_iVoice, TINT a_bPause)
{
    if (a_iVoice == -1)
        return;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_fUnk14 <= 0.0f)
        return;
    ASoundDef *pSound = pVoice->m_pSound;
    if (a_bPause == TTRUE) {
        if (pVoice->m_fUnk1C >= 0.0f)
            return;
        pVoice->m_fUnk1C = Unk7F0412B0();
        if (pVoice->m_oUnk54.IsLinked() == TTRUE)
            pVoice->m_oUnk54.Remove();
        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
            ASoundVoicePart *pPart = it;
            pPart->m_iUnk10 |= 1;
            fn_7F2D9A88(pPart->m_iChannel, 1);
            if ((pSound->m_uiFlags & 0x10) && pPart->m_iChannel != -1) {
                TINT iHandle = pPart->m_pSample->m_pBank->LoadHandle(pPart->m_pSample->m_iIndex, 0);
                GetVoice(a_iVoice)->m_iUnk20 = fn_7F2E085C(iHandle);
            }
        }
    } else {
        if (pVoice->m_fUnk1C <= 0.0f)
            return;
        ASoundVoiceBuffer *pBuffer = &pVoice->m_oUnk54;
        TFLOAT fPaused = Unk7F0412B0() - pVoice->m_fUnk1C;
        pVoice->m_fUnk1C = -1.0f;
        pVoice->m_fUnk14 += fPaused;
        if (!pBuffer->IsLinked() && !pBuffer->m_pCommands->IsEmpty())
            m_oCommandVoices.Push(pBuffer);
        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
            ASoundVoicePart *pPart = it;
            pPart->m_iUnk10 &= ~1;
            fn_7F2D9A88(pPart->m_iChannel, 0);
        }
    }
}

// FMOD: TTRUE while a channel plays.
extern "C" TBOOL fn_7F2DA198(TINT a_iChannel);

TBOOL ASoundManager::Unk7F03E4C8(TINT a_iVoice)
{
    TBOOL bResult = TFALSE;
    if (a_iVoice == -1)
        return TFALSE;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_fUnk1C > 0.0f || !pVoice->m_oUnk54.m_pCommands->IsEmpty()) {
        bResult = TTRUE;
    } else if (!(pVoice->m_fUnk14 <= 0.0f) && pVoice->m_pSound != TNULL) {
        if (pVoice->m_pSound->m_uiFlags & 0x10) {
            for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                TBOOL bPlaying = fn_7F2DA198(it->m_iChannel);
                if (!(it->m_iUnk10 & 0x20) || bPlaying == TTRUE) {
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

void ASoundManager::Unk7F03E904(ASoundVoice *a_pVoice, ASoundCommand *a_pCommand)
{
    ASoundCommand *pFirst = TNULL;
    if (!a_pVoice->m_oUnk54.m_pCommands->IsEmpty())
        pFirst = a_pVoice->m_oUnk54.m_pCommands->Front();
    a_pVoice->m_oUnk54.m_pCommands->Push(a_pCommand);
    if (pFirst != a_pVoice->m_oUnk54.m_pCommands->Front()) {
        if (a_pVoice->m_oUnk54.IsLinked() == TTRUE)
            a_pVoice->m_oUnk54.Remove();
        m_oCommandVoices.Push(&a_pVoice->m_oUnk54);
    }
}

// FMOD: a channel's priority.
extern "C" TINT fn_7F2D9CFC(TINT a_iChannel);
// INT_MAX in .sdata2, read as a small-data word (AAIBehaviour declares the
// eight words there as an array).
extern const TINT lbl_801984F8;

TINT ASoundManager::Unk7F03F0AC()
{
    TINT iChannel = -1;
    ASoundVoice *pBest = TNULL;
    TINT iBestPriority = lbl_801984F8;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    for (TINT i = 0; i < 128; i++) {
        for (T2DList<ASoundVoicePart>::Iterator it = pVoices[i].m_oParts.Begin(); it != pVoices[i].m_oParts.End(); ++it) {
            if (it->m_iChannel != -1 && !(pVoices[i].m_fUnk14 <= 0.0f)) {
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
        pBest->Unk7F03FFC8();
    } else {
        for (T2DList<ASoundVoicePart>::Iterator it = pBest->m_oParts.Begin(); it != pBest->m_oParts.End(); ++it) {
            if (it->m_iChannel != -1) {
                if (pBest->m_pSound->m_uiFlags & 0x10)
                    Unk7F0401BC(pBest, 1);
                else
                    Unk7F0401BC(pBest, 0);
                Unk7F0401BC(pBest, 2);
                Unk7F0401BC(pBest, 3);
                Unk7F0401BC(pBest, 4);
                Unk7F0401BC(pBest, 6);
                Unk7F0401BC(pBest, 7);
                Unk7F03F9EC(pBest, it);
            }
        }
    }
    return iChannel;
}

// Starts a streamed part of the command's voice: the stream is opened later
// (OpenBarnyard's EventHandler_PlayStream).
void ASoundManager::Unk7F03F830(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    if (pVoice->m_pSound && m_oPartPool.CanAllocate(sizeof(ASoundVoicePart))) {
        ASoundVoicePart *pPart = m_oPartPool.New<ASoundVoicePart>();
        pVoice->m_iUnk48++;
        pVoice->m_oParts.PushBack(pPart);
        pPart->m_pSample = a_pCommand->m_pSample;
        pPart->m_fVolume = a_pCommand->m_vValue.x * pVoice->m_fVolume;
        TMath::Clip(pPart->m_fVolume, 0.0f, 1.0f);
        pPart->m_iFrequency = pPart->m_pSample->m_iFrequency;
        pPart->m_iUnk10 = a_pCommand->m_iUnk10 & ~0x20;
        if (m_oStreamPool.CanAllocate(sizeof(ASoundStream))) {
            ASoundStream *pStream = m_oStreamPool.New<ASoundStream>();
            pPart->m_iChannel = -1;
            pStream->m_pPart = pPart;
            pStream->m_pVoice = pVoice;
            m_oStreams.PushBack(pStream);
        }
    }
}

void ASoundManager::Unk7F03E060(const TPString8 &a_rName, TINT a_bPause)
{
    NameMap::Iterator it = m_oGroupMap.Find(a_rName);
    if (it != m_oGroupMap.End()) {
        ASoundGroup *pGroups = m_aGroups;
        T2DList<ASoundVoice> *pVoices = &pGroups[it->m_Second].m_oVoices;
        for (T2DList<ASoundVoice>::Iterator itVoice = pVoices->Begin(); itVoice != pVoices->End(); ++itVoice) {
            ASoundVoice *pAll = m_oVoices.m_aVoices;
            Unk7F03DD14(itVoice - pAll, a_bPause);
        }
    }
}

// FMOD: pauses (1) or unpauses (0) a channel.

// Four instructions off: the original loads the group index into r9 and the
// group's word into r0; this gives the reverse (tried a sound local, nested
// tests, declaration orders and casts).
void ASoundManager::Unk7F03E1AC(TINT a_bPause)
{
    if (a_bPause == 1) {
        if (ms_iUnk80195738 == 0) {
            for (TINT i = 0; i < 128; i++) {
                ASoundVoice *pVoices = m_oVoices.m_aVoices;
                ASoundVoice *pVoice = &pVoices[i];
                ASoundGroup *pGroups = m_aGroups;
                if (pVoice->m_pSound && pGroups[pVoice->m_pSound->m_iGroup].m_iUnk0 == 1) {
                    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it)
                        fn_7F2D9A88(it->m_iChannel, 1);
                }
            }
        }
        ms_iUnk80195738++;
    } else if (ms_iUnk80195738 > 0) {
        if (--ms_iUnk80195738 == 0) {
            for (TINT i = 0; i < 128; i++) {
                ASoundVoice *pVoices = m_oVoices.m_aVoices;
                ASoundVoice *pVoice = &pVoices[i];
                if (pVoice->m_pSound) {
                    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                        if (!(it->m_iUnk10 & 1))
                            fn_7F2D9A88(it->m_iChannel, 0);
                    }
                }
            }
            Unk7F0412B0();
        }
    }
}

void ASoundManager::Unk7F0401BC(ASoundVoice *a_pVoice, TINT a_iType)
{
    T2DList<ASoundCommand>::Iterator it, itEnd;
    it = a_pVoice->m_oUnk54.m_pCommands->Begin();
    itEnd = a_pVoice->m_oUnk54.m_pCommands->End();
    for (T2DList<ASoundCommand>::Iterator itCur = it; itCur != itEnd;) {
        ASoundCommand *pCommand = itCur;
        if (pCommand->m_iType == a_iType) {
            T2DList<ASoundCommand>::Iterator itErase(pCommand);
            itCur = a_pVoice->m_oUnk54.m_pCommands->Erase(itErase);
            m_oCommandPool.Delete(pCommand);
        } else {
            ++itCur;
        }
    }
}

void ASoundManager::Unk7F0402B8(ASoundVoice *a_pVoice, TINT a_iType, TFLOAT a_fValue)
{
    T2DList<ASoundCommand>::Iterator it, itEnd;
    it = a_pVoice->m_oUnk54.m_pCommands->Begin();
    itEnd = a_pVoice->m_oUnk54.m_pCommands->End();
    for (T2DList<ASoundCommand>::Iterator itCur = it; itCur != itEnd; ++itCur) {
        if (itCur->m_iType == a_iType)
            itCur->m_vValue.x = a_fValue;
    }
}

void ASoundVoice::Unk7F03FFC8()
{
    T2DList<ASoundCallback> *pEndCallbacks = &m_aCallbacks[1];
    for (T2DList<ASoundCallback>::Iterator it = pEndCallbacks->Begin(); it != pEndCallbacks->End(); ++it)
        it->m_pfnCallback((void *)1, this - ASoundManager::ms_pSingleton->m_oVoices.m_aVoices, it->m_pData);
    m_iUnk8 = 0;
    m_fUnk14 = -1.0f;
    m_pSound = TNULL;
    m_fUnk1C = -1.0f;
    m_iUnkC = 0;
    m_iUnk10 = 0;
    for (T2DList<ASoundVoicePart>::Iterator it2 = m_oParts.Begin(); it2 != m_oParts.End(); ++it2)
        it2->m_pSample->m_pBank->Release(it2->m_pSample->m_iIndex);
    m_oUnk54.m_pCommands->DeleteAll(&ASoundManager::ms_pSingleton->m_oCommandPool);
    if (m_oUnk54.IsLinked() == TTRUE)
        m_oUnk54.Remove();
    T2DList<ASoundCallback> *pCallbacks = m_aCallbacks;
    for (TINT i = 0; i < 2; i++)
        pCallbacks[i].DeleteAll(&ASoundManager::ms_pSingleton->m_oCallbackPool);
    m_iUnk48 = 0;
    m_oParts.DeleteAll(&ASoundManager::ms_pSingleton->m_oPartPool);
    if (IsLinked() == TTRUE)
        Remove();
}

ASoundCommand::~ASoundCommand()
{
}

ASoundVoice::~ASoundVoice()
{
}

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

// Not matching yet (303 of 304 instructions): the original passes the
// clamped priority through `clrlwi` (a byte conversion this lacks) and keeps
// the part in r31 and the sample handle in r30 (here the other way round).
void ASoundManager::Unk7F03F370(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    ASoundDef *pSound = pVoice->m_pSound;
    if (pSound && m_oPartPool.CanAllocate(sizeof(ASoundVoicePart))) {
        ASoundVoicePart *pPart = m_oPartPool.New<ASoundVoicePart>();
        pVoice->m_iUnk48++;
        pVoice->m_oParts.PushBack(pPart);
        pPart->m_pSample = a_pCommand->m_pSample;
        pPart->m_fVolume = a_pCommand->m_vValue.x * pVoice->m_fVolume;
        TMath::Clip(pPart->m_fVolume, 0.0f, 1.0f);
        ASoundSample *pSample = pPart->m_pSample;
        pPart->m_iUnk10 = a_pCommand->m_iUnk10;
        pPart->m_iFrequency = pSample->m_iFrequency * a_pCommand->m_vValue.y;
        TINT iHandle = pSample->m_pBank->GetRawHandle(pSample->m_iIndex);
        fn_7F2DBDB4(iHandle, (pPart->m_iUnk10 & 2) ? 2 : 1);
        TINT iChannel = fn_7F2D8D10(-1, iHandle, TNULL, TTRUE);
        pPart->m_iChannel = iChannel;
        if (iChannel != -1) {
            TINT iVolume;
            if (m_iUnkAAF10 == 1)
                iVolume = 0;
            else
                iVolume = pPart->m_fVolume * 255.0f;
            fn_7F2D91B4(pPart->m_iChannel, iVolume);
            fn_7F2D9040(pPart->m_iChannel, pPart->m_iFrequency);
            TUINT8 uiPriority = pSound->m_ui8Priority > 128 ? 128 : pSound->m_ui8Priority;
            fn_7F2D9C20(pPart->m_iChannel, uiPriority);
            if (pPart->m_iUnk10 & 4) {
                TVector3 vPosition;
                ToFMODVector(vPosition, pVoice->m_vPosition);
                fn_7F2DA224(pPart->m_iChannel, pSound->m_fMinDistance, 10000.0f);
                fn_7F2D7DC0(pPart->m_iChannel, &vPosition.x, TNULL);
            }
            if (pPart->m_iUnk10 & 1) {
                if (pVoice->m_oUnk54.IsLinked() == TTRUE)
                    pVoice->m_oUnk54.Remove();
            } else {
                fn_7F2D9A88(pPart->m_iChannel, TFALSE);
            }
            for (T2DList<ASoundCallback>::Iterator it = pVoice->m_aCallbacks[0].Begin(); it != pVoice->m_aCallbacks[0].End(); ++it)
                it->m_pfnCallback(TNULL, pVoice - m_oVoices.m_aVoices, it->m_pData);
            if (a_pCommand->m_iUnk2C != -1) {
                TINT *pLoops = pVoice->m_oUnk70.m_aItems;
                TINT iLoops = pLoops[a_pCommand->m_iUnk2C];
                if (iLoops == -1) {
                    TINT iFirst = 0;
                    for (TINT i = 0; i < a_pCommand->m_iUnk2C; i++)
                        iFirst += pSound->m_oUnk30.m_aItems[i];
                    TINT iEnd = iFirst + pSound->m_oUnk30.m_aItems[a_pCommand->m_iUnk2C];
                    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                        if (!fn_7F2DA198(it->m_iChannel)) {
                            ASoundVoicePart *pDone = it;
                            T2DList<ASoundVoicePart>::Iterator itErase(pDone);
                            it = pVoice->m_oParts.Erase(itErase);
                            m_oPartPool.Delete(pDone);
                        }
                    }
                    Unk7F0404D4(pVoice, a_pCommand->m_iUnk2C, iFirst, iEnd, a_pCommand->m_iUnk10, 0.1f, 0);
                } else if (iLoops > 0) {
                    pLoops[a_pCommand->m_iUnk2C] = iLoops - 1;
                    TINT iFirst = 0;
                    for (TINT i = 0; i < a_pCommand->m_iUnk2C; i++)
                        iFirst += pSound->m_oUnk30.m_aItems[i];
                    Unk7F0404D4(pVoice, a_pCommand->m_iUnk2C, iFirst, iFirst + pSound->m_oUnk30.m_aItems[a_pCommand->m_iUnk2C], a_pCommand->m_iUnk10, -1.0f, 0);
                }
            }
        } else {
            pVoice->Unk7F03FFC8();
        }
    }
}

void ASoundManager::Unk7F03F9C4(ASoundCommand *a_pCommand)
{
    Unk7F03F9EC(a_pCommand->m_pVoice, a_pCommand->m_pPart);
}

void ASoundManager::Unk7F03F9EC(ASoundVoice *a_pVoice, ASoundVoicePart *a_pPart)
{
    if (a_pVoice->m_pSound == TNULL)
        return;
    fn_7F2D8F24(a_pPart->m_iChannel);
    a_pPart->m_pSample->m_pBank->Release(a_pPart->m_pSample->m_iIndex);
    a_pVoice->m_iUnk48--;
    a_pPart->Remove();
    m_oPartPool.Delete(a_pPart);
}

void ASoundManager::Unk7F03FA88(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    if (pVoice->m_pSound == TNULL)
        return;
    ASoundVoicePart *pPart = a_pCommand->m_pPart;
    pPart->m_fVolume = a_pCommand->m_vValue.x * pVoice->m_fVolume;
    TMath::Clip(pPart->m_fVolume, 0.0f, 1.0f);
    TINT iVolume;
    if (m_iUnkAAF10 == 1)
        iVolume = 0;
    else
        iVolume = pPart->m_fVolume * 255.0f;
    if (pVoice->m_iUnkC == 1 && a_pCommand->m_vValue.x == pPart->m_fVolume) {
        pVoice->m_iUnkC = 0;
        pVoice->m_iUnk10 = 0;
    } else if (pVoice->m_iUnk10 == 1 && pPart->m_fVolume == 0.0f) {
        pVoice->m_iUnk10 = 0;
        pVoice->m_iUnkC = 0;
    }
    fn_7F2D91B4(pPart->m_iChannel, iVolume);
}

void ASoundManager::Unk7F03FB84(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    if (pVoice->m_pSound == TNULL)
        return;
    ASoundVoicePart *pPart = a_pCommand->m_pPart;
    pPart->m_iFrequency = a_pCommand->m_pSample->m_iFrequency * a_pCommand->m_vValue.x * pVoice->m_fPitch;
    fn_7F2D9040(pPart->m_iChannel, pPart->m_iFrequency);
}

void ASoundManager::Unk7F03FC14(ASoundCommand *a_pCommand)
{
    if (a_pCommand->m_pVoice->m_pSound == TNULL)
        return;
    fn_7F2D7DC0(a_pCommand->m_pPart->m_iChannel, &a_pCommand->m_vValue.x, TNULL);
}

// Plays sound a_iSound at a position at full volume (the last argument
// goes to Unk7F03CEBC's distance).
TINT ASoundManager::Unk7F03CE84(TINT a_iSound, const TVector3 &a_rcPosition, TFLOAT a_fVolume)
{
    return Unk7F03CEBC(a_iSound, (const TVector4 &)a_rcPosition, 1.0f, 0, 0.0f, a_fVolume);
}

void ASoundManager::Unk7F03D078(TINT a_iSound)
{
    Unk7F03D0A0(a_iSound, 0.0f);
}

void ASoundManager::Unk7F03D2F4(TINT a_iSound, TFLOAT a_fVolume)
{
    Unk7F03D31C(a_iSound, a_fVolume, 0.0f);
}

void ASoundManager::Unk7F03D768(TINT a_iSound, TFLOAT a_fPitch)
{
    Unk7F03D790(a_iSound, a_fPitch, 0.0f);
}

TFLOAT ASoundManager::Unk7F03D8EC(TINT a_iId)
{
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iId];
    TFLOAT fPitch = 1.0f;
    if (a_iId == -1)
        return fPitch;
    if (pVoice->m_fUnk14 <= 0.0f)
        return fPitch;
    return pVoice->m_fPitch;
}

void ASoundManager::Unk7F03DCB8(TBOOL a_bOn)
{
    m_iUnkAAF10 = a_bOn;
    if (a_bOn == 0) {
        for (TINT i = 0; i < 128; i++)
            Unk7F03D2F4(i, 1.0f);
    }
}

TINT ASoundManager::Unk7F03E3D0(TINT a_iSound)
{
    if (a_iSound == -1)
        return 0;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    return pVoices[a_iSound].m_iUnk8;
}

TBOOL ASoundManager::Unk7F03E3B8()
{
    return ms_iUnk80195738 > 0;
}

// The index of the sound called a_rName, or -1.
TINT ASoundManager::Unk7F03CA00(const TPString8 &a_rName)
{
    TINT iSound = -1;
    NameMap::Iterator it = m_oNameMap.Find(a_rName);
    NameMap::Iterator oEnd = m_oNameMap.End();
    if (it != oEnd)
        iSound = it->m_Second;
    return iSound;
}

TFLOAT ASoundManager::Unk7F03D688(const TPString8 &a_rName)
{
    TFLOAT fVolume = 0.0f;
    NameMap::Iterator it = m_oGroupMap.Find(a_rName);
    NameMap::Iterator oEnd = m_oGroupMap.End();
    if (it != oEnd) {
        ASoundGroup *pGroups = m_aGroups;
        fVolume = pGroups[it->m_Second].m_fVolume;
    }
    return fVolume;
}

TINT ASoundManager::Unk7F03E370(TINT a_iSound)
{
    TINT iResult = 0;
    if (a_iSound != -1) {
        ASoundVoice *pVoices = m_oVoices.m_aVoices;
        ASoundVoice *pVoice = &pVoices[a_iSound];
        if (pVoice->m_pSound != 0)
            iResult = pVoice->m_fUnk1C > 0.0f;
    }
    return iResult;
}

// Sets the music mode (2 is the menu music).
void ASoundManager::Unk7F03FD24(TINT a_iMode)
{
    m_iMusicMode = a_iMode;
    fn_7F2D7938(a_iMode);
    g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0.Unk7F2408F0(a_iMode);
    if (a_iMode == 2)
        fn_8001A088(0);
    else
        fn_8001A088(1);
}

void ASoundManager::Unk7F03FD90()
{
    fn_7F2D75BC();
    TFree(m_pUnkAAF58);
    fn_800286F0(0);
}

// Sets FMOD up with its buffers. The result goes through a local (as with
// FMOD's other calls): with a plain `if (...) { ...; return TTRUE; } return
// TFALSE;` the scheduler puts the TFALSE block first.
TBOOL ASoundManager::Unk7F03FC54()
{
    m_iUnkAAF4C = 0x300000;
    m_iUnkAAF50 = fn_80028688(m_iUnkAAF4C);
    fn_7F2DA7A0(m_iUnkAAF50, m_iUnkAAF4C);
    m_iUnkAAF54 = 0xBE000;
    m_pUnkAAF58 = TMalloc(m_iUnkAAF54, TNULL, TNULL, -1);
    fn_7F2D4C64(m_pUnkAAF58, m_iUnkAAF54, 0, 0, 0);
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

void ASoundManager::OnDestroy()
{
    m_oListener.Disconnect();
}

void ASoundManager::Unk15(TBOOL a_bUnk)
{
    Unk7F03E1AC(a_bUnk ^ 1);
}

void ASoundManager::OnDeactivate()
{
}

TBOOL ASoundManager::Unk7F03B770(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    static_cast<ASoundManager *>(a_pCaller)->Unk7F03E1AC(*static_cast<TINT *>(a_pData));
    return TTRUE;
}

void ASoundManager::OnChildDied(TClass *a_pClass, TTask *a_pDeletedTask)
{
}

extern "C" void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize, ...);
// FMOD's FSOUND_SetReserved.
extern "C" signed char fn_7F2D9D7C(TINT a_iChannel, signed char a_bReserved);
void Unk7F006B28(TTRB **a_ppTRB, void **a_ppSymbol, const TCHAR *a_szName) __asm__("fn_7F006B28");
void Unk7F006BC0(TTRB **a_ppTRB, void **a_ppSymbol) __asm__("fn_7F006BC0");

// The TRB file whose "Main" symbol TUnk80195718::ms_pSingleton points to,
// and its name ("data/Sound/Sound..."; an `@sda21` load, so a single
// pointer: the words after it are other objects).
extern TTRB *g_pUnk80195714 __asm__("lbl_80195714");
extern const TCHAR *g_szUnk8019571C __asm__("lbl_8019571C");
extern const TCHAR *g_szUnk8019573C __asm__("lbl_8019573C");

ASoundDef::~ASoundDef()
{
    m_oUnk308.Destroy();
}

inline ASoundManager::CommandHandlers::CommandHandlers()
{
    memset(m_aHandlers, 0, sizeof(m_aHandlers));
}

// As OpenBarnyard's: FMOD channels 10 and 11 are reserved for the manager
// (with the highest priority) while it exists.
ASoundManager::ASoundManager()
    : m_oCommandPool(&g_aPoolAllocators[1], 0x100), m_oStreamPool(&g_aPoolAllocators[1], 0x40),
      m_oPartPool(&g_aPoolAllocators[1], 0x100), m_oCallbackPool(&g_aPoolAllocators[1], 0x100, sizeof(ASoundCallback)),
      m_oNameMap(&g_aPoolAllocators[1]), m_oGroupMap(&g_aPoolAllocators[1]), m_oUnkA8E18(&m_oUnkA8E18Pool),
      m_iUnkAAEB0(-1), m_fTime(0.0f), m_iUnkAAF10(0), m_iUnkAAF14(1), m_iUnkAAF18(0x20), m_iUnkAAF1C(0x20),
      m_iUnkAAF20(22050), m_iMusicMode(4)
{
    ms_pFileSystem = TFileManager::GetSingleton()->FindFileSystem(TString8(g_szUnk8019573C));
    m_oHandlers.Set(COMMAND_PlaySound, &ASoundManager::Unk7F03F370);
    m_oHandlers.Set(COMMAND_PlayStream, &ASoundManager::Unk7F03F830);
    m_oHandlers.Set(COMMAND_Stop, &ASoundManager::Unk7F03F9C4);
    m_oHandlers.Set(COMMAND_Volume, &ASoundManager::Unk7F03FA88);
    m_oHandlers.Set(COMMAND_Frequency, &ASoundManager::Unk7F03FB84);
    m_oHandlers.Set(COMMAND_Position, &ASoundManager::Unk7F03FC14);
    Unk7F04125C();
    fn_7F2D9D7C(10, 1);
    fn_7F2D9C20(10, 0xFF);
    fn_7F2D9D7C(11, 1);
    fn_7F2D9C20(11, 0xFF);
}

void ASoundManager::Unk7F04125C()
{
    Unk7F006B28(&g_pUnk80195714, (void **)&TUnk80195718::ms_pSingleton, g_szUnk8019571C);
}

void ASoundManager::Unk7F041288()
{
    Unk7F006BC0(&g_pUnk80195714, (void **)&TUnk80195718::ms_pSingleton);
}

void ASoundManager::Unk7F041504(T2DList<ASoundVoice> *a_pList)
{
    a_pList->Clear();
}

ASoundManager::~ASoundManager()
{
    fn_7F2D9D7C(10, 0);
    fn_7F2D9D7C(11, 0);
    Unk7F041288();
    Reset();
    m_oNameMap.Clear();
    m_oGroupMap.Clear();
    for (TINT i = 0; i < 16; i++) {
        ASoundGroup *pGroups = m_aGroups;
        Unk7F041504(&pGroups[i].m_oVoices);
    }
    m_oUnkA8E18.Clear();
    ASoundBank::DestroyAll();
    Unk7F03FD90();
}

// Stops every voice, drops all commands and streams, empties the music
// sounds' samples and starts the clock again (OpenBarnyard's Reset).
TBOOL ASoundManager::Reset()
{
    Unk7F03D1EC();
    for (T2DList<ASoundVoiceBuffer>::Iterator it = m_oCommandVoices.Begin(); it != m_oCommandVoices.End(); ++it)
        it->m_pCommands->DeleteAll(&m_oCommandPool);
    for (TINT i = 0; i < 128; i++)
        GetVoice(i)->Unk7F03FFC8();
    m_oStreams.DeleteAll(&m_oStreamPool);
    m_oUnkA8E18.Clear();
    TINT iEnd = 0x2B3;
    for (TINT iSound = 0x293; iSound < iEnd; iSound++) {
        ASoundDef *pSounds = m_oSounds.m_aSounds;
        pSounds[iSound].m_oSamples.Clear();
        pSounds[iSound].m_oSamples.Unk7F041788(0);
        m_oUnkA8E18.Push(iSound);
    }
    m_fTime = 0.0f;
    m_oTimer.Reset();
    return TTRUE;
}

// The music sounds' end is held in a local: a literal bound gives
// `cmpwi 690; ble` where the original has `cmpwi 0x2B3; blt`.
TBOOL ASoundManager::OnCreate()
{
    if (Unk7F03FC54() == 1) {
        TINT iEnd = 0x2B3;
        for (TINT iSound = 0x293; iSound < iEnd; iSound++)
            m_oUnkA8E18.Push(iSound);
    }
    m_oListener.Connect(&g_pKernel->m_oEmitter, this, Unk7F03B770, 0);
    return TTRUE;
}

void ASoundManager::Unk7F0404D4(ASoundVoice *a_pVoice, TINT a_iTrack, TINT a_iStart, TINT a_iEnd, TUINT32 a_uiFlags,
                                TFLOAT a_fDelay, TINT a_iUnk)
{
    ASoundDef *pSound = a_pVoice->m_pSound;
    TINT iLoop = pSound->m_oUnk314.m_aItems[a_iTrack];
    if (iLoop > 0 || iLoop == -1)
        a_uiFlags &= ~2;
    TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
    if (a_uiFlags & 8) {
        TINT iSample;
        if ((a_uiFlags & 0x80) && pSound->m_oUnk30.At(a_iTrack) > 1)
            iSample = Unk7F040374(pSound, a_iTrack, a_iStart, a_iEnd);
        else
            iSample = pRandom->GetInt(a_iEnd - a_iStart) + a_iStart;
        if ((a_uiFlags & 0x10) && a_pVoice->m_iUnk348 != -1) {
            if (a_pVoice->m_iUnk34C == -1)
                iSample = a_iStart;
            else
                iSample = Unk7F0410BC(pSound, a_pVoice->m_iUnk34C);
        }
                ASoundTrack *aTracks = GetVoice(a_pVoice - m_oVoices.m_aVoices)->m_pSound->m_oTracks.m_aItems;
        if (aTracks[a_iTrack].m_iUnk0 != -1)
            iSample = Unk7F040A14(pSound, a_iTrack, a_uiFlags, &aTracks[a_iTrack], a_iStart, a_iEnd);
        if (iSample == -1)
            iSample = a_iStart;
        ASoundSample *pSample = &pSound->m_oSamples[iSample];
        TFLOAT fVolume = pSample->m_fVolume * pRandom->GetFloatMinMax(pSample->m_fMinVolume, pSample->m_fMaxVolume);
        TMath::Clip(fVolume, 0.0f, 1.0f);
        TFLOAT fPitch = pRandom->GetFloatMinMax(pSample->m_fMinPitch, pSample->m_fMaxPitch);
        ASoundGroup *pGroups = m_aGroups;
        TFLOAT fGroupVolume = fVolume * pGroups[pSound->m_iGroup].m_fVolume;
        TFLOAT fDelay = 0.0f;
        if (!(a_uiFlags & 0x10) && a_pVoice->m_iUnk348 == -1) {
            TFLOAT fVarDelay = pSample->m_fVarDelay;
            fDelay = fVarDelay * pRandom->GetFloat();
        }
        TFLOAT fStart = pSample->m_fStart + fDelay;
        if (a_fDelay != -1.0f || !a_iUnk) {
            fStart += a_fDelay;
            if (!a_iUnk) {
                if (!(fStart >= 0.0f))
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
        Unk7F03E810(iStream, fStart, a_pVoice, pSample, vParams, TNULL, a_uiFlags, a_iTrack);
    } else {
        if (pSound->m_oUnk30.At(a_iTrack) > 1 && !(a_uiFlags & 0x10))
            return;
                ASoundTrack *aTracks = GetVoice(a_pVoice - m_oVoices.m_aVoices)->m_pSound->m_oTracks.m_aItems;
        if (aTracks[a_iTrack].m_iUnk0 != -1) {
            TINT iSample = Unk7F040A14(pSound, a_iTrack, a_uiFlags, &aTracks[a_iTrack], a_iStart, a_iEnd);
            if (iSample == -1)
                iSample = a_iStart;
            Unk7F040BB8(a_pVoice, iSample, a_iTrack, a_iStart, a_iEnd, a_uiFlags, a_fDelay, a_iUnk);
        } else if (a_uiFlags & 0x10) {
            TINT iSample;
            if ((a_uiFlags & 0x80) && pSound->m_oUnk30.At(a_iTrack) > 1)
                iSample = Unk7F040374(pSound, a_iTrack, a_iStart, a_iEnd);
            else
                iSample = pRandom->GetInt(a_iEnd - a_iStart) + a_iStart;
            Unk7F040BB8(a_pVoice, iSample, a_iTrack, a_iStart, a_iEnd, a_uiFlags, a_fDelay, a_iUnk);
        } else {
            for (TINT i = a_iStart; i < a_iEnd; i++)
                Unk7F040BB8(a_pVoice, i, a_iTrack, a_iStart, a_iEnd, a_uiFlags, a_fDelay, a_iUnk);
        }
    }
}

TINT ASoundManager::Unk7F040A14(ASoundDef *a_pSound, TINT a_iTrack, TUINT32 a_uiFlags,
                                ASoundTrack *a_pTrack, TINT a_iStart, TINT a_iEnd)
{
    TINT iSample = -1;
    switch (a_pTrack->m_iUnk0) {
    case 1:
    case 2:
    case 3:
        if (a_pTrack->m_oUnk4.IsEmpty() == TTRUE) {
            iSample = a_iStart;
        } else {
            TSoundIntArray::Iterator it = a_pTrack->m_oUnk4.Begin();
            TINT iLast = -1;
            for (TSoundIntArray::Iterator itEnd = a_pTrack->m_oUnk4.End(); it != itEnd; ++it) {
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
        if ((a_uiFlags & 0x80) && a_pSound->m_oUnk30.At(a_iTrack) > 1)
            iSample = Unk7F040374(a_pSound, a_iTrack, a_iStart, a_iEnd);
        else
            iSample = pRandom->GetInt(a_iEnd - a_iStart) + a_iStart;
        break;
    }
    if (iSample == -1)
        iSample = a_iStart;
    if (a_iEnd - a_iStart == a_pTrack->m_oUnk4.Size())
        a_pTrack->m_oUnk4.Clear();
    a_pTrack->m_oUnk4.PushBack(iSample);
    return iSample;
}

// With a timed start (a_iUnk 0), the sample starts after the previous one in
// the range (streamed) or the longest one in it.
void ASoundManager::Unk7F040BB8(ASoundVoice *a_pVoice, TINT a_iSample, TINT a_iTrack, TINT a_iStart, TINT a_iEnd,
                                TUINT32 a_uiFlags, TFLOAT a_fDelay, TINT a_iUnk)
{
    TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
    ASoundDef *pSound = a_pVoice->m_pSound;
    ASoundSample *pSample = &pSound->m_oSamples[a_iSample];
    TFLOAT fVolume = pSample->m_fVolume * pRandom->GetFloatMinMax(pSample->m_fMinVolume, pSample->m_fMaxVolume);
    TMath::Clip(fVolume, 0.0f, 1.0f);
    TFLOAT fPitch = pRandom->GetFloatMinMax(pSample->m_fMinPitch, pSample->m_fMaxPitch);
    ASoundGroup *pGroups = m_aGroups;
    TVector3 vParams;
    vParams.x = fVolume * pGroups[pSound->m_iGroup].m_fVolume;
    vParams.y = fPitch;
    vParams.z = 0.0f;
    TFLOAT fVarDelay = pSample->m_fVarDelay;
    TFLOAT fStart = pSample->m_fStart + fVarDelay * pRandom->GetFloat();
    if (a_fDelay != -1.0f || !a_iUnk) {
        fStart += a_fDelay;
        if (!a_iUnk) {
            if (!(fStart >= 0.0f))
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
                    if (!(fLength >= fSampleLength))
                        fLength = fSampleLength;
                }
            }
            fStart += fLength;
        }
    }
    TINT iStream = 0;
    if (a_uiFlags & 0x10)
        iStream = 1;
    Unk7F03E810(iStream, fStart, a_pVoice, &pSound->m_oSamples[a_iSample], vParams, TNULL, a_uiFlags, a_iTrack);
}

TINT ASoundManager::Unk7F0410BC(ASoundDef *a_pSound, TINT a_iIndex)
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

// Starts a stream once FMOD has opened it (OpenBarnyard's UpdateStreamCue),
// on channel a_iChannel (-1: the voice's reserved channel, any free one, or
// one taken from another voice). Then queues the next sample of each of the
// sound's tracks that loops. Returns 0 while the stream is still opening.
TINT ASoundManager::Unk7F03EB58(ASoundStream *a_pStream, TINT a_iChannel)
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
        TUnk7F28E5DC::ms_pInstance->Unk7F28E61C();
        if (iState == -1) {
            pSound->m_uiFlags &= ~0x40;
            pVoice->Unk7F03FFC8();
        } else if (iState == -2) {
            iResult = 0;
        } else if (iState == -3) {
            pSound->m_uiFlags &= ~0x40;
            pVoice->Unk7F03FFC8();
        } else if (iState == 0) {
            pSound->m_uiFlags &= ~0x40;
            if (a_iChannel == -1) {
                if (pVoice->m_iUnk350 != -1) {
                    if (fn_7F2DA198(pVoice->m_iUnk350) && !fn_7F2D8F24(pVoice->m_iUnk350))
                        fn_7F2D7A48();
                    pPart->m_iChannel = fn_7F2DF9A0(pVoice->m_iUnk350, iStream, TNULL, TTRUE);
                    if (pPart->m_iChannel != -1)
                        pPart->m_iChannel = pVoice->m_iUnk350;
                    else
                        fn_7F2D7A48();
                } else {
                    pPart->m_iChannel = fn_7F2DF9A0(-1, iStream, TNULL, TTRUE);
                }
                if (pPart->m_iChannel == -1)
                    pPart->m_iChannel = fn_7F2DF9A0(Unk7F03F0AC(), iStream, TNULL, TTRUE);
            } else {
                pPart->m_iChannel = fn_7F2DF9A0(a_iChannel, iStream, TNULL, TTRUE);
            }
            if (pPart->m_iChannel != -1) {
                fn_7F2D9C20(pPart->m_iChannel, 0xFF);
                pPart->m_iUnk10 |= 0x20;
                pSound->m_uiFlags |= 0x20;
                TUINT uiFlags = pPart->m_iUnk10;
                TINT iVolume;
                if (m_iUnkAAF10 == 1)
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
                if (pPart->m_iUnk10 & 1) {
                    if (pVoice->m_oUnk54.IsLinked() == TTRUE)
                        pVoice->m_oUnk54.Remove();
                } else {
                    TINT iPaused = fn_7F2D9A88(pPart->m_iChannel, 0);
                    if (pPart->m_iChannel == pVoice->m_iUnk350 && iPaused == 0)
                        fn_7F2D7A48();
                }
                if (pVoice->m_iUnk348 != -1) {
                    pVoice->m_iUnk348 = -1;
                    pVoice->m_iUnk34C = -2;
                }
                pVoice->m_iUnk350 = -1;
                for (T2DList<ASoundCallback>::Iterator it = pVoice->m_aCallbacks[0].Begin(); it != pVoice->m_aCallbacks[0].End(); ++it)
                    it->m_pfnCallback(TNULL, pVoice - m_oVoices.m_aVoices, it->m_pData);
                for (TINT i = 0; i < pSound->m_oUnk30.Size(); i++) {
                    TINT *aLoops = pVoice->m_oUnk70.m_aItems;
                    if (aLoops[i] == -1) {
                        TINT *aCounts = pSound->m_oUnk30.m_aItems;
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
                        Unk7F0404D4(pVoice, i, iStart, iEnd, 0x10, 0.1f, 0);
                    } else if (aLoops[i] > 0) {
                        aLoops[i]--;
                        TINT *aCounts = pSound->m_oUnk30.m_aItems;
                        TINT iStart = 0;
                        for (TINT j = 0; j < i; j++)
                            iStart += aCounts[j];
                        Unk7F0404D4(pVoice, i, iStart, iStart + aCounts[i], 0x10, -1.0f, 0);
                    }
                }
            }
        }
    }
    return iResult;
}

// FMOD's FSOUND_3D_Listener_SetAttributes and FSOUND_Update.
extern "C" void fn_7F2D7A50(const TFLOAT *a_pPosition, const TFLOAT *a_pVelocity, TFLOAT a_fForwardX,
                            TFLOAT a_fForwardY, TFLOAT a_fForwardZ, TFLOAT a_fUpX, TFLOAT a_fUpY, TFLOAT a_fUpZ);
extern "C" void fn_7F2D77C0();

// Runs the commands that are due, drops the streams that are done with,
// frees the voices that stopped, and moves FMOD's listener to the camera
// (OpenBarnyard's OnUpdate).
TBOOL ASoundManager::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (ms_iUnk80195738 == 0) {
        TFLOAT fTime = Unk7F0412B0();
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
            if (Unk7F03EB58(it, -1) == 1) {
                T2DList<ASoundStream>::Iterator itStream = it;
                ++it;
                itStream->Remove();
                m_oStreamPool.Delete<ASoundStream>(itStream);
            } else
                ++it;
        }
        for (TINT i = 0; i < 128; i++) {
            ASoundVoice *pVoice = GetVoice(i);
            if (pVoice->m_fUnk14 <= 0.0f || Unk7F03E4C8(i))
                continue;
            TINT iSound = pVoice->m_pSound - m_oSounds.m_aSounds;
            if (iSound < 0x293)
                pVoice->Unk7F03FFC8();
            else
                Unk7F03CB70(iSound, i);
        }
    }
    if (TUnk7F01FCE8::IsSingletonCreated() == TTRUE && TUnk7F01FCE8::GetSingleton()->GetUnk4() != TNULL) {
        AFreeCamera *pCamera = TUnk7F01FCE8::GetSingleton()->GetUnk4();
        TVector4 &rForward = m_oCameraData.m_vForward;
        TVector4 &rUp = m_oCameraData.m_vUp;
        m_oCameraData.m_vPosition = pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_TRANSLATION);
        rForward = pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD);
        rForward.w = 1.0f;
        rUp = pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_UP);
        rUp.w = 1.0f;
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

extern "C" void fn_7F2D6DE4(TINT);

void ASoundManager::Unk7F040F0C(TINT a_iUnk)
{
    fn_7F2D6DE4(a_iUnk);
}

TINT ASoundManager::Unk7F040F30(TINT a_iSound)
{
    if (a_iSound == -1)
        return -1;
    TSoundExtra oExtra;
    oExtra.m_i0 = 1;
    oExtra.SetUnk3(0xB);
    return Unk7F03CC28(a_iSound, oExtra);
}

TINT ASoundManager::Unk7F040FB4(TINT a_iSound)
{
    if (a_iSound == -1)
        return -1;
    TSoundExtra oExtra;
    oExtra.m_i0 = 1;
    oExtra.SetUnk3(0xA);
    return Unk7F03CC28(a_iSound, oExtra);
}

TINT ASoundManager::Unk7F041038(TINT a_iSound, TINT a_i1, TINT a_i2)
{
    if (a_iSound == -1)
        return -1;
    TSoundExtra oExtra;
    oExtra.m_i0 = 1;
    oExtra.SetUnk1(a_i1);
    oExtra.SetUnk2(a_i2);
    return Unk7F03CC28(a_iSound, oExtra);
}


// The music commands (their create functions are the manager's
// Unk7F03A21C, Unk7F03A2AC and Unk7F03A324, the constructors inline).

// Type 0: starts a track and fades it in over m_fDuration.
class TUnk80195710Play : public TUnk80195710Command {
public:
    TUnk80195710Play(TUnk80195710 *a_pManager, TINT a_iTrack, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_iTrack = a_iTrack;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
    }
    virtual ~TUnk80195710Play() {}
    virtual void Start();
    virtual TBOOL Update(TFLOAT a_fDeltaTime);
    virtual TINT GetType() { return 0; }
    virtual TINT GetTrack() { return m_iTrack; }

    TINT m_iTrack;      // 0xC
    TFLOAT m_fElapsed;  // 0x10
    TFLOAT m_fDuration; // 0x14
};

// Type 1: fades the music out and stops it.
class TUnk80195710FadeOut : public TUnk80195710Command {
public:
    TUnk80195710FadeOut(TUnk80195710 *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fDuration = a_fDuration;
        m_fTimeLeft = a_fDuration;
    }
    virtual ~TUnk80195710FadeOut() {}
    virtual void Start() {}
    virtual TBOOL Update(TFLOAT a_fDeltaTime);
    virtual TINT GetType() { return 1; }

    TFLOAT m_fTimeLeft; // 0xC
    TFLOAT m_fDuration; // 0x10
};

// Type 2: fades the music out and pauses it.
class TUnk80195710Pause : public TUnk80195710Command {
public:
    TUnk80195710Pause(TUnk80195710 *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fTimeLeft = a_fDuration;
        m_fDuration = a_fDuration;
    }
    virtual ~TUnk80195710Pause() {}
    virtual void Start() {}
    virtual TBOOL Update(TFLOAT a_fDeltaTime);
    virtual TINT GetType() { return 2; }

    TFLOAT m_fTimeLeft; // 0xC
    TFLOAT m_fDuration; // 0x10
};

// Type 3: resumes the music with a fade in.
class TUnk80195710Resume : public TUnk80195710Command {
public:
    TUnk80195710Resume(TUnk80195710 *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
    }
    virtual ~TUnk80195710Resume() {}
    virtual void Start();
    virtual TBOOL Update(TFLOAT a_fDeltaTime);
    virtual TINT GetType() { return 3; }

    TFLOAT m_fElapsed;  // 0xC
    TFLOAT m_fDuration; // 0x10
};

// Type 4: starts a streamed track (a track and two values for the
// sound manager) and fades it in over m_fDuration. Not created here.
class TUnk80195710Stream : public TUnk80195710Command {
public:
    virtual ~TUnk80195710Stream() {}
    virtual void Start();
    virtual TBOOL Update(TFLOAT a_fDeltaTime);
    virtual TINT GetType() { return 4; }
    virtual TINT GetTrack() { return m_iTrack; }

    TINT m_iTrack;      // 0xC
    TINT m_iUnk10;      // 0x10
    TFLOAT m_fElapsed;  // 0x14
    TFLOAT m_fDuration; // 0x18
    TINT m_iUnk1C;      // 0x1C
};

void TUnk80195710::Unk7F03A21C(TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_fUnk14 = a_fUnk2;
    m_iUnk8 = a_iUnk;
    Unk7F03A0F8(new (g_pUnk800E86D0[0]) TUnk80195710Play(this, a_iUnk, a_fUnk1));
}

void TUnk80195710::Unk7F03A2AC(TFLOAT a_fUnk)
{
    Unk7F03A0F8(new (g_pUnk800E86D0[0]) TUnk80195710FadeOut(this, a_fUnk));
}

void TUnk80195710::Unk7F03A324(TINT a_iUnk, TFLOAT a_fUnk)
{
    if (a_iUnk != 0)
        Unk7F03A0F8(new (g_pUnk800E86D0[0]) TUnk80195710Pause(this, a_fUnk));
    else
        Unk7F03A0F8(new (g_pUnk800E86D0[0]) TUnk80195710Resume(this, a_fUnk));
}

void TUnk80195710::Unk7F03A0F8(TUnk80195710Command *a_pCommand)
{
    if (m_iUnk20 != 0)
        m_oUnk28.PushBack(a_pCommand);
    else
        m_oUnk24.PushBack(a_pCommand);
}

TINT TUnk80195710::Unk7F03A3F4()
{
    TINT iResult = 0;
    if (m_iUnk18 == 3 || ASoundManager::ms_pSingleton->Unk7F03E370(m_iUnk4) != 0)
        iResult = 1;
    return iResult;
}

void TUnk80195710::Unk7F03A444()
{
    if (m_iUnk4 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iUnk4);
        m_iUnk4 = -1;
        m_iUnk18 = 0;
    }
}

void TUnk80195710::Unk7F03A490(TINT a_iTrack)
{
    m_iUnk4 = ASoundManager::ms_pSingleton->Unk7F040F30(a_iTrack);
    if (m_iUnk4 != -1)
        m_iUnk18 = 1;
    else
        m_iUnk18 = 0;
}

void TUnk80195710::Unk7F03A65C(TINT a_iTrack, TINT a_iUnk1, TINT a_iUnk2)
{
    m_iUnk8 = a_iTrack;
    m_iUnk4 = ASoundManager::ms_pSingleton->Unk7F041038(a_iTrack, a_iUnk1, a_iUnk2);
    if (m_iUnk4 != -1)
        m_iUnk18 = 1;
    else
        m_iUnk18 = 0;
}

// Pauses (a_iPause 1) or unpauses the track.
void TUnk80195710::Unk7F03A600(TINT a_iPause)
{
    if (Unk7F03A5E8()) {
        ASoundManager::ms_pSingleton->Unk7F03DD14(m_iUnk4, a_iPause);
        m_iUnk18 = a_iPause ? 3 : 1;
    }
}

TBOOL TUnk80195710::Unk7F03A5E8()
{
    return m_iUnk4 != -1;
}

void TUnk80195710::Unk7F03A5C8()
{
    Unk7F03A5E8();
}

void TUnk80195710::Unk7F03A568(TFLOAT a_fVolume)
{
    if (Unk7F03A5E8() != 0) {
        ASoundManager *pSound = ASoundManager::ms_pSingleton;
        pSound->Unk7F03D2F4(m_iUnk4, a_fVolume * Unk7F03A4D8());
    }
}

TFLOAT TUnk80195710::Unk7F03A4D8()
{
    ASoundManager *pSound = ASoundManager::ms_pSingleton;
    return pSound->Unk7F03D688(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"));
}

void TUnk80195710Play::Start()
{
    m_pManager->Unk7F03A444();
    m_pManager->Unk7F03A490(m_iTrack);
    if (!(m_fDuration > 0.0f)) {
        m_pManager->Unk7F03A568(1.0f);
        return;
    }
    m_pManager->Unk7F03A568(0.0f);
}

TBOOL TUnk80195710Play::Update(TFLOAT a_fDeltaTime)
{
    TBOOL bDone = TTRUE;
    if (m_fDuration <= 0.0f)
        return bDone;
    if (m_pManager->Unk7F03A5E8() == 0)
        return bDone;
    m_fElapsed += a_fDeltaTime;
    if (m_fElapsed < m_fDuration) {
        m_pManager->Unk7F03A568(m_fElapsed / m_fDuration);
        bDone = TFALSE;
        return bDone;
    }
    m_pManager->Unk7F03A568(1.0f);
    return bDone;
}

TBOOL TUnk80195710FadeOut::Update(TFLOAT a_fDeltaTime)
{
    if (m_fDuration <= 0.0f) {
        m_pManager->Unk7F03A444();
        return TTRUE;
    }
    if (m_pManager->Unk7F03A5E8() == 0)
        return TTRUE;
    m_fTimeLeft -= a_fDeltaTime;
    if (m_fTimeLeft > 0.0f) {
        m_pManager->Unk7F03A568(m_fTimeLeft / m_fDuration);
        return TFALSE;
    }
    m_pManager->Unk7F03A444();
    return TTRUE;
}

TBOOL TUnk80195710Pause::Update(TFLOAT a_fDeltaTime)
{
    if (m_pManager->Unk7F03A5E8() == 0 || m_pManager->Unk7F03A3F4() == 1)
        return TTRUE;
    if (m_fDuration <= 0.0f) {
        m_pManager->Unk7F03A600(1);
        return TTRUE;
    }
    if (m_pManager->Unk7F03A5E8() == 0)
        return TTRUE;
    m_fTimeLeft -= a_fDeltaTime;
    if (m_fTimeLeft > 0.0f) {
        m_pManager->Unk7F03A568(m_fTimeLeft / m_fDuration);
        return TFALSE;
    }
    m_pManager->Unk7F03A600(1);
    return TTRUE;
}

void TUnk80195710Resume::Start()
{
    if (m_pManager->Unk7F03A5E8() != 0) {
        m_pManager->Unk7F03A600(0);
        if (!(m_fDuration > 0.0f)) {
            m_pManager->Unk7F03A568(1.0f);
            return;
        }
        m_pManager->Unk7F03A568(0.0f);
    }
}

TBOOL TUnk80195710Resume::Update(TFLOAT a_fDeltaTime)
{
    TBOOL bDone = TTRUE;
    if (m_pManager->Unk7F03A5E8() == 0)
        return bDone;
    if (m_fDuration <= 0.0f)
        return bDone;
    if (m_pManager->Unk7F03A5E8() == 0)
        return bDone;
    m_fElapsed += a_fDeltaTime;
    if (m_fElapsed < m_fDuration) {
        m_pManager->Unk7F03A568(m_fElapsed / m_fDuration);
        bDone = TFALSE;
        return bDone;
    }
    m_pManager->Unk7F03A568(1.0f);
    return bDone;
}

void TUnk80195710Stream::Start()
{
    m_pManager->Unk7F03A444();
    m_pManager->Unk7F03A65C(m_iTrack, m_iUnk1C, m_iUnk10);
    if (!(m_fDuration > 0.0f)) {
        m_pManager->Unk7F03A568(1.0f);
        return;
    }
    m_pManager->Unk7F03A568(0.0f);
}

TBOOL TUnk80195710Stream::Update(TFLOAT a_fDeltaTime)
{
    TBOOL bDone = TTRUE;
    if (m_fDuration <= 0.0f)
        return bDone;
    if (m_pManager->Unk7F03A5E8() == 0)
        return bDone;
    m_fElapsed += a_fDeltaTime;
    if (m_fElapsed < m_fDuration) {
        m_pManager->Unk7F03A568(m_fElapsed / m_fDuration);
        bDone = TFALSE;
        return bDone;
    }
    m_pManager->Unk7F03A568(1.0f);
    return bDone;
}

void TUnk80195710::Unk7F03A078(TINT a_iHold)
{
    if (a_iHold != 0) {
        m_iUnk20 = 1;
        return;
    }
    if (m_iUnk20 != 0) {
        m_iUnk20 = a_iHold;
        while (!m_oUnk28.IsEmpty())
            m_oUnk24.PushBack(m_oUnk28.PopFront());
    }
}

void TUnk80195710::Unk7F03A134()
{
    T2SList<TUnk80195710Command> *pList = &m_oUnk24;
    while (!pList->IsEmpty()) {
        TUnk80195710Command *pCommand = static_cast<TUnk80195710Command *>(pList->PopFront());
        delete pCommand;
    }
    pList = &m_oUnk28;
    while (!pList->IsEmpty()) {
        TUnk80195710Command *pCommand = static_cast<TUnk80195710Command *>(pList->PopFront());
        delete pCommand;
    }
    delete m_pUnk1C;
    m_pUnk1C = TNULL;
}

TBOOL TUnk80195710::Unk7F03A6AC(TINT a_iTrack)
{
    TBOOL bPlaying = TFALSE;
    if (m_iUnk4 != -1)
        bPlaying = m_iUnk8 == a_iTrack;
    T2SList<TUnk80195710Command>::Iterator it(m_oUnk24.Begin());
    T2SList<TUnk80195710Command>::Iterator itEnd(m_oUnk24.End());
    while (it != itEnd) {
        if (it->GetType() == 0 && it->GetTrack() == a_iTrack)
            bPlaying = TTRUE;
        it++;
    }
    return bPlaying;
}

void TUnk80195710::Unk7F03A780()
{
    Unk7F03A134();
    Unk7F03A444();
    ASoundManager::ms_pSingleton->Reset();
}

TUnk80195710::TUnk80195710()
    : m_iUnk4(-1), m_iUnk8(-1), m_iUnkC(-1), m_fUnk10(0.0f), m_fUnk14(0.0f), m_iUnk18(0), m_pUnk1C(TNULL), m_iUnk20(0)
{
    m_oUnk2C.Reset();
    m_iUnk44 = 1;
}

TUnk80195710::~TUnk80195710()
{
}

// Runs the current command, takes the next one from the queue, and
// restarts the track after a random pause when it has ended.
void TUnk80195710::Update(TFLOAT a_fDeltaTime)
{
    if (m_pUnk1C != TNULL) {
        if (m_pUnk1C->Update(a_fDeltaTime) != 0) {
            delete m_pUnk1C;
            m_pUnk1C = TNULL;
        }
        if (m_pUnk1C == TNULL)
            goto NextCommand;
    } else {
    NextCommand:
        if (!m_oUnk24.IsEmpty()) {
            m_pUnk1C = static_cast<TUnk80195710Command *>(m_oUnk24.PopFront());
            m_pUnk1C->Start();
        }
    }
    switch (m_iUnk18) {
    case 1: {
        TINT iPlaying = ASoundManager::ms_pSingleton->Unk7F03E3D0(m_iUnk4);
        if (iPlaying == 0 && m_iUnk44 == 1) {
            TFLOAT fGap = m_fUnk14;
            if (!(fGap < 0.0f)) {
                m_fUnk10 = fGap * ARandom::ms_pSingleton->m_oRandom.GetFloat();
                m_iUnk18 = 2;
                return;
            }
            m_iUnk18 = iPlaying;
            m_iUnk4 = -1;
            return;
        }
        return;
    }
    case 2:
        m_fUnk10 -= a_fDeltaTime;
        if (!(m_fUnk10 > 0.0f))
            Unk7F03A21C(m_iUnk8, 1.0f, 30.0f);
        break;
    case 0:
        break;
    }
}

// ---- TUnk7F03800C: a picture ----

TUnk7F03800C::TUnk7F03800C() : m_uiUnk4C(0)
{
    TUtil::MemClear(m_aUnk50, 0x18);
}

TUnk7F03800C::~TUnk7F03800C()
{
    Unk7F038488();
}

void TUnk7F03800C::Unk7F038488()
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apUnk50[i] != TNULL) {
            lbl_80196140->GetUnk00()->DestroyMaterial(m_apUnk50[i]->m_pUnk4C);
            m_apUnk50[i]->RemoveFromParent();
            delete m_apUnk50[i];
            m_apUnk50[i] = TNULL;
        }
    }
    if (m_uiUnk4C != 0) {
        TUnk7F05A498::ms_pSingleton->Unk7F05A778(m_uiUnk4C);
        m_uiUnk4C = 0;
    }
}

// The picture's offsets (1.0 each; their use is unknown).
extern TFLOAT lbl_80195700;
extern TFLOAT lbl_80195704;

// Fills the element with its texture "<a_szName>_1.tga" to "_6.tga", cut in
// three columns and two rows of 256 x 256 (the last column 128 wide, the
// last row 192 high) and scaled to the root element's size.
void TUnk7F03800C::SetTexture(const TCHAR *a_szName)
{
    static const TINT s_aiColumnWidths[3] = { 256, 256, 128 };
    static const TINT s_aiRowHeights[2] = { 256, 192 };

    Unk7F038488();
    Unk7F038550(a_szName);
    SetAttachment(0, 0);
    TINT iY = 0;
    TINT iTile = 0;
    TString8 strName;
    TFLOAT fWidth, fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth, fHeight);
    TFLOAT fTotalHeight = 0.0f;
    TFLOAT fTotalWidth = 0.0f;
    for (TINT i = 0; i < 2; i++)
        fTotalHeight += s_aiRowHeights[i];
    for (TINT i = 0; i < 3; i++)
        fTotalWidth += s_aiColumnWidths[i];
    for (TINT iRow = 0; iRow < 2; iRow++) {
        TINT iHeight = TMath::Round(fHeight * (s_aiRowHeights[iRow] / fTotalHeight));
        TINT iX = 0;
        for (TINT iColumn = 0; iColumn < 3; iColumn++) {
            TINT iWidth = TMath::Round(fWidth * (s_aiColumnWidths[iColumn] / fTotalWidth));
            strName.Format("%s_%d.tga", a_szName, iTile + 1);
            m_apUnk50[iTile] = new TUnk7F2AE338();
            m_apUnk50[iTile]->Unk7F2AE3F0(4);
            m_apUnk50[iTile]->SetAttachment(0, 0);
            ASpriteMaterial *pMaterial =
                (ASpriteMaterial *)lbl_80196140->GetUnk00()->CreateMaterialFromName(strName.m_pBuffer);
            pMaterial->SetBlendMode(6);
            m_apUnk50[iTile]->m_pUnk4C = pMaterial;
            TFLOAT fV = 1.0f;
            TVector2 *pUVs = (TVector2 *)m_apUnk50[iTile]->m_pFloats58;
            if (iRow > 0)
                fV = 0.75f;
            pUVs[0].Set(0.0f, 0.0f);
            pUVs[1].Set(1.0f, 0.0f);
            pUVs[2].Set(0.0f, fV);
            pUVs[3].Set(1.0f, fV);
            TINT iRight = iX + iWidth;
            TFLOAT fLeft = iX - lbl_80195700;
            TFLOAT fTop = iY - lbl_80195704;
            TFLOAT fRight = iRight;
            TINT iBottom = iY + iHeight;
            TFLOAT fBottom = iBottom;
            TVector2 *pPositions = (TVector2 *)m_apUnk50[iTile]->m_pFloats54;
            pPositions[0].Set(fLeft, fTop);
            pPositions[1].Set(fRight, fTop);
            pPositions[2].Set(fLeft, fBottom);
            pPositions[3].Set(fRight, fBottom);
            AddChildTail(m_apUnk50[iTile]);
            iX = iRight;
            iTile++;
        }
        iY += iHeight;
    }
}

// Never set (0): with 1, Unk7F038550 loads the "16" libraries.
extern TINT lbl_80195708 __asm__("lbl_80195708");

void TUnk7F03800C::Unk7F038550(const TCHAR *a_szName)
{
    TString8 strSuffix("16");
    TString8 strName(a_szName);
    TUnk7F05A498 *pLibs = TUnk7F05A498::ms_pSingleton;
    TCHAR szPath[0x100];
    if (lbl_80195708 == 1) {
        TINT iDot = strName.FindReverse('.', -1);
        TStringManager::String8Format(szPath, sizeof(szPath), "data/matlibs/%s%s%s.ttl", strName.Mid(0, iDot).m_pBuffer,
                                      strSuffix.m_pBuffer, strName.Mid(iDot, strName.Length()).m_pBuffer);
        m_uiUnk4C = pLibs->Unk7F05A5E4(szPath);
    } else {
        TStringManager::String8Format(szPath, sizeof(szPath), "data/matlibs/%s.ttl", strName.m_pBuffer);
        m_uiUnk4C = pLibs->Unk7F05A5E4(szPath);
    }
}

extern const TCHAR *lbl_800A5004[] __asm__("lbl_800A5004");

TUnk7F038698::TUnk7F038698(TUINT32 a_uiColour, TINT a_iUnk)
    : TUnk7F21A4EC(a_iUnk, a_uiColour, 1, 0, lbl_800A5004), m_pUnkB4(TNULL), m_pUnkB8(TNULL), m_iUnkBC(0)
{
}

TUnk7F038698::~TUnk7F038698()
{
}

void TUnk7F038698::Unk7F038730(TUnk7F038B90 *a_pEntry)
{
    if (m_pUnkB4 != TNULL)
        a_pEntry->Unk7F038C40(m_pUnkB4);
    else
        m_pUnkB4 = a_pEntry;
    AddChildTail(a_pEntry);
}

void TUnk7F038698::Unk7F038784(TFLOAT a_fUnk, TFLOAT a_fTop, TFLOAT a_fWidth)
{
    TFLOAT fY = a_fTop;
    m_fUnk34 = 0.0f;
    TUnk7F038B90 *pEntry = m_pUnkB4;
    m_fUnk38 = 0.0f;
    if (pEntry != TNULL) {
        do {
            TFLOAT fWidth, fHeight;
            pEntry->GetDimensions(fWidth, fHeight);
            fY += fHeight * 0.5f + pEntry->Unk17();
            pEntry->m_oTransform.SetTranslation(0.0f, fY);
            pEntry->m_iUnk2C = 1;
            pEntry->m_iUnk30 = 1;
            TFLOAT fMax = m_fUnk34;
            if (!(fMax >= fWidth))
                fMax = fWidth;
            m_fUnk34 = fMax;
            fY += fHeight * 0.5f + pEntry->Unk18();
            pEntry = pEntry->m_pUnk50;
        } while (pEntry != m_pUnkB4);
        Unk7F038AAC(pEntry);
    }
    if (a_fWidth != -1.0f)
        m_fUnk34 = a_fWidth;
    m_fUnk38 = fY + a_fUnk + a_fTop;
}

TINT TUnk7F038698::Unk7F0388EC(TFLOAT a_fDeltaTime, TINT *a_piButtons)
{
    TUnk7F038B90 *pEntry = m_pUnkB4;
    if (pEntry != TNULL) {
        do {
            pEntry->Unk13(a_fDeltaTime);
            pEntry = pEntry->m_pUnk50;
        } while (pEntry != m_pUnkB4);
        TINT iResult;
        if (m_pUnkB8 != TNULL && a_piButtons != TNULL) {
            if (*a_piButtons & 0x40) {
                T2GUITransform oTransform;
                TVector2 vPoint;
                pEntry = m_pUnkB4;
                do {
                    pEntry->Unk7F2ACF88(oTransform);
                    oTransform.Transform(vPoint, *(const TVector2 *)(a_piButtons + 1));
                    if (pEntry->Unk10(&vPoint.x)) {
                        Unk7F038AAC(pEntry);
                        break;
                    }
                    pEntry = pEntry->m_pUnk50;
                } while (pEntry != m_pUnkB4);
            }
            iResult = m_pUnkB8->Unk14((const TUINT32 *)a_piButtons);
            if (iResult == 0) {
                if (*a_piButtons & 1) {
                    TUnk7F038B90 *pSelected = m_pUnkB8;
                    TUnk7F038B90 *pNext = pSelected->m_pUnk4C;
                    while (pNext->m_pUnk4C != TNULL && !pNext->m_bEnabled) {
                        pNext = pNext->m_pUnk4C;
                        if (pNext == pSelected)
                            break;
                    }
                    if (pSelected != pNext)
                        Unk7F038AAC(pNext);
                } else if (*a_piButtons & 2) {
                    TUnk7F038B90 *pSelected = m_pUnkB8;
                    TUnk7F038B90 *pNext = pSelected->m_pUnk50;
                    while (pNext->m_pUnk50 != TNULL && !pNext->m_bEnabled) {
                        pNext = pNext->m_pUnk50;
                        if (pNext == pSelected)
                            break;
                    }
                    if (pSelected != pNext)
                        Unk7F038AAC(pNext);
                }
            }
        } else {
            iResult = 0;
        }
        return iResult;
    }
    return 0;
}

void TUnk7F038698::Unk7F038AAC(TUnk7F038B90 *a_pEntry)
{
    if (m_pUnkB8 != TNULL)
        m_pUnkB8->Unk12();
    m_pUnkB8 = a_pEntry;
    if (a_pEntry != TNULL) {
        if (m_iUnkBC == 1) {
            a_pEntry->RemoveFromParent();
            AddChildTail(m_pUnkB8);
        }
        m_pUnkB8->Unk11();
    }
}

TINT TUnk7F038698::Unk7F038B4C()
{
    if (m_pUnkB8 == TNULL)
        return -1;
    TINT i = 0;
    TUnk7F038B90 *pEntry = m_pUnkB4;
    do {
        if (m_pUnkB8 == pEntry)
            break;
        pEntry = pEntry->m_pUnk50;
        i++;
    } while (pEntry != m_pUnkB4);
    return i;
}

// ---- TUnk7F038B90: the base of the menu elements ----

TUnk7F038B90::TUnk7F038B90()
{
    m_bEnabled = TTRUE;
    m_pUnk4C = this;
    m_pUnk50 = this;
}

TUnk7F038B90::~TUnk7F038B90() {}

void TUnk7F038B90::Unk11() {}
void TUnk7F038B90::Unk12() {}
void TUnk7F038B90::Unk13(TFLOAT a_fUnk) {}
TINT TUnk7F038B90::Unk14(const TUINT32 *a_puiFlags)
{
    TUINT32 uiFlags = *a_puiFlags;
    if (uiFlags & 0x20)
        return 2;
    if (uiFlags & 0x10)
        return 1;
    return 0;
}

void TUnk7F038B90::Unk7F038C40(TUnk7F038B90 *a_pOther)
{
    m_pUnk50 = a_pOther;
    m_pUnk4C = a_pOther->m_pUnk4C;
    a_pOther->m_pUnk4C = this;
    m_pUnk4C->m_pUnk50 = this;
}

void TUnk7F038B90::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
}

TINT TUnk7F038B90::Unk16()
{
    return 0;
}

TFLOAT TUnk7F038B90::Unk17()
{
    return 0.0f;
}

TFLOAT TUnk7F038B90::Unk18()
{
    return 0.0f;
}
void TUnk7F038B90::Unk19(TFLOAT a_fWidth) {}

// ---- TUnk7F038C88: a menu picture ----

TUnk7F038C88::TUnk7F038C88()
{
}

TUnk7F038C88::~TUnk7F038C88()
{
}

void TUnk7F038C88::SetSize(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oPicture.Unk7F2AE640(a_fWidth, a_fHeight);
}

void TUnk7F038C88::SetSection(TUnk7F2AECAC *a_pSection)
{
    m_oPicture.Unk7F2AE710(a_pSection);
}

void TUnk7F038C88::Unk11()
{
    m_oPicture.SetColour(0xFFFF8080);
}

void TUnk7F038C88::Unk12()
{
    m_oPicture.SetColour(0xFFFFFFFF);
}

void TUnk7F038C88::Render()
{
    m_oPicture.Render();
    TUnkGUIElement::Render();
}

void TUnk7F038C88::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oPicture.GetDimensions(a_rfWidth, a_rfHeight);
}

// ---- TUnk7F038DD8: a menu text ----

TUnk7F038DD8::TUnk7F038DD8() : m_pFont(TNULL)
{
}

TUnk7F038DD8::~TUnk7F038DD8()
{
}

void TUnk7F038DD8::Unk7F038E74(void *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fWidth)
{
    m_pFont = a_pFont;
    TUnk7F2AE940 *pText = &m_oText;
    pText->SetFont(m_pFont, a_fWidth);
    pText->SetText(a_wszText);
}

void TUnk7F038DD8::Unk11()
{
    TUnk7F2AE940 *pText = &m_oText;
    pText->SetScale(1.1f);
    pText->SetColour(0xFFFF8080);
}

void TUnk7F038DD8::Unk12()
{
    TUnk7F2AE940 *pText = &m_oText;
    pText->SetScale(1.0f);
    pText->SetColour(0xFFFFFFFF);
}

void TUnk7F038DD8::Render()
{
    m_oText.Unk7F2AEAB8(TNULL);
    TUnkGUIElement::Render();
}

TFLOAT TUnk7F038DD8::Unk17()
{
    return ((T2GUIFont *)m_pFont)->GetLinesMargin();
}

TFLOAT TUnk7F038DD8::Unk18()
{
    return ((T2GUIFont *)m_pFont)->GetLinesMargin();
}

void TUnk7F038DD8::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oText.GetDimensions(a_rfWidth, a_rfHeight);
}

// A picture that takes itself out of its parent when it goes (vtable
// lbl_800496A0, the last thing of its source file). Nothing builds one; its
// destructor is here because its vtable is.
class TUnk7F038FAC : public TUnk7F2AE5C0 {
public:
    virtual ~TUnk7F038FAC();
};

TUnk7F038FAC::~TUnk7F038FAC()
{
    RemoveFromParent();
}

// ---- TUnk7F038FFC: the GUI renderer ----

TUnk7F038FFC::TUnk7F038FFC(AGUIDisplayContext *a_pDisplayContext)
    : m_pDisplayContext(a_pDisplayContext), m_pShader(a_pDisplayContext->m_pShader)
{
}

TUnk7F038FFC::~TUnk7F038FFC()
{
}

void *TUnk7F038FFC::CreateMaterial(void *a_pTexture)
{
    TMaterial *pMaterial = m_pShader->CreateMaterial(TNULL);
    pMaterial->Create();
    pMaterial->SetTexture(0, (TTexture *)a_pTexture);
    pMaterial->m_iNumTex = 1;
    return pMaterial;
}

void *TUnk7F038FFC::CreateMaterialFromName(const TCHAR *a_szName)
{
    void *pTexture = GetTexture(a_szName);
    return CreateMaterial(pTexture);
}

void TUnk7F038FFC::DestroyMaterial(void *a_pMaterial)
{
    TMaterial *pMaterial = (TMaterial *)a_pMaterial;
    if (pMaterial) {
        pMaterial->OnDestroy();
        delete pMaterial;
    }
}

void *TUnk7F038FFC::GetTexture(const TCHAR *a_szName)
{
    TUnk7F05A510 *pRecord = TUnk7F05A498::ms_pSingleton->Unk7F05A510(a_szName);
    if (pRecord)
        return pRecord->m_pTexture;
    return TNULL;
}

TINT TUnk7F038FFC::GetWidth(void *a_pMaterial)
{
    return ((ASpriteTexture *)((TMaterial *)a_pMaterial)->m_pTextures[0])->m_iWidth;
}

TINT TUnk7F038FFC::GetHeight(void *a_pMaterial)
{
    return ((ASpriteTexture *)((TMaterial *)a_pMaterial)->m_pTextures[0])->m_iHeight;
}

void TUnk7F038FFC::Unk7F0391F8(TFLOAT *a_pfX, TFLOAT *a_pfY)
{
    TRenderDisplayMode *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = (TFLOAT)pMode->m_iWidth / fWidth;
    TFLOAT fScaleY = (TFLOAT)pMode->m_iHeight / fHeight;
    *a_pfX /= fScaleX;
    *a_pfY /= fScaleY;
}

void TUnk7F038FFC::Unk7()
{
    m_fScaleX = m_pDisplayContext->m_fScaleX;
    m_fScaleY = m_pDisplayContext->m_fScaleY;
    TRenderDisplayMode *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = (TFLOAT)pMode->m_iWidth / fWidth;
    TFLOAT fScaleY = (TFLOAT)pMode->m_iHeight / fHeight;
    m_pDisplayContext->m_fScaleX = fScaleX;
    m_pDisplayContext->m_fScaleY = fScaleY;
    m_pDisplayContext->BeginScene();
}

void TUnk7F038FFC::Unk8()
{
    m_pDisplayContext->EndScene();
    m_pDisplayContext->m_fScaleX = m_fScaleX;
    m_pDisplayContext->m_fScaleY = m_fScaleY;
}

void TUnk7F038FFC::SetMaterial(void *a_pMaterial)
{
    if (!a_pMaterial)
        a_pMaterial = m_pShader->m_pFillMaterial;
    m_pShader->SetMaterial((ASpriteMaterial *)a_pMaterial);
}

void TUnk7F038FFC::SetTransform(const T2GUITransform &a_rTransform)
{
    TUnk7F2AE894::SetTransform(a_rTransform);
    TMatrix44 mTransform;
    mTransform.Set(m_oTransform.m_aVectors[0].x, m_oTransform.m_aVectors[0].y, 0.0f, 0.0f,
                   m_oTransform.m_aVectors[1].x, m_oTransform.m_aVectors[1].y, 0.0f, 0.0f,
                   0.0f, 0.0f, 1.0f, 0.0f,
                   m_oTransform.m_aVectors[2].x, m_oTransform.m_aVectors[2].y, 0.0f, 1.0f);
    m_pShader->SetTransform(mTransform);
}

void TUnk7F038FFC::RenderRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, const TVector2 &a_rUV0,
                                   const TVector2 &a_rUV1)
{
    m_pShader->Unk7F04BF28(m_iUnk18);
    m_pShader->Unk7F04AE44(a_rMin, a_rUV0, a_rMax, a_rUV1, 0.0f);
}

void TUnk7F038FFC::RenderTriStrip(TVector2 *a_pVertices, TVector2 *a_pUVs, TUINT32 a_uiCount)
{
    m_pShader->Unk7F04BF28(m_iUnk18);
    m_pShader->Unk7F04B288(a_pVertices, a_pUVs, a_uiCount);
}

// ---- TUnk8019570C: the sound loader ----

extern T2GlobalAllocator lbl_80197624;

TUnk8019570C::TUnk8019570C() : m_oUnk4(&lbl_80197624, 10, 10), m_oUnk1C(&lbl_80197624, 10, 10)
{
}

TUnk8019570C::~TUnk8019570C()
{
    m_oUnk4.Clear();
    m_oUnk1C.Clear();
}

void TUnk8019570C::Unk7F0397A4(const TCHAR **a_ppNames, TINT a_iCount)
{
    for (TINT i = 0; i < a_iCount; i++) {
        ASoundBank *pBank = ASoundBank::Find(TPString8::Create(TUnk80196050::GetTPString8Pool(), a_ppNames[i]));
        if (pBank) {
            if (pBank->LoadSounds() == 0)
                ASoundManager::ms_pSingleton->Unk7F03E3F4(pBank);
            Unk7F039960(pBank, 1);
        }
    }
}

void TUnk8019570C::Unk7F039884(const TCHAR **a_ppNames, TINT a_iCount)
{
    for (TINT i = 0; i < a_iCount; i++) {
        ASoundBank *pBank = ASoundBank::Find(TPString8::Create(TUnk80196050::GetTPString8Pool(), a_ppNames[i]));
        if (pBank) {
            if (pBank->LoadSounds() == 0)
                ASoundManager::ms_pSingleton->Unk7F03E3F4(pBank);
            Unk7F0399F0(pBank);
        }
    }
}

void TUnk8019570C::Unk7F039960(void *a_pBank, TINT a_iFlag)
{
    TUnk8019570CEntry oEntry(a_pBank, a_iFlag);
    Vector::Iterator itEnd = m_oUnk4.End();
    Vector::Iterator it = m_oUnk4.Find(oEntry);
    if (itEnd == it)
        m_oUnk4.PushBack(oEntry);
}

void TUnk8019570C::Unk7F0399F0(void *a_pBank)
{
    TUnk8019570CEntry oEntry(a_pBank, 0);
    Vector::Iterator itEnd = m_oUnk1C.End();
    Vector::Iterator it = m_oUnk1C.Find(oEntry);
    if (itEnd == it)
        m_oUnk1C.PushBack(oEntry);
}

void TUnk8019570C::Unk7F039A84(TINT a_iClear)
{
    for (TINT i = 0; i < m_oUnk4.Size(); i++) {
        if (m_oUnk4.At(i).m_pBank) {
            ((ASoundBank *)m_oUnk4.At(i).m_pBank)->UnloadSounds();
            m_oUnk4.At(i).m_iFlag = 0;
        }
    }
    if (a_iClear == 1)
        m_oUnk4.Clear();
}

void TUnk8019570C::Unk7F039B20(TINT a_iClear)
{
    for (TINT i = 0; i < m_oUnk1C.Size(); i++) {
        if (m_oUnk1C.At(i).m_pBank) {
            ((ASoundBank *)m_oUnk1C.At(i).m_pBank)->UnloadSounds();
            m_oUnk1C.At(i).m_iFlag = 0;
        }
    }
    if (a_iClear == 1)
        m_oUnk1C.Clear();
}

// Template copies in the original (a list of ints with a pool behind it).
void TSoundIndexList::Push(const TINT &a_riIndex)
{
    Node *pNode = m_pAllocator->New<Node, TINT>(a_riIndex);
    pNode->InsertBefore(&m_oRoot);
}

void TSoundIndexList::Clear()
{
    T2GenericDList::Node *pNode;
    while ((pNode = m_oRoot.m_pNext) != &m_oRoot) {
        pNode->Remove();
        m_pAllocator->Free(pNode);
    }
}
