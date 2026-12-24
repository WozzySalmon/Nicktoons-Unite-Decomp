// Unit 0x7F1CBA30-0x7F1CD46C: TUnk7F1CBA30 and the options screen TUnk7F1CBB30.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/TPString8.h"
#include "game/TUnk7F20EFA4.h"
#include "game/TUnk7F1CAEC0.h"
#include "game/TUnk7F1CBB30.h"
#include "game/TUnk7F1CEA3C.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F1D08E0.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/AMusicManager.h"
#include "game/TUnk7F1C84DC.h"
#include "game/AInGameMainMenuState.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F20BF94.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80195958.h"
#include "game/TUnk80195698.h"
#include "toshi/TMath.h"
#include "game/AGoddardSaveState.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AInputMapManager.h"
#include "game/ASSeqState.h"
#include "game/T2GUITextureSection.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk801956A0.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk7F02FA7C.h"
#include "game/AControllerRemovedState.h"
#include "toshi/TColor.h"

// --- TUnk7F1CBA30 and the options screen TUnk7F1CBB30 ---

TUnk7F1CBA30::TUnk7F1CBA30(TUnk7F1CBB30 *a_pScreen)
    : SaveLoadSKU(g_oTheApp.m_pUnk68, 1)
{
    m_pScreen = a_pScreen;
}

void TUnk7F1CBA30::OnRemoval()
{
    m_pScreen->OnQuestionDone(m_iResult == 1);
    SaveLoadSKU::OnRemoval();
}

void TUnk7F1CBB30::OnQuestionDone(TINT a_iFlag)
{
    ShowEntries(1);
    if (a_iFlag == 1) {
        m_iUnk08 = 3;
    } else {
        if (m_pState->m_pUnk58)
            m_pState->m_pUnk58->m_uiFlags |= 1;
        m_iUnk08 = 5;
    }
}

TUnk7F1CBB30::TUnk7F1CBB30(AInGameMainMenuState *a_pState, TINT a_iFlag)
    : TUnk7F1CAEC0(a_pState, 5), m_pUnk124(TNULL), m_pUnk128(TNULL), m_pUnk12C(TNULL),
      m_pUnk130(TNULL), m_fUnk134(0.0f), m_fUnk138(0.0f), m_fUnk13C(0.0f), m_iUnk140(1), m_iUnk144(a_iFlag),
      m_iUnk148(0), m_iUnk14C(0)
{
    m_iUnk08 = 5;
    m_pSelf = this;
    if (a_iFlag == 0)
        RebuildMenu(4);
}

TUnk7F1CBB30::~TUnk7F1CBB30()
{
}

