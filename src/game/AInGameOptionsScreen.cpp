// Unit 0x7F1CBA30-0x7F1CD46C: AOptionsSave and the options screen AInGameOptionsScreen.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/TPString8.h"
#include "game/AGUIMenu.h"
#include "game/AInGameMenuScreen.h"
#include "game/AInGameOptionsScreen.h"
#include "game/AInGameMessageScreen.h"
#include "game/APlasmaBackground.h"
#include "game/AWeaponUpgradeList.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/AMusicManager.h"
#include "game/AInGameTwoEntryScreen.h"
#include "game/AInGameMainMenuState.h"
#include "game/ANickToonsWorldState.h"
#include "game/ALivesManager.h"
#include "game/AGUIFadingText.h"
#include "game/AHudPlayerIconRow.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/APlayerManager.h"
#include "game/AGUISystem.h"
#include "game/AHudData.h"
#include "game/ACheatManager.h"
#include "toshi/TMath.h"
#include "game/AGoddardSaveState.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AInputMapManager.h"
#include "game/ASSeqState.h"
#include "game/T2GUITextureSection.h"
#include "game/AFonts.h"
#include "game/AInputDeviceManager.h"
#include "game/AVibratorManager.h"
#include "game/AControllerRemovedState.h"
#include "toshi/TColor.h"
#include "game/AGameStateController.h"
#include "game/ALocaleString.h"

// --- AOptionsSave and the options screen AInGameOptionsScreen ---

AOptionsSave::AOptionsSave(AInGameOptionsScreen *a_pScreen)
    : SaveLoadSKU(g_oTheApp.m_pSaveFile, 1)
{
    m_pScreen = a_pScreen;
}

void AOptionsSave::OnRemoval()
{
    m_pScreen->OnQuestionDone(m_iResult == 1);
    SaveLoadSKU::OnRemoval();
}

void AInGameOptionsScreen::OnQuestionDone(TINT a_iFlag)
{
    ShowEntries(1);
    if (a_iFlag == 1) {
        m_iChoice = 3;
    } else {
        if (m_pState->m_pPlasma)
            m_pState->m_pPlasma->m_uiFlags |= 1;
        m_iChoice = 5;
    }
}

AInGameOptionsScreen::AInGameOptionsScreen(AInGameMainMenuState *a_pState, TINT a_iFlag)
    : AInGameMenuScreen(a_pState, 5), m_pSoundVolume(TNULL), m_pMusicVolume(TNULL), m_pSpeakerToggle(TNULL),
      m_pVibrationToggle(TNULL), m_fUpdateTime(0.0f), m_fOldMusicVolume(0.0f), m_fOldSoundVolume(0.0f), m_iFirstUpdate(1), m_iOpenedFromPause(a_iFlag),
      m_iOldSpeakerOption(0), m_iOldVibrationOption(0)
{
    m_iChoice = 5;
    m_pSelf = this;
    if (a_iFlag == 0)
        RebuildMenu(4);
}

AInGameOptionsScreen::~AInGameOptionsScreen()
{
}

