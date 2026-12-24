// Unit 0x7F2AE338-0x7F2AE5C0: T2GUIPolygon (include/game/T2GUIPolygon.h), a
// GUI element that draws a textured polygon from a list of points.

#include <new>
#include "game/T2GUIPolygon.h"
#include "game/T2GUIRenderer.h"
#include "toshi/TMemory.h"
#include "toshi/TVector2.h"

extern const TFLOAT lbl_801984E8 __asm__("lbl_801984E8");
extern const TFLOAT lbl_801984EC __asm__("lbl_801984EC");

T2GUIPolygon::T2GUIPolygon()
{
    m_pMaterial = TNULL;
    m_iMaxPoints = 0;
    m_pFloats54 = TNULL;
    m_pFloats58 = TNULL;
    m_iSizeValid = 0;
}

T2GUIPolygon::~T2GUIPolygon()
{
    if (m_pFloats58)
        delete[] m_pFloats58;
    if (m_pFloats54)
        delete[] m_pFloats54;
}

void T2GUIPolygon::CreateBuffers(TINT a_iCount)
{
    m_iMaxPoints = a_iCount;
    m_pFloats54 = (TFLOAT *)new TVector2[a_iCount];
    m_pFloats58 = (TFLOAT *)new TVector2[a_iCount];
}

TBOOL T2GUIPolygon::IsPointInside(const TFLOAT *a_pfPoint)
{
    return TFALSE;
}

void T2GUIPolygon::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    if (m_iSizeValid == 0) {
        TFLOAT fMinX = lbl_801984EC;
        TFLOAT fMaxX = lbl_801984E8;
        TFLOAT fMinY = lbl_801984EC;
        TFLOAT fMaxY = lbl_801984E8;
        TFLOAT *pf = m_pFloats54;
        for (TINT i = 0; i < m_iMaxPoints; i++) {
            if (fMinX > pf[0])
                fMinX = pf[0];
            if (fMaxX < pf[0])
                fMaxX = pf[0];
            if (fMinY > pf[1])
                fMinY = pf[1];
            if (fMaxY < pf[1])
                fMaxY = pf[1];
            pf += 2;
        }
        m_iSizeValid = 1;
    }
    a_rfWidth = m_fWidth;
    a_rfHeight = m_fHeight;
}

void T2GUIPolygon::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
}

void T2GUIPolygon::Render()
{
    T2GUIRenderer *pRenderer = (T2GUIRenderer *)lbl_80196140->GetUnk00();
    pRenderer->SetMaterial(m_pMaterial);
    pRenderer->SetColour(m_iColour);
    pRenderer->RenderTriStrip((TVector2 *)m_pFloats54, (TVector2 *)m_pFloats58, m_iMaxPoints);
    T2GUIElement::Render();
}
