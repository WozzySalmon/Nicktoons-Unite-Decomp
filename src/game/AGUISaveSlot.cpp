// Unit 0x7F211D54-0x7F213E64: AGUISaveSlot.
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
#include "game/AFonts.h"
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

AGUISaveSlot::AGUISaveSlot()
    : m_pLeftFrame(TNULL), m_pLeftHalf(TNULL), m_pIcon(TNULL), m_pRightHalf(TNULL), m_pRightTop(TNULL), m_pRightBottom(TNULL),
      m_pLeftEntry(TNULL), m_pRightEntry(TNULL), m_pName(TNULL), m_pTitle(TNULL), m_fMarginTop(0.0f), m_fMarginBottom(0.0f),
      m_iSelected(0), m_fAlpha(0.0f), m_pBackPicture(TNULL), m_pFrame(TNULL), m_fScale(1.0f), m_iGrowing(1), m_iPulsing(0),
      m_iShouldPulse(1)
{
}

AGUISaveSlot::~AGUISaveSlot()
{
    TFree(m_wszNameText);
    TFree(m_wszTitleText);
    if (m_pFrame) {
        m_pFrame->RemoveFromParent();
        if (m_pFrame)
            delete m_pFrame;
        m_pFrame = TNULL;
    }
    if (m_pBackPicture) {
        m_pBackPicture->RemoveFromParent();
        if (m_pBackPicture)
            delete m_pBackPicture;
        m_pBackPicture = TNULL;
    }
    if (m_pName) {
        m_pName->RemoveFromParent();
        if (m_pName)
            delete m_pName;
        m_pName = TNULL;
    }
    if (m_pIcon) {
        m_pIcon->RemoveFromParent();
        if (m_pIcon)
            delete m_pIcon;
        m_pIcon = TNULL;
    }
    if (m_pLeftHalf) {
        m_pLeftHalf->RemoveFromParent();
        if (m_pLeftHalf)
            delete m_pLeftHalf;
        m_pLeftHalf = TNULL;
    }
    if (m_pLeftEntry) {
        m_pLeftEntry->RemoveFromParent();
        if (m_pLeftEntry)
            delete m_pLeftEntry;
        m_pLeftEntry = TNULL;
    }
    if (m_pRightEntry) {
        m_pRightEntry->RemoveFromParent();
        if (m_pRightEntry)
            delete m_pRightEntry;
        m_pRightEntry = TNULL;
    }
    if (m_pRightBottom) {
        m_pRightBottom->RemoveFromParent();
        if (m_pRightBottom)
            delete m_pRightBottom;
        m_pRightBottom = TNULL;
    }
    if (m_pTitle) {
        m_pTitle->RemoveFromParent();
        if (m_pTitle)
            delete m_pTitle;
        m_pTitle = TNULL;
    }
    if (m_pRightTop) {
        m_pRightTop->RemoveFromParent();
        if (m_pRightTop)
            delete m_pRightTop;
        m_pRightTop = TNULL;
    }
    if (m_pRightHalf) {
        m_pRightHalf->RemoveFromParent();
        if (m_pRightHalf)
            delete m_pRightHalf;
        m_pRightHalf = TNULL;
    }
    if (m_pLeftFrame) {
        m_pLeftFrame->RemoveFromParent();
        if (m_pLeftFrame)
            delete m_pLeftFrame;
        m_pLeftFrame = TNULL;
    }
}

