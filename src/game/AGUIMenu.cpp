// Unit 0x7F20EFA4-0x7F2107E0: AGUIMenu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/ACreditsLine.h"
#include "game/APlasmaBackground.h"
#include "game/AGUIFader.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIFadingText.h"
#include "game/AHudIcon.h"
#include "game/AGUIMaterialPicture.h"
#include "game/AHudHealthIcon.h"
#include "game/AHudLivesCounter.h"
#include "game/AHudCharacterIcon.h"
#include "game/AHudPlayerIcon.h"
#include "game/AHudEnergyIcon.h"
#include "game/AHudWeaponIcon.h"
#include "game/ACharacterHud.h"
#include "game/AHudCountIcon.h"
#include "game/AButtonHint.h"
#include "game/AGUIMenu.h"
#include "game/AButtonHintRow.h"
#include "game/AHudPlayerIconRow.h"
#include "game/ARandom.h"
#include "game/AGUIMenuButton.h"
#include "game/AGUISpinEntry.h"
#include "toshi/TStringManager.h"
#include "game/AWeaponManager.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/AHudData.h"
#include "game/T2GUIPolygon.h"
#include "game/AMessageBoxHudElement.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/AMenuFont.h"
#include "toshi/T2Locale.h"
#include "game/AInGameHud.h"
#include "game/APlayerEntity.h"
#include "game/ATokenManager.h"
#include "game/AGUIQuestionBox.h"
#include "game/ALivesManager.h"
#include "toshi/PPropertyReader.h"
#include "game/AGUIFrame.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/A2GUIRenderer.h"

// ---- AGUIMenu: the front-end menu ----

extern TCHAR g_apszFrameStyle[];

extern void *g_pMenuInputDevice;

extern TFLOAT g_fMenuTitleGap;

// The colour's four bytes (0xRRGGBBAA); OpenBarnyard's TColor::GetComponents
// with this game's byte order.
static inline void GetComponents(TUINT32 a_uiColour, TINT &a_riR, TINT &a_riG, TINT &a_riB, TINT &a_riA)
{
    a_riR = (a_uiColour >> 24) & 0xFF;
    a_riG = (a_uiColour >> 16) & 0xFF;
    a_riB = (a_uiColour >> 8) & 0xFF;
    a_riA = a_uiColour & 0xFF;
}

AGUIMenu::AGUIMenu(TINT a_iCapacity, T2GUIElement *a_pParent, TINT a_iUnk2, TINT a_iUnk3,
                           TUINT32 a_uiColour, TINT a_iUnk5, TFLOAT a_fUnk6, TFLOAT a_fWidth,
                           TFLOAT a_fHeight)
    : m_iCount(0), m_iCapacity(a_iCapacity), m_iInputFlags(0), m_fUnk20(a_fUnk6), m_fUnselectedScale(0.9f), m_fSelectedScale(1.0f),
      m_pSubtitleText(TNULL), m_pTitle(TNULL), m_pHintRow(TNULL), m_iPlaysSound(1)
{
    m_pFont = AMenuFont::ms_pMediumFont;
    TINT iR, iG, iB, iA;
    GetComponents(a_uiColour, iR, iG, iB, iA);
    iA = iA * 0.75f;
    m_pHighlightBar = new AGUIHighlightBar(iR << 24 | iG << 16 | iB << 8 | iA, a_iUnk5);
    m_pSlots = new AGUIMenuSlot[a_iCapacity];
    m_pHighlightBar->SetAttachment(a_iUnk2, a_iUnk3);
    m_pHighlightBar->SetDimensions(a_fWidth, a_fHeight);
    // White and opaque black as float colours: their 0.0f stays in f31 for
    // the fonts' widths below.
    m_pTitle = new AGUIFrame(Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f), Unk7F211480Colour(0.0f, 0.0f, 0.0f, 1.0f),
                                1, 0, (const TCHAR **)g_apszFrameStyle);
    m_pTitle->HideText();
    m_pTitle->m_fBorderScale = 0.2f;
    m_pTitleText = new T2GUITextBox();
    T2GUITextBox_SetFont(m_pTitleText, AMenuFont::ms_pLargeFont, 0.0f);
    m_pSubtitleText = new T2GUITextBox();
    T2GUITextBox_SetFont(m_pSubtitleText, AMenuFont::ms_pSingleton, 0.0f);
    m_pSubtitleHolder = new T2GUIRectangle();
    m_pTitleBar = new T2GUIRectangle();
    m_pTitleBox = new T2GUITextBox();
    T2GUITextBox_SetFont(m_pTitleBox, AMenuFont::ms_pSingleton, 0.0f);
    a_pParent->AddChildTail(m_pHighlightBar);
    a_pParent->AddChildTail(m_pTitle);
}

