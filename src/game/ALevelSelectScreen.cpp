// Unit 0x7F00C614-0x7F00D43C: ALevelSelectScreen, the main menu's level picker
// (include/game/AMainMenuScreen.h), and the cheat that opens every level.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TInputDeviceController.h"
#include "toshi/TInputDeviceKeyboard.h"
#include "game/AMainMenuScreen.h"
#include "game/AGUIFadingPicture.h"
#include "game/AApplication.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/ASoundManager.h"
#include "game/ACheatManager.h"
#include "game/AHudData.h"
#include "toshi/T2Locale.h"
#include "toshi/TColor.h"
#include "game/AGameStateController.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ALocaleString.h"

ALevelSelectScreen::ALevelSelectScreen(AFrontEndMainMenuState *a_pState, ASaveFile *a_pMemory)
    : AMainMenuScreen(a_pState, 4)
{
    m_iSelected = 0;
    m_iFirst = 0;
    m_iLevel = -1;
    m_iUnk44 = 0;
    m_iNumShown = 0;
    m_pMemory = a_pMemory;
    m_iStep = 3;
    for (TINT i = 0; i < 2; i++)
        m_apArrows[i] = TNULL;
}

ALevelSelectScreen::~ALevelSelectScreen()
{
    DeleteArrows();
}

void ALevelSelectScreen::Open()
{
    BuildPage();
    ACheatManager::ms_pSingleton->SetEnabled(1, 0);
}

void ALevelSelectScreen::Close()
{
    ACheatManager::ms_pSingleton->SetEnabled(0, 1);
}

void ALevelSelectScreen::OnDeactivate()
{
    if (m_pMenu)
        m_pMenu->Show(TFALSE);
}

void ALevelSelectScreen::OnActivate()
{
    if (m_pMenu)
        m_pMenu->Show(TTRUE);
}

void ALevelSelectScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iStep = 1;

    switch (m_iStep) {
    case 1:
        SwitchTo(new ALoadGameScreen(m_pState, m_pMemory));
        m_iStep = 0;
        break;
    case 2:
        if (m_pMemory)
            delete m_pMemory;
        if (m_iLevel == 0)
            m_iLevel = 0xE;
        m_pState->StartLevel(m_iLevel);
        SwitchTo(TNULL);
        break;
    case 0:
    case 3:
        // Waiting for a choice.
        break;
    }
}

// While the left shoulder button or the ` key is held, the commands and
// buttons go to the cheat-code reader (ACheatManager) instead of the menu.
TBOOL ALevelSelectScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_pSource->IsDown(TInputDeviceController::BUTTON_SHOULDER_LEFT_1) == TTRUE ||
        a_pEvent->m_pSource->IsDown(TInputDeviceKeyboard::KEY_GRAVE))
        return TTRUE;
    if (HandleCommand(a_iCommand, a_pEvent) == TTRUE)
        return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
    return TFALSE;
}

void ALevelSelectScreen::OnInputEvent(const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_pSource->IsDown(TInputDeviceController::BUTTON_SHOULDER_LEFT_1) == TTRUE ||
        a_pEvent->m_pSource->IsDown(TInputDeviceKeyboard::KEY_GRAVE)) {
        if (a_pEvent->m_eEventType == TInputInterface::EVENT_TYPE_GONE_DOWN)
            ACheatManager::ms_pSingleton->OnButton(*a_pEvent);
    }
}

TBOOL ALevelSelectScreen::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_pSource->IsDown(TInputDeviceController::BUTTON_SHOULDER_LEFT_1) == TTRUE ||
        a_pEvent->m_pSource->IsDown(TInputDeviceKeyboard::KEY_GRAVE))
        return TTRUE;

    TINT iCommand = AGUIMenu::GetCommand(a_pEvent);
    TBOOL bPass = TFALSE;
    if (a_pEvent->m_eEventType == TInputInterface::EVENT_TYPE_REPEAT)
        bPass = HandleCommand(iCommand, a_pEvent);
    if (bPass == TTRUE)
        return AMainMenuScreen::ProcessInput(a_pEvent);
    return TFALSE;
}

TBOOL ALevelSelectScreen::HandleCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TBOOL bResult = TTRUE;

    if (a_pEvent->m_eEventType == TInputInterface::EVENT_TYPE_GONE_DOWN ||
        a_pEvent->m_eEventType == TInputInterface::EVENT_TYPE_REPEAT) {
        m_iSelected = m_pMenu->m_pHighlightBar->GetSelectedIndex();
        switch (a_iCommand) {
        case 0x10:
            bResult = IsPreviousLevelOnPage();
            break;
        case 0x11:
            bResult = IsNextLevelOnPage();
            break;
        }
    }

    return bResult;
}