void AGUISaveSlot::Create(const AGUISaveSlotRecord *a_pRecord)
{
    m_wszNameText = TStringManager::String16Duplicate(a_pRecord->m_wszName, -1);
    m_wszTitleText = TStringManager::String16Duplicate(a_pRecord->m_wszLevelName, -1);
    m_fAlpha = a_pRecord->m_fAlpha;
    TFLOAT fWidth = a_pRecord->m_fWidth;
    TFLOAT fHeight = a_pRecord->m_pNameFont->GetLineHeight() * a_pRecord->m_fNameScale + a_pRecord->m_fExtraHeight;

    AGUIPictureEntryRecord oBar;
    oBar.m_pMaterial = a_pRecord->m_pBarPicture;
    oBar.m_uiColour = a_pRecord->m_uiBarColour;
    oBar.m_fWidth = fWidth;
    oBar.m_fHeight = fHeight;
    CreatePicture(&oBar);
    m_fMarginTop = a_pRecord->m_fMarginTop;
    m_fMarginBottom = a_pRecord->m_fMarginBottom;

    m_pLeftHalf = new T2GUIRectangle();
    m_pLeftHalf->Create(fWidth * AHudData::ms_pSingleton->m_pSaveSlots->m_fLeftPart, fHeight);
    m_pLeftHalf->SetAttachment(3, 3);
    m_pLeftHalf->m_iColour = 0;
    m_pLeftHalf->m_uiFlags |= 1;

    m_pName = new AGUIMenuButton();
    AGUIMenuButtonRecord oText;
    oText.m_pFont = a_pRecord->m_pNameFont;
    oText.m_wszText = m_wszNameText;
    oText.m_fWidth = a_pRecord->m_pNameFont->GetTextWidth(a_pRecord->m_wszName, 1.0f);
    TFLOAT fHalf = fHeight * 0.5f;
    oText.m_uiChosenColour = a_pRecord->m_uiChosenColour;
    oText.m_uiSelectedColour = a_pRecord->m_uiSelectedColour;
    oText.m_uiColour = a_pRecord->m_uiTextColour;
    oText.m_uiDisabledColour = a_pRecord->m_uiTextColour;
    oText.m_fScale = a_pRecord->m_fTextScale;
    oText.m_fSelectedScale = a_pRecord->m_fSelectedTextScale;
    m_pName->Create(&oText);
    m_pName->SetAttachment(3, 3);
    m_pName->SetEnabled(TTRUE);
    m_pName->m_oTransform.Scale(a_pRecord->m_fNameScale, a_pRecord->m_fNameScale);
    m_pName->m_iNoFrame = 1;

    m_pIcon = new T2GUIRectangle();
    m_pIcon->Create(fHeight, fHeight);
    m_pIcon->SetMaterial(a_pRecord->m_pLevelIcon);
    m_pIcon->SetAttachment(5, 5);
    m_pIcon->m_uiFlags |= 1;
    m_pLeftHalf->AddChildTail(m_pName);
    m_pLeftHalf->AddChildTail(m_pIcon);

    TFLOAT fRight = fWidth * (1.0f - AHudData::ms_pSingleton->m_pSaveSlots->m_fLeftPart);
    m_pRightHalf = new T2GUIRectangle();
    m_pRightHalf->Create(fRight, fHeight);
    m_pRightHalf->SetAttachment(5, 5);
    m_pRightHalf->m_iColour = 0;
    m_pRightHalf->m_uiFlags |= 1;
    m_pRightTop = new T2GUIRectangle();
    m_pRightTop->Create(fRight, fHalf);
    m_pRightTop->SetAttachment(1, 1);
    m_pRightTop->m_iColour = 0;
    m_pRightTop->m_uiFlags |= 1;
    m_pRightBottom = new T2GUIRectangle();
    m_pRightBottom->Create(fRight, fHalf);
    m_pRightBottom->SetAttachment(7, 7);
    m_pRightBottom->m_iColour = 0;
    m_pRightBottom->m_uiFlags |= 1;

    m_pTitle = new AGUIMenuButton();
    AGUIMenuButtonRecord oText2;
    oText2.m_pFont = a_pRecord->m_pTitleFont;
    oText2.m_wszText = m_wszTitleText;
    oText2.m_fWidth = a_pRecord->m_pTitleFont->GetTextWidth(a_pRecord->m_wszLevelName, 1.0f);
    oText2.m_uiChosenColour = a_pRecord->m_uiChosenColour;
    oText2.m_uiSelectedColour = a_pRecord->m_uiSelectedColour;
    oText2.m_uiColour = a_pRecord->m_uiTextColour;
    oText2.m_uiDisabledColour = a_pRecord->m_uiTextColour;
    oText2.m_fScale = a_pRecord->m_fTextScale;
    oText2.m_fSelectedScale = a_pRecord->m_fSelectedTextScale;
    m_pTitle->Create(&oText2);
    m_pTitle->SetAttachment(0, 0);
    m_pTitle->SetEnabled(TTRUE);
    m_pTitle->m_oText.SetAlignment(0);
    m_pTitle->m_iNoFrame = 1;

    m_pLeftEntry = new AGUISpinEntry();
    AGUISpinEntryRecord oSub;
    oSub.m_pSection = a_pRecord->m_pLivesPicture;
    oSub.m_pFont = a_pRecord->m_pNameFont;
    oSub.m_pFont2 = a_pRecord->m_pSmallFont;
    oSub.m_uiColour = a_pRecord->m_uiTextColour;
    oSub.m_uiSelectedColour = a_pRecord->m_uiLivesSelectedColour;
    oSub.m_wszText = a_pRecord->m_wszLives;
    oSub.m_wszText2 = a_pRecord->m_wszLivesMark;
    oSub.m_fWidth = fRight * 0.35f;
    oSub.m_fAlpha = a_pRecord->m_fAlpha;
    m_pLeftEntry->Init(&oSub);
    m_pLeftEntry->SetAttachment(3, 3);
    m_pLeftEntry->SetDimensions(oSub.m_fWidth, fHalf);
    m_pLeftEntry->m_uiFlags |= 1;

    m_pRightEntry = new AGUISpinEntry();
    AGUISpinEntryRecord oSub2;
    oSub2.m_pFont = a_pRecord->m_pNameFont;
    oSub2.m_pFont2 = a_pRecord->m_pSmallFont;
    oSub2.m_uiColour = a_pRecord->m_uiTextColour;
    oSub2.m_uiSelectedColour = a_pRecord->m_uiChosenColour;
    oSub2.m_wszText = a_pRecord->m_wszPercent;
    oSub2.m_wszText2 = a_pRecord->m_wszPercentMark;
    oSub2.m_fWidth = fRight * 0.65f;
    oSub2.m_fAlpha = a_pRecord->m_fAlpha;
    m_pRightEntry->Init(&oSub2);
    m_pRightEntry->SetAttachment(5, 5);
    m_pRightEntry->SetDimensions(oSub2.m_fWidth, fHalf);
    m_pRightEntry->m_uiFlags |= 1;

    m_pRightBottom->AddChildTail(m_pLeftEntry);
    m_pRightBottom->AddChildTail(m_pRightEntry);
    m_pRightTop->AddChildTail(m_pTitle);
    m_pRightHalf->AddChildTail(m_pRightBottom);
    m_pRightHalf->AddChildTail(m_pRightTop);
    T2GUITransform *pTransform = &m_pRightHalf->m_oTransform;
    pTransform->SetTranslation(pTransform->m_aVectors[2].x + AHudData::ms_pSingleton->m_pSaveSlots->m_fNameOffsetX, pTransform->m_aVectors[2].y);

    m_pLeftFrame = new T2GUIRectangle();
    m_pLeftFrame->Create(fWidth, fHeight);
    m_pLeftFrame->SetAttachment(4, 4);
    m_pLeftFrame->m_iColour = 0;
    m_pLeftFrame->m_uiFlags |= 1;
    m_pBackPicture = new T2GUIRectangle();
    m_pBackPicture->Create(fWidth * 1.2f, fHeight * 1.5f);
    m_pBackPicture->SetAttachment(4, 4);
    m_pBackPicture->m_iColour = 0;
    m_pBackPicture->m_uiFlags |= 1;

    m_pFrame = new AGUIFrame(0xFFFFFF7F, 0xFF, 1, 1, (const TCHAR **)g_apszFrameStyle);
    m_pFrame->m_fBorderScale = AHudData::ms_pSingleton->m_pSaveSlots->m_fBorderScale;
    AHudSaveSlotData *pColours = AHudData::ms_pSingleton->m_pSaveSlots;
    m_pFrame->SetColourB(MakeColourFromFloats(pColours->m_afSaveSlotGlow[0], pColours->m_afSaveSlotGlow[1], pColours->m_afSaveSlotGlow[2], 1.0f));
    m_pBackPicture->AddChildTail(m_pFrame);
    m_pLeftFrame->AddChildTail(m_pLeftHalf);
    m_pLeftFrame->AddChildTail(m_pRightHalf);
    AddChildTail(m_pBackPicture);
    AddChildTail(m_pLeftFrame);
    SetEnabled(TTRUE);
    m_uiFlags |= 1;

    TFLOAT fScale = AHudData::ms_pSingleton->m_pSaveSlots->m_fSecondTextScale;
    m_oTransform.Scale(fScale, fScale);
    TFLOAT fFrameWidth, fFrameHeight;
    m_pBackPicture->GetDimensions(fFrameWidth, fFrameHeight);
    SetDimensions(fFrameWidth * fScale, fFrameHeight * fScale);
}

