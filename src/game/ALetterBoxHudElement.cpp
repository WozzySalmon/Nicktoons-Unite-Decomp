// Unit 0x7F01C4FC-0x7F01CAE0 (was game/Unk7F01C4FC.cpp): the JellyFishHarvester
// walk-bar's two functions and ALetterBoxHudElement
// (include/game/ALetterBoxHudElement.h).

#include <new>
#include "toshi/TTextureFactory.h"
#include "game/ALetterBoxHudElement.h"

TDEFINE_CLASS(ALetterBoxHudElement, AHudElement, 0x10000, 4);

TUnk7F01C4FC::TUnk7F01C4FC(void *a_pUnk)
{
    Unk7F017890(a_pUnk);
    TUnk24 oRecord;
    void *pVTable = (void *)lbl_80046D98;
    TUnk8019565C *pUnk = (TUnk8019565C *)TUnk8019565C::ms_pSingleton->m_pUnk1C;
    void *p08 = TUnk801956C4::ms_pValue;
    m_pVTable = pVTable;
    oRecord.m_p1C = *(void **)((char *)pUnk + 0x20);
    oRecord.m_p20 = *(void **)((char *)pUnk + 0x24);
    oRecord.m_p0C = *(void **)((char *)pUnk + 0x8);
    oRecord.m_p10 = *(void **)((char *)pUnk + 0xC);
    oRecord.m_p14 = *(void **)((char *)pUnk + 0x10);
    oRecord.m_p18 = *(void **)((char *)pUnk + 0x14);
    oRecord.m_p08 = p08;
    oRecord.m_p00 = TUnk80196100::ms_pSingleton->GetStringPtr(0xEB);
    oRecord.m_p04 = lbl_80046D84;
    m_p8C = *(void **)pUnk;
    m_p90 = *(void **)((char *)pUnk + 4);
    Unk7F018998(oRecord);

}

void TUnk7F01C4FC::Unk7F01C614()
{
    m_pVTable = (void *)lbl_80046D98;
    Unk7F01792C();
}

ALetterBoxHudElement::ALetterBoxHudElement(TFLOAT a_fUnk0, TFLOAT a_fUnk1)
    : AHudElement(0x20), m_iUnk2C(0), m_oUnk30(0, 0, 0, 0), m_oUnk40(0, 0, 0, 0),
      m_fUnk50(a_fUnk0), m_fUnk54(a_fUnk1)
{
}

ALetterBoxHudElement::~ALetterBoxHudElement()
{
}

TBOOL ALetterBoxHudElement::OnAttach()
{
    TUnk801956D8_4 *pUnk = TUnk801956D8::ms_pSingleton->m_pUnk4;
    TINT iWidth = pUnk->m_iUnk6C;
    TINT iHeight = pUnk->m_iUnk6E;
    TINT iA = (TINT)((TFLOAT)iWidth * m_fUnk50);
    TINT iB = (TINT)((TFLOAT)iWidth * m_fUnk54);
    TINT iTop = (iHeight - iA) >> 1;
    TINT iBottom = iHeight - iB - iTop;

    m_oUnk30.Set(0, 0, iWidth, iTop);
    m_oUnk40.Set(0, iHeight - iBottom, iWidth, iBottom);
    return TTRUE;
}

void ALetterBoxHudElement::OnDetach()
{
}

TBOOL ALetterBoxHudElement::Show()
{
    TUnk801956D8_4 *pUnk = TUnk801956D8::ms_pSingleton->m_pUnk4;
    m_oListener.Connect(&pUnk->m_oUnkC0, this, Unk7F01C90C, 0);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void ALetterBoxHudElement::Hide()
{
    m_oListener.Disconnect();
    m_bCurrentlyVisible = TFALSE;
}

TBOOL ALetterBoxHudElement::Unk7F01C90C(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return ((ALetterBoxHudElement *)a_pCaller)->Unk7F01C92C(a_pOwner, (TINT *)a_pData);
}

TBOOL ALetterBoxHudElement::Unk7F01C92C(void *a_pOwner, TINT *a_pData)
{
    if (*a_pData == 0)
    {
        TGUIColour oColour;
        oColour.m_uiAlpha = 0xFF;
        oColour.m_uiRed = 0;
        oColour.m_uiGreen = 0;
        oColour.m_uiBlue = 0;
        TGUIDisplayContext *pContext = ((TUnk801956D8 *)a_pOwner)->m_pUnkCC;

        Unk0(pContext, m_oUnk30, oColour);
        Unk0(pContext, m_oUnk40, oColour);
    }
    return TTRUE;
}