void TUnk7F1CBB30::Open()
{
    TUnk8019565C34 *pLook = TUnk8019565C::ms_pSingleton->m_pUnk34;
    TUINT32 uiColour30 = Unk7F211480Colour(pLook->m_afUnk30[0], pLook->m_afUnk30[1], pLook->m_afUnk30[2], 1.0f);
    TUINT32 uiColour0C = Unk7F211480Colour(pLook->m_afUnk0C[0], pLook->m_afUnk0C[1], pLook->m_afUnk0C[2], 1.0f);
    TUINT32 uiColour18 = Unk7F211480Colour(pLook->m_afUnk18[0], pLook->m_afUnk18[1], pLook->m_afUnk18[2], 1.0f);
    TUINT32 uiColour24 = Unk7F211480Colour(pLook->m_afUnk24[0], pLook->m_afUnk24[1], pLook->m_afUnk24[2], 1.0f);
    TUINT32 uiColour = Unk7F211480Colour(pLook->m_afColour[0], pLook->m_afColour[1], pLook->m_afColour[2], 1.0f);

    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(0x163));

    if (m_iUnk144 == 1) {
        TUnk7F20F818 oEntry;
        oEntry.m_pFont = TUnk801956C0::ms_pUnk801956C4;
        oEntry.m_pMaterial = Unk7F2AECAC("HighlightBarMenu");
        oEntry.m_uiColour = uiColour;
        oEntry.m_wszTitle = T2Locale::ms_pSingleton->GetString(0x3BA);
        oEntry.m_wszOn = T2Locale::ms_pSingleton->GetString(0x16F);
        oEntry.m_wszOff = T2Locale::ms_pSingleton->GetString(0x170);
        oEntry.m_fUnk20 = pLook->m_fUnk3C;
        oEntry.m_fUnk24 = pLook->m_fUnk50;
        oEntry.m_fUnk28 = pLook->m_fUnk4C;
        oEntry.m_fUnk18 = pLook->m_fUnk44;
        oEntry.m_fUnk1C = pLook->m_fUnk48;
        m_pUnk130 = m_pMenu->AddToggleEntry(oEntry, TNULL, &m_pSelf);
    }

    {
        TUnk7F20F818 oEntry;
        oEntry.m_pFont = TUnk801956C0::ms_pUnk801956C4;
        oEntry.m_pMaterial = Unk7F2AECAC("HighlightBarMenu");
        oEntry.m_uiColour = uiColour;
        oEntry.m_wszTitle = T2Locale::ms_pSingleton->GetString(0x16C);
        oEntry.m_wszOn = T2Locale::ms_pSingleton->GetString(0x16E);
        oEntry.m_wszOff = T2Locale::ms_pSingleton->GetString(0x16D);
        oEntry.m_fUnk20 = pLook->m_fUnk3C;
        oEntry.m_fUnk24 = pLook->m_fUnk40;
        oEntry.m_fUnk28 = pLook->m_fUnk4C;
        oEntry.m_fUnk18 = pLook->m_fUnk44;
        oEntry.m_fUnk1C = pLook->m_fUnk48;
        m_pUnk12C = m_pMenu->AddToggleEntry(oEntry, TNULL, &m_pSelf);

        TUnk7F213EE8Record oRecord;
        oRecord.m_pSection00 = Unk7F2AECAC("HighlightBarMenu");
        oRecord.m_pSection04 = Unk7F2AECAC("scroll3");
        oRecord.m_pSection08 = Unk7F2AECAC("scroll1");
        oRecord.m_pSection0C = Unk7F2AECAC("scroll0");
        oRecord.m_pSection10 = Unk7F2AECAC("scroll2");
        oRecord.m_fUnk14 = pLook->m_fUnk4C;
        oRecord.m_uiUnk18 = uiColour0C;
        oRecord.m_uiUnk1C = uiColour18;
        oRecord.m_uiUnk20 = uiColour24;
        oRecord.m_uiUnk24 = uiColour30;
        oRecord.m_uiUnk28 = uiColour;
        oRecord.m_fUnk2C = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk00;
        oRecord.m_fUnk30 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk0C;
        oRecord.m_fUnk34 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk10;
        oRecord.m_fUnk38 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk08;
        oRecord.m_wszLabel = T2Locale::ms_pSingleton->GetString(0x164);
        oRecord.m_pFont = TUnk801956C0::ms_pUnk801956C4;
        oRecord.m_fUnk44 = pLook->m_fUnk44;
        oRecord.m_fScale = pLook->m_fUnk48;
        m_pUnk124 = m_pMenu->AddSliderEntry(&oRecord, TNULL, &m_pSelf);
    }

    {
        TUnk7F213EE8Record oRecord;
        oRecord.m_pSection00 = Unk7F2AECAC("HighlightBarMenu");
        oRecord.m_pSection04 = Unk7F2AECAC("scroll3");
        oRecord.m_pSection08 = Unk7F2AECAC("scroll1");
        oRecord.m_pSection0C = Unk7F2AECAC("scroll0");
        oRecord.m_pSection10 = Unk7F2AECAC("scroll2");
        oRecord.m_fUnk14 = pLook->m_fUnk4C;
        oRecord.m_uiUnk18 = uiColour0C;
        oRecord.m_uiUnk1C = uiColour18;
        oRecord.m_uiUnk20 = uiColour24;
        oRecord.m_uiUnk24 = uiColour30;
        oRecord.m_uiUnk28 = uiColour;
        oRecord.m_fUnk2C = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk04;
        oRecord.m_fUnk30 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk0C;
        oRecord.m_fUnk34 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk10;
        oRecord.m_fUnk38 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk08;
        oRecord.m_wszLabel = T2Locale::ms_pSingleton->GetString(0x165);
        oRecord.m_pFont = TUnk801956C0::ms_pUnk801956C4;
        oRecord.m_fUnk44 = pLook->m_fUnk44;
        oRecord.m_fScale = pLook->m_fUnk48;
        m_pUnk128 = m_pMenu->AddSliderEntry(&oRecord, TNULL, &m_pSelf);
    }

    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x167), (void (*)(void *))BackCallback, &m_pSelf,
                         TNULL, -1.0f, -1.0f)
        ->SetAttachment(3, 3);

    m_pUnk124->SetValue(
        ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame")));
    m_pUnk128->SetValue(
        ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music")));
    m_fUnk13C = m_pUnk124->m_fValue;
    m_fUnk138 = m_pUnk128->m_fValue;

    UpdateSpeakerOption();
    if (m_iUnk144 == 1)
        UpdateVibrationOption();
    m_pMenu->LayOut(-1, 0.0f, 0.0f, -1.0f, 50.0f);
    m_iUnk148 = m_pUnk12C->m_iValue;
    if (m_iUnk144 == 1)
        m_iUnk14C = m_pUnk130->m_iValue;
    TUnk7F1CAEC0::Open();
}

void TUnk7F1CBB30::Close()
{
}

TBOOL TUnk7F1CBB30::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TBOOL bResult = TFALSE;
    TInputDevice *pSource = a_pEvent->m_pSource;
    if (m_pDevice == pSource || m_iUnk144 == 0) {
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

TBOOL TUnk7F1CBB30::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    TInputDevice *pSource = a_pEvent->m_pSource;
    if (m_pDevice == pSource || m_iUnk144 == 0) {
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
        return TUnk7F1CAEC0::ProcessInput(a_pEvent);
    }
    return TFALSE;
}

void TUnk7F1CBB30::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iUnk08 = 4;

    // The music plays only while its slider is not selected.
    if (m_iUnk144 == 1) {
        AMusicManager *pMusic = AMusicManager::ms_pSingleton;
        if (m_pUnk128 == m_pMenu->m_pUnkC->m_pUnkB8) {
            if (m_iUnk140 == 1) {
                ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"), 0);
                m_iUnk140 = 0;
                pMusic->m_iUnk44 = 1;
            }
        } else if (m_iUnk140 == 0) {
            pMusic->m_iUnk44 = 0;
            ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"), 1);
            m_iUnk140 = 1;
        }
    }

    switch (m_iUnk08) {
    case 2:
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame"),
                                                  GetSoundVolume(), 0.0f);
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI"),
                                                  GetSoundVolume(), 0.0f);
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO"),
                                                  GetSoundVolume(), 0.0f);
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"),
                                                  GetMusicVolume(), 0.0f);
        g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0.SetSoundVolume(GetSoundVolume());
        g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0.SetMusicVolume(GetMusicVolume());
        if (m_iUnk144 == 1) {
            TUnk7F1CDE44 *pScreen = new TUnk7F1CDE44(m_pState);
            pScreen->SetDevice(m_pDevice);
            SwitchTo(pScreen);
            return;
        }
        if (m_iUnk144 == 0) {
            ShowEntries(0);
            TUnk7F1CBA30 *pSave = new TUnk7F1CBA30(this);
            pSave->SaveOptions();
            AGameStateController::ms_pSingleton->Unk7F011918(pSave);
            return;
        }
        break;
    case 4:
        m_pUnk124->SetValue(m_fUnk13C);
        m_pUnk128->SetValue(m_fUnk138);
        SetSpeakerOption(m_iUnk148);
        UpdateSpeakerOption();
        if (m_iUnk144 == 1) {
            SetVibrationOption(m_iUnk14C, 0, 1);
            UpdateVibrationOption();
        }
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame"),
                                                  GetSoundVolume(), 0.0f);
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI"),
                                                  GetSoundVolume(), 0.0f);
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO"),
                                                  GetSoundVolume(), 0.0f);
        ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"),
                                                  GetMusicVolume(), 0.0f);
        if (m_iUnk144 == 1) {
            TUnk7F1CDE44 *pScreen = new TUnk7F1CDE44(m_pState);
            pScreen->SetDevice(m_pDevice);
            SwitchTo(pScreen);
            return;
        }
        if (m_iUnk144 == 0) {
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

    SetSpeakerOption(m_pUnk12C->m_iValue);
    if (m_iUnk144 == 1)
        SetVibrationOption(m_pUnk130->m_iValue, 0, 0);

    // Every 0.1 seconds, the volumes follow the sliders.
    if (m_fUnk134 < 0.1f) {
        m_fUnk134 += a_fDeltaTime;
    } else {
        m_fUnk134 = 0.0f;
        TFLOAT fSound = GetSoundVolume();
        TFLOAT fMusic = GetMusicVolume();
        if (fSound != ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame")))
            ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame"),
                                                      fSound, 0.0f);
        if (fSound != ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI")))
            ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI"),
                                                      fSound, 0.0f);
        if (fSound != ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO")))
            ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO"),
                                                      fSound, 0.0f);
        if (fMusic != ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music")))
            ASoundManager::ms_pSingleton->SetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"),
                                                      fMusic, 0.0f);
    }
}

