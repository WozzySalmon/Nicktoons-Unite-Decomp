// Unit 0x7F01C644-0x7F01CAE0: ALetterBoxHudElement
// (include/game/ALetterBoxHudElement.h).
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/ALetterBoxHudElement.h"

TDEFINE_CLASS(ALetterBoxHudElement, AHudElement, 0x10000, 4);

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
    TINT iSize = (TINT)((TFLOAT)iWidth * m_fUnk50);
    TINT iTop = (iHeight - iSize) >> 1;
    iSize = (TINT)((TFLOAT)iWidth * m_fUnk54);
    TINT iBottom = iHeight - iSize - iTop;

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
        TGUIColour oColour(0, 0, 0, 0xFF);
        TGUIDisplayContext *pContext = ((TUnk801956D8 *)a_pOwner)->m_pUnkCC;

        Unk0(pContext, m_oUnk30, oColour);
        Unk0(pContext, m_oUnk40, oColour);
    }
    return TTRUE;
}
