// Unit 0x7F2107E0-0x7F211480: TUnk7F2107E0.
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

// ---- TUnk7F2107E0: an on/off menu entry ----

TUnk7F2107E0::TUnk7F2107E0()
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

TUnk7F2107E0::~TUnk7F2107E0()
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

void TUnk7F2107E0::Unk11()
{
    TUnk7F211480::Unk11();
    TUnkGUIElement *pPicture = m_pUnk64;
    pPicture->RemoveFromParent();
    AddChildTail(m_pUnk64);
    m_iUnk80 = 1;
    m_pUnk6C->Unk11();
    if (m_iValue == 0) {
        m_pUnk70->Unk7F211A80(1);
        m_pUnk70->Unk11();
        m_pUnk74->Unk12();
    } else if (m_iValue == 1) {
        m_pUnk74->Unk7F211A80(1);
        m_pUnk70->Unk12();
        m_pUnk74->Unk11();
    }
}

void TUnk7F2107E0::Unk12()
{
    TUnk7F211480::Unk12();
    m_iUnk80 = 0;
    m_pUnk6C->Unk12();
    m_pUnk70->Unk12();
    m_pUnk74->Unk12();
}

void TUnk7F2107E0::SetEnabled(TBOOL a_bEnabled)
{
    TUnk7F211480::SetEnabled(a_bEnabled);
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

void TUnk7F2107E0::Render()
{
    TUnk7F211480::Render();
}

TFLOAT TUnk7F2107E0::Unk17()
{
    return m_fUnk78;
}

TFLOAT TUnk7F2107E0::Unk18()
{
    return m_fUnk78;
}

// The size of the entry is the size of its first element.
void TUnk7F2107E0::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pUnk64->GetDimensions(a_rfWidth, a_rfHeight);
}

void TUnk7F2107E0::Unk13(TFLOAT a_fUnk)
{
    TUnk7F211480::Unk13(a_fUnk);
}

// Inputs 4 and 8 flip the value.
TINT TUnk7F2107E0::Unk14(const TUINT32 *a_puiFlags)
{
    switch (*a_puiFlags) {
    case 4:
        if (m_iValue == 0)
            Unk7F21130C(1, 1);
        else if (m_iValue == 1)
            Unk7F21130C(0, 1);
        break;
    case 8:
        if (m_iValue == 1)
            Unk7F21130C(0, 1);
        else if (m_iValue == 0)
            Unk7F21130C(1, 1);
        break;
    }
    return TUnk7F211480::Unk14(a_puiFlags);
}

