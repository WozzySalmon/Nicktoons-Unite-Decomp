// Unit 0x7F2AE338-0x7F2AE5C0: TUnk7F2AE338 (include/game/TUnk7F2AE338.h), a
// GUI element that draws a textured polygon from a list of points.

#include <new>
#include "game/TUnk7F2AE338.h"
#include "game/TUnk7F2AE894.h"
#include "toshi/TMemory.h"
#include "toshi/TVector2.h"

extern const TFLOAT lbl_801984E8 __asm__("lbl_801984E8");
extern const TFLOAT lbl_801984EC __asm__("lbl_801984EC");

TUnk7F2AE338::TUnk7F2AE338()
{
    m_pUnk4C = TNULL;
    m_iUnk50 = 0;
    m_pFloats54 = TNULL;
    m_pFloats58 = TNULL;
    m_iUnk5C = 0;
}

TUnk7F2AE338::~TUnk7F2AE338()
{
    if (m_pFloats58)
        delete[] m_pFloats58;
    if (m_pFloats54)
        delete[] m_pFloats54;
}

void TUnk7F2AE338::Unk7F2AE3F0(TINT a_iCount)
{
    m_iUnk50 = a_iCount;
    m_pFloats54 = (TFLOAT *)new TVector2[a_iCount];
    m_pFloats58 = (TFLOAT *)new TVector2[a_iCount];
}

TBOOL TUnk7F2AE338::Unk10(const TFLOAT *a_pfPoint)
{
    return TFALSE;
}

void TUnk7F2AE338::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    if (m_iUnk5C == 0) {
        TFLOAT fMinX = lbl_801984EC;
        TFLOAT fMaxX = lbl_801984E8;
        TFLOAT fMinY = lbl_801984EC;
        TFLOAT fMaxY = lbl_801984E8;
        TFLOAT *pf = m_pFloats54;
        for (TINT i = 0; i < m_iUnk50; i++) {
            if (!(fMinX <= pf[0]))
                fMinX = pf[0];
            if (!(fMaxX >= pf[0]))
                fMaxX = pf[0];
            if (!(fMinY <= pf[1]))
                fMinY = pf[1];
            if (!(fMaxY >= pf[1]))
                fMaxY = pf[1];
            pf += 2;
        }
        m_iUnk5C = 1;
    }
    a_rfWidth = m_fUnk34;
    a_rfHeight = m_fUnk38;
}

void TUnk7F2AE338::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
}

void TUnk7F2AE338::Render()
{
    TUnk7F2AE894 *pRenderer = (TUnk7F2AE894 *)lbl_80196140->GetUnk00();
    pRenderer->SetMaterial(m_pUnk4C);
    pRenderer->Unk11(m_iUnk3C);
    pRenderer->RenderTriStrip((TVector2 *)m_pFloats54, (TVector2 *)m_pFloats58, m_iUnk50);
    TUnkGUIElement::Render();
}