AGUIMenu::~AGUIMenu()
{
    for (TINT i = 0; i < m_iCapacity; i++) {
        AGUIMenuEntry *pEntry = m_pSlots[i].m_pEntry;
        if (pEntry) {
            pEntry->RemoveFromParent();
            if (m_pSlots[i].m_pEntry)
                delete m_pSlots[i].m_pEntry;
        }
    }
    if (m_pHintRow) {
        m_pHintRow->RemoveFromParent();
        if (m_pHintRow)
            delete m_pHintRow;
        m_pHintRow = TNULL;
    }
    if (m_pTitleBox) {
        m_pTitleBox->RemoveFromParent();
        if (m_pTitleBox)
            delete m_pTitleBox;
        m_pTitleBox = TNULL;
    }
    if (m_pSubtitleText) {
        m_pSubtitleText->RemoveFromParent();
        if (m_pSubtitleText)
            delete m_pSubtitleText;
        m_pSubtitleText = TNULL;
    }
    if (m_pSubtitleHolder) {
        m_pSubtitleHolder->RemoveFromParent();
        if (m_pSubtitleHolder)
            delete m_pSubtitleHolder;
        m_pSubtitleHolder = TNULL;
    }
    if (m_pTitleBar) {
        m_pTitleBar->RemoveFromParent();
        if (m_pTitleBar)
            delete m_pTitleBar;
        m_pTitleBar = TNULL;
    }
    m_pTitleText->RemoveFromParent();
    delete m_pTitleText;
    m_pTitle->RemoveFromParent();
    delete m_pTitle;
    if (m_pSlots)
        TFree(m_pSlots);
    m_pHighlightBar->RemoveFromParent();
    if (m_pHighlightBar)
        delete m_pHighlightBar;
}

void AGUIMenu::SetMargins(TFLOAT a_f0, TFLOAT a_f1)
{
    m_fUnselectedScale = a_f0;
    m_fSelectedScale = a_f1;
}

AGUIMenuEntry *AGUIMenu::AddTextEntry(const TWCHAR *a_wszText, void (*a_pCallback)(void *), void *a_pData,
                                        AMenuFont *a_pFont, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    AGUIFramedText *pEntry = new AGUIFramedText();
    AMenuFont *pFont;
    if (!a_pFont)
        pFont = m_pFont;
    else
        pFont = a_pFont;
    TFLOAT fWidth, fHeight;
    m_pHighlightBar->GetDimensions(fWidth, fHeight);
    TFLOAT fUnk1 = m_fUnk20;
    if (a_fUnk1 != -1.0f)
        fUnk1 = a_fUnk1;
    TFLOAT fUnk2;
    if (a_fUnk2 == -1.0f) {
        TFLOAT fTextWidth = m_pFont->GetWidth(a_wszText, 1.0f);
        fUnk2 = TMath::Min(fTextWidth, fWidth);
    } else {
        fUnk2 = a_fUnk2;
    }
    pEntry->SetText(pFont, fUnk2, a_wszText, fUnk1, m_fUnselectedScale, m_fSelectedScale);
    m_pSlots[m_iCount].m_pCallback = a_pCallback;
    m_pSlots[m_iCount].m_pData = a_pData;
    m_pSlots[m_iCount].m_pEntry = pEntry;
    m_pHighlightBar->AddEntry(pEntry);
    m_iCount++;
    if (a_fUnk1 != -1.0f)
        pEntry->m_iFixedHeight = 1;
    return pEntry;
}

