// Unit 0x7F1CF054-0x7F1D0750: AUpgradeMenuPanel, the upgrade screen's info element.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/TPString8.h"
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
#include "toshi/TMathFunctions.h"
#include "game/ALocaleString.h"

extern TCHAR g_apszFrameStyle[];

// The angle where the element is fully open (pi - 0.9, set up when the game
// starts; defined at the end of the unit).
extern TFLOAT g_fGrowAngleEnd;

// The element's size while it opens or closes: grows with the sine of the
// angle at 0xE4.

static inline void AUpgradeMenuPanel_Resize(AUpgradeMenuPanel *a_pThis)
{
    TFLOAT fGrowX = (sinf(a_pThis->m_fGrowAngle) - 0.9f) * a_pThis->m_fTitleWidth * 0.9f;
    TFLOAT fGrowY = (sinf(a_pThis->m_fGrowAngle) - 0.9f) * a_pThis->m_fTitleHeight * 0.9f;
    a_pThis->m_pTitleBox->SetDimensions(a_pThis->m_fTitleWidth + fGrowX, a_pThis->m_fTitleHeight + fGrowY);
    fGrowX = (sinf(a_pThis->m_fGrowAngle) - 0.9f) * a_pThis->m_fFrameWidth * 0.9f;
    fGrowY = (sinf(a_pThis->m_fGrowAngle) - 0.9f) * a_pThis->m_fFrameHeight * 0.9f;
    a_pThis->m_pFrame->SetDimensions(a_pThis->m_fFrameWidth + fGrowX, a_pThis->m_fFrameHeight + fGrowY);
}

// Built when the game starts (fn_7F1D06AC).
TFLOAT g_fGrowAngleEnd = g_fPi - 0.9f;

AUpgradeMenuPanel::AUpgradeMenuPanel(AWeaponUpgradeState *a_pState)
    : AUpgradePanel(a_pState), m_iAnswer(13), m_pPrompt(TNULL), m_fPulseAngle(0.0f), m_pFrame(TNULL),
      m_ppEntryTexts(TNULL), m_iNumEntries(0), m_iSelected(0), m_pTitleBox(TNULL), m_pTitleText1(TNULL), m_pTitleText2(TNULL),
      m_iPanelState(0), m_fGrowAngle(0.0f)
{
    CreateNameBar();
    CreateFrames();
}

AUpgradeMenuPanel::~AUpgradeMenuPanel()
{
    m_pPrompt->RemoveFromParent();
    delete m_pPrompt;
    m_pTitleText1->RemoveFromParent();
    delete m_pTitleText1;
    m_pTitleText2->RemoveFromParent();
    delete m_pTitleText2;
    m_pTitleBox->RemoveFromParent();
    delete m_pTitleBox;
    m_pHighlight->RemoveFromParent();
    delete m_pHighlight;
    for (TINT i = 0; i < m_iNumEntries; i++) {
        m_ppEntries[i]->RemoveFromParent();
        m_ppEntryTexts[i]->RemoveFromParent();
        delete m_ppEntryTexts[i];
        delete m_ppEntries[i];
    }
    delete[] m_ppEntryTexts;
    delete[] m_ppEntries;
    m_pFrame->RemoveFromParent();
    delete m_pFrame;
}

