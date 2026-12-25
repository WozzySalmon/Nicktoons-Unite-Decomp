// Unit 0x7F2107E0-0x7F211480: AGUIMenuToggle.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALoadingScreenState.h"
#include "game/AGUIMenu.h"

// ---- AGUIMenuToggle: an on/off menu entry ----

AGUIMenuToggle::AGUIMenuToggle()
{
    m_pFrame = TNULL;
    m_pValueFrame = TNULL;
    m_pTitle = TNULL;
    m_pValue0 = TNULL;
    m_pValue1 = TNULL;
    m_fEntryMargin = 0.0f;
    m_iValue = 0;
    m_iIsHighlighted = 0;
}


AGUIMenuToggle::~AGUIMenuToggle()
{
    if (m_pTitle) {
        m_pTitle->RemoveFromParent();
        if (m_pTitle)
            delete m_pTitle;
        m_pTitle = TNULL;
    }
    if (m_pValue0) {
        m_pValue0->RemoveFromParent();
        if (m_pValue0)
            delete m_pValue0;
        m_pValue0 = TNULL;
    }
    if (m_pValue1) {
        m_pValue1->RemoveFromParent();
        if (m_pValue1)
            delete m_pValue1;
        m_pValue1 = TNULL;
    }
    if (m_pValueFrame) {
        m_pValueFrame->RemoveFromParent();
        if (m_pValueFrame)
            delete m_pValueFrame;
        m_pValueFrame = TNULL;
    }
    if (m_pFrame) {
        m_pFrame->RemoveFromParent();
        if (m_pFrame)
            delete m_pFrame;
        m_pFrame = TNULL;
    }
}


void AGUIMenuToggle::Create(const AGUIMenuToggleRecord &a_rEntry)
{
    AHudMenuColours *pLook = AHudData::ms_pSingleton->m_pColours;
    AGUIPictureEntryRecord oPicture;
    oPicture.m_pMaterial = a_rEntry.m_pMaterial;
    oPicture.m_fWidth = a_rEntry.m_fPictureWidth;
    oPicture.m_fHeight = a_rEntry.m_pFont->GetLineHeight() * a_rEntry.m_fHeightScale;
    oPicture.m_uiColour = a_rEntry.m_uiColour;
    CreatePicture(&oPicture);

    TUINT32 uiColour20 = MakeColourFromFloats(pLook->m_afChosenColour[0], pLook->m_afChosenColour[1], pLook->m_afChosenColour[2], 1.0f);
    TUINT32 uiColour14 = MakeColourFromFloats(pLook->m_afSelectedColour[0], pLook->m_afSelectedColour[1], pLook->m_afSelectedColour[2], 1.0f);
    TUINT32 uiColour18 = MakeColourFromFloats(pLook->m_afEnabledColour[0], pLook->m_afEnabledColour[1], pLook->m_afEnabledColour[2], 1.0f);
    TUINT32 uiColour1C = MakeColourFromFloats(pLook->m_afDisabledColour[0], pLook->m_afDisabledColour[1], pLook->m_afDisabledColour[2], 1.0f);
    m_fEntryMargin = a_rEntry.m_fMargin;

    m_pValue0 = new AGUIMenuButton();
    {
        AGUIMenuButtonRecord oText;
        oText.m_pFont = a_rEntry.m_pFont;
        oText.m_wszText = a_rEntry.m_wszOn;
        oText.m_fWidth = oText.m_pFont->GetTextWidth(oText.m_wszText, 1.0f);
        oText.m_fScale = a_rEntry.m_fTextScale;
        oText.m_fSelectedScale = a_rEntry.m_fHeightScale;
        oText.m_uiChosenColour = uiColour20;
        oText.m_uiSelectedColour = uiColour14;
        oText.m_uiColour = uiColour18;
        oText.m_uiDisabledColour = uiColour1C;
        m_pValue0->Create(&oText);
    }
    m_pValue0->SetAttachment(3, 3);

    m_pValue1 = new AGUIMenuButton();
    {
        AGUIMenuButtonRecord oText;
        oText.m_pFont = a_rEntry.m_pFont;
        oText.m_wszText = a_rEntry.m_wszOff;
        oText.m_fWidth = oText.m_pFont->GetTextWidth(oText.m_wszText, 1.0f);
        oText.m_fScale = a_rEntry.m_fTextScale;
        oText.m_fSelectedScale = a_rEntry.m_fHeightScale;
        oText.m_uiChosenColour = uiColour20;
        oText.m_uiSelectedColour = uiColour14;
        oText.m_uiColour = uiColour18;
        oText.m_uiDisabledColour = uiColour1C;
        m_pValue1->Create(&oText);
    }
    m_pValue1->SetAttachment(5, 5);

    m_pValueFrame = new T2GUIRectangle();
    m_pValueFrame->Create(a_rEntry.m_fWidth, a_rEntry.m_pFont->GetLineHeight());
    m_pValueFrame->SetAttachment(5, 5);
    m_pValueFrame->m_iColour = 0;
    m_pValueFrame->AddChildTail(m_pValue0);
    m_pValueFrame->AddChildTail(m_pValue1);

    m_pTitle = new AGUIMenuButton();
    {
        AGUIMenuButtonRecord oText;
        oText.m_pFont = a_rEntry.m_pFont;
        oText.m_wszText = a_rEntry.m_wszTitle;
        oText.m_fWidth = oText.m_pFont->GetTextWidth(oText.m_wszText, 1.0f);
        oText.m_uiChosenColour = uiColour20;
        oText.m_uiSelectedColour = uiColour14;
        oText.m_uiColour = uiColour18;
        oText.m_uiDisabledColour = uiColour1C;
        oText.m_fScale = a_rEntry.m_fTextScale;
        oText.m_fSelectedScale = a_rEntry.m_fHeightScale;
        m_pTitle->Create(&oText);
    }
    m_pTitle->SetAttachment(3, 3);
    m_pTitle->m_oText.SetAlignment(0);

    m_pFrame = new T2GUIRectangle();
    m_pFrame->Create(a_rEntry.m_fPictureWidth, a_rEntry.m_pFont->GetLineHeight());
    m_pFrame->SetAttachment(4, 4);
    m_pFrame->m_iColour = 0;
    m_pFrame->AddChildTail(m_pTitle);
    m_pFrame->AddChildTail(m_pValueFrame);
    AddChildTail(m_pFrame);
    SetValue(a_rEntry.m_iValue, 0);
    m_pTitle->SetEnabled(TTRUE);
}


