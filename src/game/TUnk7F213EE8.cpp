// Unit 0x7F213E64-0x7F214FF0: TUnk7F213EE8.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F202744.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F203F38.h"
#include "game/TUnk7F204B5C.h"
#include "game/TUnk7F204C60.h"
#include "game/TUnk7F20A894.h"
#include "game/TUnk7F20B2E8.h"
#include "game/TUnk7F20C4B8.h"
#include "game/TUnk7F20B0CC.h"
#include "game/TUnk7F20CD9C.h"
#include "game/TUnk7F204E20.h"
#include "game/TUnk7F20E668.h"
#include "game/TUnk7F203B2C.h"
#include "game/TUnk7F20EFA4.h"
#include "game/TUnk7F2034D0.h"
#include "game/TUnk7F20BF94.h"
#include "game/ARandom.h"
#include "game/TUnk7F21171C.h"
#include "game/TUnk7F2132F0.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195C40.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk7F2AE338.h"
#include "game/TUnk7F215A70.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/TUnk801956C0.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80195DE0.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D1C.h"
#include "game/TUnk7F20D7D0.h"
#include "game/TUnk80195D0C.h"
#include "toshi/PPropertyReader.h"
#include "game/TUnk7F21A4EC.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/TUnk7F038FFC.h"

TUnk7F213EE8::TUnk7F213EE8()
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

TUnk7F213EE8::~TUnk7F213EE8()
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

void TUnk7F213EE8::Init(const TUnk7F213EE8Record *a_pRecord)
{
    TFLOAT fHeight = a_pRecord->m_pFont->GetLineHeight() * a_pRecord->m_fScale;
    m_pFont = a_pRecord->m_pFont;
    m_iUnkAC = a_pRecord->m_oUnk24.m_uiValue;
    m_iUnkB0 = a_pRecord->m_oUnk1C.m_uiValue;
    TUnk7F211560Record oBar;
    oBar.m_pMaterial = a_pRecord->m_pSection00;
    oBar.m_uiColour = a_pRecord->m_oUnk28.m_uiValue;
    oBar.m_fWidth = a_pRecord->m_fUnk30;
    oBar.m_fHeight = fHeight;
    Unk7F211560(&oBar);
    m_pUnkB4 = TStringManager::String16Duplicate(a_pRecord->m_wszLabel, -1);
    m_fUnk8C = a_pRecord->m_fUnk14;

    m_pUnk80 = new TUnk7F038C88();
    m_pUnk80->SetSize(a_pRecord->m_pSection08->GetWidth(), a_pRecord->m_pSection08->GetHeight());
    m_pUnk80->SetSection(a_pRecord->m_pSection08);
    m_pUnk80->SetEnabled(TTRUE);
    m_pUnk80->RemoveFromParent();
    m_pUnk80->SetAttachment(4, 4);

    if (a_pRecord->m_pSection0C && a_pRecord->m_pSection10) {
        m_pUnk84 = new TUnk7F038C88();
        m_pUnk84->SetSize(a_pRecord->m_pSection0C->GetWidth(), a_pRecord->m_pSection0C->GetHeight());
        m_pUnk84->SetSection(a_pRecord->m_pSection0C);
        m_pUnk84->SetEnabled(TTRUE);
        m_pUnk88 = new TUnk7F038C88();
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

    m_pUnk7C = new TUnk7F038C88();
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

    m_pUnk78 = new TUnk7F2AE5C0();
    m_pUnk78->Unk7F2AE640(fLeftWidth + fWidth + fRightWidth, m_fUnk98);
    TFLOAT fKnobStart = 0.0f;
    m_pUnk78->SetAttachment(3, 3);
    m_pUnk78->m_uiFlags |= 1;
    m_pUnk78->m_iUnk3C = 0;
    m_pUnk78->AddChildTail(m_pUnk80);
    m_pUnk80->AddChildTail(m_pUnk7C);
    m_fUnk9C = fKnobStart;
    m_fUnkA0 = fWidth;

    TFLOAT fLabelWidth = a_pRecord->m_fUnk30 * TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk08;
    m_pUnk68 = new TUnk7F2AE5C0();
    m_pUnk68->Unk7F2AE640(fLabelWidth, fHeight);
    m_pUnk68->m_iUnk3C = 0;
    m_pUnk68->SetAttachment(3, 3);
    m_pUnk68->m_uiFlags |= 1;

    m_pUnk70 = new TUnk7F21171C();
    {
        TUnk7F21171CRecord oText;
        oText.m_pFont = a_pRecord->m_pFont;
        oText.m_wszText = m_pUnkB4;
        oText.m_fUnk24 = a_pRecord->m_pFont->GetWidth(m_pUnkB4, 1.0f);
        oText.m_oUnk20 = a_pRecord->m_oUnk24;
        oText.m_oUnk14 = a_pRecord->m_oUnk18;
        oText.m_oUnk18 = a_pRecord->m_oUnk1C;
        oText.m_oUnk1C = a_pRecord->m_oUnk20;
        oText.m_fUnk0C = a_pRecord->m_fUnk44;
        oText.m_fUnk10 = a_pRecord->m_fScale;
        m_pUnk70->Unk7F211828(&oText);
        m_pUnk70->SetAttachment(3, 3);
        m_pUnk70->SetDimensions(oText.m_fUnk24 * a_pRecord->m_fScale, a_pRecord->m_pFont->GetLineHeight());
    }
    m_pUnk70->m_oText.SetUnk58(0);
    m_pUnk68->AddChildTail(m_pUnk70);

    m_pUnk6C = new TUnk7F2AE5C0();
    m_pUnk6C->Unk7F2AE640(a_pRecord->m_fUnk30 * (1.0f - TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk08), fHeight);
    m_pUnk6C->m_iUnk3C = 0;
    m_pUnk6C->SetAttachment(5, 5);
    m_pUnk6C->m_uiFlags |= 1;
    Unk7F0124B0(m_wszValue, 0x40, 0x117, PPropertyValue((TINT)(m_fValue * 100.0f)));

    m_pUnk74 = new TUnk7F21171C();
    {
        TUnk7F21171CRecord oText;
        oText.m_pFont = a_pRecord->m_pFont;
        oText.m_wszText = m_wszValue;
        oText.m_fUnk24 = a_pRecord->m_fUnk34;
        oText.m_oUnk20 = a_pRecord->m_oUnk24;
        oText.m_oUnk14 = a_pRecord->m_oUnk18;
        oText.m_oUnk18 = a_pRecord->m_oUnk1C;
        oText.m_oUnk1C = a_pRecord->m_oUnk20;
        oText.m_fUnk0C = a_pRecord->m_fUnk44;
        oText.m_fUnk10 = a_pRecord->m_fScale;
        m_pUnk74->Unk7F211828(&oText);
        m_pUnk74->SetAttachment(5, 5);
        m_pUnk74->SetDimensions(oText.m_fUnk24 * a_pRecord->m_fScale, a_pRecord->m_pFont->GetLineHeight());
    }
    m_pUnk6C->AddChildTail(m_pUnk78);
    m_pUnk6C->AddChildTail(m_pUnk74);

    m_pUnk64 = new TUnk7F2AE5C0();
    m_pUnk64->Unk7F2AE640(a_pRecord->m_fUnk30, fHeight);
    m_pUnk64->SetAttachment(4, 4);
    m_pUnk64->m_uiFlags |= 1;
    m_pUnk64->m_iUnk3C = 0;
    m_pUnk64->AddChildTail(m_pUnk68);
    m_pUnk64->AddChildTail(m_pUnk6C);
    AddChildTail(m_pUnk64);
    Unk12();
}

void TUnk7F213EE8::Render() { TUnk7F211480::Render(); }

void TUnk7F213EE8::Unk13(TFLOAT a_fUnk) { TUnk7F211480::Unk13(a_fUnk); }

void TUnk7F213EE8::SetEnabled(TBOOL a_bEnabled) { TUnk7F211480::SetEnabled(a_bEnabled); }

TFLOAT TUnk7F213EE8::Unk17() { return m_fUnk8C; }

TFLOAT TUnk7F213EE8::Unk18() { return m_fUnk8C; }

void TUnk7F213EE8::Unk11()
{
    TUnk7F211480::Unk11();
    TUnkGUIElement *pPicture = m_pUnk64;
    m_iUnk90 = 1;
    pPicture->RemoveFromParent();
    AddChildTail(m_pUnk64);
    m_pUnk70->Unk11();
    m_pUnk74->Unk11();
    m_pUnk7C->m_oPicture.m_iUnk3C = m_iUnkAC;
    m_pUnk74->Unk7F211A80(1);
}

void TUnk7F213EE8::Unk12()
{
    m_iUnk90 = 0;
    m_pUnk7C->m_oPicture.m_iUnk3C = m_iUnkB0;
    m_pUnk74->Unk7F211A80(0);
    m_pUnk70->Unk12();
    m_pUnk74->Unk12();
    TUnk7F211480::Unk12();
}

void TUnk7F213EE8::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pUnk64->GetDimensions(a_rfWidth, a_rfHeight);
}

