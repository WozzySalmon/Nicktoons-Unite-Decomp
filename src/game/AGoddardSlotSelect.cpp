// Unit 0x7F1D78B4-0x7F1D8960: AGoddardSlotSelect, the state that draws the
// three save slots and lets the player pick one. See
// include/game/AGoddardSlotSelect.h.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TUtil.h"
#include "game/AGoddardSlotSelect.h"
#include "game/T2GUIElement.h"
#include "game/AGUISpinEntry.h"


TDEFINE_CLASS(AGoddardSlotSelect, ANTGameState, 0, 4);

AGoddardSlotSelect::AGoddardSlotSelect()
{
    m_iAnswer5C = 0;
    m_pSaveFile = TNULL;
    m_iSlot64 = 0;
    m_pState140 = TNULL;
    m_iStep144 = 0;
    m_pMenu148 = TNULL;
    m_pElement14C = TNULL;
    m_iSavedSlotState = 0;
    m_iAnswer = 2;

    void *pMap = AInputMapManagerView::ms_pSingleton->GetInputMap(
        TPString8::Create(TStringPools::GetTPString8Pool(), "FrontEndInputMap"));
    m_pInputMap = pMap;

    TFLOAT fWidth, fHeight;
    const TFLOAT fScale = 1.0f;
    T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
    pRoot->GetDimensions(fWidth, fHeight);

    T2GUIElement *pElement = new T2GUIElement();
    m_pElement14C = pElement;
    pElement->m_iAnchor = 4;
    pElement->m_iPivot = 4;
    m_pElement14C->SetDimensions(fWidth, fHeight);
    pRoot->AddChildHead(m_pElement14C);

    m_pMenu148 = new AGUIMenu(3, m_pElement14C, 4, 4, 0xFF, -1, 10.0f, fWidth, fHeight);
    m_pMenu148->SetMargins(0.9f, fScale);
}

AGoddardSlotSelect::~AGoddardSlotSelect()
{
    if (m_pMenu148)
        delete m_pMenu148;

    if (m_pElement14C) {
        m_pElement14C->RemoveFromParent();
        delete m_pElement14C;
    }

}

void AGoddardSlotSelect::Init(AGoddardSaveState *a_pState, ASaveFile *a_pMemory)
{
    m_pState140 = a_pState;
    m_pSaveFile = a_pMemory;
}

void SlotChosenCallback(AGoddardSlotCallback *a_pData);

TBOOL AGoddardSlotSelect::OnUpdate(TFLOAT a_fDeltaTime)
{
    AGameState::OnUpdate(a_fDeltaTime);

    if (m_pMenu148->Update(a_fDeltaTime) == 2) {
        if (m_pSaveFile)
            delete m_pSaveFile;
        m_pSaveFile = TNULL;
        m_pState140->SetStep(5);
        RemoveSelf();
        return TTRUE;
    }

    switch (m_iStep144) {
    case 5:
        m_pMenu148->Show(0);
        if (m_iAnswer != 2)
            m_iStep144 = 3;
        break;
    case 1:
        m_pMenu148->Show(0);
        AddChildState(new AQuestionDialogState(0x3D8, &m_iAnswer, 2, 1));
        m_iStep144 = 5;
        break;
    case 2:
        m_pMenu148->Show(0);
        AddChildState(new AQuestionDialogState(0x3D9, &m_iAnswer, 2, 1));
        m_iStep144 = 5;
        break;
    case 3:
        if (m_iAnswer == 1) {
            m_pMenu148->Show(1);
            m_iStep144 = 0;
            m_iAnswer = 2;
        } else {
            m_iAnswer = 2;
            TUtil::MemCopy(&m_pSaveFile->m_pSaveData->GetSlot(m_iSlot64)->m_oData, g_oTheApp.m_pProgress, 0x38);
            m_iSavedSlotState = m_pSaveFile->m_pSaveData->GetSlot(m_iSlot64)->m_iState;
            m_pSaveFile->m_pSaveData->GetSlot(m_iSlot64)->m_iState = 1;
            // Take the slots, but keep the options.
            AGameSettings oOptions = g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings;
            g_oTheApp.m_pSaveFile->CopyFrom(m_pSaveFile);
            g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings = oOptions;
            g_oTheApp.m_iSaveSlot = m_iSlot64;
            ASavePrompt *pMenu = new ASavePrompt(&m_iAnswer5C, g_oTheApp.m_pSaveFile);
            pMenu->SaveGame();
            AGameStateController::ms_pSingleton->PushState(pMenu);
            m_iStep144 = 4;
        }
        break;
    case 4:
        switch (m_iAnswer5C) {
        case 0:
            m_pMenu148->Show(1);
            m_iStep144 = 0;
            m_pSaveFile->m_pSaveData->GetSlot(m_iSlot64)->m_iState = m_iSavedSlotState;
            break;
        case 2:
            m_pState140->DeleteMemory();
            m_pState140->SetStep(0);
            RemoveSelf();
            return TTRUE;
        default:
            m_pState140->DeleteMemory();
            m_pState140->SetStep(4);
            RemoveSelf();
            return TTRUE;
        }
        break;
    }
    return TTRUE;
}