void TUnk7F2107E0::Unk7F2109F4(const TUnk7F20F818 &a_rEntry)
{
    TUnk8019565C34 *pLook = TUnk8019565C::ms_pSingleton->m_pUnk34;
    TUnk7F211560Record oPicture;
    oPicture.m_pMaterial = a_rEntry.m_pMaterial;
    oPicture.m_fWidth = a_rEntry.m_fUnk20;
    oPicture.m_fHeight = a_rEntry.m_pFont->GetLineHeight() * a_rEntry.m_fUnk1C;
    oPicture.m_uiColour = a_rEntry.m_uiColour;
    Unk7F211560(&oPicture);

    TUINT32 uiColour20 = Unk7F211480Colour(pLook->m_afUnk30[0], pLook->m_afUnk30[1], pLook->m_afUnk30[2], 1.0f);
    TUINT32 uiColour14 = Unk7F211480Colour(pLook->m_afUnk0C[0], pLook->m_afUnk0C[1], pLook->m_afUnk0C[2], 1.0f);
    TUINT32 uiColour18 = Unk7F211480Colour(pLook->m_afUnk18[0], pLook->m_afUnk18[1], pLook->m_afUnk18[2], 1.0f);
    TUINT32 uiColour1C = Unk7F211480Colour(pLook->m_afUnk24[0], pLook->m_afUnk24[1], pLook->m_afUnk24[2], 1.0f);
    m_fUnk78 = a_rEntry.m_fUnk28;

    m_pUnk70 = new TUnk7F21171C();
    {
        TUnk7F21171CRecord oText;
        oText.m_pFont = a_rEntry.m_pFont;
        oText.m_wszText = a_rEntry.m_wszOn;
        oText.m_fUnk24 = oText.m_pFont->GetWidth(oText.m_wszText, 1.0f);
        oText.m_fUnk0C = a_rEntry.m_fUnk18;
        oText.m_fUnk10 = a_rEntry.m_fUnk1C;
        oText.m_oUnk20 = uiColour20;
        oText.m_oUnk14 = uiColour14;
        oText.m_oUnk18 = uiColour18;
        oText.m_oUnk1C = uiColour1C;
        m_pUnk70->Unk7F211828(&oText);
    }
    m_pUnk70->SetAttachment(3, 3);

    m_pUnk74 = new TUnk7F21171C();
    {
        TUnk7F21171CRecord oText;
        oText.m_pFont = a_rEntry.m_pFont;
        oText.m_wszText = a_rEntry.m_wszOff;
        oText.m_fUnk24 = oText.m_pFont->GetWidth(oText.m_wszText, 1.0f);
        oText.m_fUnk0C = a_rEntry.m_fUnk18;
        oText.m_fUnk10 = a_rEntry.m_fUnk1C;
        oText.m_oUnk20 = uiColour20;
        oText.m_oUnk14 = uiColour14;
        oText.m_oUnk18 = uiColour18;
        oText.m_oUnk1C = uiColour1C;
        m_pUnk74->Unk7F211828(&oText);
    }
    m_pUnk74->SetAttachment(5, 5);

    m_pUnk68 = new TUnk7F2AE5C0();
    m_pUnk68->Unk7F2AE640(a_rEntry.m_fUnk24, a_rEntry.m_pFont->GetLineHeight());
    m_pUnk68->SetAttachment(5, 5);
    m_pUnk68->m_iUnk3C = 0;
    m_pUnk68->AddChildTail(m_pUnk70);
    m_pUnk68->AddChildTail(m_pUnk74);

    m_pUnk6C = new TUnk7F21171C();
    {
        TUnk7F21171CRecord oText;
        oText.m_pFont = a_rEntry.m_pFont;
        oText.m_wszText = a_rEntry.m_wszTitle;
        oText.m_fUnk24 = oText.m_pFont->GetWidth(oText.m_wszText, 1.0f);
        oText.m_oUnk20 = uiColour20;
        oText.m_oUnk14 = uiColour14;
        oText.m_oUnk18 = uiColour18;
        oText.m_oUnk1C = uiColour1C;
        oText.m_fUnk0C = a_rEntry.m_fUnk18;
        oText.m_fUnk10 = a_rEntry.m_fUnk1C;
        m_pUnk6C->Unk7F211828(&oText);
    }
    m_pUnk6C->SetAttachment(3, 3);
    m_pUnk6C->m_oText.SetUnk58(0);

    m_pUnk64 = new TUnk7F2AE5C0();
    m_pUnk64->Unk7F2AE640(a_rEntry.m_fUnk20, a_rEntry.m_pFont->GetLineHeight());
    m_pUnk64->SetAttachment(4, 4);
    m_pUnk64->m_iUnk3C = 0;
    m_pUnk64->AddChildTail(m_pUnk6C);
    m_pUnk64->AddChildTail(m_pUnk68);
    AddChildTail(m_pUnk64);
    Unk7F21130C(a_rEntry.m_iUnk2C, 0);
    m_pUnk6C->SetEnabled(TTRUE);
}

void TUnk7F2107E0::Unk7F21130C(TINT a_iValue, TINT a_iUnk)
{
    m_iValue = a_iValue;
    if (a_iValue == 0) {
        m_pUnk70->SetEnabled(1);
        m_pUnk74->SetEnabled(0);
        if (m_iUnk80 == 1)
            m_pUnk70->Unk7F211A80(1);
        if (a_iUnk == 1) {
            m_pUnk70->Unk11();
            m_pUnk74->Unk12();
        }
    } else if (a_iValue == 1) {
        m_pUnk70->SetEnabled(0);
        m_pUnk74->SetEnabled(1);
        if (m_iUnk80 == 1)
            m_pUnk74->Unk7F211A80(1);
        if (a_iUnk == 1) {
            m_pUnk70->Unk12();
            m_pUnk74->Unk11();
        }
    }
}