void AGUISaveSlot::Highlight()
{
    m_pBackPicture->RemoveFromParent();
    AddChildTail(m_pBackPicture);
    AGUIPictureEntry::Highlight();
    m_pLeftFrame->RemoveFromParent();
    AddChildTail(m_pLeftFrame);
    m_iSelected = 1;
    m_pName->Highlight();
    m_pTitle->Highlight();
    m_pLeftEntry->Highlight();
    m_pRightEntry->Highlight();
    m_pFrame->SetColourA(0xFFFFFFFF);
    m_pFrame->SetGlowAlpha(1.0f);
    m_pName->SetAlpha(1.0f);
    m_pIcon->SetAlpha(1.0f);
    m_pTitle->SetAlpha(1.0f);
    m_pLeftEntry->SetAlpha(1.0f);
    m_pRightEntry->SetAlpha(1.0f);
    m_iPulsing = 1;
}

void AGUISaveSlot::Unhighlight()
{
    AGUIPictureEntry::Unhighlight();
    m_iSelected = 0;
    m_pName->Unhighlight();
    m_pTitle->Unhighlight();
    m_pLeftEntry->Unhighlight();
    m_pRightEntry->Unhighlight();
    TFLOAT fFrameAlpha = 0.5f;
    m_pFrame->SetColourA(0xFFFFFF7F);
    m_pFrame->SetGlowAlpha(fFrameAlpha);
    m_pName->SetAlpha(m_fAlpha);
    m_pIcon->SetAlpha(m_fAlpha);
    m_pTitle->SetAlpha(m_fAlpha);
    m_pLeftEntry->SetAlpha(m_fAlpha);
    m_pRightEntry->SetAlpha(m_fAlpha);
    StopPulse();
}