void AInGameOptionsScreen::Open()
{
    AHudMenuColours *pLook = AHudData::ms_pSingleton->m_pColours;
    TUINT32 uiColour30 = MakeColourFromFloats(pLook->m_afChosenColour[0], pLook->m_afChosenColour[1], pLook->m_afChosenColour[2], 1.0f);
    TUINT32 uiColour0C = MakeColourFromFloats(pLook->m_afSelectedColour[0], pLook->m_afSelectedColour[1], pLook->m_afSelectedColour[2], 1.0f);
    TUINT32 uiColour18 = MakeColourFromFloats(pLook->m_afEnabledColour[0], pLook->m_afEnabledColour[1], pLook->m_afEnabledColour[2], 1.0f);
    TUINT32 uiColour24 = MakeColourFromFloats(pLook->m_afDisabledColour[0], pLook->m_afDisabledColour[1], pLook->m_afDisabledColour[2], 1.0f);
    TUINT32 uiColour = MakeColourFromFloats(pLook->m_afColour[0], pLook->m_afColour[1], pLook->m_afColour[2], 1.0f);

    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_OPTIONS_TITLE));

    if (m_iOpenedFromPause == 1) {
        AGUIMenuToggleRecord oEntry;
        oEntry.m_pFont = g_pMediumFont;
        oEntry.m_pMaterial = T2GUITextureSectionManager::GetTextureSection("HighlightBarMenu");
        oEntry.m_uiColour = uiColour;
        oEntry.m_wszTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_VIBRATION);
        oEntry.m_wszOn = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_ON);
        oEntry.m_wszOff = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_OFF);
        oEntry.m_fPictureWidth = pLook->m_fPictureWidth;
        oEntry.m_fWidth = pLook->m_fVibrationEntryWidth;
        oEntry.m_fMargin = pLook->m_fMargin;
        oEntry.m_fTextScale = pLook->m_fTextScale;
        oEntry.m_fHeightScale = pLook->m_fHeightScale;
        m_pVibrationToggle = m_pMenu->AddToggleEntry(oEntry, TNULL, &m_pSelf);
    }

    {
        AGUIMenuToggleRecord oEntry;
        oEntry.m_pFont = g_pMediumFont;
        oEntry.m_pMaterial = T2GUITextureSectionManager::GetTextureSection("HighlightBarMenu");
        oEntry.m_uiColour = uiColour;
        oEntry.m_wszTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_SOUNDTYPE);
        oEntry.m_wszOn = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_STEREO);
        oEntry.m_wszOff = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_MONO);
        oEntry.m_fPictureWidth = pLook->m_fPictureWidth;
        oEntry.m_fWidth = pLook->m_fEntryWidth;
        oEntry.m_fMargin = pLook->m_fMargin;
        oEntry.m_fTextScale = pLook->m_fTextScale;
        oEntry.m_fHeightScale = pLook->m_fHeightScale;
        m_pSpeakerToggle = m_pMenu->AddToggleEntry(oEntry, TNULL, &m_pSelf);

        AGUIMenuSliderRecord oRecord;
        oRecord.m_pBarPicture = T2GUITextureSectionManager::GetTextureSection("HighlightBarMenu");
        oRecord.m_pKnobPicture = T2GUITextureSectionManager::GetTextureSection("scroll3");
        oRecord.m_pTrackPicture = T2GUITextureSectionManager::GetTextureSection("scroll1");
        oRecord.m_pLeftEndPicture = T2GUITextureSectionManager::GetTextureSection("scroll0");
        oRecord.m_pRightEndPicture = T2GUITextureSectionManager::GetTextureSection("scroll2");
        oRecord.m_fMargin = pLook->m_fMargin;
        oRecord.m_uiSelectedColour = uiColour0C;
        oRecord.m_uiKnobColour = uiColour18;
        oRecord.m_uiDisabledColour = uiColour24;
        oRecord.m_uiKnobSelectedColour = uiColour30;
        oRecord.m_uiBarColour = uiColour;
        oRecord.m_fTrackLength = AHudData::ms_pSingleton->m_pMenu->m_fTrackLength1;
        oRecord.m_fBarWidth = AHudData::ms_pSingleton->m_pMenu->m_fSliderBarWidth;
        oRecord.m_fTextWidth = AHudData::ms_pSingleton->m_pMenu->m_fSliderTextWidth;
        oRecord.m_fLabelWidth = AHudData::ms_pSingleton->m_pMenu->m_fSliderLabelWidth;
        oRecord.m_wszLabel = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_SOUND_FX_VOLUME);
        oRecord.m_pFont = g_pMediumFont;
        oRecord.m_fTextScale = pLook->m_fTextScale;
        oRecord.m_fScale = pLook->m_fHeightScale;
        m_pSoundVolume = m_pMenu->AddSliderEntry(&oRecord, TNULL, &m_pSelf);
    }

    {
        AGUIMenuSliderRecord oRecord;
        oRecord.m_pBarPicture = T2GUITextureSectionManager::GetTextureSection("HighlightBarMenu");
        oRecord.m_pKnobPicture = T2GUITextureSectionManager::GetTextureSection("scroll3");
        oRecord.m_pTrackPicture = T2GUITextureSectionManager::GetTextureSection("scroll1");
        oRecord.m_pLeftEndPicture = T2GUITextureSectionManager::GetTextureSection("scroll0");
        oRecord.m_pRightEndPicture = T2GUITextureSectionManager::GetTextureSection("scroll2");
        oRecord.m_fMargin = pLook->m_fMargin;
        oRecord.m_uiSelectedColour = uiColour0C;
        oRecord.m_uiKnobColour = uiColour18;
        oRecord.m_uiDisabledColour = uiColour24;
        oRecord.m_uiKnobSelectedColour = uiColour30;
        oRecord.m_uiBarColour = uiColour;
        oRecord.m_fTrackLength = AHudData::ms_pSingleton->m_pMenu->m_fTrackLength2;
        oRecord.m_fBarWidth = AHudData::ms_pSingleton->m_pMenu->m_fSliderBarWidth;
        oRecord.m_fTextWidth = AHudData::ms_pSingleton->m_pMenu->m_fSliderTextWidth;
        oRecord.m_fLabelWidth = AHudData::ms_pSingleton->m_pMenu->m_fSliderLabelWidth;
        oRecord.m_wszLabel = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_MUSIC_VOLUME);
        oRecord.m_pFont = g_pMediumFont;
        oRecord.m_fTextScale = pLook->m_fTextScale;
        oRecord.m_fScale = pLook->m_fHeightScale;
        m_pMusicVolume = m_pMenu->AddSliderEntry(&oRecord, TNULL, &m_pSelf);
    }

    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_DONE), (void (*)(void *))BackCallback, &m_pSelf,
                         TNULL, -1.0f, -1.0f)
        ->SetAttachment(3, 3);

    m_pSoundVolume->SetValue(
        ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame")));
    m_pMusicVolume->SetValue(
        ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "Music")));
    m_fOldSoundVolume = m_pSoundVolume->m_fValue;
    m_fOldMusicVolume = m_pMusicVolume->m_fValue;

    UpdateSpeakerOption();
    if (m_iOpenedFromPause == 1)
        UpdateVibrationOption();
    m_pMenu->LayOut(-1, 0.0f, 0.0f, -1.0f, 50.0f);
    m_iOldSpeakerOption = m_pSpeakerToggle->m_iValue;
    if (m_iOpenedFromPause == 1)
        m_iOldVibrationOption = m_pVibrationToggle->m_iValue;
    AInGameMenuScreen::Open();
}