void LevelChosenCallback(void *a_pData);

void ALevelSelectScreen::BuildPage()
{
    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_LEVEL_SELECT));

    AGameProgress *pSave = g_oTheApp.m_pProgress;
    for (TINT i = 0; i <= 3; i++) {
        Entry *pEntry = &m_aEntries[i];
        TINT iLevel = m_iFirst + i;
        if (iLevel > 12)
            continue;
        if (iLevel < 0)
            continue;

        pEntry->m_iIndex = iLevel;
        pEntry->m_pScreen = this;
        AGUIMenuEntry *pItem = m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(GetLevelText(iLevel)),
                                                   LevelChosenCallback, pEntry, g_pMediumFont,
                                                   AHudData::ms_pSingleton->m_pMenu->m_fLevelTextScale, -1.0f);
        if (pSave->GetLevel() >= pEntry->m_iIndex) {
            pItem->SetEnabled(TTRUE);
            m_iNumShown++;
        } else {
            pItem->m_uiFlags &= ~1;
        }
    }

    AHudMenuData *pColours = AHudData::ms_pSingleton->m_pMenu;
    m_pMenu->LayOut(m_iSelected, pColours->m_fLevelSelectMargin, pColours->m_fLevelSelectExtraHeight, pColours->m_fLevelSelectWidth, 50.0f);
    m_pMenu->m_pHighlightBar->SetGlowAlpha(AHudData::ms_pSingleton->m_pMenu->m_fLevelSelectAlpha);
    m_pMenu->m_pHighlightBar->SetTextAlpha(AHudData::ms_pSingleton->m_pMenu->m_fLevelSelectAlpha);
    m_pMenu->m_pHighlightBar->m_iKeepsWidth = 1;
    CreateArrows();
    AMainMenuScreen::Open();
}

// The entries' callback: a_pData is the entry's Entry (screen, level).
void LevelChosenCallback(void *a_pData)
{
    AMainMenuScreen::Entry *pEntry = static_cast<AMainMenuScreen::Entry *>(a_pData);
    static_cast<ALevelSelectScreen *>(pEntry->m_pScreen)->m_iLevel = pEntry->m_iIndex;
    pEntry->m_pScreen->m_iStep = 2;
}

TBOOL ALevelSelectScreen::IsNextLevelOnPage()
{
    AGameProgress *pSave = g_oTheApp.m_pProgress;
    TINT iLevel = m_iSelected + m_iFirst + 1;
    while (iLevel < GetNumLevels() && iLevel > pSave->GetLevel())
        iLevel++;

    TBOOL bOnPage;
    if (iLevel >= m_iFirst && iLevel < m_iFirst + m_iNumShown) {
        bOnPage = TTRUE;
    } else if (iLevel == 13 || iLevel > pSave->GetLevel()) {
        bOnPage = TFALSE;
        ASoundManager::ms_pSingleton->PlayCue(1);
    } else {
        ShowPage(iLevel - m_iNumShown + 1, TFALSE);
        bOnPage = TFALSE;
    }
    return bOnPage;
}

void ALevelSelectScreen::ShowPage(TINT a_iFirst, TBOOL a_bAtTop)
{
    m_iFirst = a_iFirst;
    m_iUnk44 = 0;
    if (!a_bAtTop)
        m_iSelected = m_iNumShown - 1;
    else
        m_iSelected = 0;
    m_iNumShown = 0;

    DeleteArrows();
    ASoundManager::ms_pSingleton->PlayCue(7);
    RebuildMenu(4);
    BuildPage();
}

TBOOL ALevelSelectScreen::IsPreviousLevelOnPage()
{
    AGameProgress *pSave = g_oTheApp.m_pProgress;
    TINT iLevel = m_iSelected + m_iFirst - 1;
    while (iLevel >= 0 && iLevel > pSave->GetLevel())
        iLevel--;

    TBOOL bOnPage;
    if (iLevel >= m_iFirst && iLevel < m_iFirst + m_iNumShown) {
        bOnPage = TTRUE;
    } else if (iLevel == -1) {
        bOnPage = TFALSE;
        ASoundManager::ms_pSingleton->PlayCue(1);
    } else {
        ShowPage(iLevel, TTRUE);
        bOnPage = TFALSE;
    }
    return bOnPage;
}