void AGUISaveSlot::SetEnabled(TBOOL a_bEnabled)
{
    AGUIPictureEntry::SetEnabled(a_bEnabled);
    m_pName->SetEnabled(a_bEnabled);
    m_pTitle->SetEnabled(a_bEnabled);
    m_pLeftEntry->SetEnabled(a_bEnabled);
    m_pRightEntry->SetEnabled(a_bEnabled);
}

void AGUISaveSlot::Render() { AGUIPictureEntry::Render(); }

TFLOAT AGUISaveSlot::GetMarginTop() { return m_fMarginTop; }

TFLOAT AGUISaveSlot::GetMarginBottom() { return m_fMarginBottom; }

void AGUISaveSlot::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    TFLOAT fWidth, fHeight;
    m_pBackPicture->GetDimensions(fWidth, fHeight);
    a_rfWidth = fWidth * AHudData::ms_pSingleton->m_pSaveSlots->m_fSecondTextScale;
    a_rfHeight = fHeight * AHudData::ms_pSingleton->m_pSaveSlots->m_fSecondTextScale;
}

void AGUISaveSlot::UpdateEntry(TFLOAT a_fDeltaTime)
{
    AGUIPictureEntry::UpdateEntry(a_fDeltaTime);
    m_pLeftEntry->UpdateEntry(a_fDeltaTime);
    m_pRightEntry->UpdateEntry(a_fDeltaTime);
    if (m_iPulsing == 1)
        UpdatePulse(a_fDeltaTime);
}