void AInGameOptionsScreen::Close()
{
}

TBOOL AInGameOptionsScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TBOOL bResult = TFALSE;
    TInputDevice *pSource = a_pEvent->m_pSource;
    if (m_pDevice == pSource || m_iOpenedFromPause == 0) {
        bResult = m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
        if (a_pEvent->m_eEventType == 0 || a_pEvent->m_eEventType == 2) {
            switch (a_iCommand) {
            case 0x12:
            case 0x13:
                PlayVolumeSound();
                break;
            }
        }
    }
    return bResult;
}

TBOOL AInGameOptionsScreen::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    TInputDevice *pSource = a_pEvent->m_pSource;
    if (m_pDevice == pSource || m_iOpenedFromPause == 0) {
        if (a_pEvent->m_eEventType == 2) {
            switch (a_pEvent->m_iDoodad) {
            case 0x10002:
            case 0x10004:
            case 0x10012:
            case 0x10014:
                PlayVolumeSound();
                break;
            }
        }
        return AInGameMenuScreen::ProcessInput(a_pEvent);
    }
    return TFALSE;
}

void AInGameOptionsScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iChoice = 4;

    // The music plays only while its slider is not selected.
    if (m_iOpenedFromPause == 1) {
        AMusicManager *pMusic = AMusicManager::ms_pSingleton;
        if (m_pMusicVolume == m_pMenu->m_pHighlightBar->m_pSelected) {
            if (m_iFirstUpdate == 1) {
                ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "Music"), 0);
                m_iFirstUpdate = 0;
                pMusic->m_iPlaysNext = 1;
            }
        } else if (m_iFirstUpdate == 0) {
            pMusic->m_iPlaysNext = 0;
            ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "Music"), 1);
            m_iFirstUpdate = 1;
        }
    }

    switch (m_iChoice) {
    case 2:
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame"),
                                                  GetSoundVolume(), 0.0f);
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "GUI"),
                                                  GetSoundVolume(), 0.0f);
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "VO"),
                                                  GetSoundVolume(), 0.0f);
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "Music"),
                                                  GetMusicVolume(), 0.0f);
        g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings.SetSoundVolume(GetSoundVolume());
        g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings.SetMusicVolume(GetMusicVolume());
        if (m_iOpenedFromPause == 1) {
            AInGamePauseScreen *pScreen = new AInGamePauseScreen(m_pState);
            pScreen->SetDevice(m_pDevice);
            SwitchTo(pScreen);
            return;
        }
        if (m_iOpenedFromPause == 0) {
            ShowEntries(0);
            AOptionsSave *pSave = new AOptionsSave(this);
            pSave->SaveOptions();
            AGameStateController::ms_pSingleton->PushState(pSave);
            return;
        }
        break;
    case 4:
        m_pSoundVolume->SetValue(m_fOldSoundVolume);
        m_pMusicVolume->SetValue(m_fOldMusicVolume);
        SetSpeakerOption(m_iOldSpeakerOption);
        UpdateSpeakerOption();
        if (m_iOpenedFromPause == 1) {
            SetVibrationOption(m_iOldVibrationOption, 0, 1);
            UpdateVibrationOption();
        }
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame"),
                                                  GetSoundVolume(), 0.0f);
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "GUI"),
                                                  GetSoundVolume(), 0.0f);
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "VO"),
                                                  GetSoundVolume(), 0.0f);
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "Music"),
                                                  GetMusicVolume(), 0.0f);
        if (m_iOpenedFromPause == 1) {
            AInGamePauseScreen *pScreen = new AInGamePauseScreen(m_pState);
            pScreen->SetDevice(m_pDevice);
            SwitchTo(pScreen);
            return;
        }
        if (m_iOpenedFromPause == 0) {
            m_pState->RequestClose();
            SwitchTo(TNULL);
            return;
        }
        break;
    case 3:
        m_pState->RequestClose();
        SwitchTo(TNULL);
        return;
    }

    SetSpeakerOption(m_pSpeakerToggle->m_iValue);
    if (m_iOpenedFromPause == 1)
        SetVibrationOption(m_pVibrationToggle->m_iValue, 0, 0);

    // Every 0.1 seconds, the volumes follow the sliders.
    if (m_fUpdateTime < 0.1f) {
        m_fUpdateTime += a_fDeltaTime;
    } else {
        m_fUpdateTime = 0.0f;
        TFLOAT fSound = GetSoundVolume();
        TFLOAT fMusic = GetMusicVolume();
        if (fSound != ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame")))
            ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame"),
                                                      fSound, 0.0f);
        if (fSound != ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "GUI")))
            ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "GUI"),
                                                      fSound, 0.0f);
        if (fSound != ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "VO")))
            ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "VO"),
                                                      fSound, 0.0f);
        if (fMusic != ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "Music")))
            ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "Music"),
                                                      fMusic, 0.0f);
    }
}