void ALevelSelectScreen::CreateArrows()
{
    TFLOAT fWidth, fHeight;
    TVector2 oUV0, oUV1, oUV2, oUV3;

    AHudMenuData *pColours = AHudData::ms_pSingleton->m_pMenu;
    TUINT32 uiColour = MakeColourFromFloats(pColours->m_afArrowColour[0], pColours->m_afArrowColour[1], pColours->m_afArrowColour[2], 1.0f);

    T2GUITextureSection *pMaterial = T2GUITextureSectionManager::GetTextureSection("LocationIcon");

    // The up arrow: the picture upside down.
    m_apArrows[0] = new AGUIFadingPicture();
    m_apArrows[0]->SetSize((TFLOAT)(pMaterial->m_iRight - pMaterial->m_iLeft),
                               (TFLOAT)(pMaterial->m_iBottom - pMaterial->m_iTop));
    m_apArrows[0]->SetPicture(pMaterial);
    m_apArrows[0]->SetAttachment(4, 4);
    m_apArrows[0]->m_oPicture.m_iColour = uiColour;
    m_pMenu->m_pHighlightBar->AddChildTail(m_apArrows[0]);

    m_apArrows[0]->m_oPicture.GetUV(&oUV0, &oUV1, &oUV2, &oUV3);
    m_apArrows[0]->m_oPicture.SetUV(&oUV2, &oUV3, &oUV0, &oUV1);

    // The down arrow.
    m_apArrows[1] = new AGUIFadingPicture();
    m_apArrows[1]->SetSize((TFLOAT)(pMaterial->m_iRight - pMaterial->m_iLeft),
                               (TFLOAT)(pMaterial->m_iBottom - pMaterial->m_iTop));
    m_apArrows[1]->SetPicture(pMaterial);
    m_apArrows[1]->SetAttachment(4, 4);
    m_apArrows[1]->m_oPicture.m_iColour = uiColour;
    m_pMenu->m_pHighlightBar->AddChildTail(m_apArrows[1]);

    m_pMenu->m_pHighlightBar->GetDimensions(fWidth, fHeight);

    // Up while earlier levels are hidden, down while later ones the save has
    // reached are.
    TINT iLast = g_oTheApp.m_pProgress->GetLevel();
    if (iLast > 12)
        iLast = 12;
    if (m_iNumShown > 3 && iLast >= m_iNumShown) {
        if (m_iFirst == 0) {
            m_apArrows[0]->m_uiFlags &= ~1;
            m_apArrows[1]->m_uiFlags |= 1;
        } else if (m_iFirst + m_iNumShown - 1 < iLast) {
            m_apArrows[0]->m_uiFlags |= 1;
            m_apArrows[1]->m_uiFlags |= 1;
        } else {
            m_apArrows[0]->m_uiFlags |= 1;
            m_apArrows[1]->m_uiFlags &= ~1;
        }
    } else {
        m_apArrows[0]->m_uiFlags &= ~1;
        m_apArrows[1]->m_uiFlags &= ~1;
    }

    m_apArrows[0]->SetTransform(0.0f, -fHeight * AHudData::ms_pSingleton->m_pMenu->m_fArrowDistance, 0.0f);
    m_apArrows[1]->SetTransform(0.0f, fHeight * AHudData::ms_pSingleton->m_pMenu->m_fArrowDistance, 0.0f);

    // Both arrows scaled in height.
    m_apArrows[0]->m_oTransform.Scale(1.0f, AHudData::ms_pSingleton->m_pMenu->m_fArrowScale);
    m_apArrows[1]->m_oTransform.Scale(1.0f, AHudData::ms_pSingleton->m_pMenu->m_fArrowScale);
}

void ALevelSelectScreen::DeleteArrows()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_apArrows[i]) {
            m_apArrows[i]->RemoveFromParent();
            delete m_apArrows[i];
            m_apArrows[i] = TNULL;
        }
    }
}

// A cheat: opens every level and, when the level picker is showing, shows
// its first page again.
void OpenAllLevels()
{
    g_oTheApp.m_pProgress->m_aProgress[2] = 0xF;
    AGameState *pState = AGameStateController::ms_pSingleton->GetCurrentState();
    if (pState->IsA(&AFrontEndMainMenuState::ms_oClass) == TTRUE)
        static_cast<ALevelSelectScreen *>(static_cast<AFrontEndMainMenuState *>(pState)->m_pScreen)->ShowPage(0, TTRUE);
}
