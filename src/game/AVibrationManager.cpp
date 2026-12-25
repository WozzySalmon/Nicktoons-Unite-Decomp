// Unit 0x7F02F338-0x7F02FE88: AVibrationManager (the singleton at AVibrationManager::ms_pSingleton)
// and AVibratorManager.
#include <new>
#include "game/AGUIMenu.h"
#include "toshi/TObject.h"
#include "game/AJoinManager.h"
#include "game/AVibrationManager.h"
#include "game/AVibratorManager.h"
#include "game/AGUIAudioContext.h"
#include "game/APlayerManager.h"
#include "game/AMenuFont.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALoadingScreenState.h"
#include "game/AElektronFont.h"
#include "game/APlayerEntity.h"
#include "game/AApplication.h"
#include "game/AVibrationPattern.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/TInputDeviceController.h"

// Other units' functions and objects.
AVibratorManager *AVibratorManager::ms_pSingleton = TNULL;

// The ten controller-glyph tables in this unit's .data. The first has four
// records, the others two; the values are the floats the game uses for the
// button prompts (0.25, 0.5, 0.75, 0.1, 0.2, 0.3, 0.4, 0.6, 0.3, 0.6, 0.9).
static AVibrationStep s_aVibrationWave[4] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.25f, { 0, 0, 0, 1 } },
    { 0.50f, { 0, 0, 0, 0 } },
    { 0.75f, { 0, 0, 0, 2 } },
};

static AVibrationStep s_aVibration100ms[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.10f, { 0, 0, 0, 2 } },
};

static AVibrationStep s_aVibration200ms[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.20f, { 0, 0, 0, 2 } },
};

static AVibrationStep s_aVibration300ms[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.30f, { 0, 0, 0, 2 } },
};

static AVibrationStep s_aVibration200msB[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.20f, { 0, 0, 0, 2 } },
};

static AVibrationStep s_aVibration400ms[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.40f, { 0, 0, 0, 2 } },
};

static AVibrationStep s_aVibration600ms[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.60f, { 0, 0, 0, 2 } },
};

static AVibrationStep s_aVibration300msB[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.30f, { 0, 0, 0, 2 } },
};

static AVibrationStep s_aVibration600msB[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.60f, { 0, 0, 0, 2 } },
};

static AVibrationStep s_aVibration900ms[2] = {
    { 0.00f, { 0, 0, 0, 0 } },
    { 0.90f, { 0, 0, 0, 2 } },
};

static AVibrationPattern s_aVibrationPatterns[10] = {
    { s_aVibrationWave, 4 },
    { s_aVibration100ms, 2 },
    { s_aVibration200ms, 2 },
    { s_aVibration300ms, 2 },
    { s_aVibration200msB, 2 },
    { s_aVibration400ms, 2 },
    { s_aVibration600ms, 2 },
    { s_aVibration300msB, 2 },
    { s_aVibration600msB, 2 },
    { s_aVibration900ms, 2 },
};

void RunScript(TINT a_i0, TINT a_i1) __asm__("RunScript__9TVibratorPQ224TInputGCDeviceController12MotorCommandi");

TBOOL Create(TVibrator *a_pEntry) __asm__("Create__9TVibratorP24TInputGCDeviceController");

void *T2GUIFontManager_FindFont(const char *a_szName) __asm__("FindFont__16T2GUIFontManagerPCc");

void T2GUIFontManager_ReleaseFont(void *a_pFont) __asm__("ReleaseFont__16T2GUIFontManagerP9T2GUIFont");

AVibrationManager::AVibrationManager()
{
    AVibrationEffect *p = m_aEntries.GetArray();
    for (TINT i = 0; i < 32; i++) {
        p->m_iPlayer = 5;
        p->m_fTimeLeft = -1.0f;
        p->m_fDuration = 0.0f;
        p->m_iPriority = TNULL;
        p->m_iRepeats = 0;
        p->m_iEffect = -1;
        p->m_pSounds = TNULL;
        p->m_iNumSounds = 0;
        p++;
    }
    m_i404 = -1;
    m_iDisabled = 0;
}

AVibrationManager::~AVibrationManager()
{
    Reset();
}

