// Unit 0x7F2107E0-0x7F211480: AGUIMenuToggle.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALoadingScreenState.h"
#include "game/AGUIMenu.h"

// ---- AGUIMenuToggle: an on/off menu entry ----

AGUIMenuToggle::AGUIMenuToggle()
{
    m_pUnk64 = TNULL;
    m_pUnk68 = TNULL;
    m_pUnk6C = TNULL;
    m_pUnk70 = TNULL;
    m_pUnk74 = TNULL;
    m_fUnk78 = 0.0f;
    m_iValue = 0;
    m_iUnk80 = 0;
}


AGUIMenuToggle::~AGUIMenuToggle()
{
    if (m_pUnk6C) {
        m_pUnk6C->RemoveFromParent();
        if (m_pUnk6C)
            delete m_pUnk6C;
        m_pUnk6C = TNULL;
    }
    if (m_pUnk70) {
        m_pUnk70->RemoveFromParent();
        if (m_pUnk70)
            delete m_pUnk70;
        m_pUnk70 = TNULL;
    }
    if (m_pUnk74) {
        m_pUnk74->RemoveFromParent();
        if (m_pUnk74)
            delete m_pUnk74;
        m_pUnk74 = TNULL;
    }
    if (m_pUnk68) {
        m_pUnk68->RemoveFromParent();
        if (m_pUnk68)
            delete m_pUnk68;
        m_pUnk68 = TNULL;
    }
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        if (m_pUnk64)
            delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
}


void AGUIMenuToggle::Create(const AGUIMenuToggleRecord &a_rEntry)
{
    AHudMenuColours *pLook = AHudData::ms_pSingleton->m_pUnk34;
    AGUIPictureEntryRecord oPicture;
    oPicture.m_pMaterial = a_rEntry.m_pMaterial;
    oPicture.m_fWidth = a_rEntry.m_fUnk20;
    oPicture.m_fHeight = a_rEntry.m_pFont->GetLineHeight() * a_rEntry.m_fUnk1C;
    oPicture.m_uiColour = a_rEntry.m_uiColour;
    CreatePicture(&oPicture);

    TUINT32 uiColour20 = Unk7F211480Colour(pLook->m_afUnk30[0], pLook->m_afUnk30[1], pLook->m_afUnk30[2], 1.0f);
    TUINT32 uiColour14 = Unk7F211480Colour(pLook->m_afUnk0C[0], pLook->m_afUnk0C[1], pLook->m_afUnk0C[2], 1.0f);
    TUINT32 uiColour18 = Unk7F211480Colour(pLook->m_afUnk18[0], pLook->m_afUnk18[1], pLook->m_afUnk18[2], 1.0f);
    TUINT32 uiColour1C = Unk7F211480Colour(pLook->m_afUnk24[0], pLook->m_afUnk24[1], pLook->m_afUnk24[2], 1.0f);
    m_fUnk78 = a_rEntry.m_fUnk28;

    m_pUnk70 = new AGUIMenuButton();
    {
        AGUIMenuButtonRecord oText;
        oText.m_pFont = a_rEntry.m_pFont;
        oText.m_wszText = a_rEntry.m_wszOn;
        oText.m_fUnk24 = oText.m_pFont->GetWidth(oText.m_wszText, 1.0f);
        oText.m_fUnk0C = a_rEntry.m_fUnk18;
        oText.m_fUnk10 = a_rEntry.m_fUnk1C;
        oText.m_uiUnk20 = uiColour20;
        oText.m_uiUnk14 = uiColour14;
        oText.m_uiUnk18 = uiColour18;
        oText.m_uiUnk1C = uiColour1C;
        m_pUnk70->Create(&oText);
    }
    m_pUnk70->SetAttachment(3, 3);

    m_pUnk74 = new AGUIMenuButton();
    {
        AGUIMenuButtonRecord oText;
        oText.m_pFont = a_rEntry.m_pFont;
        oText.m_wszText = a_rEntry.m_wszOff;
        oText.m_fUnk24 = oText.m_pFont->GetWidth(oText.m_wszText, 1.0f);
        oText.m_fUnk0C = a_rEntry.m_fUnk18;
        oText.m_fUnk10 = a_rEntry.m_fUnk1C;
        oText.m_uiUnk20 = uiColour20;
        oText.m_uiUnk14 = uiColour14;
        oText.m_uiUnk18 = uiColour18;
        oText.m_uiUnk1C = uiColour1C;
        m_pUnk74->Create(&oText);
    }
    m_pUnk74->SetAttachment(5, 5);

    m_pUnk68 = new T2GUIRectangle();
    m_pUnk68->Create(a_rEntry.m_fUnk24, a_rEntry.m_pFont->GetLineHeight());
    m_pUnk68->SetAttachment(5, 5);
    m_pUnk68->m_iUnk3C = 0;
    m_pUnk68->AddChildTail(m_pUnk70);
    m_pUnk68->AddChildTail(m_pUnk74);

    m_pUnk6C = new AGUIMenuButton();
    {
        AGUIMenuButtonRecord oText;
        oText.m_pFont = a_rEntry.m_pFont;
        oText.m_wszText = a_rEntry.m_wszTitle;
        oText.m_fUnk24 = oText.m_pFont->GetWidth(oText.m_wszText, 1.0f);
        oText.m_uiUnk20 = uiColour20;
        oText.m_uiUnk14 = uiColour14;
        oText.m_uiUnk18 = uiColour18;
        oText.m_uiUnk1C = uiColour1C;
        oText.m_fUnk0C = a_rEntry.m_fUnk18;
        oText.m_fUnk10 = a_rEntry.m_fUnk1C;
        m_pUnk6C->Create(&oText);
    }
    m_pUnk6C->SetAttachment(3, 3);
    m_pUnk6C->m_oText.SetUnk58(0);

    m_pUnk64 = new T2GUIRectangle();
    m_pUnk64->Create(a_rEntry.m_fUnk20, a_rEntry.m_pFont->GetLineHeight());
    m_pUnk64->SetAttachment(4, 4);
    m_pUnk64->m_iUnk3C = 0;
    m_pUnk64->AddChildTail(m_pUnk6C);
    m_pUnk64->AddChildTail(m_pUnk68);
    AddChildTail(m_pUnk64);
    SetValue(a_rEntry.m_iUnk2C, 0);
    m_pUnk6C->SetEnabled(TTRUE);
}


