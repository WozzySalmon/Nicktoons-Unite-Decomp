// Unit 0x7F213E64-0x7F214FF0: AGUIMenuSlider.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALoadingScreenState.h"
#include "game/AGUIMenu.h"
#include "game/AGUISpinEntry.h"
#include "toshi/TMath.h"
#include "toshi/PPropertyReader.h"
#include "game/ATextFormat.h"
#include "game/ALocaleString.h"

AGUIMenuSlider::AGUIMenuSlider()
{
    m_pHolder = TNULL;
    m_pLabelHolder = TNULL;
    m_pValueHolder = TNULL;
    m_pLabel = TNULL;
    m_pValueText = TNULL;
    m_pTrackHolder = TNULL;
    m_pKnob = TNULL;
    m_pTrack = TNULL;
    m_pTrackEnds = TNULL;
    m_pTrackRightEnd = TNULL;
    m_fEntryMargin = 0.0f;
    m_iSelected = 0;
    m_fTrackLength = 0.0f;
    m_fKnobHeight = 0.0f;
    m_fValue = 0.0f;
}

AGUIMenuSlider::~AGUIMenuSlider()
{
    if (m_pTrackEnds) {
        m_pTrackEnds->RemoveFromParent();
        if (m_pTrackEnds)
            delete m_pTrackEnds;
        m_pTrackEnds = TNULL;
    }
    if (m_pTrackRightEnd) {
        m_pTrackRightEnd->RemoveFromParent();
        if (m_pTrackRightEnd)
            delete m_pTrackRightEnd;
        m_pTrackRightEnd = TNULL;
    }
    if (m_pKnob) {
        m_pKnob->RemoveFromParent();
        if (m_pKnob)
            delete m_pKnob;
        m_pKnob = TNULL;
    }
    if (m_pTrack) {
        m_pTrack->RemoveFromParent();
        if (m_pTrack)
            delete m_pTrack;
        m_pTrack = TNULL;
    }
    if (m_pTrackHolder) {
        m_pTrackHolder->RemoveFromParent();
        if (m_pTrackHolder)
            delete m_pTrackHolder;
        m_pTrackHolder = TNULL;
    }
    if (m_pLabel) {
        m_pLabel->RemoveFromParent();
        if (m_pLabel)
            delete m_pLabel;
        m_pLabel = TNULL;
    }
    if (m_pValueText) {
        m_pValueText->RemoveFromParent();
        if (m_pValueText)
            delete m_pValueText;
        m_pValueText = TNULL;
    }
    if (m_pLabelHolder) {
        m_pLabelHolder->RemoveFromParent();
        if (m_pLabelHolder)
            delete m_pLabelHolder;
        m_pLabelHolder = TNULL;
    }
    if (m_pValueHolder) {
        m_pValueHolder->RemoveFromParent();
        if (m_pValueHolder)
            delete m_pValueHolder;
        m_pValueHolder = TNULL;
    }
    if (m_pHolder) {
        m_pHolder->RemoveFromParent();
        if (m_pHolder)
            delete m_pHolder;
        m_pHolder = TNULL;
    }
    TFree(m_wszLabel);
}