AGUIMenuSlider *AGUIMenu::AddSliderEntry(const AGUIMenuSliderRecord *a_pRecord, void (*a_pCallback)(void *), void *a_pData)
{
    AGUIMenuSlider *pEntry = new AGUIMenuSlider();
    pEntry->Init(a_pRecord);
    m_pSlots[m_iCount].m_pCallback = a_pCallback;
    m_pSlots[m_iCount].m_pData = a_pData;
    m_pSlots[m_iCount].m_pEntry = pEntry;
    m_pHighlightBar->AddEntry(pEntry);
    m_iCount++;
    return pEntry;
}

AGUIMenuToggle *AGUIMenu::AddToggleEntry(const AGUIMenuToggleRecord &a_rEntry, void (*a_pCallback)(void *), void *a_pData)
{
    AGUIMenuToggle *pEntry = new AGUIMenuToggle();
    pEntry->Create(a_rEntry);
    m_pSlots[m_iCount].m_pCallback = a_pCallback;
    m_pSlots[m_iCount].m_pData = a_pData;
    m_pSlots[m_iCount].m_pEntry = pEntry;
    m_pHighlightBar->AddEntry(pEntry);
    m_iCount++;
    return pEntry;
}

class AGUISaveSlot *AGUIMenu::AddSaveSlotEntry(const AGUISaveSlotRecord *a_pRecord, void (*a_pCallback)(void *), void *a_pData)
{
    AGUISaveSlot *pEntry = new AGUISaveSlot();
    pEntry->Create(a_pRecord);
    m_pSlots[m_iCount].m_pCallback = a_pCallback;
    m_pSlots[m_iCount].m_pData = a_pData;
    m_pSlots[m_iCount].m_pEntry = pEntry;
    m_pHighlightBar->AddEntry(pEntry);
    m_iCount++;
    return pEntry;
}

void AGUIMenu::LayOut(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4)
{
    if (m_iPlaysSound == 1)
        ASoundManager::ms_pSingleton->PlayCue(0);
    m_pHighlightBar->LayOut(a_f1, a_f2, a_f3);
    TFLOAT fTotal = a_f2;
    TFLOAT fWidthA = 0.0f;
    TFLOAT fWidthB = 0.0f;
    TFLOAT fWidth, fHeight;
    for (TINT i = 0; i < m_iCapacity; i++) {
        AGUIMenuEntry *pEntry = m_pSlots[i].m_pEntry;
        if (pEntry) {
            pEntry->GetDimensions(fWidth, fHeight);
            fWidthA = TMath::Max(fWidth, fWidthA);
            if (m_pSlots[i].m_pEntry->m_bEnabled)
                fWidthB = TMath::Max(fWidth, fWidthB);
            fTotal += fHeight;
            fTotal += m_pSlots[i].m_pEntry->GetMarginBottom();
            fTotal += m_pSlots[i].m_pEntry->GetMarginTop();
        }
    }
    fWidthA += 20.0f;
    fWidthB += 20.0f;
    for (TINT i = 0; i < m_iCapacity; i++) {
        AGUIMenuEntry *pEntry = m_pSlots[i].m_pEntry;
        if (pEntry)
            pEntry->SetEntryWidth(fWidthB);
    }
    TFLOAT fBarWidth, fBarHeight;
    m_pHighlightBar->GetMinimumSize(fBarWidth, fBarHeight);
    fWidthA += 120.0f;
    fTotal += fBarHeight + a_f1;
    TFLOAT fTitleWidth = 0.0f;
    if (m_oSubtitle.Length()) {
        fTitleWidth = AMenuFont::ms_pLargeFont->GetWidth(m_oSubtitle.GetString(0), 1.0f) + a_f4;
        if (fTitleWidth > fWidthA)
            fWidthA = fTitleWidth + a_f4;
    }
    if (a_f3 != -1.0f)
        fWidthA = a_f3;
    m_pHighlightBar->SetDimensions(fWidthA, fTotal);
    TFLOAT fTitleHeight = T2GUIFont_GetLineHeight(AMenuFont::ms_pLargeFont) * 1.25f + g_fMenuTitleGap;
    TFLOAT fTitleW, fTitleH;
    m_pTitle->GetMinimumSize(fTitleW, fTitleH);
    fTitleHeight += fTitleH + fTitleH;
    m_pTitle->SetDimensions(fTitleWidth, fTitleHeight);
    fTitleHeight = fTitleHeight * 0.5f;
    m_pTitle->SetTransform(0.0f, -fTotal * 0.5f - fTitleHeight + fTitleH, 0.0f);
    if (!m_oSubtitle.Length())
        m_pTitle->m_uiFlags &= ~1;
    if (a_iUnk != -1 && m_pSlots[a_iUnk].m_pEntry->m_bEnabled != 0) {
        m_pHighlightBar->SelectEntry(m_pSlots[a_iUnk].m_pEntry);
        for (TINT i = 0; i < m_iCapacity; i++) {
            if (i != a_iUnk)
                m_pSlots[i].m_pEntry->Unhighlight();
        }
    } else {
        TBOOL bFound = TFALSE;
        for (TINT i = 0; i < m_iCapacity; i++) {
            if (m_pSlots[i].m_pEntry->m_bEnabled != 0) {
                m_pHighlightBar->SelectEntry(m_pSlots[i].m_pEntry);
                bFound = TTRUE;
                break;
            }
        }
        if (!bFound) {
            for (TINT i = 0; i < m_iCapacity; i++)
                m_pSlots[i].m_pEntry->Unhighlight();
        }
    }
}