TINT AGUISaveSlot::HandleButtons(const TUINT32 *a_puiFlags) { return AGUIMenuEntry::HandleButtons(a_puiFlags); }

void AGUISaveSlot::SetSecondText(const TWCHAR *a_wszText)
{
    m_pTitle->SetText(a_wszText);
    TFLOAT fWidth, fHeight;
    m_pTitle->GetDimensions(fWidth, fHeight);
    m_pTitle->SetDimensions(m_pTitle->m_oStyle.m_pFont->GetTextWidth(a_wszText, 1.0f) *
                                AHudData::ms_pSingleton->m_pSaveSlots->m_fSecondTextScale,
                            fHeight * AHudData::ms_pSingleton->m_pSaveSlots->m_fSecondTextScale);
}

void AGUISaveSlot::SetUsed(TINT a_iUsed)
{
    if (a_iUsed != 1) {
        m_pIcon->RemoveFromParent();
        m_pRightBottom->RemoveFromParent();
        m_pLeftEntry->SetEnabled(TFALSE);
        m_pRightEntry->SetEnabled(TFALSE);
    }
}

void AGUISaveSlot::UpdatePulse(TFLOAT a_fDeltaTime)
{
    if (m_iShouldPulse == 1 && m_iGrowing == 0 && m_fScale < AHudData::ms_pSingleton->m_pSaveSlots->m_fPulseStop)
        return;
    if (m_iGrowing == 1)
        m_fScale += a_fDeltaTime * AHudData::ms_pSingleton->m_pSaveSlots->m_fPulseSpeed;
    else
        m_fScale -= a_fDeltaTime * AHudData::ms_pSingleton->m_pSaveSlots->m_fPulseSpeed;
    if (m_fScale > AHudData::ms_pSingleton->m_pSaveSlots->m_fPulseMax)
        m_iGrowing = 0;
    if (m_fScale < AHudData::ms_pSingleton->m_pSaveSlots->m_fPulseMin)
        m_iGrowing = 1;
    TMath::Clip(m_fScale, AHudData::ms_pSingleton->m_pSaveSlots->m_fPulseMin, AHudData::ms_pSingleton->m_pSaveSlots->m_fPulseMax);
    SetEntryScale(m_fScale);
}

void AGUISaveSlot::StopPulse()
{
    m_iPulsing = 0;
    m_iGrowing = 1;
    m_fScale = AHudData::ms_pSingleton->m_pSaveSlots->m_fSecondTextScale;
    SetEntryScale(m_fScale);
}

void AGUISaveSlot::SetEntryScale(TFLOAT a_fScale)
{
    T2GUITransform *pTransform = &m_oTransform;
    TFLOAT fX = pTransform->m_aVectors[2].x;
    TFLOAT fY = pTransform->m_aVectors[2].y;
    m_oTransform.SetIdentity();
    pTransform->m_aVectors[2].x = fX;
    pTransform->m_aVectors[2].y = fY;
    pTransform->Scale(a_fScale, a_fScale);
}

// ---- three more menu entries: the small functions ----

AGUISpinEntry::AGUISpinEntry()
    : m_pHolder(TNULL), m_pPicture(TNULL), m_pPictureBox(TNULL), m_pText1(TNULL), m_pText2(TNULL), m_fMargin(0.0f), m_iSelected(0),
      m_fAlpha(0.0f), m_uiColour(0xFF), m_iTurning(0)
{
}