void AGUIMenuSlider::Init(const AGUIMenuSliderRecord *a_pRecord)
{
    TFLOAT fHeight = a_pRecord->m_pFont->GetLineHeight() * a_pRecord->m_fScale;
    m_pFont = a_pRecord->m_pFont;
    m_iKnobSelectedColour = a_pRecord->m_uiKnobSelectedColour;
    m_iKnobColour = a_pRecord->m_uiKnobColour;
    AGUIPictureEntryRecord oBar;
    oBar.m_pMaterial = a_pRecord->m_pBarPicture;
    oBar.m_uiColour = a_pRecord->m_uiBarColour;
    oBar.m_fWidth = a_pRecord->m_fBarWidth;
    oBar.m_fHeight = fHeight;
    CreatePicture(&oBar);
    m_wszLabel = TStringManager::String16Duplicate(a_pRecord->m_wszLabel, -1);
    m_fEntryMargin = a_pRecord->m_fMargin;

    m_pTrack = new AGUIPicture();
    m_pTrack->SetSize(a_pRecord->m_pTrackPicture->GetWidth(), a_pRecord->m_pTrackPicture->GetHeight());
    m_pTrack->SetSection(a_pRecord->m_pTrackPicture);
    m_pTrack->SetEnabled(TTRUE);
    m_pTrack->RemoveFromParent();
    m_pTrack->SetAttachment(4, 4);

    if (a_pRecord->m_pLeftEndPicture && a_pRecord->m_pRightEndPicture) {
        m_pTrackEnds = new AGUIPicture();
        m_pTrackEnds->SetSize(a_pRecord->m_pLeftEndPicture->GetWidth(), a_pRecord->m_pLeftEndPicture->GetHeight());
        m_pTrackEnds->SetSection(a_pRecord->m_pLeftEndPicture);
        m_pTrackEnds->SetEnabled(TTRUE);
        m_pTrackRightEnd = new AGUIPicture();
        m_pTrackRightEnd->SetSize(a_pRecord->m_pRightEndPicture->GetWidth(), a_pRecord->m_pRightEndPicture->GetHeight());
        m_pTrackRightEnd->SetSection(a_pRecord->m_pRightEndPicture);
        m_pTrackRightEnd->SetEnabled(TTRUE);
        m_pTrackEnds->RemoveFromParent();
        m_pTrackEnds->SetAttachment(3, 5);
        m_pTrackRightEnd->RemoveFromParent();
        m_pTrackRightEnd->SetAttachment(5, 3);
        m_pTrack->AddChildTail(m_pTrackEnds);
        m_pTrack->AddChildTail(m_pTrackRightEnd);
    }

    m_pKnob = new AGUIPicture();
    m_pKnob->SetSize(a_pRecord->m_pKnobPicture->GetWidth(), a_pRecord->m_pKnobPicture->GetHeight());
    m_pKnob->SetSection(a_pRecord->m_pKnobPicture);
    m_pKnob->SetEnabled(TTRUE);
    m_pKnob->RemoveFromParent();
    m_pKnob->SetAttachment(3, 4);

    TFLOAT fTrackWidth, fTrackHeight;
    m_pTrack->GetPicture()->GetDimensions(fTrackWidth, fTrackHeight);
    TFLOAT fKnobWidth, fKnobHeight;
    m_pKnob->GetPicture()->GetDimensions(fKnobWidth, fKnobHeight);
    m_fTrackLength = fTrackWidth;
    m_fKnobHeight = fKnobHeight;
    if (a_pRecord->m_fBarWidth != -1.0f) {
        m_pTrack->GetPicture()->SetDimensions(a_pRecord->m_fTrackLength, fTrackHeight);
        m_fTrackLength = a_pRecord->m_fTrackLength;
    }

    TFLOAT fLeftWidth, fLeftHeight;
    m_pTrackEnds->GetDimensions(fLeftWidth, fLeftHeight);
    TFLOAT fRightWidth, fRightHeight;
    m_pTrackRightEnd->GetDimensions(fRightWidth, fRightHeight);
    TFLOAT fWidth, fBarHeight;
    m_pTrack->GetDimensions(fWidth, fBarHeight);

    m_pTrackHolder = new T2GUIRectangle();
    m_pTrackHolder->Create(fLeftWidth + fWidth + fRightWidth, m_fKnobHeight);
    TFLOAT fKnobStart = 0.0f;
    m_pTrackHolder->SetAttachment(3, 3);
    m_pTrackHolder->m_uiFlags |= 1;
    m_pTrackHolder->m_iColour = 0;
    m_pTrackHolder->AddChildTail(m_pTrack);
    m_pTrack->AddChildTail(m_pKnob);
    m_fKnobMin = fKnobStart;
    m_fKnobMax = fWidth;

    TFLOAT fLabelWidth = a_pRecord->m_fBarWidth * AHudData::ms_pSingleton->m_pMenu->m_fSliderLabelWidth;
    m_pLabelHolder = new T2GUIRectangle();
    m_pLabelHolder->Create(fLabelWidth, fHeight);
    m_pLabelHolder->m_iColour = 0;
    m_pLabelHolder->SetAttachment(3, 3);
    m_pLabelHolder->m_uiFlags |= 1;

    m_pLabel = new AGUIMenuButton();
    {
        AGUIMenuButtonRecord oText;
        oText.m_pFont = a_pRecord->m_pFont;
        oText.m_wszText = m_wszLabel;
        oText.m_fWidth = a_pRecord->m_pFont->GetTextWidth(m_wszLabel, 1.0f);
        oText.m_uiChosenColour = a_pRecord->m_uiKnobSelectedColour;
        oText.m_uiSelectedColour = a_pRecord->m_uiSelectedColour;
        oText.m_uiColour = a_pRecord->m_uiKnobColour;
        oText.m_uiDisabledColour = a_pRecord->m_uiDisabledColour;
        oText.m_fScale = a_pRecord->m_fTextScale;
        oText.m_fSelectedScale = a_pRecord->m_fScale;
        m_pLabel->Create(&oText);
        m_pLabel->SetAttachment(3, 3);
        m_pLabel->SetDimensions(oText.m_fWidth * a_pRecord->m_fScale, a_pRecord->m_pFont->GetLineHeight());
    }
    m_pLabel->m_oText.SetAlignment(0);
    m_pLabelHolder->AddChildTail(m_pLabel);

    m_pValueHolder = new T2GUIRectangle();
    m_pValueHolder->Create(a_pRecord->m_fBarWidth * (1.0f - AHudData::ms_pSingleton->m_pMenu->m_fSliderLabelWidth), fHeight);
    m_pValueHolder->m_iColour = 0;
    m_pValueHolder->SetAttachment(5, 5);
    m_pValueHolder->m_uiFlags |= 1;
    FormatTags(m_wszValue, 0x40, ALocaleString::FE_MENU_LEVEL_PERCENTAGE, PPropertyValue((TINT)(m_fValue * 100.0f)));

    m_pValueText = new AGUIMenuButton();
    {
        AGUIMenuButtonRecord oText;
        oText.m_pFont = a_pRecord->m_pFont;
        oText.m_wszText = m_wszValue;
        oText.m_fWidth = a_pRecord->m_fTextWidth;
        oText.m_uiChosenColour = a_pRecord->m_uiKnobSelectedColour;
        oText.m_uiSelectedColour = a_pRecord->m_uiSelectedColour;
        oText.m_uiColour = a_pRecord->m_uiKnobColour;
        oText.m_uiDisabledColour = a_pRecord->m_uiDisabledColour;
        oText.m_fScale = a_pRecord->m_fTextScale;
        oText.m_fSelectedScale = a_pRecord->m_fScale;
        m_pValueText->Create(&oText);
        m_pValueText->SetAttachment(5, 5);
        m_pValueText->SetDimensions(oText.m_fWidth * a_pRecord->m_fScale, a_pRecord->m_pFont->GetLineHeight());
    }
    m_pValueHolder->AddChildTail(m_pTrackHolder);
    m_pValueHolder->AddChildTail(m_pValueText);

    m_pHolder = new T2GUIRectangle();
    m_pHolder->Create(a_pRecord->m_fBarWidth, fHeight);
    m_pHolder->SetAttachment(4, 4);
    m_pHolder->m_uiFlags |= 1;
    m_pHolder->m_iColour = 0;
    m_pHolder->AddChildTail(m_pLabelHolder);
    m_pHolder->AddChildTail(m_pValueHolder);
    AddChildTail(m_pHolder);
    Unhighlight();
}