TINT AGUIMenu::Update(TFLOAT a_fDeltaTime)
{
    TINT iResult = m_pHighlightBar->Update(a_fDeltaTime, &m_iInputFlags);
    m_iInputFlags = 0;
    AGUIMenuSlot *pFound = TNULL;
    void *pSelected = m_pHighlightBar->m_pSelected;
    for (TINT i = 0; i < m_iCapacity; i++) {
        if (m_pSlots[i].m_pEntry == pSelected)
            pFound = &m_pSlots[i];
    }
    if (iResult == 1 && pFound && pFound->m_pEntry->m_bEnabled != 0 && pFound->m_pCallback)
        pFound->m_pCallback(pFound->m_pData);
    return iResult;
}

TBOOL AGUIMenu::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    // A const local: its constant's high half is formed once at the top
    // and each case loads the value (a literal is formed in each case).
    const TFLOAT fDelay = 0.5f;
    if (a_pEvent->m_eEventType == 0 || a_pEvent->m_eEventType == 2) {
        switch (a_iCommand) {
        case 0x10:
            m_iInputFlags |= 1;
            a_pEvent->StartRepeat(fDelay, 0.1f);
            ASoundManager::ms_pSingleton->PlayCue(7);
            return TTRUE;
        case 0x11:
            m_iInputFlags |= 2;
            a_pEvent->StartRepeat(fDelay, 0.1f);
            ASoundManager::ms_pSingleton->PlayCue(7);
            return TTRUE;
        case 0x12:
            m_iInputFlags |= 4;
            a_pEvent->StartRepeat(fDelay, 0.1f);
            return TTRUE;
        case 0x13:
            m_iInputFlags |= 8;
            a_pEvent->StartRepeat(fDelay, 0.1f);
            return TTRUE;
        case 1:
            m_iInputFlags |= 0x10;
            g_pMenuInputDevice = a_pEvent->m_pSource;
            ASoundManager::ms_pSingleton->PlayCue(5);
            return TTRUE;
        case 2:
            m_iInputFlags |= 0x20;
            ASoundManager::ms_pSingleton->PlayCue(6);
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AGUIMenu::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_eEventType == 2) {
        TINT iCommand = GetCommand(a_pEvent);
        if (iCommand)
            return ProcessCommand(iCommand, a_pEvent);
    }
    return TFALSE;
}