TINT TUnk7F213EE8::Unk14(const TUINT32 *a_puiFlags)
{
    switch (*a_puiFlags) {
    case 4:
        Unk7F214DA4(0);
        break;
    case 8:
        Unk7F214DA4(1);
        break;
    }
    return TUnk7F038B90::Unk14(a_puiFlags);
}

void TUnk7F213EE8::Unk7F214DA4(TINT a_iDirection)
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
        m_pUnk7C->Unk7F2AC944(fNewX, fY, 0.0f);
        Unk7F214F24();
    }
}

void TUnk7F213EE8::Unk7F214E84(TFLOAT a_fValue)
{
    m_pUnk7C->Unk7F2AC944(a_fValue * m_fUnk94 + m_fUnk9C, m_pUnk7C->m_oTransform.m_aVectors[2].y, 0.0f);
}

void TUnk7F213EE8::Unk7F214EC4(TFLOAT a_fValue)
{
    TFLOAT fValue = a_fValue;
    TMath::Clip(fValue, 0.0f, 1.0f);
    m_fValue = fValue;
    Unk7F214E84(fValue);
    Unk7F214F24();
}

void TUnk7F213EE8::Unk7F214F24()
{
    Unk7F0124B0(m_wszValue, 0x40, 0x117, PPropertyValue(TMath::Round(m_fValue * 100.0f)));
    m_pUnk74->SetText(m_wszValue);
    TFLOAT fWidth = m_pFont->GetWidth(m_wszValue, 1.0f);
    m_pUnk74->SetDimensions(fWidth, Unk7F2AD1B8(m_pFont));
}
