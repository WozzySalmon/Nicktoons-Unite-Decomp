// Unit 0x7F214FF0-0x7F215A70: TUnk7F214FF0.
#include <new>
#include "game/TUnk7F20EFA4.h"
#include "toshi/TSkeleton.h"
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

TFLOAT Unk7F2AD200(void *a_pFont) __asm__("GetLinesMargin__9T2GUIFont");

void Unk7F2156A0(void *a_pUnk, TFLOAT *a_pfX, TFLOAT *a_pfY);

// ---- TUnk7F214FF0: the menu's text box ----

TUnk7F214FF0::TUnk7F214FF0()
    : m_pFont(TNULL)
{
    m_fUnkD0 = 0.0f;
    m_fUnkE0 = 0.5f;
    m_fUnkE4 = 0.75f;
    m_iUnkCC = 0;
    m_pwszCopy = TNULL;
    m_iUnkD8 = 0;
    m_iUnkE8 = 0;
}

TUnk7F214FF0::~TUnk7F214FF0()
{
    m_pFrame->RemoveFromParent();
    if (m_pFrame)
        delete m_pFrame;
    for (TINT i = 0; i < 2; i++) {
        m_apKnob[i]->RemoveFromParent();
        if (m_apKnob[i])
            delete m_apKnob[i];
    }
    TFree(m_pwszCopy);
}