void AGoddardSlotSelect::OnInsertion()
{
    m_pMenu148->SetHint(T2Locale::ms_pSingleton->GetString(0x151));

    AHudSaveSlotData *pColours = AHudData::ms_pSingleton->m_pSaveSlots;
    AGUISaveSlotRecord oRecord;

    // The same code as the main menu's save-slot screens' (ASaveSlotScreen::Open).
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

    TINT i;
    for (i = 0; i <= 2; i++) {
        m_aCallback[i].m_pOwner = this;
        m_aCallback[i].m_iIndex = i;

        AGameProgress oSlot = m_pSaveFile->m_pSaveData->GetSlot(i)->m_oData;
        TINT16 iLevel = oSlot.GetLevel();
        if (iLevel > 13)
            iLevel = 12;

        oRecord = AGUISaveSlotRecord();
        oRecord.m_p00 = AMenuFont::ms_pUnk801956CC;
        oRecord.m_p04 = AMenuFont::ms_pUnk801956C4;
        oRecord.m_p08 = AMenuFont::ms_pUnk801956C4;
        oRecord.m_p0C = AMenuFont::ms_pSingleton;
        oRecord.m_p10 = T2GUITextureSectionManager_GetTextureSection("HighlightBarMenu");
        oRecord.m_p14 = T2GUITextureSectionManager_GetTextureSection(GetLevelIcon(iLevel));
        oRecord.m_p18 = T2GUITextureSectionManager_GetTextureSection("LivesBg");
        oRecord.m_ui1C = uiColour2;
        oRecord.m_ui20 = uiColour1;
        oRecord.m_ui24 = uiColour0;
        oRecord.m_ui28 = uiColour1;
        oRecord.m_ui2C = uiColour3;

        FormatTagsValue(m_oProp150.m_wszText, 0x40, 0x5D, PPropertyValue(i + 1));
        oRecord.m_wsz30 = m_oProp150.m_wszText;
        FormatTags(m_oProp1D0.m_wszText, 0x40, GetLevelText(iLevel));
        oRecord.m_wsz34 = m_oProp1D0.m_wszText;
        FormatTagsValue(m_oProp250.m_wszText, 0x40, 0x5D, PPropertyValue(oSlot.m_aUnk00[1]));
        oRecord.m_wsz38 = m_oProp250.m_wszText;
        oRecord.m_wsz3C = TS16_LITERAL("\000X\000");

        TINT iTotal = GetNumLevels();
        TINT iDone = CountLevelsBefore(iLevel);
        TFLOAT fTotal = (TFLOAT)iTotal;
        TFLOAT fPercent = (TFLOAT)iDone / fTotal * 100.0f;
        TINT iPercent = (TINT)fPercent;
        if (oSlot.m_aUnk00[3] & 1)
            iPercent = 100;
        FormatTagsValue(m_oProp2D0.m_wszText, 0x40, 0x117, PPropertyValue(iPercent));
        oRecord.m_wsz40 = m_oProp2D0.m_wszText;
        oRecord.m_wsz44 = T2Locale::ms_pSingleton->GetString(0x11B);

        oRecord.m_f48 = pColours->m_fSlotWidth;
        oRecord.m_f4C = pColours->m_fUnk4C;
        oRecord.m_f50 = pColours->m_fUnk50;
        oRecord.m_f54 = pColours->m_fNameScale;
        oRecord.m_f58 = pColours->m_fAlpha;
        oRecord.m_f5C = pColours->m_fTextScale;
        oRecord.m_f60 = pColours->m_fSelectedTextScale;
        oRecord.m_f64 = pColours->m_fExtraHeight;
        AddSaveSlotEntry(m_pMenu148, &oRecord, &SlotChosenCallback, &m_aCallback[i]);
    }

    m_pMenu148->m_pHighlightBar->m_iMoveToTop = 1;
    UpdateEmptySlots();
    m_pMenu148->m_pHighlightBar->SetShown(0);

    m_pMenu148->SetTitle(T2Locale::ms_pSingleton->GetString(0x118),
                            (TINT)(AHudData::ms_pSingleton->m_pMenu->m_afSaveTitleColour[0] * 255.0f) << 24 |
                            (TINT)(AHudData::ms_pSingleton->m_pMenu->m_afSaveTitleColour[1] * 255.0f) << 16 |
                            (TINT)(AHudData::ms_pSingleton->m_pMenu->m_afSaveTitleColour[2] * 255.0f) << 8 | 0xFF);

    AButtonHintTexts oData;
    GetMenuText(4, &oData);

    AButtonHintTexts oCopy = oData;
    m_pMenu148->SetScrollText(&oCopy);

    AGameState::OnInsertion();
}

