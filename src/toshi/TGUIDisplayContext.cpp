// Unit 0x7F261408-0x7F261908 (was toshi/TGUIDisplayContext.cpp): the abstract
// TGUIDisplayContext (include/toshi/TGUIDisplayContext.h), as in
// OpenBarnyard's Toshi/Source/TGUI/TGUIDisplayContext.cpp.

#include <new>
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIFont.h"

TDEFINE_CLASS_NORUNTIME(TGUIDisplayContext, TObject, 0x10000, 1);

TGUIDisplayContext::TGUIDisplayContext()
{
    m_fCurrentTime = 0.0f;
    m_fTime = 0.0f;
}

TGUIDisplayContext::~TGUIDisplayContext()
{
}

void TGUIDisplayContext::PushClip(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight)
{
    m_oClipStack.Push();
    m_oClipStack.Top().m_iX += a_iX;
    m_oClipStack.Top().m_iY += a_iY;
    m_oClipStack.Top().m_iWidth = a_iWidth;
    m_oClipStack.Top().m_iHeight = a_iHeight;
}

void TGUIDisplayContext::PopClip()
{
    m_oClipStack.Pop();
}

void TGUIDisplayContext::PushRotation(TFLOAT a_fAngle)
{
    PushRotation(a_fAngle, m_oClipStack.Top().m_iWidth / 2, m_oClipStack.Top().m_iHeight / 2);
}

// a_iHeight is unused in the original code.
void TGUIDisplayContext::DrawFormattedText(TGUIFormattedText &a_rText, TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight)
{
    TGUIRectangle oRect;
    TNodeList<TGUIFormattedText::Segment>::Iterator it = a_rText.Begin();
    TNodeList<TGUIFormattedText::Segment>::Iterator itEnd = a_rText.End();
    oRect.m_iY = a_iY;

    for (; it != itEnd; it++) {
        TGUIFormattedText::Segment *pSegment = it;
        switch (pSegment->m_eAlignment) {
        case TGUIAlignment_Left:
            oRect.m_iX = a_iX;
            break;
        case TGUIAlignment_Center:
            oRect.m_iX = a_iX + (a_iWidth - pSegment->m_uiWidth) / 2;
            break;
        case TGUIAlignment_Right:
            oRect.m_iX = a_iX + a_iWidth - pSegment->m_uiWidth;
            break;
        }

        oRect.m_iWidth = pSegment->m_uiWidth;
        oRect.m_iHeight = pSegment->m_uiHeight;
        DrawLabel(&oRect, pSegment->m_pFont, pSegment->m_oColour, pSegment->m_strText.GetString());
        oRect.m_iY += pSegment->m_uiHeight + pSegment->m_pFont->GetLineSpacing();
    }
}

void TGUIDisplayContext::ClipStack::Push(const TGUIRectangle &a_rcRect)
{
    m_iTop++;
    if (m_iTop < MAX_CLIP_DEPTH)
        m_aRects[m_iTop] = a_rcRect;
}

void TGUIDisplayContext::ClipStack::Push()
{
    Push(Top());
}

TGUIRectangle &TGUIDisplayContext::ClipStack::Pop()
{
    m_iTop--;
    if (m_iTop < 0)
        m_iTop = 0;
    return m_aRects[m_iTop];
}
