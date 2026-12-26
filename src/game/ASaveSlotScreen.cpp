// Unit 0x7F00E674-0x7F00F128: ASaveSlotScreen, the main menu's save-slot
// screens' base (include/game/AMainMenuScreen.h), and the level table the slot
// entries take their level's name and icon from.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/PPropertyReader.h"
#include "game/AMainMenuScreen.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/AApplication.h"
#include "game/AFonts.h"
#include "game/AHudData.h"
#include "toshi/T2Locale.h"
#include "game/AGUISpinEntry.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ATextFormat.h"
#include "game/ALocaleString.h"

// A level: its name text, its number in the save data (-1: none) and its
// icon material.
struct ASaveSlotLevel {
    TINT m_iText;
    TINT m_iLevel;
    const TCHAR *m_szIcon;
};

extern const ASaveSlotLevel g_aSaveSlotLevels[16];

const ASaveSlotLevel g_aSaveSlotLevels[16] = {
    { ALocaleString::LEVEL_DANNYL1, 0, "DP1" },
    { ALocaleString::LEVEL_DANNYL2, 1, "DP2" },
    { ALocaleString::LEVEL_DANNYL3, 2, "DP3" },
    { ALocaleString::LEVEL_DANNYL4, 3, "DP4" },
    { ALocaleString::LEVEL_SPONGEBOB, 4, "SB1" },
    { ALocaleString::LEVEL_SPONGEBOB2, 5, "SB2" },
    { ALocaleString::LEVEL_SPONGEBOB3, 6, "SB3" },
    { ALocaleString::LEVEL_SPONGEBOB4, 7, "SB4" },
    { ALocaleString::LEVEL_TIMMYL1, 8, "TT1" },
    { ALocaleString::LEVEL_TIMMYL2, 9, "TT2" },
    { ALocaleString::LEVEL_TIMMYL3, -1, "CleftBoyWonder" },
    { ALocaleString::LEVEL_TIMMYL4, 10, "TT3" },
    { ALocaleString::LEVEL_JIMMY1, 11, "JN1" },
    { ALocaleString::LEVEL_JIMMY2, -1, "FlareGun" },
    { ALocaleString::LEVEL_JIMMY3, -1, "Helmet" },
    { ALocaleString::LEVEL_JIMMY4, 12, "JN2" },
};

ASaveSlotScreen::ASaveSlotScreen(AFrontEndMainMenuState *a_pState, ASaveFile *a_pMemory, TBOOL a_bDisableEmpty)
    : AMainMenuScreen(a_pState, 3)
{
    m_pMemory = a_pMemory;
    m_iSlot = 0;
    m_bDisableEmpty = a_bDisableEmpty;
}

void SaveSlotChosenCallback(void *a_pData);