void AVibrationManager::Update(TFLOAT a_fDeltaTime)
{
    TINT ai00[4], ai18[4];
    for (TINT i = 0; i < 4; i++) {
        ai00[i] = -1;
        ai18[i] = -1;
    }
    AVibrationEffect *pEntries = m_aEntries.GetArray();
    for (TINT i = 0; i < 32; i++) {
        AVibrationEffect *p = &pEntries[i];
        if (p->m_fTimeLeft < 0.0f) {
            if (p->m_iRepeats == 1)
                p->m_fTimeLeft = p->m_fDuration;
            else {
                p->m_iPlayer = 5;
                p->m_fTimeLeft = -1.0f;
                p->m_fDuration = 0.0f;
                p->m_iPriority = TNULL;
                p->m_iRepeats = 0;
                p->m_iEffect = -1;
                p->m_pSounds = TNULL;
                p->m_iNumSounds = 0;
            }
        }
        if (p->m_fTimeLeft == p->m_fDuration && p->m_iPlayer != 5) {
            TINT iIndex = p->m_iPlayer;
            if (CheckHigherPriority(ai18[iIndex], p->m_iPriority) == TTRUE) {
                ai00[iIndex] = i;
                ai18[iIndex] = p->m_iPriority;
            }
        }
    }
    if (AInputDeviceManager::IsSingletonCreated() == TTRUE && APlayerManager::IsSingletonCreated() == TTRUE) {
        AInputDeviceManager *pInput = AInputDeviceManager::ms_pSingleton;
        APlayerManager *pManager = APlayerManager::ms_pSingleton;
        for (TINT i = 0; i < 4; i++) {
            TINT iIndex = ai00[i];
            APlayerEntity *pPlayer = pManager->GetPlayer(i);
            if (pPlayer != TNULL && iIndex != -1) {
                if (pPlayer->IsPlayerControlled() == TTRUE && pManager->m_aiControllers[i] != 0) {
                    TInputDevice *pDevice = (TInputDevice *)pManager->m_aiControllers[i];
                    TVibrator *pMap = pInput->GetVibrator(pDevice);
                    if (pMap != TNULL && m_iDisabled == 0) {
                        AVibrationEffect *p = &pEntries[iIndex];
                        reinterpret_cast<TVibrator *>(pMap)->RunScript(
                            (TInputGCDeviceController::MotorCommand *)p->m_pSounds, p->m_iNumSounds);
                    }
                }
            }
        }
    }
    for (TINT i = 0; i < 32; i++) {
        AVibrationEffect *p = &pEntries[i];
        if (p->m_iEffect != -1 && p->m_fTimeLeft >= 0.0f)
            p->m_fTimeLeft -= a_fDeltaTime;
    }
}

void AVibrationManager::Reset()
{
    AVibrationEffect *p = m_aEntries.GetArray();
    for (TINT i = 0; i < 32; i++) {
        p->m_iPlayer = 5;
        p->m_fTimeLeft = -1.0f;
        p->m_fDuration = 0.0f;
        p->m_iPriority = TNULL;
        p->m_iRepeats = 0;
        p->m_iEffect = -1;
        p->m_pSounds = TNULL;
        p->m_iNumSounds = 0;
        p++;
    }
}

void AVibrationManager::Stop(TINT a_iIndex)
{
    AVibrationEffect *pEntries = m_aEntries.GetArray();
    AVibrationEffect *pEntry = &pEntries[a_iIndex];
    pEntry->Reset();
}

TINT AVibrationManager::PlayByStrength(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    return Play(a_i0, ChooseEffect(a_i1, a_i2), a_i3, a_i4);
}

TINT AVibrationManager::Play(TINT a_i0, TINT a_iSound, TINT a_i2, TINT a_i3)
{
    AVibrationEffect entry;
    entry.Reset();
    entry.m_iPlayer = a_i0;
    entry.m_iPriority = a_i2;
    entry.m_iEffect = a_iSound;
    GetEffect(a_iSound, &entry.m_pSounds, &entry.m_iNumSounds);
    TFLOAT f = GetEffectLength(entry.m_iEffect);
    entry.m_iRepeats = a_i3;
    entry.m_fTimeLeft = f;
    entry.m_fDuration = f;
    return AddRequest(entry);
}

TBOOL AVibrationManager::CheckHigherPriority(TINT a_i0, TINT a_i1)
{
    if (a_i1 == 999)
        return TTRUE;
    return a_i1 > a_i0;
}

TINT AVibrationManager::AddRequest(const AVibrationEffect &a_rEntry)
{
    TINT i = FindFreeRequest();
    if (i == -1)
        return -1;
    m_aEntries[i] = a_rEntry;
    return i;
}