void TUnk7F1CBB30::OnActivate()
{
}

void TUnk7F1CBB30::OnDeactivate()
{
}

void TUnk7F1CBB30::BackCallback(TUnk7F1CBB30Entry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iUnk08 = 2;
}

TFLOAT TUnk7F1CBB30::GetSoundVolume()
{
    return m_pUnk124->m_fValue;
}

TFLOAT TUnk7F1CBB30::GetMusicVolume()
{
    return m_pUnk128->m_fValue;
}

void TUnk7F1CBB30::PlayVolumeSound()
{
    TUnk7F213EE8 *pSelected = (TUnk7F213EE8 *)m_pMenu->m_pUnkC->m_pUnkB8;
    if (pSelected == m_pUnk124) {
        ASoundManager::ms_pSingleton->PlayCueEx(7, pSelected->m_fValue, 0, 0.0f, -1, -2, -1);
    }
}

void TUnk7F1CBB30::SetSpeakerOption(TINT a_iMode)
{
    if (a_iMode == 0) {
        if (ASoundManager::ms_pSingleton->GetMusicMode() != 4)
            ASoundManager::ms_pSingleton->SetSpeakerMode(4);
    } else if (a_iMode == 1) {
        if (ASoundManager::ms_pSingleton->GetMusicMode() != 2)
            ASoundManager::ms_pSingleton->SetSpeakerMode(2);
    }
}

