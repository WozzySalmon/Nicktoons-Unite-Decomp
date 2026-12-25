// Unit 0x7F1AA064-0x7F1AA454 (was game/AFxGlow.cpp): AFxGlow.

#include <new>
#include "game/AFxGlow.h"
#include "game/ANTWorldEntity.h"
#include "game/AModelInstance.h"
#include "game/AEntityParams.h"
#include "toshi/TVector4.h"

TDEFINE_CLASS(AFxGlow, ANTWorldEntityStaticMesh, 0x10000, 16);

AFxGlow::AFxGlow()
    : m_fGlowSize(-1.0f), m_iStartOn(1)
{
}

AFxGlow::~AFxGlow()
{
}

void AFxGlow::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntityStaticMesh::ProcessParams(a_pProperties);

    m_oStaticMesh.GetModel()->SetBlendModeAlpha();
    m_oStaticMesh.GetModel()->m_iFlags |= 0x10;

    TVector4 oVec(0.0f, 0.0f, 0.0f, 1.0f);
    m_oStaticMesh.GetModel()->SetBoundingSphere(oVec);

    TFLOAT fGlowOffset;
    a_pProperties->GetValue(fGlowOffset, "GlowOffset");
    a_pProperties->GetValue(m_fGlowSize, "GlowSize");

    m_oStaticMesh.m_vScale.Set(m_fGlowSize, fGlowOffset, m_fGlowSize, 1.0f);

    a_pProperties->GetValue(oVec, "AABBDimensions");
    for (TINT i = 0; i <= 2; i++) {
        TFLOAT &f = ((TFLOAT *)&oVec)[i];
        if (f == 0.0f)
            f = ((TFLOAT *)&oVec)[(i + 1) % 3];
    }

    TFLOAT *pScale = &fGlowOffset;
    TFLOAT *pOther = &m_fGlowSize;
    if (fGlowOffset < m_fGlowSize)
        pScale = pOther;
    oVec.Multiply(*pScale);

    SetHalfSize(oVec);
    a_pProperties->GetIntAsBool(m_iStartOn, "StartOn");
}

void AFxGlow::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    m_iStartOn ^= 1;
    SetVisible(m_iStartOn);
}