void ASaveSlotScreen::Open()
{
    AHudSaveSlotData *pColours = AHudData::ms_pSingleton->m_pSaveSlots;
    AGUISaveSlotRecord oRecord;

    TUINT32 uiColour0 = (TINT)(pColours->m_fSelectedTextRed * 255.0f) << 24 |
                        (TINT)(pColours->m_fSelectedTextGreen * 255.0f) << 16 |
                        (TINT)(pColours->m_fSelectedTextBlue * 255.0f) << 8 | 0xFF;
    TUINT32 uiColour1 = (TINT)(pColours->m_fChosenTextRed * 255.0f) << 24 |
                        (TINT)(pColours->m_fChosenTextGreen * 255.0f) << 16 |
                        (TINT)(pColours->m_fChosenTextBlue * 255.0f) << 8 | 0xFF;
    TUINT32 uiColour2 = (TINT)(pColours->m_fIdleTextRed * 255.0f) << 24 |
                        (TINT)(pColours->m_fIdleTextGreen * 255.0f) << 16 |
                        (TINT)(pColours->m_fIdleTextBlue * 255.0f) << 8 | 0xFF;
    TINT iR = (TINT)(pColours->m_fBarRed * 255.0f);
    TINT iG = (TINT)(pColours->m_fBarGreen * 255.0f);
    TINT iB = (TINT)(pColours->m_fBarBlue * 255.0f);
    TINT iA = (TINT)(pColours->m_fBarAlpha * 255.0f);
    TUINT32 uiColour3 = iR << 24 | iG << 16 | iB << 8 | iA;

    for (TINT i = 0; i <= 2; i++) {
        m_aEntries[i].m_pScreen = this;
        m_aEntries[i].m_iIndex = i;

        AGameProgress oSlot = m_pMemory->m_pSaveData->GetSlot(i)->m_oData;
        TINT16 iLevel = oSlot.GetLevel();
        if (iLevel > 13)
            iLevel = 12;

        oRecord = AGUISaveSlotRecord();
        oRecord.m_pLargeFont = g_pLargeFont;
        oRecord.m_pTitleFont = g_pMediumFont;
        oRecord.m_pNameFont = g_pMediumFont;
        oRecord.m_pSmallFont = g_pMenuFont;
        oRecord.m_pBarPicture = T2GUITextureSectionManager::GetTextureSection("HighlightBarMenu");
        oRecord.m_pLevelIcon = T2GUITextureSectionManager::GetTextureSection(GetLevelIcon(iLevel));
        oRecord.m_pLivesPicture = T2GUITextureSectionManager::GetTextureSection("LivesBg");
        oRecord.m_uiTextColour = uiColour2;
        oRecord.m_uiSelectedColour = uiColour1;
        oRecord.m_uiLivesSelectedColour = uiColour0;
        oRecord.m_uiChosenColour = uiColour1;
        oRecord.m_uiBarColour = uiColour3;

        FormatTags(m_aTexts[0].m_wszText, 0x40, ALocaleString::ANickTokens_LevelThreeLeft, PPropertyValue(i + 1));
        oRecord.m_wszName = m_aTexts[0].m_wszText;
        FormatTags(m_aTexts[1].m_wszText, 0x40, GetLevelText(iLevel));
        oRecord.m_wszLevelName = m_aTexts[1].m_wszText;
        FormatTags(m_aTexts[2].m_wszText, 0x40, ALocaleString::ANickTokens_LevelThreeLeft, PPropertyValue(oSlot.m_aProgress[1]));
        oRecord.m_wszLives = m_aTexts[2].m_wszText;
        oRecord.m_wszLivesMark = TS16_LITERAL("\000X\000");

        TINT iTotal = GetNumLevels();
        TINT iDone = CountLevelsBefore(iLevel);
        TFLOAT fTotal = (TFLOAT)iTotal;
        TFLOAT fPercent = (TFLOAT)iDone / fTotal * 100.0f;
        TINT iPercent = (TINT)fPercent;
        if (oSlot.m_aProgress[3] & 1)
            iPercent = 100;
        FormatTags(m_aTexts[3].m_wszText, 0x40, ALocaleString::FE_MENU_LEVEL_PERCENTAGE, PPropertyValue(iPercent));
        oRecord.m_wszPercent = m_aTexts[3].m_wszText;
        oRecord.m_wszPercentMark = T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_COMPLETE);

        oRecord.m_fWidth = pColours->m_fSlotWidth;
        oRecord.m_fMarginTop = pColours->m_fMarginTop;
        oRecord.m_fMarginBottom = pColours->m_fMarginBottom;
        oRecord.m_fNameScale = pColours->m_fNameScale;
        oRecord.m_fAlpha = pColours->m_fAlpha;
        oRecord.m_fTextScale = pColours->m_fTextScale;
        oRecord.m_fSelectedTextScale = pColours->m_fSelectedTextScale;
        oRecord.m_fExtraHeight = pColours->m_fExtraHeight;
        m_pMenu->AddSaveSlotEntry(&oRecord, SaveSlotChosenCallback, &m_aEntries[i]);
    }

    m_pMenu->m_pHighlightBar->m_iMoveToTop = 1;
    MarkEmptySlots();
    m_pMenu->m_pHighlightBar->SetShown(0);

    m_pMenu->SetTitle(T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_LOAD_TEXT),
                         (TINT)(AHudData::ms_pSingleton->m_pMenu->m_afSaveTitleColour[0] * 255.0f) << 24 |
                         (TINT)(AHudData::ms_pSingleton->m_pMenu->m_afSaveTitleColour[1] * 255.0f) << 16 |
                         (TINT)(AHudData::ms_pSingleton->m_pMenu->m_afSaveTitleColour[2] * 255.0f) << 8 | 0xFF);

    m_iHintText = 4;
    AMainMenuScreen::Open();
}

ASaveSlotScreen::~ASaveSlotScreen()
{
}

void ASaveSlotScreen::Close()
{
}

void ASaveSlotScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2) {
        if (m_pMemory)
            delete m_pMemory;
        m_pMemory = TNULL;
        SwitchTo(new ASaveLoadScreen(m_pState, 0));
    }
}

void ASaveSlotScreen::OnDeactivate()
{
    if (m_pMenu)
        m_pMenu->Show(TFALSE);
}

void ASaveSlotScreen::OnActivate()
{
    if (m_pMenu)
        m_pMenu->Show(TTRUE);
}

TBOOL ASaveSlotScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

void ASaveSlotScreen::MarkEmptySlots()
{
    for (TINT i = 0; i <= 2; i++) {
        if (m_pMemory->m_pSaveData->GetSlot(i)->m_iState == 0) {
            ((AGUISaveSlot *)m_pMenu->GetEntry(i))->SetSecondText(T2Locale::ms_pSingleton->GetString(ALocaleString::SAVEGAME_EMPTY_SLOT));
            ((AGUISaveSlot *)m_pMenu->GetEntry(i))->SetUsed(0);
            if (m_bDisableEmpty)
                m_pMenu->GetEntry(i)->SetEnabled(TFALSE);
        }
    }
    m_pMenu->LayOut(0, AHudData::ms_pSingleton->m_pSaveSlots->m_fMenuMargin, 0.0f, -1.0f, 50.0f);
}

// The entries' callback: a_pData is the entry's AMainMenuScreen::Entry.
void SaveSlotChosenCallback(void *a_pData)
{
    AMainMenuScreen::Entry *pEntry = static_cast<AMainMenuScreen::Entry *>(a_pData);
    TINT iSlot = pEntry->m_iIndex;
    static_cast<ASaveSlotScreen *>(pEntry->m_pScreen)->m_iSlot = iSlot;
    if (iSlot <= 2)
        static_cast<ASaveSlotScreen *>(pEntry->m_pScreen)->OnSlotChosen();
}

TINT GetLevelText(TINT a_iLevel)
{
    const ASaveSlotLevel *pLevel = g_aSaveSlotLevels;
    for (TINT i = 0; i < 16; i++, pLevel++) {
        if (pLevel->m_iLevel == a_iLevel)
            return pLevel->m_iText;
    }
    return -1;
}

const TCHAR *GetLevelIcon(TINT a_iLevel)
{
    const ASaveSlotLevel *pLevel = g_aSaveSlotLevels;
    for (TINT i = 0; i < 16; i++, pLevel++) {
        if (pLevel->m_iLevel == a_iLevel)
            return pLevel->m_szIcon;
    }
    return "";
}