void AGUIMenuSlider::Highlight()
{
    AGUIPictureEntry::Highlight();
    T2GUIElement *pPicture = m_pHolder;
    m_iSelected = 1;
    pPicture->RemoveFromParent();
    AddChildTail(m_pHolder);
    m_pLabel->Highlight();
    m_pValueText->Highlight();
    m_pKnob->m_oPicture.m_iColour = m_iKnobSelectedColour;
    m_pValueText->SetChosen(1);
}

void AGUIMenuSlider::Unhighlight()
{
    m_iSelected = 0;
    m_pKnob->m_oPicture.m_iColour = m_iKnobColour;
    m_pValueText->SetChosen(0);
    m_pLabel->Unhighlight();
    m_pValueText->Unhighlight();
    AGUIPictureEntry::Unhighlight();
}

void AGUIMenuSlider::SetEnabled(TBOOL a_bEnabled) { AGUIPictureEntry::SetEnabled(a_bEnabled); }

void AGUIMenuSlider::Render() { AGUIPictureEntry::Render(); }

TFLOAT AGUIMenuSlider::GetMarginTop() { return m_fEntryMargin; }

TFLOAT AGUIMenuSlider::GetMarginBottom() { return m_fEntryMargin; }

void AGUIMenuSlider::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pHolder->GetDimensions(a_rfWidth, a_rfHeight);
}