void TUnk7F1CBB30::UpdateSpeakerOption()
{
    TINT iMode = ASoundManager::ms_pSingleton->GetMusicMode();
    if (iMode == 4)
        m_pUnk12C->SetValue(0, 0);
    else if (iMode == 2)
        m_pUnk12C->SetValue(1, 0);
}

void TUnk7F1CBB30::ShowEntries(TINT a_bShow)
{
    m_pMenu->Show(a_bShow);
    m_pUnk124->SetFlag(1, a_bShow);
    m_pUnk128->SetFlag(1, a_bShow);
    m_pUnk12C->SetFlag(1, a_bShow);
    if (m_iUnk144 == 1)
        m_pUnk130->SetFlag(1, a_bShow);
}

void TUnk7F1CBB30::SetVibrationOption(TINT a_iValue, TINT a_iUnk, TINT a_bNoTest)
{
    if (a_iValue == 0) {
        if (m_iUnk144 == 0) {
            if (((TUnk7F02FA7C::ms_pSingleton->m_iFlags & 1) == 0 || a_iUnk == 1) && a_bNoTest == 0) {
                RumbleAllDevices();
                TUnk7F02FA7C::ms_pSingleton->SetEnabled(1);
            }
        } else {
            SetControllerVibration(1);
        }
    } else if (a_iValue == 1) {
        if (m_iUnk144 == 0) {
            if (TUnk7F02FA7C::ms_pSingleton->m_iFlags & 1)
                TUnk7F02FA7C::ms_pSingleton->SetEnabled(0);
        } else {
            SetControllerVibration(0);
        }
    }
}

void TUnk7F1CBB30::SetControllerVibration(TINT a_bOff)
{
    if (m_pDevice && TUnk801956A0::IsSingletonCreated() == TTRUE) {
        TClass *pClass = &TInputDeviceController::ms_oClass;
        if (m_pDevice->GetClass()->IsA(pClass) == TTRUE) {
            TInputDevice *pDevice = m_pDevice;
            TUnkCommand oCommand = TUnk801956A0::ms_pSingleton->GetCommandFor(pDevice);
            TINT iIndex = TUnk801956A0::ms_pSingleton->GetPort(oCommand);
            if (a_bOff != TUnk801956A0::ms_pSingleton->IsVibrationOn(iIndex)) {
                if (pDevice == TUnk801956A0::ms_pSingleton->GetFirstDevice())
                    g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0.SetFlag(a_bOff);
                TUnk801956A0::ms_pSingleton->SetVibration(a_bOff, iIndex);
                TINT iController = TUnk80195D14::ms_pSingleton->GetPlayerIndex(pDevice);
                if (iController != 5 && a_bOff == 1)
                    RumblePlayer(iController);
            }
        }
    }
}

void TUnk7F1CBB30::UpdateVibrationOption()
{
    if (m_iUnk144 == 0) {
        if (TUnk7F02FA7C::ms_pSingleton->m_iFlags & 1)
            m_pUnk130->SetValue(0, 0);
        else
            m_pUnk130->SetValue(1, 0);
    } else {
        TVibrator *pCommand = TUnk801956A0::ms_pSingleton->GetVibrator(m_pDevice);
        if (pCommand) {
            if (pCommand->m_uiFlags & 1)
                m_pUnk130->SetValue(0, 0);
            else
                m_pUnk130->SetValue(1, 0);
        }
    }
}

TUnk7F1CBA30::~TUnk7F1CBA30()
{
}
