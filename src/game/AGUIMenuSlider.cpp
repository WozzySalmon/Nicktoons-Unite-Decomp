// Unit 0x7F213E64-0x7F214FF0: AGUIMenuSlider.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALoadingScreenState.h"
#include "game/AGUIMenu.h"
#include "game/AGUISpinEntry.h"
#include "toshi/TMath.h"
#include "toshi/PPropertyReader.h"

AGUIMenuSlider::AGUIMenuSlider()
{
    m_pUnk64 = TNULL;
    m_pUnk68 = TNULL;
    m_pUnk6C = TNULL;
    m_pUnk70 = TNULL;
    m_pUnk74 = TNULL;
    m_pUnk78 = TNULL;
    m_pUnk7C = TNULL;
    m_pUnk80 = TNULL;
    m_pUnk84 = TNULL;
    m_pUnk88 = TNULL;
    m_fUnk8C = 0.0f;
    m_iUnk90 = 0;
    m_fUnk94 = 0.0f;
    m_fUnk98 = 0.0f;
    m_fValue = 0.0f;
}


AGUIMenuSlider::~AGUIMenuSlider()
{
    if (m_pUnk84) {
        m_pUnk84->RemoveFromParent();
        if (m_pUnk84)
            delete m_pUnk84;
        m_pUnk84 = TNULL;
    }
    if (m_pUnk88) {
        m_pUnk88->RemoveFromParent();
        if (m_pUnk88)
            delete m_pUnk88;
        m_pUnk88 = TNULL;
    }
    if (m_pUnk7C) {
        m_pUnk7C->RemoveFromParent();
        if (m_pUnk7C)
            delete m_pUnk7C;
        m_pUnk7C = TNULL;
    }
    if (m_pUnk80) {
        m_pUnk80->RemoveFromParent();
        if (m_pUnk80)
            delete m_pUnk80;
        m_pUnk80 = TNULL;
    }
    if (m_pUnk78) {
        m_pUnk78->RemoveFromParent();
        if (m_pUnk78)
            delete m_pUnk78;
        m_pUnk78 = TNULL;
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
    if (m_pUnk6C) {
        m_pUnk6C->RemoveFromParent();
        if (m_pUnk6C)
            delete m_pUnk6C;
        m_pUnk6C = TNULL;
    }
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        if (m_pUnk64)
            delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
    TFree(m_pUnkB4);
}


void AGUIMenuSlider::Init(const AGUIMenuSliderRecord *a_pRecord)
{
    TFLOAT fHeight = a_pRecord->m_pFont->GetLineHeight() * a_pRecord->m_fScale;
    m_pFont = a_pRecord->m_pFont;
    m_iUnkAC = a_pRecord->m_uiUnk24;
    m_iUnkB0 = a_pRecord->m_uiUnk1C;
    AGUIPictureEntryRecord oBar;
    oBar.m_pMaterial = a_pRecord->m_pSection00;
    oBar.m_uiColour = a_pRecord->m_uiUnk28;
    oBar.m_fWidth = a_pRecord->m_fUnk30;
    oBar.m_fHeight = fHeight;
    CreatePicture(&oBar);
    m_pUnkB4 = TStringManager::String16Duplicate(a_pRecord->m_wszLabel, -1);
    m_fUnk8C = a_pRecord->m_fUnk14;

    m_pUnk80 = new AGUIPicture();
    m_pUnk80->SetSize(a_pRecord->m_pSection08->GetWidth(), a_pRecord->m_pSection08->GetHeight());
    m_pUnk80->SetSection(a_pRecord->m_pSection08);
    m_pUnk80->SetEnabled(TTRUE);
    m_pUnk80->RemoveFromParent();
    m_pUnk80->SetAttachment(4, 4);

    if (a_pRecord->m_pSection0C && a_pRecord->m_pSection10) {
        m_pUnk84 = new AGUIPicture();
        m_pUnk84->SetSize(a_pRecord->m_pSection0C->GetWidth(), a_pRecord->m_pSection0C->GetHeight());
        m_pUnk84->SetSection(a_pRecord->m_pSection0C);
        m_pUnk84->SetEnabled(TTRUE);
        m_pUnk88 = new AGUIPicture();
        m_pUnk88->SetSize(a_pRecord->m_pSection10->GetWidth(), a_pRecord->m_pSection10->GetHeight());
        m_pUnk88->SetSection(a_pRecord->m_pSection10);
        m_pUnk88->SetEnabled(TTRUE);
        m_pUnk84->RemoveFromParent();
        m_pUnk84->SetAttachment(3, 5);
        m_pUnk88->RemoveFromParent();
        m_pUnk88->SetAttachment(5, 3);
        m_pUnk80->AddChildTail(m_pUnk84);
        m_pUnk80->AddChildTail(m_pUnk88);
    }

    m_pUnk7C = new AGUIPicture();
    m_pUnk7C->SetSize(a_pRecord->m_pSection04->GetWidth(), a_pRecord->m_pSection04->GetHeight());
    m_pUnk7C->SetSection(a_pRecord->m_pSection04);
    m_pUnk7C->SetEnabled(TTRUE);
    m_pUnk7C->RemoveFromParent();
    m_pUnk7C->SetAttachment(3, 4);

    TFLOAT fTrackWidth, fTrackHeight;
    m_pUnk80->GetPicture()->GetDimensions(fTrackWidth, fTrackHeight);
    TFLOAT fKnobWidth, fKnobHeight;
    m_pUnk7C->GetPicture()->GetDimensions(fKnobWidth, fKnobHeight);
    m_fUnk94 = fTrackWidth;
    m_fUnk98 = fKnobHeight;
    if (a_pRecord->m_fUnk30 != -1.0f) {
        m_pUnk80->GetPicture()->SetDimensions(a_pRecord->m_fUnk2C, fTrackHeight);
        m_fUnk94 = a_pRecord->m_fUnk2C;
    }

    TFLOAT fLeftWidth, fLeftHeight;
    m_pUnk84->GetDimensions(fLeftWidth, fLeftHeight);
    TFLOAT fRightWidth, fRightHeight;
    m_pUnk88->GetDimensions(fRightWidth, fRightHeight);
    TFLOAT fWidth, fBarHeight;
    m_pUnk80->GetDimensions(fWidth, fBarHeight);

    m_pUnk78 = new T2GUIRectangle();
    m_pUnk78->Create(fLeftWidth + fWidth + fRightWidth, m_fUnk98);
    TFLOAT fKnobStart = 0.0f;
    m_pUnk78->SetAttachment(3, 3);
    m_pUnk78->m_uiFlags |= 1;
    m_pUnk78->m_iUnk3C = 0;
    m_pUnk78->AddChildTail(m_pUnk80);
    m_pUnk80->AddChildTail(m_pUnk7C);
    m_fUnk9C = fKnobStart;
    m_fUnkA0 = fWidth;

    TFLOAT fLabelWidth = a_pRecord->m_fUnk30 * AHudData::ms_pSingleton->m_pUnk2C->m_fUnk08;
    m_pUnk68 = new T2GUIRectangle();
    m_pUnk68->Create(fLabelWidth, fHeight);
    m_pUnk68->m_iUnk3C = 0;
    m_pUnk68->SetAttachment(3, 3);
    m_pUnk68->m_uiFlags |= 1;

    m_pUnk70 = new AGUIMenuButton();
    {
        AGUIMenuButtonRecord oText;
        oText.m_pFont = a_pRecord->m_pFont;
        oText.m_wszText = m_pUnkB4;
        oText.m_fUnk24 = a_pRecord->m_pFont->GetWidth(m_pUnkB4, 1.0f);
        oText.m_uiUnk20 = a_pRecord->m_uiUnk24;
        oText.m_uiUnk14 = a_pRecord->m_uiUnk18;
        oText.m_uiUnk18 = a_pRecord->m_uiUnk1C;
        oText.m_uiUnk1C = a_pRecord->m_uiUnk20;
        oText.m_fUnk0C = a_pRecord->m_fUnk44;
        oText.m_fUnk10 = a_pRecord->m_fScale;
        m_pUnk70->Create(&oText);
        m_pUnk70->SetAttachment(3, 3);
        m_pUnk70->SetDimensions(oText.m_fUnk24 * a_pRecord->m_fScale, a_pRecord->m_pFont->GetLineHeight());
    }
    m_pUnk70->m_oText.SetUnk58(0);
    m_pUnk68->AddChildTail(m_pUnk70);

    m_pUnk6C = new T2GUIRectangle();
    m_pUnk6C->Create(a_pRecord->m_fUnk30 * (1.0f - AHudData::ms_pSingleton->m_pUnk2C->m_fUnk08), fHeight);
    m_pUnk6C->m_iUnk3C = 0;
    m_pUnk6C->SetAttachment(5, 5);
    m_pUnk6C->m_uiFlags |= 1;
    Unk7F0124B0(m_wszValue, 0x40, 0x117, PPropertyValue((TINT)(m_fValue * 100.0f)));

    m_pUnk74 = new AGUIMenuButton();
    {
        AGUIMenuButtonRecord oText;
        oText.m_pFont = a_pRecord->m_pFont;
        oText.m_wszText = m_wszValue;
        oText.m_fUnk24 = a_pRecord->m_fUnk34;
        oText.m_uiUnk20 = a_pRecord->m_uiUnk24;
        oText.m_uiUnk14 = a_pRecord->m_uiUnk18;
        oText.m_uiUnk18 = a_pRecord->m_uiUnk1C;
        oText.m_uiUnk1C = a_pRecord->m_uiUnk20;
        oText.m_fUnk0C = a_pRecord->m_fUnk44;
        oText.m_fUnk10 = a_pRecord->m_fScale;
        m_pUnk74->Create(&oText);
        m_pUnk74->SetAttachment(5, 5);
        m_pUnk74->SetDimensions(oText.m_fUnk24 * a_pRecord->m_fScale, a_pRecord->m_pFont->GetLineHeight());
    }
    m_pUnk6C->AddChildTail(m_pUnk78);
    m_pUnk6C->AddChildTail(m_pUnk74);

    m_pUnk64 = new T2GUIRectangle();
    m_pUnk64->Create(a_pRecord->m_fUnk30, fHeight);
    m_pUnk64->SetAttachment(4, 4);
    m_pUnk64->m_uiFlags |= 1;
    m_pUnk64->m_iUnk3C = 0;
    m_pUnk64->AddChildTail(m_pUnk68);
    m_pUnk64->AddChildTail(m_pUnk6C);
    AddChildTail(m_pUnk64);
    Unhighlight();
}


void AGUIMenuSlider::Highlight()
{
    AGUIPictureEntry::Highlight();
    T2GUIElement *pPicture = m_pUnk64;
    m_iUnk90 = 1;
    pPicture->RemoveFromParent();
    AddChildTail(m_pUnk64);
    m_pUnk70->Highlight();
    m_pUnk74->Highlight();
    m_pUnk7C->m_oPicture.m_iUnk3C = m_iUnkAC;
    m_pUnk74->SetChosen(1);
}


void AGUIMenuSlider::Unhighlight()
{
    m_iUnk90 = 0;
    m_pUnk7C->m_oPicture.m_iUnk3C = m_iUnkB0;
    m_pUnk74->SetChosen(0);
    m_pUnk70->Unhighlight();
    m_pUnk74->Unhighlight();
    AGUIPictureEntry::Unhighlight();
}


void AGUIMenuSlider::SetEnabled(TBOOL a_bEnabled) { AGUIPictureEntry::SetEnabled(a_bEnabled); }


void AGUIMenuSlider::Render() { AGUIPictureEntry::Render(); }


TFLOAT AGUIMenuSlider::Unk17() { return m_fUnk8C; }


TFLOAT AGUIMenuSlider::Unk18() { return m_fUnk8C; }


void AGUIMenuSlider::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pUnk64->GetDimensions(a_rfWidth, a_rfHeight);
}


