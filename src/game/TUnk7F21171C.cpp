// Unit 0x7F21171C-0x7F211D54: TUnk7F21171C.
#include <new>
#include "toshi/TRenderName.h"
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

void Unk7F211C00(void *a_pUnk, TFLOAT *a_pfX, TFLOAT *a_pfY);
TFLOAT Unk7F2AD200(void *a_pFont) __asm__("GetLinesMargin__9T2GUIFont");

TUnk7F21171C::TUnk7F21171C()
    : m_iUnkBC(0), m_iUnkC0(0), m_iUnkEC(0)
{
}

TUnk7F21171C::~TUnk7F21171C()
{
    TFree(m_oStyle.m_wszText);
}

// The style's assignment returns a copy (the original's stack copy of all
// 0x28 bytes, never used).
TUnk7F21171CStyle TUnk7F21171CStyle::operator=(const TUnk7F21171CRecord &a_rRecord)
{
    m_pFont = a_rRecord.m_pFont;
    TFree(m_wszText);
    m_wszText = TStringManager::String16Duplicate(a_rRecord.m_wszText, -1);
    m_fUnk08 = a_rRecord.m_fUnk08;
    m_fUnk0C = a_rRecord.m_fUnk0C;
    m_fUnk10 = a_rRecord.m_fUnk10;
    m_uiUnk14 = a_rRecord.m_oUnk14.m_uiValue;
    m_uiUnk18 = a_rRecord.m_oUnk18.m_uiValue;
    m_uiUnk1C = a_rRecord.m_oUnk1C.m_uiValue;
    m_uiUnk20 = a_rRecord.m_oUnk20.m_uiValue;
    m_fUnk24 = a_rRecord.m_fUnk24;
    return *this;
}

void TUnk7F21171C::Unk7F211828(const TUnk7F21171CRecord *a_pRecord)
{
    m_oStyle = *a_pRecord;
    TUnk7F2AE940 *pText = &m_oText;
    m_oStyle.m_fUnk24 = a_pRecord->m_fUnk24;
    pText->SetFont(m_oStyle.m_pFont, m_oStyle.m_fUnk24);
    pText->SetText(a_pRecord->m_wszText);
    pText->SetColour(a_pRecord->m_oUnk14.m_uiValue);
    pText->SetScale(a_pRecord->m_fUnk0C);
}

void TUnk7F21171C::SetText(const TWCHAR *a_wszText)
{
    TUnk7F2AE940 *pText = &m_oText;
    pText->m_iUnk5C = 1;
    pText->m_pUnk4C = (void *)a_wszText;
    TFree(m_oStyle.m_wszText);
    m_oStyle.m_wszText = TStringManager::String16Duplicate(a_wszText, -1);
}

void TUnk7F21171C::Unk11()
{
    if (m_bEnabled != 0) {
        TUnk7F2AE940 *pText = &m_oText;
        pText->SetScale(m_oStyle.m_fUnk10);
        if (m_iUnkC0 == 1) {
            m_oText.SetColour(m_oStyle.m_uiUnk20);
        } else {
            m_oText.SetColour(m_oStyle.m_uiUnk14);
        }
        m_oText.SetLayoutWidth(m_oStyle.m_fUnk24 * m_oStyle.m_fUnk10);
        m_iUnkBC = 1;
    }
}

void TUnk7F21171C::Unk12()
{
    TUnk7F2AE940 *pText = &m_oText;
    pText->SetScale(m_oStyle.m_fUnk0C);
    pText->SetLayoutWidth(m_oStyle.m_fUnk24);
    pText->m_iUnk3C = m_bEnabled == 1 ? m_oStyle.m_uiUnk18 : m_oStyle.m_uiUnk1C;
    m_iUnkBC = 0;
    m_iUnkC0 = 0;
}

void TUnk7F21171C::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
    if (a_bEnabled == 1) {
        m_oText.m_iUnk3C = m_oStyle.m_uiUnk18;
        return;
    }
    m_oText.m_iUnk3C = m_oStyle.m_uiUnk1C;
}

void TUnk7F21171C::Unk7F211A80(TINT a_iUnk)
{
    m_iUnkC0 = a_iUnk;
    m_oText.m_iUnk3C = m_oStyle.m_uiUnk20;
}

void TUnk7F21171C::Render()
{
    TUnkGUIElement::Render();
    if (m_iUnkBC != 0 && m_iUnkEC == 0) {
        m_oText.Unk7F2AEAB8((void *)Unk7F211C00);
        return;
    }
    m_oText.Unk7F2AEAB8(TNULL);
}

TFLOAT TUnk7F21171C::Unk17()
{
    return Unk7F2AD200(m_oStyle.m_pFont) + m_oStyle.m_fUnk08;
}

TFLOAT TUnk7F21171C::Unk18()
{
    return Unk7F2AD200(m_oStyle.m_pFont) + m_oStyle.m_fUnk08;
}

void TUnk7F21171C::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oText.GetDimensions(a_rfWidth, a_rfHeight);
    a_rfWidth *= m_oStyle.m_fUnk10;
}

void TUnk7F21171C::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oText.SetLayoutWidth(a_fWidth * m_oStyle.m_fUnk10);
    TUnkGUIElement::SetDimensions(a_fWidth, a_fHeight);
}

void TUnk7F21171C::Unk13(TFLOAT a_fUnk)
{
    TUnk7F038B90::Unk13(a_fUnk);
}

// The selected text's shake: a random offset from -1 to 1 on each axis (the
// text's per-character callback).
void Unk7F211C00(void *a_pUnk, TFLOAT *a_pfX, TFLOAT *a_pfY)
{
    *a_pfX = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f);
    *a_pfY = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f);
}

TINT TUnk7F21171C::Unk16()
{
    return 1;
}