void AInGameOptionsScreen::OnActivate()
{
}

void AInGameOptionsScreen::OnDeactivate()
{
}

void AInGameOptionsScreen::BackCallback(AInGameOptionsEntry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iChoice = 2;
}

TFLOAT AInGameOptionsScreen::GetSoundVolume()
{
    return m_pSoundVolume->m_fValue;
}

TFLOAT AInGameOptionsScreen::GetMusicVolume()
{
    return m_pMusicVolume->m_fValue;
}

void AInGameOptionsScreen::PlayVolumeSound()
{
    AGUIMenuSlider *pSelected = (AGUIMenuSlider *)m_pMenu->m_pHighlightBar->m_pSelected;
    if (pSelected == m_pSoundVolume) {
        ASoundManager::ms_pSingleton->PlayCueEx(7, pSelected->m_fValue, 0, 0.0f, -1, -2, -1);
    }
}

void AInGameOptionsScreen::SetSpeakerOption(TINT a_iMode)
{
    if (a_iMode == 0) {
        if (ASoundManager::ms_pSingleton->GetMusicMode() != 4)
            ASoundManager::ms_pSingleton->SetSpeakerMode(4);
    } else if (a_iMode == 1) {
        if (ASoundManager::ms_pSingleton->GetMusicMode() != 2)
            ASoundManager::ms_pSingleton->SetSpeakerMode(2);
    }
}