void AGUIMenuSlider::UpdateEntry(TFLOAT a_fUnk) { AGUIPictureEntry::UpdateEntry(a_fUnk); }


TINT AGUIMenuSlider::Unk14(const TUINT32 *a_puiFlags)
{
    switch (*a_puiFlags) {
    case 4:
        Step(0);
        break;
    case 8:
        Step(1);
        break;
    }
    return AGUIMenuEntry::Unk14(a_puiFlags);
}


void AGUIMenuSlider::Step(TINT a_iDirection)
{
    if (m_pUnk7C) {
        TFLOAT *pfPos = &m_pUnk7C->m_oTransform.m_aVectors[0].x;
        TFLOAT fStep = 0.05f;
        TFLOAT fX = pfPos[4];
        TFLOAT fY = pfPos[5];
        TFLOAT fNewX;
        switch (a_iDirection) {
        case 0:
            fNewX = fX - m_fUnk94 * fStep;
            m_fValue = m_fValue - fStep;
            break;
        case 1:
            m_fValue = m_fValue + fStep;
            fNewX = m_fUnk94 * fStep + fX;
            break;
        }
        TMath::Clip(fNewX, m_fUnk9C, m_fUnkA0);
        TMath::Clip(m_fValue, 0.0f, 1.0f);
        m_pUnk7C->SetTransform(fNewX, fY, 0.0f);
        UpdateValueText();
    }
}


void AGUIMenuSlider::PlaceKnob(TFLOAT a_fValue)
{
    m_pUnk7C->SetTransform(a_fValue * m_fUnk94 + m_fUnk9C, m_pUnk7C->m_oTransform.m_aVectors[2].y, 0.0f);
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
    Unk7F0124B0(m_wszValue, 0x40, 0x117, PPropertyValue(TMath::Round(m_fValue * 100.0f)));
    m_pUnk74->SetText(m_wszValue);
    TFLOAT fWidth = m_pFont->GetWidth(m_wszValue, 1.0f);
    m_pUnk74->SetDimensions(fWidth, Unk7F2AD1B8(m_pFont));
}