TINT AGUIMenu::GetCommand(const TInputInterface::InputEvent *a_pEvent)
{
    TINT iResult = 0;
    switch (a_pEvent->m_iDoodad) {
    case 0x10001:
    case 0x10011:
        iResult = 0x10;
        break;
    case 0x10003:
    case 0x10013:
        iResult = 0x11;
        break;
    case 0x10004:
    case 0x10014:
        iResult = 0x12;
        break;
    case 0x10002:
    case 0x10012:
        iResult = 0x13;
        break;
    }
    return iResult;
}

void AGUIMenu::SetEntryColour(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2)
{
    if (a_iUnk0 >= 0 && a_iUnk0 < m_iCapacity) {
        AGUIMenuEntry *pEntry = m_pSlots[a_iUnk0].m_pEntry;
        if (pEntry->HasText())
            ((AGUIFramedText *)m_pSlots[a_iUnk0].m_pEntry)->SetTextColour(a_iUnk1, a_iUnk2);
    }
}

AGUIMenuEntry *AGUIMenu::GetEntry(TINT a_iIndex)
{
    if (a_iIndex >= 0 && a_iIndex < m_iCapacity)
        return m_pSlots[a_iIndex].m_pEntry;
    return TNULL;
}

void AGUIMenu::Show(TINT a_bOn)
{
    if (m_pHighlightBar) {
        if (a_bOn == 1)
            m_pHighlightBar->m_uiFlags |= 1;
        else
            m_pHighlightBar->m_uiFlags &= ~1;
    }
    if (m_pTitle) {
        if (a_bOn) {
            if (m_oSubtitle.Length())
                m_pTitle->m_uiFlags |= 1;
        } else {
            m_pTitle->m_uiFlags &= ~1;
        }
    }
    if (m_pHintRow) {
        if (a_bOn == 1)
            m_pHintRow->m_uiFlags |= 1;
        else
            m_pHintRow->m_uiFlags &= ~1;
    }
}

void AGUIMenu::ShowEntries(TINT a_bOn)
{
    if (m_pHighlightBar) {
        if (a_bOn == 1)
            m_pHighlightBar->m_uiFlags |= 1;
        else
            m_pHighlightBar->m_uiFlags &= ~1;
    }
}

void AGUIMenu::SetHint(const TWCHAR *a_wszText)
{
    m_oSubtitle = a_wszText;
    const TWCHAR *wszString = m_oSubtitle.GetString(0);
    T2GUITextBox *pText = m_pTitleText;
    pText->m_wszText = (void *)wszString;
    pText->m_iHeightDirty = 1;
    TFLOAT fWidth = AMenuFont::ms_pLargeFont->GetWidth(m_oSubtitle.GetString(0), 1.0f);
    T2GUITextBox *pText2 = m_pTitleText;
    pText2->m_fWidth = fWidth;
    pText2->m_iHeightDirty = 1;
    m_pTitleText->m_iPivot = m_pTitleText->m_iAnchor = 4;
    m_pTitle->m_pContent->AddChildTail(m_pTitleText);
}

void AGUIMenu::MoveHint(TFLOAT a_fUnk)
{
    TFLOAT *pfUnk = &m_pTitleText->m_oTransform.m_aVectors[0].x;
    pfUnk[5] += a_fUnk;
}

void AGUIMenu::SetScrollText(const AButtonHintTexts *a_pData)
{
    AButtonHintRow *pText = new AButtonHintRow(*a_pData, AHudData::ms_pSingleton->m_pMenu->m_fHintScale);
    m_pHintRow = pText;
    pText->SetAttachment(4, 1);
    m_pHighlightBar->AddChildTail(m_pHintRow);
    TFLOAT fWidth, fHeight;
    m_pHighlightBar->GetDimensions(fWidth, fHeight);
    TFLOAT fX, fY;
    m_pHighlightBar->m_oTransform.GetTranslation(fX, fY);
    m_pHintRow->m_oTransform.SetTranslation(fX, fHeight * 0.5f + fY + AHudData::ms_pSingleton->m_pMenu->m_fHintY +
                                                  AHudData::ms_pSingleton->m_pMenu->m_fUnk18);
}