void AGUIMenuSlider::UpdateEntry(TFLOAT a_fDeltaTime) { AGUIPictureEntry::UpdateEntry(a_fDeltaTime); }

TINT AGUIMenuSlider::HandleButtons(const TUINT32 *a_puiFlags)
{
    switch (*a_puiFlags) {
    case 4:
        Step(0);
        break;
    case 8:
        Step(1);
        break;
    }
    return AGUIMenuEntry::HandleButtons(a_puiFlags);
}

void AGUIMenuSlider::Step(TINT a_iDirection)
{
    if (m_pKnob) {
        TFLOAT *pfPos = &m_pKnob->m_oTransform.m_aVectors[0].x;
        TFLOAT fStep = 0.05f;
        TFLOAT fX = pfPos[4];
        TFLOAT fY = pfPos[5];
        TFLOAT fNewX;
        switch (a_iDirection) {
        case 0:
            fNewX = fX - m_fTrackLength * fStep;
            m_fValue = m_fValue - fStep;
            break;
        case 1:
            m_fValue = m_fValue + fStep;
            fNewX = m_fTrackLength * fStep + fX;
            break;
        }
        TMath::Clip(fNewX, m_fKnobMin, m_fKnobMax);
        TMath::Clip(m_fValue, 0.0f, 1.0f);
        m_pKnob->SetTransform(fNewX, fY, 0.0f);
        UpdateValueText();
    }
}

void AGUIMenuSlider::PlaceKnob(TFLOAT a_fValue)
{
    m_pKnob->SetTransform(a_fValue * m_fTrackLength + m_fKnobMin, m_pKnob->m_oTransform.m_aVectors[2].y, 0.0f);
}

void AGUIMenuSlider::SetValue(TFLOAT a_fValue)
{
    TFLOAT fValue = a_fValue;
    TMath::Clip(fValue, 0.0f, 1.0f);
    m_fValue = fValue;
    PlaceKnob(fValue);
    UpdateValueText();
}

void AGUIMenuSlider::UpdateValueText()
{
    FormatTags(m_wszValue, 0x40, ALocaleString::FE_MENU_LEVEL_PERCENTAGE, PPropertyValue(TMath::Round(m_fValue * 100.0f)));
    m_pValueText->SetText(m_wszValue);
    TFLOAT fWidth = m_pFont->GetTextWidth(m_wszValue, 1.0f);
    m_pValueText->SetDimensions(fWidth, m_pFont->GetLineHeight());
}