void AUpgradeMenuPanel::Tick(TFLOAT a_fDeltaTime)
{
    PlaceSelection();
    switch (m_iPanelState) {
    case 0:
        m_fGrowAngle += a_fDeltaTime * 8.0f;
        if (m_fGrowAngle > g_fGrowAngleEnd) {
            m_fGrowAngle = g_fGrowAngleEnd;
            m_iPanelState = 1;
            m_fPulseAngle = 0.0f;
            m_pTitleBox->SetDimensions(m_fTitleWidth, m_fTitleHeight);
            m_pFrame->SetDimensions(m_fFrameWidth, m_fFrameHeight);
        } else {
            AUpgradeMenuPanel_Resize(this);
            m_pTitleBox->m_uiFlags |= 1;
            m_pFrame->m_uiFlags |= 1;
        }
        break;
    case 1:
        m_fPulseAngle += a_fDeltaTime * 4.0f;
        if (m_fPulseAngle > 1.0f) {
            m_fPulseAngle = 1.0f;
            m_iPanelState = 2;
            m_fGrowAngle = 0.0f;
        }
        SetStackAlpha(m_fPulseAngle);
        break;
    case 2:
        break;
    case 3:
        m_fPulseAngle -= a_fDeltaTime * 4.0f;
        if (m_fPulseAngle < 0.0f) {
            m_fPulseAngle = 0.0f;
            m_iPanelState = 4;
            m_fGrowAngle = g_fGrowAngleEnd;
        }
        SetStackAlpha(m_fPulseAngle);
        break;
    case 4:
        m_fGrowAngle -= a_fDeltaTime * 8.0f;
        if (m_fGrowAngle < 0.0f) {
            m_fGrowAngle = 0.0f;
            m_iPanelState = 5;
            m_fPulseAngle = 1.0f;
        }
        AUpgradeMenuPanel_Resize(this);
        break;
    case 5:
        break;
    }
    T2GUIElement::Tick(a_fDeltaTime);
}

// The sound manager is updated in a counting loop: GCC reverses it, which
// puts the counter's li after the hoisted constant's lis.
TBOOL AUpgradeMenuPanel::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    const TFLOAT fDt = 0.01f;
    if (a_pEvent->m_eEventType == 0 && m_iPanelState == 2) {
        switch (a_iCommand) {
        case 0x10:
        case 0x22: {
            ASoundManager::ms_pSingleton->PlayCue(7);
            for (TINT i = 0; i < 1; i++)
                ASoundManager::ms_pSingleton->Update(fDt);
            m_iSelected--;
            if (m_iSelected < 0)
                m_iSelected = m_iNumEntries - 1;
            return TTRUE;
        }
        case 0x11:
        case 0x23: {
            ASoundManager::ms_pSingleton->PlayCue(7);
            for (TINT i = 0; i < 1; i++)
                ASoundManager::ms_pSingleton->Update(fDt);
            m_iSelected++;
            if (m_iSelected >= m_iNumEntries)
                m_iSelected = 0;
            return TTRUE;
        }
        case 0xA: {
            ASoundManager::ms_pSingleton->PlayCue(5);
            m_iAnswer = GetEntryAnswer(m_iSelected);
            for (TINT i = 0; i < 1; i++)
                ASoundManager::ms_pSingleton->Update(fDt);
            return TTRUE;
        }
        }
    }
    return TFALSE;
}