void AGoddardSlotSelect::OnDeactivate()
{
    if (m_pMenu148)
        m_pMenu148->Show(0);
}

void AGoddardSlotSelect::OnActivate()
{
    if (m_pMenu148)
        m_pMenu148->Show(1);
}

TBOOL AGoddardSlotSelect::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TBOOL bResult = TTRUE;
    return AGameState::ProcessCommand(a_iCommand, a_pEvent) ? bResult
        : m_pMenu148->ProcessCommand(a_iCommand, a_pEvent);
}

void AGoddardSlotSelect::ChooseSlot()
{
    if (m_pSaveFile->m_pSaveData->GetSlot(m_iSlot64)->m_iState)
        m_iStep144 = 2;
    else
        m_iStep144 = 1;
}

void AGoddardSlotSelect::UpdateEmptySlots()
{
    for (TINT i = 0; i <= 2; i++) {
        if (m_pSaveFile->m_pSaveData->GetSlot(i)->m_iState == 0) {
            AGUISaveSlot *pEntry = (AGUISaveSlot *)m_pMenu148->GetEntry(i);
            pEntry->SetSecondText(T2Locale::ms_pSingleton->GetString(0x95));
            ((AGUISaveSlot *)m_pMenu148->GetEntry(i))->SetUsed(0);
        }
    }
    m_pMenu148->LayOut(0, AHudData::ms_pSingleton->m_pSaveSlots->m_fMenuMargin, 0.0f, -1.0f, 50.0f);
}

void SlotChosenCallback(AGoddardSlotCallback *a_pData)
{
    TINT iIndex = a_pData->m_iIndex;
    AGoddardSlotSelect *pOwner = a_pData->m_pOwner;
    pOwner->m_iSlot64 = iIndex;
    if (iIndex <= 2)
        a_pData->m_pOwner->ChooseSlot();
}
