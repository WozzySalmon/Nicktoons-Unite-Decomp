// Unit 0x7F1AA064-0x7F1AA454 (was game/Unk7F1AA064.cpp): AFxGlow.

#include <new>
#include "game/AFxGlow.h"
#include "game/ANTWorldEntity.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F069E78.h"
#include "toshi/TVector4.h"

TDEFINE_CLASS(AFxGlow, ANTWorldEntityStaticMesh, 0x10000, 16);

AFxGlow::AFxGlow()
    : m_fGlowSize(-1.0f), m_iStartOn(1)
{
}

inline AFxGlow::~AFxGlow()
{
}

void AFxGlow::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntityStaticMesh::Unk7F0828CC(a_pProperties);

    TUnk7F059C10 *pUnk = &m_oUnkD0;
    pUnk->m_pUnk2C->Unk7F05C808();
    pUnk->m_pUnk2C->m_uiUnk14 |= 0x10;

    TVector4 oVec(0.0f, 0.0f, 0.0f, 1.0f);
    AModelInstance *pModel = pUnk->m_pUnk2C;
    pModel->Unk7F05D2F0(oVec);

    TFLOAT fGlowOffset;
    a_pProperties->Unk7F069E78(fGlowOffset, "GlowOffset");
    a_pProperties->Unk7F069E78(m_fGlowSize, "GlowSize");

    m_oUnkD0.m_vUnk10.Set(m_fGlowSize, fGlowOffset, m_fGlowSize, 1.0f);

    a_pProperties->Unk7F069EB8(oVec, "AABBDimensions");
    for (TINT i = 0; i <= 2; i++) {
        TFLOAT &f = ((TFLOAT *)&oVec)[i];
        if (f == 0.0f)
            f = ((TFLOAT *)&oVec)[(i + 1) % 3];
    }

    TFLOAT *pScale = &fGlowOffset;
    TFLOAT *pOther = &m_fGlowSize;
    if (!(fGlowOffset >= m_fGlowSize))
        pScale = pOther;
    oVec.Multiply(*pScale);

    Unk7F082B04(oVec);
    a_pProperties->Unk7F069CC4(m_iStartOn, "StartOn");
}

void AFxGlow::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    m_iStartOn ^= 1;
    Unk7F08461C(m_iStartOn);
}