void AUpgradeMenuPanel::CreateNameBar()
{
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    m_pTitleBox = new AGUIFrame(0x646464FF, 0x053C41FF, 1, 0, (const TCHAR **)g_apszFrameStyle);
    pRoot->AddChildTail(m_pTitleBox);
    m_pTitleBox->m_iPivot = m_pTitleBox->m_iAnchor = 4;

    TFLOAT fMaxWidth = 0.0f;
    const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_GODDARD_ACCESS_HEADER);
    TFLOAT fWidth = g_pLargeFont->GetTextWidth(wszText, 1.3f);
    fMaxWidth = TMath::Max(fMaxWidth, fWidth);
    m_pTitleText1 = new T2GUITextBox();
    m_pTitleText1->SetFont(g_pLargeFont, fWidth);
    m_pTitleText1->SetText(wszText);
    m_pTitleText1->SetScale(1.3f);
    TFLOAT fTextWidth, fTextHeight;
    m_pTitleText1->GetDimensions(fTextWidth, fTextHeight);
    m_pTitleText1->SetColour(0x0BD87BFF);
    m_pTitleText1->m_iPivot = m_pTitleText1->m_iAnchor = 1;
    m_pTitleBox->m_pContent->AddChildTail(m_pTitleText1);
    TFLOAT fHeight = g_pLargeFont->GetLineHeight() * 1.3f;
    m_oStack.Push((T2GUIElement *const *)&m_pTitleText1);

    wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_GODDARD_ACCESS_SUB);
    fWidth = g_pMediumFont->GetTextWidth(wszText, 0.75f);
    fMaxWidth = TMath::Max(fMaxWidth, fWidth);
    m_pTitleText2 = new T2GUITextBox();
    m_pTitleText2->SetFont(g_pMediumFont, fWidth);
    m_pTitleText2->SetText(wszText);
    m_pTitleText2->SetScale(0.75f);
    m_pTitleText2->GetDimensions(fTextWidth, fTextHeight);
    m_pTitleText2->SetColour(0x0BD87BFF);
    m_pTitleText2->m_iPivot = m_pTitleText2->m_iAnchor = 7;
    m_pTitleBox->m_pContent->AddChildTail(m_pTitleText2);
    fHeight += g_pMediumFont->GetLineHeight() * 0.75f;
    m_oStack.Push((T2GUIElement *const *)&m_pTitleText2);

    m_pTitleBox->SetDimensions(fMaxWidth * 1.25f, fHeight * 2.3f);
}

void AUpgradeMenuPanel::CreateFrames()
{
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    TFLOAT fX = 0.0f;
    m_pFrame = new AGUIFrame(0x646464FF, 0xFF, 1, 0, (const TCHAR **)g_apszFrameStyle);
    pRoot->AddChildTail(m_pFrame);
    m_pFrame->m_iPivot = m_pFrame->m_iAnchor = 4;
    TFLOAT fWidth, fHeight;
    m_pTitleBox->GetDimensions(fWidth, fHeight);
    m_pFrame->SetTransform(fX, fHeight + 25.0f, fX);
    pRoot->GetDimensions(fWidth, fHeight);
    m_pFrame->SetDimensions(fWidth * 0.75f, 300.0f);

    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection("HighlightBar");
    m_pHighlight = new T2GUIRectangle();
    m_pHighlight->Create(pSection->GetWidth(), pSection->GetHeight());
    m_pHighlight->SetMaterial(pSection);
    m_pHighlight->m_iPivot = m_pHighlight->m_iAnchor = 4;
    m_pHighlight->SetColour(0x1950557F);
}

void AUpgradeMenuPanel::Layout()
{
    PlaceSelection();
    m_pFrame->GetDimensions(m_fFrameWidth, m_fFrameHeight);
    m_pTitleBox->GetDimensions(m_fTitleWidth, m_fTitleHeight);
    TFLOAT fTotal = m_fTitleHeight + m_fFrameHeight;
    TFLOAT fBottom = 1.0f - m_fTitleHeight / fTotal;
    TFLOAT fTop = 1.0f - m_fFrameHeight / fTotal;
    TFLOAT fHalf = fTotal * 0.5f;
    m_pTitleBox->SetTransform(0.0f, -fHalf * fBottom - 15.0f, 0.0f);
    m_pFrame->SetTransform(0.0f, fHalf * fTop + 15.0f, 0.0f);
    m_pTitleBox->m_uiFlags &= ~1;
    m_pFrame->m_uiFlags &= ~1;
    AButtonHint *pPrompt = new AButtonHint(10, T2Locale::ms_pSingleton->GetString(ALocaleString::Dialog_Confirm), 1.0f);
    m_pPrompt = pPrompt;
    pPrompt->UpdateIcon();
    m_pPrompt->m_iPivot = m_pPrompt->m_iAnchor = 7;
    m_pPrompt->SetTransform(0.0f, 25.0f, 0.0f);
    m_pFrame->AddChildTail(m_pPrompt);
    m_oStack.Push(&m_pPrompt);
    SetStackAlpha(0.0f);
}