AGUISpinEntry::~AGUISpinEntry()
{
    TFree(m_wszText);
    TFree(m_wszText2);
    if (m_pPicture) {
        m_pPicture->RemoveFromParent();
        if (m_pPicture)
            delete m_pPicture;
        m_pPicture = TNULL;
    }
    if (m_pPictureBox) {
        m_pPictureBox->RemoveFromParent();
        if (m_pPictureBox)
            delete m_pPictureBox;
        m_pPictureBox = TNULL;
    }
    if (m_pText2) {
        m_pText2->RemoveFromParent();
        if (m_pText2)
            delete m_pText2;
        m_pText2 = TNULL;
    }
    if (m_pText1) {
        m_pText1->RemoveFromParent();
        if (m_pText1)
            delete m_pText1;
        m_pText1 = TNULL;
    }
    if (m_pHolder) {
        m_pHolder->RemoveFromParent();
        if (m_pHolder)
            delete m_pHolder;
        m_pHolder = TNULL;
    }
}

// 26 instructions off: the original stores the first record's default colours
// through the record's address register, like plain TUINT32 fields, and the
// second record's through the stack pointer, like TColor fields (one record of
// each kind matches).
void AGUISpinEntry::Init(const AGUISpinEntryRecord *a_pRecord)
{
    m_wszText = TStringManager::String16Duplicate(a_pRecord->m_wszText, -1);
    m_wszText2 = TStringManager::String16Duplicate(a_pRecord->m_wszText2, -1);
    AHudSaveSlotData *pColours = AHudData::ms_pSingleton->m_pSaveSlots;
    m_fMargin = a_pRecord->m_fMargin;
    TUINT32 uiSelected = MakeColourFromFloats(pColours->m_fSelectedTextRed, pColours->m_fSelectedTextGreen, pColours->m_fSelectedTextBlue, 1.0f);
    m_uiColour = MakeColourFromFloats(pColours->m_fTextRed, pColours->m_fTextGreen, pColours->m_fTextBlue, 1.0f);
    m_fAlpha = a_pRecord->m_fAlpha;
    TFLOAT fWidth = a_pRecord->m_fWidth;
    TFLOAT fHeight = a_pRecord->m_pFont->GetLineHeight();

    m_pText1 = new AGUIMenuButton();
    AGUIMenuButtonRecord oText;
    oText.m_pFont = a_pRecord->m_pFont;
    oText.m_wszText = m_wszText;
    oText.m_fWidth = a_pRecord->m_pFont->GetTextWidth(a_pRecord->m_wszText, 1.0f);
    oText.m_uiSelectedColour = a_pRecord->m_uiSelectedColour;
    oText.m_uiColour = a_pRecord->m_uiColour;
    oText.m_uiDisabledColour = m_uiColour;
    oText.m_uiChosenColour = uiSelected;
    oText.m_fScale = a_pRecord->m_fScale;
    oText.m_fSelectedScale = a_pRecord->m_fScaleSelected;
    m_pText1->Create(&oText);
    m_pText1->SetAttachment(3, 3);
    m_pText1->SetDimensions(oText.m_fWidth, oText.m_pFont->GetLineHeight());
    m_pText1->SetEnabled(TTRUE);
    m_pText1->m_iNoFrame = 1;

    m_pText2 = new AGUIMenuButton();
    AGUIMenuButtonRecord oText2;
    oText2.m_pFont = a_pRecord->m_pFont2;
    oText2.m_wszText = m_wszText2;
    oText2.m_fWidth = a_pRecord->m_pFont2->GetTextWidth(a_pRecord->m_wszText2, 1.0f);
    oText2.m_uiSelectedColour = a_pRecord->m_uiSelectedColour;
    oText2.m_uiColour = a_pRecord->m_uiColour;
    oText2.m_uiDisabledColour = m_uiColour;
    oText2.m_uiChosenColour = uiSelected;
    oText2.m_fScale = a_pRecord->m_fScale;
    oText2.m_fSelectedScale = a_pRecord->m_fScaleSelected;
    m_pText2->Create(&oText2);
    m_pText2->SetAttachment(8, 6);
    m_pText2->SetDimensions(oText2.m_fWidth, oText2.m_pFont->GetLineHeight());
    m_pText2->SetEnabled(TTRUE);
    m_pText2->m_iNoFrame = 1;

    if (a_pRecord->m_pSection) {
        m_pPicture = new T2GUIRectangle();
        m_pPicture->Create(a_pRecord->m_pSection->GetWidth(), a_pRecord->m_pSection->GetHeight());
        m_pPicture->SetMaterial(a_pRecord->m_pSection);
        m_pPicture->SetAttachment(4, 4);
        m_pPicture->m_uiFlags |= 1;
        m_pPicture->m_oTransform.Scale(0.75f, 0.75f);
        m_pPictureBox = new T2GUIRectangle();
        m_pPictureBox->Create(a_pRecord->m_pSection->GetWidth(), a_pRecord->m_pSection->GetHeight());
        m_pPictureBox->SetAttachment(8, 6);
        m_pPictureBox->m_iColour = 0;
        m_pPictureBox->m_uiFlags |= 1;
        m_pPictureBox->m_oTransform.Scale(0.75f, 0.75f);
    }

    m_pHolder = new T2GUIRectangle();
    m_pHolder->Create(fWidth, fHeight);
    m_pHolder->SetAttachment(4, 4);
    m_pHolder->m_iColour = 0;
    m_pHolder->m_uiFlags |= 1;
    if (m_pPictureBox) {
        m_pPictureBox->AddChildTail(m_pPicture);
        m_pText2->AddChildTail(m_pPictureBox);
    }
    m_pText1->AddChildTail(m_pText2);
    m_pHolder->AddChildTail(m_pText1);
    AddChildTail(m_pHolder);
}