void AGUIMenuToggle::Highlight()
{
    AGUIPictureEntry::Highlight();
    T2GUIElement *pPicture = m_pFrame;
    pPicture->RemoveFromParent();
    AddChildTail(m_pFrame);
    m_iIsHighlighted = 1;
    m_pTitle->Highlight();
    if (m_iValue == 0) {
        m_pValue0->SetChosen(1);
        m_pValue0->Highlight();
        m_pValue1->Unhighlight();
    } else if (m_iValue == 1) {
        m_pValue1->SetChosen(1);
        m_pValue0->Unhighlight();
        m_pValue1->Highlight();
    }
}


void AGUIMenuToggle::Unhighlight()
{
    AGUIPictureEntry::Unhighlight();
    m_iIsHighlighted = 0;
    m_pTitle->Unhighlight();
    m_pValue0->Unhighlight();
    m_pValue1->Unhighlight();
}


void AGUIMenuToggle::SetEnabled(TBOOL a_bEnabled)
{
    AGUIPictureEntry::SetEnabled(a_bEnabled);
    if (a_bEnabled == 1) {
        m_pTitle->SetEnabled(1);
        m_pValue0->SetEnabled(1);
        m_pValue1->SetEnabled(0);
    } else {
        m_pTitle->SetEnabled(0);
        m_pValue0->SetEnabled(0);
        m_pValue1->SetEnabled(0);
    }
}


void AGUIMenuToggle::Render()
{
    AGUIPictureEntry::Render();
}


TFLOAT AGUIMenuToggle::GetMarginTop()
{
    return m_fEntryMargin;
}


TFLOAT AGUIMenuToggle::GetMarginBottom()
{
    return m_fEntryMargin;
}


// The size of the entry is the size of its first element.
void AGUIMenuToggle::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pFrame->GetDimensions(a_rfWidth, a_rfHeight);
}


void AGUIMenuToggle::UpdateEntry(TFLOAT a_fDeltaTime)
{
    AGUIPictureEntry::UpdateEntry(a_fDeltaTime);
}


// Inputs 4 and 8 flip the value.
TINT AGUIMenuToggle::HandleButtons(const TUINT32 *a_puiFlags)
{
    switch (*a_puiFlags) {
    case 4:
        if (m_iValue == 0)
            SetValue(1, 1);
        else if (m_iValue == 1)
            SetValue(0, 1);
        break;
    case 8:
        if (m_iValue == 1)
            SetValue(0, 1);
        else if (m_iValue == 0)
            SetValue(1, 1);
        break;
    }
    return AGUIPictureEntry::HandleButtons(a_puiFlags);
}


void AGUIMenuToggle::SetValue(TINT a_iValue, TINT a_iUnk)
{
    m_iValue = a_iValue;
    if (a_iValue == 0) {
        m_pValue0->SetEnabled(1);
        m_pValue1->SetEnabled(0);
        if (m_iIsHighlighted == 1)
            m_pValue0->SetChosen(1);
        if (a_iUnk == 1) {
            m_pValue0->Highlight();
            m_pValue1->Unhighlight();
        }
    } else if (a_iValue == 1) {
        m_pValue0->SetEnabled(0);
        m_pValue1->SetEnabled(1);
        if (m_iIsHighlighted == 1)
            m_pValue1->SetChosen(1);
        if (a_iUnk == 1) {
            m_pValue0->Unhighlight();
            m_pValue1->Highlight();
        }
    }
}