void AUpgradeMenuPanel::PlaceSelection()
{
    if (m_iPanelState == 2) {
        m_pHighlight->m_uiFlags |= 1;
        TFLOAT fWidth, fHeight;
        m_pFrame->GetDimensions(fWidth, fHeight);
        m_pHighlight->RemoveFromParent();
        m_pHighlight->SetDimensions(fWidth * 0.8f, 40.0f);
        m_ppEntries[m_iSelected]->AddChildHead(m_pHighlight);
    } else {
        m_pHighlight->m_uiFlags &= ~1;
    }
}

void AUpgradeMenuPanel::SetStackAlpha(TFLOAT a_fAlpha)
{
    for (TINT i = 0; i < m_oStack.GetCount(); i++) {
        TUINT32 uiColour = (*m_oStack.At(i))->m_iColour;
        TUINT32 uiR = uiColour >> 24;
        TUINT32 uiG = (uiColour >> 16) & 0xFF;
        TUINT32 uiB = (uiColour >> 8) & 0xFF;
        TINT iAlpha = TMath::Round(a_fAlpha * 255.0f);
        (*m_oStack.At(i))->m_iColour = (uiR << 24) | (uiG << 16) | (uiB << 8) | iAlpha;
    }
}

// Included here, after AUpgradeMenuPanel's functions: the original's .rodata has
// its L"" (and a 1.0f, from an inline the linker stripped) only at this point.
#include "game/AGUIMenu.h"

static TSTRIPPED TFLOAT AUpgradeMenuPanel_StrippedOne() { return 1.0f; }

// The rows of upgrade texts in the frame (the two variants have the same
// code, each with its own table). fWidth's dead 0.0f start value puts 0.0f
// first in the constants and keeps its address in r16 for the loop's
// 0.0f. The text's SetAttachment(4, 4) keeps the loop small enough for its
// 4 to be hoisted in the first loop pass. The text is pushed by reference
// (PushRef), which puts the slot's offset first in its address add.
void AUpgradeMainPanel::Layout()
{
    static const TINT s_aiTexts[4] = { ALocaleString::MENU_GODDARD_UPGRADE, ALocaleString::MENU_EXIT_GODDARD, ALocaleString::MENU_GODDARD_SAVE_CONT, ALocaleString::MENU_GODDARD_SAVE_QUIT };

    m_iNumEntries = 4;
    m_ppEntryTexts = new T2GUITextBox *[4];
    m_ppEntries = new T2GUIElement *[4];
    T2GUIFont *pFont = g_pElektronFont;
    TFLOAT fWidth = 0.0f;
    const TFLOAT fBorder = 4.0f;
    TFLOAT fY = 2.0f;
    TFLOAT fHeight = fBorder;
    TFLOAT fStep = 44.0f;
    for (TINT i = 0; i < m_iNumEntries; i++) {
        const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(s_aiTexts[i]);
        fWidth = pFont->GetTextWidth(wszText, 0.7f);
        m_ppEntries[i] = new T2GUIElement();
        m_ppEntries[i]->SetAttachment(1, 1);
        m_ppEntries[i]->SetTransform(0.0f, fY, 0.0f);
        m_ppEntries[i]->SetDimensions(fWidth, fStep);
        m_pFrame->m_pContent->AddChildTail(m_ppEntries[i]);
        m_ppEntryTexts[i] = new T2GUITextBox();
        m_ppEntryTexts[i]->SetFont(pFont, fWidth);
        m_ppEntryTexts[i]->SetText(wszText);
        m_ppEntryTexts[i]->SetScale(0.7f);
        m_ppEntryTexts[i]->SetColour(0x15E28FFF);
        m_ppEntryTexts[i]->SetAttachment(4, 4);
        m_ppEntries[i]->AddChildTail(m_ppEntryTexts[i]);
        m_oStack.PushRef(m_ppEntryTexts[i]);
        fY += fStep;
        fHeight += fStep;
    }
    TFLOAT fFrameWidth, fFrameHeight;
    m_pFrame->GetMinimumSize(fFrameWidth, fFrameHeight);
    TFLOAT fMenuWidth, fOldHeight;
    m_pFrame->GetDimensions(fMenuWidth, fOldHeight);
    m_pFrame->SetDimensions(fMenuWidth, fHeight + 2.0f + (fFrameHeight + fFrameHeight));
    AUpgradeMenuPanel::Layout();
}

