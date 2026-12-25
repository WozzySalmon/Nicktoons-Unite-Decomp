// Unit 0x7F038698-0x7F038B90: AGUIHighlightBar.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AGUIHighlightBar.h"

extern const TCHAR *g_apszFrameStyle[] __asm__("g_apszFrameStyle");

AGUIHighlightBar::AGUIHighlightBar(TUINT32 a_uiColour, TINT a_iUnk)
    : AGUIFrame(a_iUnk, a_uiColour, 1, 0, g_apszFrameStyle), m_pFirst(TNULL), m_pSelected(TNULL), m_iMoveToTop(0)
{
}

AGUIHighlightBar::~AGUIHighlightBar()
{
}

void AGUIHighlightBar::AddEntry(AGUIMenuEntry *a_pEntry)
{
    if (m_pFirst != TNULL)
        a_pEntry->LinkAfter(m_pFirst);
    else
        m_pFirst = a_pEntry;
    AddChildTail(a_pEntry);
}

void AGUIHighlightBar::LayOut(TFLOAT a_fUnk, TFLOAT a_fTop, TFLOAT a_fWidth)
{
    TFLOAT fY = a_fTop;
    m_fWidth = 0.0f;
    AGUIMenuEntry *pEntry = m_pFirst;
    m_fHeight = 0.0f;
    if (pEntry != TNULL) {
        do {
            TFLOAT fWidth, fHeight;
            pEntry->GetDimensions(fWidth, fHeight);
            fY += fHeight * 0.5f + pEntry->GetMarginTop();
            pEntry->m_oTransform.SetTranslation(0.0f, fY);
            pEntry->m_iAnchor = 1;
            pEntry->m_iPivot = 1;
            TFLOAT fMax = m_fWidth;
            if (fMax < fWidth)
                fMax = fWidth;
            m_fWidth = fMax;
            fY += fHeight * 0.5f + pEntry->GetMarginBottom();
            pEntry = pEntry->m_pPrevEntry;
        } while (pEntry != m_pFirst);
        SelectEntry(pEntry);
    }
    if (a_fWidth != -1.0f)
        m_fWidth = a_fWidth;
    m_fHeight = fY + a_fUnk + a_fTop;
}

TINT AGUIHighlightBar::Update(TFLOAT a_fDeltaTime, TINT *a_piButtons)
{
    AGUIMenuEntry *pEntry = m_pFirst;
    if (pEntry != TNULL) {
        do {
            pEntry->UpdateEntry(a_fDeltaTime);
            pEntry = pEntry->m_pPrevEntry;
        } while (pEntry != m_pFirst);
        TINT iResult;
        if (m_pSelected != TNULL && a_piButtons != TNULL) {
            if (*a_piButtons & 0x40) {
                T2GUITransform oTransform;
                TVector2 vPoint;
                pEntry = m_pFirst;
                do {
                    pEntry->GetInvScreenTransform(oTransform);
                    oTransform.Transform(vPoint, *(const TVector2 *)(a_piButtons + 1));
                    if (pEntry->IsPointInside(&vPoint.x)) {
                        SelectEntry(pEntry);
                        break;
                    }
                    pEntry = pEntry->m_pPrevEntry;
                } while (pEntry != m_pFirst);
            }
            iResult = m_pSelected->HandleButtons((const TUINT32 *)a_piButtons);
            if (iResult == 0) {
                if (*a_piButtons & 1) {
                    AGUIMenuEntry *pSelected = m_pSelected;
                    AGUIMenuEntry *pNext = pSelected->m_pNextEntry;
                    while (pNext->m_pNextEntry != TNULL && !pNext->m_bEnabled) {
                        pNext = pNext->m_pNextEntry;
                        if (pNext == pSelected)
                            break;
                    }
                    if (pSelected != pNext)
                        SelectEntry(pNext);
                } else if (*a_piButtons & 2) {
                    AGUIMenuEntry *pSelected = m_pSelected;
                    AGUIMenuEntry *pNext = pSelected->m_pPrevEntry;
                    while (pNext->m_pPrevEntry != TNULL && !pNext->m_bEnabled) {
                        pNext = pNext->m_pPrevEntry;
                        if (pNext == pSelected)
                            break;
                    }
                    if (pSelected != pNext)
                        SelectEntry(pNext);
                }
            }
        } else {
            iResult = 0;
        }
        return iResult;
    }
    return 0;
}

void AGUIHighlightBar::SelectEntry(AGUIMenuEntry *a_pEntry)
{
    if (m_pSelected != TNULL)
        m_pSelected->Unhighlight();
    m_pSelected = a_pEntry;
    if (a_pEntry != TNULL) {
        if (m_iMoveToTop == 1) {
            a_pEntry->RemoveFromParent();
            AddChildTail(m_pSelected);
        }
        m_pSelected->Highlight();
    }
}

TINT AGUIHighlightBar::GetSelectedIndex()
{
    if (m_pSelected == TNULL)
        return -1;
    TINT i = 0;
    AGUIMenuEntry *pEntry = m_pFirst;
    do {
        if (m_pSelected == pEntry)
            break;
        pEntry = pEntry->m_pPrevEntry;
        i++;
    } while (pEntry != m_pFirst);
    return i;
}
