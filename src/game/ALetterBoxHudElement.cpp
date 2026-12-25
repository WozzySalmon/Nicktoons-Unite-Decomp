// Unit 0x7F01C644-0x7F01CAE0: ALetterBoxHudElement
// (include/game/ALetterBoxHudElement.h).
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/ALetterBoxHudElement.h"

TDEFINE_CLASS(ALetterBoxHudElement, AHudElement, 0x10000, 4);

ALetterBoxHudElement::ALetterBoxHudElement(TFLOAT a_fTopRatio, TFLOAT a_fBottomRatio)
    : AHudElement(0x20), m_iUnk2C(0), m_oTopBar(0, 0, 0, 0), m_oBottomBar(0, 0, 0, 0),
      m_fTopRatio(a_fTopRatio), m_fBottomRatio(a_fBottomRatio)
{
}

ALetterBoxHudElement::~ALetterBoxHudElement()
{
}

TBOOL ALetterBoxHudElement::OnAttach()
{
    TGUIScreen *pScreen = AGUISystem::ms_pSingleton->m_pScreen;
    TINT iWidth = pScreen->m_iWidth;
    TINT iHeight = pScreen->m_iHeight;
    TINT iSize = (TINT)((TFLOAT)iWidth * m_fTopRatio);
    TINT iTop = (iHeight - iSize) >> 1;
    iSize = (TINT)((TFLOAT)iWidth * m_fBottomRatio);
    TINT iBottom = iHeight - iSize - iTop;

    m_oTopBar.Set(0, 0, iWidth, iTop);
    m_oBottomBar.Set(0, iHeight - iBottom, iWidth, iBottom);
    return TTRUE;
}

void ALetterBoxHudElement::OnDetach()
{
}

TBOOL ALetterBoxHudElement::Show()
{
    TGUIScreen *pScreen = AGUISystem::ms_pSingleton->m_pScreen;
    m_oListener.Connect(&pScreen->m_oScreenPaintEmitter, this, DrawCallback, 0);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void ALetterBoxHudElement::Hide()
{
    m_oListener.Disconnect();
    m_bCurrentlyVisible = TFALSE;
}

TBOOL ALetterBoxHudElement::DrawCallback(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return ((ALetterBoxHudElement *)a_pCaller)->Draw(a_pOwner, (TINT *)a_pData);
}

TBOOL ALetterBoxHudElement::Draw(void *a_pOwner, TINT *a_pData)
{
    if (*a_pData == 0)
    {
        TGUIColour oColour(0, 0, 0, 0xFF);
        TGUIDisplayContext *pContext = ((TGUIScreen *)a_pOwner)->m_pDisplayContext;

        DrawBar(pContext, m_oTopBar, oColour);
        DrawBar(pContext, m_oBottomBar, oColour);
    }
    return TTRUE;
}