TINT AUpgradeMainPanel::GetEntryAnswer(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0:
        return 2;
    case 1:
        return 5;
    case 2:
        return 3;
    case 3:
        return 4;
    default:
        return 13;
    }
}

void AUpgradeSavingPanel::Layout()
{
    static const TINT s_aiTexts[4] = { ALocaleString::MENU_GODDARD_UPGRADE, ALocaleString::MENU_EXIT_GODDARD, ALocaleString::MENU_GODDARD_SAVE_CONT, ALocaleString::MENU_GODDARD_SAVE_QUIT };

    m_iNumEntries = 4;
    m_ppEntryTexts = new T2GUITextBox *[4];
    m_ppEntries = new T2GUIElement *[4];
    T2GUIFont *pFont = g_pElektronFont;
    TFLOAT fWidth = 0.0f;
    const TFLOAT fBorder = 4.0f;
    TFLOAT fY = 2.0f;
    TFLOAT fHeight = fBorder;
    TFLOAT fStep = 44.0f;
    for (TINT i = 0; i < m_iNumEntries; i++) {
        const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(s_aiTexts[i]);
        fWidth = pFont->GetTextWidth(wszText, 0.7f);
        m_ppEntries[i] = new T2GUIElement();
        m_ppEntries[i]->SetAttachment(1, 1);
        m_ppEntries[i]->SetTransform(0.0f, fY, 0.0f);
        m_ppEntries[i]->SetDimensions(fWidth, fStep);
        m_pFrame->m_pContent->AddChildTail(m_ppEntries[i]);
        m_ppEntryTexts[i] = new T2GUITextBox();
        m_ppEntryTexts[i]->SetFont(pFont, fWidth);
        m_ppEntryTexts[i]->SetText(wszText);
        m_ppEntryTexts[i]->SetScale(0.7f);
        m_ppEntryTexts[i]->SetColour(0x15E28FFF);
        m_ppEntryTexts[i]->SetAttachment(4, 4);
        m_ppEntries[i]->AddChildTail(m_ppEntryTexts[i]);
        m_oStack.PushRef(m_ppEntryTexts[i]);
        fY += fStep;
        fHeight += fStep;
    }
    TFLOAT fFrameWidth, fFrameHeight;
    m_pFrame->GetMinimumSize(fFrameWidth, fFrameHeight);
    TFLOAT fMenuWidth, fOldHeight;
    m_pFrame->GetDimensions(fMenuWidth, fOldHeight);
    m_pFrame->SetDimensions(fMenuWidth, fHeight + 2.0f + (fFrameHeight + fFrameHeight));
    AUpgradeMenuPanel::Layout();
}

TINT AUpgradeSavingPanel::GetEntryAnswer(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0:
        return 2;
    case 1:
        return 5;
    case 2:
        return 3;
    case 3:
        return 4;
    default:
        return 13;
    }
}

void AGUIElementStack::Push(T2GUIElement *const *a_ppElement)
{
    TINT iIndex = ++m_iLast;
    if (iIndex > 19)
        return;
    m_apElements[iIndex] = *a_ppElement;
}

TINT AGUIElementStack::GetCount()
{
    return m_iLast + 1;
}

T2GUIElement **AGUIElementStack::At(TINT a_iIndex)
{
    return &m_apElements[a_iIndex];
}
