// Unit 0x7F2AE338-0x7F2AE5C0: T2GUIPolygon (include/game/T2GUIPolygon.h), a
// GUI element that draws a textured polygon from a list of points.

#include <new>
#include "game/T2GUIPolygon.h"
#include "game/T2GUIRenderer.h"
#include "toshi/TMemory.h"
#include "toshi/TVector2.h"

extern const TFLOAT g_fMinFloat __asm__("g_fMinFloat");
extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");

T2GUIPolygon::T2GUIPolygon()
{
    m_pMaterial = TNULL;
    m_iMaxPoints = 0;
    m_pVertices = TNULL;
    m_pUVs = TNULL;
    m_iSizeValid = 0;
}

T2GUIPolygon::~T2GUIPolygon()
{
    if (m_pUVs)
        delete[] m_pUVs;
    if (m_pVertices)
        delete[] m_pVertices;
}

void T2GUIPolygon::CreateBuffers(TINT a_iCount)
{
    m_iMaxPoints = a_iCount;
    m_pVertices = (TFLOAT *)new TVector2[a_iCount];
    m_pUVs = (TFLOAT *)new TVector2[a_iCount];
}

TBOOL T2GUIPolygon::IsPointInside(const TFLOAT *a_pfPoint)
{
    return TFALSE;
}

void T2GUIPolygon::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    if (m_iSizeValid == 0) {
        TFLOAT fMinX = g_fMaxFloat;
        TFLOAT fMaxX = g_fMinFloat;
        TFLOAT fMinY = g_fMaxFloat;
        TFLOAT fMaxY = g_fMinFloat;
        TFLOAT *pf = m_pVertices;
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
    T2GUIRenderer *pRenderer = (T2GUIRenderer *)g_pT2GUI->GetUnk00();
    pRenderer->SetMaterial(m_pMaterial);
    pRenderer->SetColour(m_iColour);
    pRenderer->RenderTriStrip((TVector2 *)m_pVertices, (TVector2 *)m_pUVs, m_iMaxPoints);
    T2GUIElement::Render();
}
