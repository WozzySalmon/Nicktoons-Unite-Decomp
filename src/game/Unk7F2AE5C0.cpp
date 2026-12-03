// Unit 0x7F2AE5C0-0x7F2AE894: TUnk7F2AE5C0 (include/game/TUnk7F2AE5C0.h), the
// picture of the GUI.

#include <new>
#include "game/TUnk7F2AE5C0.h"
#include "game/TUnk7F2AE894.h"
#include "game/TUnk7F2AECAC.h"

TUnk7F2AE5C0::TUnk7F2AE5C0() : m_pUnk4C(TNULL)
{
}

TUnk7F2AE5C0::~TUnk7F2AE5C0()
{
}

void TUnk7F2AE5C0::Unk7F2AE640(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fUnk34 = a_fWidth;
    m_fUnk38 = a_fHeight;
}

void TUnk7F2AE5C0::Unk7F2AE64C(TINT a_iValue)
{
    m_pUnk4C = (void *)a_iValue;
    m_aUV[0].Set(0.0f, 0.0f);
    m_aUV[1].Set(1.0f, 0.0f);
    m_aUV[2].Set(1.0f, 1.0f);
    m_aUV[3].Set(0.0f, 1.0f);
}

void TUnk7F2AE5C0::Unk7F2AE684(void *a_pUnk, const TFLOAT *a_pf0, const TFLOAT *a_pf1, const TFLOAT *a_pf2,
                               const TFLOAT *a_pf3)
{
    m_pUnk4C = a_pUnk;
    m_aUV[0] = *(const TVector2 *)a_pf0;
    m_aUV[1] = *(const TVector2 *)a_pf1;
    m_aUV[2] = *(const TVector2 *)a_pf2;
    m_aUV[3] = *(const TVector2 *)a_pf3;
}

void TUnk7F2AE5C0::Unk7F2AE6CC(const TVector2 *a_pUV0, const TVector2 *a_pUV1, const TVector2 *a_pUV2,
                               const TVector2 *a_pUV3)
{
    m_aUV[0] = *a_pUV0;
    m_aUV[1] = *a_pUV1;
    m_aUV[2] = *a_pUV2;
    m_aUV[3] = *a_pUV3;
}

void TUnk7F2AE5C0::Unk7F2AE710(const TUnk7F2AECAC *a_pEntry)
{
    m_pUnk4C = a_pEntry->m_pUnk18;
    const TFLOAT *pf = &a_pEntry->m_fUnk20;
    TVector2 *pDst = m_aUV;
    for (TINT i = 0; i < 4; i++) {
        pDst->Set(pf[-1], pf[0]);
        pDst++;
        pf += 2;
    }
}

void TUnk7F2AE5C0::Unk7F2AE748(TVector2 *a_pUV0, TVector2 *a_pUV1, TVector2 *a_pUV2, TVector2 *a_pUV3)
{
    *a_pUV0 = m_aUV[0];
    *a_pUV1 = m_aUV[1];
    *a_pUV2 = m_aUV[2];
    *a_pUV3 = m_aUV[3];
}

// The vector helpers the rectangle is worked out with (as inline functions
// their loads of the size come before the stores of the rectangle).
static inline void AddVector(TVector2 &a_rDst, const TVector2 &a_rSrc)
{
    a_rDst.x += a_rSrc.x;
    a_rDst.y += a_rSrc.y;
}

static inline void MultiplyVector(TVector2 &a_rDst, TFLOAT a_fScale)
{
    a_rDst.x *= a_fScale;
    a_rDst.y *= a_fScale;
}

void TUnk7F2AE5C0::Render()
{
    TUnk7F2AE894 *pRenderer = (TUnk7F2AE894 *)lbl_80196140->GetUnk00();
    pRenderer->SetMaterial(m_pUnk4C);
    pRenderer->Unk11(m_iUnk3C);
    TVector2 *pSize = (TVector2 *)&m_fUnk34;
    TVector2 vecMin;
    vecMin = *pSize;
    MultiplyVector(vecMin, -0.5f);
    TVector2 vecMax;
    vecMax = vecMin;
    AddVector(vecMax, *pSize);
    pRenderer->RenderRectangle(vecMin, vecMax, m_aUV[0], m_aUV[2]);
    TUnkGUIElement::Render();
}