void AGUISpinEntry::Highlight()
{
    AGUIMenuEntry::Highlight();
    m_iSelected = 1;
    m_pText1->Highlight();
    m_pText2->Highlight();
    m_pText1->SetAlpha(1.0f);
    m_pText2->SetAlpha(1.0f);
    if (m_pPicture) {
        m_pPicture->m_iColour = -1;
        m_pPicture->SetAlpha(1.0f);
        m_iTurning = 1;
    }
}

void AGUISpinEntry::Unhighlight()
{
    AGUIMenuEntry::Unhighlight();
    m_iSelected = 0;
    m_pText1->Unhighlight();
    m_pText2->Unhighlight();
    m_pText1->SetAlpha(m_fAlpha);
    m_pText2->SetAlpha(m_fAlpha);
    if (m_pPicture) {
        m_pPicture->m_iColour = m_uiColour;
        m_pPicture->SetAlpha(m_fAlpha);
        StopSpin();
    }
}

void AGUISpinEntry::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
    m_pText1->SetEnabled(a_bEnabled);
    m_pText2->SetEnabled(a_bEnabled);
}

void AGUISpinEntry::Render() { T2GUIElement::Render(); }

TFLOAT AGUISpinEntry::GetMarginTop() { return m_fMargin; }

TFLOAT AGUISpinEntry::GetMarginBottom() { return m_fMargin; }

void AGUISpinEntry::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pHolder->GetDimensions(a_rfWidth, a_rfHeight);
}

void AGUISpinEntry::UpdateEntry(TFLOAT a_fDeltaTime)
{
    AGUIMenuEntry::UpdateEntry(a_fDeltaTime);
    if (m_pPicture && m_iTurning == 1)
        UpdateSpin(a_fDeltaTime);
}

TINT AGUISpinEntry::HandleButtons(const TUINT32 *a_puiFlags) { return AGUIMenuEntry::HandleButtons(a_puiFlags); }

void AGUISpinEntry::UpdateSpin(TFLOAT a_fDeltaTime)
{
    m_pPicture->m_oTransform.Rotate(AHudData::ms_pSingleton->m_pSaveSlots->m_fSaveSlotSpin * a_fDeltaTime * 0.017453294f);
}

void AGUISpinEntry::StopSpin()
{
    m_iTurning = 0;
    m_pPicture->m_oTransform.SetIdentity();
    m_pPicture->m_oTransform.Scale(0.75f, 0.75f);
}