void AInGameOptionsScreen::UpdateSpeakerOption()
{
    TINT iMode = ASoundManager::ms_pSingleton->GetMusicMode();
    if (iMode == 4)
        m_pSpeakerToggle->SetValue(0, 0);
    else if (iMode == 2)
        m_pSpeakerToggle->SetValue(1, 0);
}

void AInGameOptionsScreen::ShowEntries(TINT a_bShow)
{
    m_pMenu->Show(a_bShow);
    m_pSoundVolume->SetFlag(1, a_bShow);
    m_pMusicVolume->SetFlag(1, a_bShow);
    m_pSpeakerToggle->SetFlag(1, a_bShow);
    if (m_iOpenedFromPause == 1)
        m_pVibrationToggle->SetFlag(1, a_bShow);
}

void AInGameOptionsScreen::SetVibrationOption(TINT a_iValue, TINT a_iUnk, TINT a_bNoTest)
{
    if (a_iValue == 0) {
        if (m_iOpenedFromPause == 0) {
            if (((AVibratorManager::ms_pSingleton->m_iFlags & 1) == 0 || a_iUnk == 1) && a_bNoTest == 0) {
                RumbleAllDevices();
                AVibratorManager::ms_pSingleton->SetEnabled(1);
            }
        } else {
            SetControllerVibration(1);
        }
    } else if (a_iValue == 1) {
        if (m_iOpenedFromPause == 0) {
            if (AVibratorManager::ms_pSingleton->m_iFlags & 1)
                AVibratorManager::ms_pSingleton->SetEnabled(0);
        } else {
            SetControllerVibration(0);
        }
    }
}

void AInGameOptionsScreen::SetControllerVibration(TINT a_bOff)
{
    if (m_pDevice && AInputDeviceManager::IsSingletonCreated() == TTRUE) {
        TClass *pClass = &TInputDeviceController::ms_oClass;
        if (m_pDevice->GetClass()->IsA(pClass) == TTRUE) {
            TInputDevice *pDevice = m_pDevice;
            ADeviceCommand oCommand = AInputDeviceManager::ms_pSingleton->GetCommandFor(pDevice);
            TINT iIndex = AInputDeviceManager::ms_pSingleton->GetPort(oCommand);
            if (a_bOff != AInputDeviceManager::ms_pSingleton->IsVibrationOn(iIndex)) {
                if (pDevice == AInputDeviceManager::ms_pSingleton->GetFirstDevice())
                    g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings.SetFlag(a_bOff);
                AInputDeviceManager::ms_pSingleton->SetVibration(a_bOff, iIndex);
                TINT iController = APlayerManager::ms_pSingleton->GetPlayerIndex(pDevice);
                if (iController != 5 && a_bOff == 1)
                    RumblePlayer(iController);
            }
        }
    }
}

void AInGameOptionsScreen::UpdateVibrationOption()
{
    if (m_iOpenedFromPause == 0) {
        if (AVibratorManager::ms_pSingleton->m_iFlags & 1)
            m_pVibrationToggle->SetValue(0, 0);
        else
            m_pVibrationToggle->SetValue(1, 0);
    } else {
        TVibrator *pCommand = AInputDeviceManager::ms_pSingleton->GetVibrator(m_pDevice);
        if (pCommand) {
            if (pCommand->m_uiFlags & 1)
                m_pVibrationToggle->SetValue(0, 0);
            else
                m_pVibrationToggle->SetValue(1, 0);
        }
    }
}

AOptionsSave::~AOptionsSave()
{
}