TINT AVibrationManager::FindFreeRequest()
{
    TINT iLast = m_i404;
    TINT i = iLast + 1;
    do {
        if (i == 32)
            i = 0;
        if (i == iLast) {
            i = -1;
            break;
        }
        AVibrationEffect *pEntry = &m_aEntries[i];
        if (pEntry->m_fTimeLeft < 0.0f)
            break;
        i++;
    } while (TTRUE);
    if (i != -1)
        m_i404 = i;
    return i;
}

TINT AVibrationManager::ChooseEffect(TINT a_i0, TINT a_i1)
{
    switch (a_i0) {
    case 0:
        switch (a_i1) {
        case 0: return 9;
        case 1: return 8;
        case 2: return 7;
        }
        break;
    case 1:
        switch (a_i1) {
        case 0: return 6;
        case 1: return 5;
        case 2: return 4;
        }
        break;
    case 2:
        switch (a_i1) {
        case 0: return 3;
        case 1: return 2;
        case 2: return 1;
        }
        break;
    }
    return -1;
}

TFLOAT AVibrationManager::GetEffectLength(TINT a_iIndex)
{
    const AVibrationStep *pSounds = TNULL;
    TINT iCount = 0;
    if (GetEffect(a_iIndex, &pSounds, &iCount) == 1) {
        const AVibrationStep *pEnd = pSounds + iCount;
        return pEnd[-1].m_fValue;
    }
    return -1.0f;
}

TBOOL AVibrationManager::GetEffect(TINT a_iIndex, const AVibrationStep **a_ppSounds, TINT *a_pCount)
{
    AVibratorManager *pSingleton = AVibratorManager::ms_pSingleton;
    if (pSingleton != TNULL)
        return pSingleton->GetPattern(a_iIndex, a_ppSounds, a_pCount);
    return TFALSE;
}

AVibratorManager::AVibratorManager()
{
    m_pEntries = TNULL;
    m_iCount = 0;
    m_iFlags = 0;
    ms_pSingleton = this;
}

AVibratorManager::~AVibratorManager()
{
    ms_pSingleton = TNULL;
}

TBOOL AVibratorManager::CreateVibrators()
{
    m_pEntries = new TVibrator[4];
    m_iCount = 4;
    m_iFlags = 1;
    SetEnabled(g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings.m_bVibration == 1);
    return TTRUE;
}

void AVibratorManager::UpdateVibrators(TFLOAT a_fValue)
{
    if (((m_iFlags & 1) || AJoinManager::ms_pSingleton->m_iJoinMode == 0) && !(m_iFlags & 2)) {
        for (TINT i = 0; i < m_iCount; i++)
            m_pEntries[i].Update(a_fValue);
    }
}

void AVibratorManager::DestroyVibrators()
{
    if (m_pEntries != TNULL) {
        delete[] m_pEntries;
    }
    m_pEntries = TNULL;
    m_iCount = 0;
}

void AVibratorManager::SetPaused(TINT a_iValue)
{
    for (TINT i = 0; i < m_iCount; i++)
        m_pEntries[i].Pause(a_iValue);
    m_iFlags = (a_iValue != 0) ? (m_iFlags | 2) : (m_iFlags & ~2);
}

void AVibratorManager::SetEnabled(TINT a_iValue)
{
    g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings.SetFlag(a_iValue);
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pEntries[i].m_pController != TNULL)
            m_pEntries[i].Enable(a_iValue);
    }
    m_iFlags = (a_iValue != 0) ? (m_iFlags | 1) : (m_iFlags & ~1);
}

TVibrator *AVibratorManager::TakeVibrator()
{
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pEntries[i].m_pController == TNULL) {
            if (Create(&m_pEntries[i]) != 0) {
                m_pEntries[i].Enable(m_iFlags & 1);
                return &m_pEntries[i];
            }
            m_pEntries[i].Destroy();
            return TNULL;
        }
    }
    return TNULL;
}

TBOOL AVibratorManager::GetPattern(TUINT a_iIndex, const AVibrationStep **a_ppSounds, TINT *a_pCount)
{
    if (a_iIndex <= 9) {
        *a_ppSounds = s_aVibrationPatterns[a_iIndex].m_pSounds;
        *a_pCount = s_aVibrationPatterns[a_iIndex].m_iCount;
        return TTRUE;
    }
    *a_ppSounds = TNULL;
    *a_pCount = 0;
    return TFALSE;
}