void AGUIMenu::SetTitle(const TWCHAR *a_wszText, TUINT32 a_uiColour)
{
    m_oTitleString = a_wszText;
    const TWCHAR *wszString = m_oTitleString.GetString(0);
    T2GUITextBox *pText = m_pTitleBox;
    pText->m_wszText = (void *)wszString;
    pText->m_iHeightDirty = 1;
    TFLOAT fTextWidth = AMenuFont::ms_pSingleton->GetWidth(m_oTitleString.GetString(0), 1.0f);
    T2GUITextBox *pText2 = m_pTitleBox;
    pText2->m_fWidth = fTextWidth;
    pText2->m_iHeightDirty = 1;
    m_pTitleBox->m_iPivot = m_pTitleBox->m_iAnchor = 4;
    m_pTitleBox->m_iColour = a_uiColour;
    TFLOAT fWidth, fHeight;
    m_pTitleBox->GetDimensions(fWidth, fHeight);
    m_pTitleBar->Create(fWidth, fHeight * AHudData::ms_pSingleton->m_pMenu->m_fTitleBarHeight);
    m_pTitleBar->AddChildTail(m_pTitleBox);
    m_pTitleBar->m_iColour = 0;
    T2GUIRectangle *pPicture = m_pTitleBar;
    pPicture->m_iAnchor = 7;
    pPicture->m_iPivot = 1;
    m_pTitleBar->m_uiFlags |= 1;
    m_pTitle->AddChildTail(m_pTitleBar);
    TFLOAT *pfPos = &m_pHighlightBar->m_oTransform.m_aVectors[0].x;
    TFLOAT fX = pfPos[4];
    TFLOAT fY = pfPos[5];
    TFLOAT fPicWidth, fPicHeight;
    m_pTitleBar->GetDimensions(fPicWidth, fPicHeight);
    TFLOAT *pfPos2 = &m_pHighlightBar->m_oTransform.m_aVectors[0].x;
    fY += fPicHeight;
    pfPos2[4] = fX;
    pfPos2[5] = fY;
}

void AGUIMenu::SetSubtitle(const TWCHAR *a_wszText, TUINT32 a_uiColour, TFLOAT a_fScale)
{
    m_oSubtitleString = a_wszText;
    const TWCHAR *wszString = m_oSubtitleString.GetString(0);
    T2GUITextBox *pText = m_pSubtitleText;
    pText->m_wszText = (void *)wszString;
    pText->m_iHeightDirty = 1;
    TFLOAT fTextWidth = AMenuFont::ms_pSingleton->GetWidth(m_oSubtitleString.GetString(0), 1.0f);
    T2GUITextBox *pText2 = m_pSubtitleText;
    pText2->m_fWidth = fTextWidth;
    pText2->m_iHeightDirty = 1;
    m_pSubtitleText->m_iPivot = m_pSubtitleText->m_iAnchor = 4;
    m_pSubtitleText->m_iColour = a_uiColour;
    TFLOAT *pfTransform = &m_pSubtitleText->m_oTransform.m_aVectors[0].x;
    T2GUITransform oScale;
    oScale.m_aVectors[0].x = a_fScale;
    oScale.m_aVectors[0].y = 0.0f;
    oScale.m_aVectors[1].x = 0.0f;
    oScale.m_aVectors[1].y = a_fScale;
    oScale.m_aVectors[2].x = 0.0f;
    oScale.m_aVectors[2].y = 0.0f;
    ((T2GUITransform *)pfTransform)->PreMultiply(oScale);
    TFLOAT fWidth, fHeight;
    m_pSubtitleText->GetDimensions(fWidth, fHeight);
    m_pSubtitleHolder->Create(fWidth, fHeight * AHudData::ms_pSingleton->m_pMenu->m_fSubtitleHeight);
    m_pSubtitleHolder->AddChildTail(m_pSubtitleText);
    m_pSubtitleHolder->m_iColour = 0;
    m_pSubtitleHolder->m_iPivot = m_pSubtitleHolder->m_iAnchor = 7;
    m_pSubtitleHolder->m_uiFlags |= 1;
    m_pTitle->AddChildTail(m_pSubtitleHolder);
}