void AGUIMenuToggle::Highlight()
{
    AGUIPictureEntry::Highlight();
    T2GUIElement *pPicture = m_pUnk64;
    pPicture->RemoveFromParent();
    AddChildTail(m_pUnk64);
    m_iUnk80 = 1;
    m_pUnk6C->Highlight();
    if (m_iValue == 0) {
        m_pUnk70->SetChosen(1);
        m_pUnk70->Highlight();
        m_pUnk74->Unhighlight();
    } else if (m_iValue == 1) {
        m_pUnk74->SetChosen(1);
        m_pUnk70->Unhighlight();
        m_pUnk74->Highlight();
    }
}


void AGUIMenuToggle::Unhighlight()
{
    AGUIPictureEntry::Unhighlight();
    m_iUnk80 = 0;
    m_pUnk6C->Unhighlight();
    m_pUnk70->Unhighlight();
    m_pUnk74->Unhighlight();
}


void AGUIMenuToggle::SetEnabled(TBOOL a_bEnabled)
{
    AGUIPictureEntry::SetEnabled(a_bEnabled);
    if (a_bEnabled == 1) {
        m_pUnk6C->SetEnabled(1);
        m_pUnk70->SetEnabled(1);
        m_pUnk74->SetEnabled(0);
    } else {
        m_pUnk6C->SetEnabled(0);
        m_pUnk70->SetEnabled(0);
        m_pUnk74->SetEnabled(0);
    }
}


void AGUIMenuToggle::Render()
{
    AGUIPictureEntry::Render();
}


TFLOAT AGUIMenuToggle::Unk17()
{
    return m_fUnk78;
}


TFLOAT AGUIMenuToggle::Unk18()
{
    return m_fUnk78;
}


// The size of the entry is the size of its first element.
void AGUIMenuToggle::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pUnk64->GetDimensions(a_rfWidth, a_rfHeight);
}


void AGUIMenuToggle::UpdateEntry(TFLOAT a_fUnk)
{
    AGUIPictureEntry::UpdateEntry(a_fUnk);
}


// Inputs 4 and 8 flip the value.
TINT AGUIMenuToggle::Unk14(const TUINT32 *a_puiFlags)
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
    return AGUIPictureEntry::Unk14(a_puiFlags);
}


void AGUIMenuToggle::SetValue(TINT a_iValue, TINT a_iUnk)
{
    m_iValue = a_iValue;
    if (a_iValue == 0) {
        m_pUnk70->SetEnabled(1);
        m_pUnk74->SetEnabled(0);
        if (m_iUnk80 == 1)
            m_pUnk70->SetChosen(1);
        if (a_iUnk == 1) {
            m_pUnk70->Highlight();
            m_pUnk74->Unhighlight();
        }
    } else if (a_iValue == 1) {
        m_pUnk70->SetEnabled(0);
        m_pUnk74->SetEnabled(1);
        if (m_iUnk80 == 1)
            m_pUnk74->SetChosen(1);
        if (a_iUnk == 1) {
            m_pUnk70->Unhighlight();
            m_pUnk74->Highlight();
        }
    }
}