void TUnk7F214FF0::SetText(TUnk801956C0 *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fWidth, TFLOAT a_fMargin,
                           TFLOAT a_fScale, TFLOAT a_fScaleSelected)
{
    m_fUnkE0 = a_fScale;
    m_fUnkE4 = a_fScaleSelected;
    m_fUnkD0 = a_fMargin;
    m_fUnkDC = a_fWidth;
    m_pFont = a_pFont;
    TUnk7F2AE940 *pText = &m_oText;
    Unk7F2AE9D0(pText, a_pFont, a_fWidth);
    pText->m_iUnk5C = 1;
    pText->m_iUnk3C = 0xFF00FF;
    pText->m_pUnk4C = (void *)a_wszText;
    pText->m_fUnk54 = m_fUnkE0;
    TFLOAT fZero = 0.0f;
    TFLOAT fOne = 1.0f;
    m_pFrame = new TUnk7F037D6C(3, 0.05f);
    TUnk7F2AECAC *pEntry = Unk7F2AECAC("zap1");
    m_pFrame->Unk7F037E50((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    TFLOAT *pfTransform = &m_pFrame->m_oTransform.m_aVectors[0].x;
    TFLOAT fScale = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk194;
    T2GUITransform oScale;
    oScale.m_aVectors[0].x = fOne;
    oScale.m_aVectors[0].y = fZero;
    oScale.m_aVectors[1].x = fZero;
    oScale.m_aVectors[1].y = fScale;
    oScale.m_aVectors[2].x = fZero;
    oScale.m_aVectors[2].y = fZero;
    ((T2GUITransform *)pfTransform)->PreMultiply(oScale);
    m_pFrame->Unk7F037E74(0, pEntry);
    m_pFrame->Unk7F037E74(1, Unk7F2AECAC("zap2"));
    m_pFrame->Unk7F037E74(2, Unk7F2AECAC("zap3"));
    for (TINT i = 0; i < 2; i++) {
        pEntry = Unk7F2AECAC("MenuKnob");
        m_apKnob[i] = new TUnk7F2AE5C0();
        m_apKnob[i]->Unk7F2AE640((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
        Unk7F2AE710(m_apKnob[i], pEntry);
    }
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_apKnob[1]->Unk7F2AE748(&vUV0, &vUV1, &vUV2, &vUV3);
    m_apKnob[1]->Unk7F2AE6CC(&vUV1, &vUV0, &vUV3, &vUV2);
    TFree(m_pwszCopy);
    m_pwszCopy = TStringManager::String16Duplicate(a_wszText, -1);
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    m_pFrame->SetDimensions(m_fUnkDC, fHeight);
}

void TUnk7F214FF0::Unk11()
{
    TUnk7F2AE940 *pText = &m_oText;
    pText->m_fUnk54 = m_fUnkE4;
    pText->m_iUnk5C = 1;
    if (m_iUnkD8 == 0)
        pText->m_iUnk3C = -1;
    pText->m_fUnk34 = m_fUnkDC * m_fUnkE4;
    pText->m_iUnk5C = 1;
    m_pFrame->RemoveFromParent();
    TUnk7F037D6C *pFrame = m_pFrame;
    pFrame->m_iUnk30 = pFrame->m_iUnk2C = 4;
    AddChildTail(m_pFrame);
    m_apKnob[0]->RemoveFromParent();
    TUnk7F2AE5C0 *pKnob0 = m_apKnob[0];
    pKnob0->m_iUnk2C = 3;
    pKnob0->m_iUnk30 = 4;
    AddChildTail(m_apKnob[0]);
    m_apKnob[1]->RemoveFromParent();
    TUnk7F2AE5C0 *pKnob1 = m_apKnob[1];
    pKnob1->m_iUnk2C = 5;
    pKnob1->m_iUnk30 = 4;
    AddChildTail(m_apKnob[1]);
    m_iUnkCC = 1;
}

void TUnk7F214FF0::Unk12()
{
    m_pFrame->RemoveFromParent();
    for (TINT i = 0; i < 2; i++)
        m_apKnob[i]->RemoveFromParent();
    TUnk7F2AE940 *pText = &m_oText;
    pText->m_fUnk54 = m_fUnkE0;
    pText->m_iUnk5C = 1;
    pText->m_fUnk34 = m_fUnkDC;
    if (m_iUnkD8 == 0) {
        TINT iColour;
        if (m_bEnabled != 0)
            iColour = 0xFF0000;
        else
            iColour = 0x7F0000;
        pText->m_iUnk3C = iColour | 0xFF;
    }
    m_iUnkCC = 0;
}

void TUnk7F214FF0::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
    if (m_iUnkD8 == 0)
        m_oText.m_iUnk3C = (a_bEnabled != 0 ? 0xFF0000 : 0x7F0000) | 0xFF;
}

void TUnk7F214FF0::Unk7F215634(TUINT32 a_uiColour, TINT a_iFixed)
{
    m_oText.m_iUnk3C = a_uiColour;
    m_iUnkD8 = a_iFixed;
    m_bEnabled = a_iFixed ^ 1;
}

void TUnk7F214FF0::Render()
{
    TUnkGUIElement::Render();
    if (m_iUnkCC != 0)
        m_oText.Unk7F2AEAB8((void *)Unk7F2156A0);
    else
        m_oText.Unk7F2AEAB8(TNULL);
}

void Unk7F2156A0(void *a_pUnk, TFLOAT *a_pfX, TFLOAT *a_pfY)
{
    *a_pfX = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f);
    *a_pfY = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f);
}

TFLOAT TUnk7F214FF0::Unk17()
{
    return m_iUnkE8 != 0 ? m_fUnkD0 : Unk7F2AD200(m_pFont) + m_fUnkD0;
}

TFLOAT TUnk7F214FF0::Unk18()
{
    return m_iUnkE8 != 0 ? m_fUnkD0 : Unk7F2AD200(m_pFont) + m_fUnkD0;
}

void TUnk7F214FF0::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oText.TUnk7F2AE940::GetDimensions(a_rfWidth, a_rfHeight);
    a_rfWidth *= m_fUnkE4;
    TFLOAT fFrameWidth, fFrameHeight;
    m_pFrame->GetDimensions(fFrameWidth, fFrameHeight);
    TFLOAT fKnobWidth, fKnobHeight;
    m_apKnob[0]->GetDimensions(fKnobWidth, fKnobHeight);
    TFLOAT fMinWidth = fKnobWidth * 0.5f + fFrameWidth;
    a_rfWidth = TMath::Max(a_rfWidth, fMinWidth);
}

void TUnk7F214FF0::Unk19(TFLOAT a_fWidth)
{
    TFLOAT fWidth, fHeight;
    m_pFrame->GetDimensions(fWidth, fHeight);
    m_pFrame->SetDimensions(a_fWidth, fHeight);
    GetDimensions(fWidth, fHeight);
    SetDimensions(a_fWidth, fHeight);
}

void TUnk7F214FF0::Unk13(TFLOAT a_fUnk)
{
    TUnk7F038B90::Unk13(a_fUnk);
    m_pFrame->Unk13(a_fUnk);
}

TINT TUnk7F214FF0::Unk16()
{
    return 1;
}
