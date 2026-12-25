// Unit 0x7F2AE5C0-0x7F2AE894: T2GUIRectangle (include/game/T2GUIRectangle.h), the
// picture of the GUI.

#include <new>
#include "game/T2GUIRectangle.h"
#include "game/T2GUIRenderer.h"
#include "game/T2GUITextureSection.h"

T2GUIRectangle::T2GUIRectangle() : m_pTexture(TNULL)
{
}

T2GUIRectangle::~T2GUIRectangle()
{
}

void T2GUIRectangle::Create(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fWidth = a_fWidth;
    m_fHeight = a_fHeight;
}

void T2GUIRectangle::SetWholeTexture(TINT a_iValue)
{
    m_pTexture = (void *)a_iValue;
    m_aUV[0].Set(0.0f, 0.0f);
    m_aUV[1].Set(1.0f, 0.0f);
    m_aUV[2].Set(1.0f, 1.0f);
    m_aUV[3].Set(0.0f, 1.0f);
}

void T2GUIRectangle::SetTextureAndUVs(void *a_pTexture, const TFLOAT *a_pf0, const TFLOAT *a_pf1, const TFLOAT *a_pf2,
                               const TFLOAT *a_pf3)
{
    m_pTexture = a_pTexture;
    m_aUV[0] = *(const TVector2 *)a_pf0;
    m_aUV[1] = *(const TVector2 *)a_pf1;
    m_aUV[2] = *(const TVector2 *)a_pf2;
    m_aUV[3] = *(const TVector2 *)a_pf3;
}

void T2GUIRectangle::SetUV(const TVector2 *a_pUV0, const TVector2 *a_pUV1, const TVector2 *a_pUV2,
                               const TVector2 *a_pUV3)
{
    m_aUV[0] = *a_pUV0;
    m_aUV[1] = *a_pUV1;
    m_aUV[2] = *a_pUV2;
    m_aUV[3] = *a_pUV3;
}

void T2GUIRectangle::SetMaterial(const T2GUITextureSection *a_pEntry)
{
    m_pTexture = a_pEntry->m_pMaterial;
    const TFLOAT *pf = &a_pEntry->m_fV0;
    TVector2 *pDst = m_aUV;
    for (TINT i = 0; i < 4; i++) {
        pDst->Set(pf[-1], pf[0]);
        pDst++;
        pf += 2;
    }
}

void T2GUIRectangle::GetUV(TVector2 *a_pUV0, TVector2 *a_pUV1, TVector2 *a_pUV2, TVector2 *a_pUV3)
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

void T2GUIRectangle::Render()
{
    T2GUIRenderer *pRenderer = (T2GUIRenderer *)g_pT2GUI->GetRenderer();
    pRenderer->SetMaterial(m_pTexture);
    pRenderer->SetColour(m_iColour);
    TVector2 *pSize = (TVector2 *)&m_fWidth;
    TVector2 vecMin;
    vecMin = *pSize;
    MultiplyVector(vecMin, -0.5f);
    TVector2 vecMax;
    vecMax = vecMin;
    AddVector(vecMax, *pSize);
    pRenderer->RenderRectangle(vecMin, vecMax, m_aUV[0], m_aUV[2]);
    T2GUIElement::Render();
}
