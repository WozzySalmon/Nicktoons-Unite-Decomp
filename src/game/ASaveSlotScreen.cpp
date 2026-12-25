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
#include "game/AMenuFont.h"
#include "game/AHudData.h"
#include "toshi/T2Locale.h"
#include "game/AGUISpinEntry.h"

// A level: its name text, its number in the save data (-1: none) and its
// icon material.
struct ASaveSlotLevel {
    TINT m_iText;
    TINT m_iLevel;
    const TCHAR *m_szIcon;
};

extern const ASaveSlotLevel g_aSaveSlotLevels[16];

const ASaveSlotLevel g_aSaveSlotLevels[16] = {
    { 0x9A, 0, "DP1" },
    { 0x9B, 1, "DP2" },
    { 0x9C, 2, "DP3" },
    { 0x9D, 3, "DP4" },
    { 0x99, 4, "SB1" },
    { 0xA2, 5, "SB2" },
    { 0xA3, 6, "SB3" },
    { 0xA4, 7, "SB4" },
    { 0x9E, 8, "TT1" },
    { 0x9F, 9, "TT2" },
    { 0xA0, -1, "CleftBoyWonder" },
    { 0xA1, 10, "TT3" },
    { 0xA5, 11, "JN1" },
    { 0xA6, -1, "FlareGun" },
    { 0xA7, -1, "Helmet" },
    { 0xA8, 12, "JN2" },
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
    TUINT32 uiColour1 = (TINT)(pColours->m_fUnk10 * 255.0f) << 24 |
                        (TINT)(pColours->m_fUnk14 * 255.0f) << 16 |
                        (TINT)(pColours->m_fUnk18 * 255.0f) << 8 | 0xFF;
    TUINT32 uiColour2 = (TINT)(pColours->m_fUnk1C * 255.0f) << 24 |
                        (TINT)(pColours->m_fUnk20 * 255.0f) << 16 |
                        (TINT)(pColours->m_fUnk24 * 255.0f) << 8 | 0xFF;
    TINT iR = (TINT)(pColours->m_fUnk00 * 255.0f);
    TINT iG = (TINT)(pColours->m_fUnk04 * 255.0f);
    TINT iB = (TINT)(pColours->m_fUnk08 * 255.0f);
    TINT iA = (TINT)(pColours->m_fUnk0C * 255.0f);
    TUINT32 uiColour3 = iR << 24 | iG << 16 | iB << 8 | iA;

    for (TINT i = 0; i <= 2; i++) {
        m_aEntries[i].m_pScreen = this;
        m_aEntries[i].m_iIndex = i;

        AGameProgress oSlot = m_pMemory->m_pSaveData->GetSlot(i)->m_oData;
        TINT16 iLevel = oSlot.GetLevel();
        if (iLevel > 13)
            iLevel = 12;

        oRecord = AGUISaveSlotRecord();
        oRecord.m_p00 = AMenuFont::ms_pLargeFont;
        oRecord.m_p04 = AMenuFont::ms_pMediumFont;
        oRecord.m_p08 = AMenuFont::ms_pMediumFont;
        oRecord.m_p0C = AMenuFont::ms_pSingleton;
        oRecord.m_p10 = T2GUITextureSectionManager_GetTextureSection("HighlightBarMenu");
        oRecord.m_p14 = T2GUITextureSectionManager_GetTextureSection(GetLevelIcon(iLevel));
        oRecord.m_p18 = T2GUITextureSectionManager_GetTextureSection("LivesBg");
        oRecord.m_ui1C = uiColour2;
        oRecord.m_ui20 = uiColour1;
        oRecord.m_ui24 = uiColour0;
        oRecord.m_ui28 = uiColour1;
        oRecord.m_ui2C = uiColour3;

        FormatTagsValue(m_aTexts[0].m_wszText, 0x40, 0x5D, PPropertyValue(i + 1));
        oRecord.m_wsz30 = m_aTexts[0].m_wszText;
        FormatTags(m_aTexts[1].m_wszText, 0x40, GetLevelText(iLevel));
        oRecord.m_wsz34 = m_aTexts[1].m_wszText;
        FormatTagsValue(m_aTexts[2].m_wszText, 0x40, 0x5D, PPropertyValue(oSlot.m_aUnk00[1]));
        oRecord.m_wsz38 = m_aTexts[2].m_wszText;
        oRecord.m_wsz3C = TS16_LITERAL("\000X\000");

        TINT iTotal = GetNumLevels();
        TINT iDone = CountLevelsBefore(iLevel);
        TFLOAT fTotal = (TFLOAT)iTotal;
        TFLOAT fPercent = (TFLOAT)iDone / fTotal * 100.0f;
        TINT iPercent = (TINT)fPercent;
        if (oSlot.m_aUnk00[3] & 1)
            iPercent = 100;
        FormatTagsValue(m_aTexts[3].m_wszText, 0x40, 0x117, PPropertyValue(iPercent));
        oRecord.m_wsz40 = m_aTexts[3].m_wszText;
        oRecord.m_wsz44 = T2Locale::ms_pSingleton->GetString(0x11B);

        oRecord.m_f48 = pColours->m_fSlotWidth;
        oRecord.m_f4C = pColours->m_fUnk4C;
        oRecord.m_f50 = pColours->m_fUnk50;
        oRecord.m_f54 = pColours->m_fNameScale;
        oRecord.m_f58 = pColours->m_fAlpha;
        oRecord.m_f5C = pColours->m_fTextScale;
        oRecord.m_f60 = pColours->m_fSelectedTextScale;
        oRecord.m_f64 = pColours->m_fExtraHeight;
        m_pMenu->AddSaveSlotEntry(&oRecord, SaveSlotChosenCallback, &m_aEntries[i]);
    }

    m_pMenu->m_pHighlightBar->m_iMoveToTop = 1;
    MarkEmptySlots();
    m_pMenu->m_pHighlightBar->SetShown(0);

    m_pMenu->SetTitle(T2Locale::ms_pSingleton->GetString(0x118),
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
            ((AGUISaveSlot *)m_pMenu->GetEntry(i))->SetSecondText(T2Locale::ms_pSingleton->GetString(0x95));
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
