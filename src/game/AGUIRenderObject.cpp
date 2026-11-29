// Unit 0x7F035068-0x7F035548: AGUIRenderObject
// (include/game/AGUIRenderObject.h).

#include <new>
#include "game/AGUIRenderObject.h"
#include "toshi/TRenderName.h"

TDEFINE_CLASS(AGUIRenderObject, TResource, 0x10000, 4);

AGUIRenderObject::AGUIRenderObject()
{
    m_oUnk2C.Unk7F03534C(this);
    m_pUnk34 = TNULL;
    m_pUnk38 = TNULL;
    m_uiUnk3C = 0;
}

AGUIRenderObject::~AGUIRenderObject()
{
    if (m_pUnk34 != TNULL)
        m_pUnk34->Unk00(3);
}

TBOOL AGUIRenderObject::Unk08(TUINT32 a_uiUnk3C)
{
    m_uiUnk3C = a_uiUnk3C;
    return TResource::Create();
}

void AGUIRenderObject::OnDestroy()
{
}

TUnk7F2B1F6C *AGUIRenderObject::Unk7F0351C4()
{
    return m_pUnk34;
}

TUnk7F2B1F6C *AGUIRenderObject::Unk7F0351CC(TUnk7F2B1F6C *a_pUnk34)
{
    m_pUnk34 = a_pUnk34;
    if (a_pUnk34 != TNULL && m_pUnk38 != TNULL) {
        TUnk7F035CA8 *pUnkCC = m_pUnk38->m_pUnkCC;
        TFLOAT fValue = m_pUnk34->Unk7F2B251C() / (TFLOAT)m_pUnk38->m_iUnk6C;
        pUnkCC->m_fUnk21C = fValue;
        pUnkCC->m_fUnk220 = m_pUnk34->Unk7F2B2528() / (TFLOAT)m_pUnk38->m_iUnk6E;
    }
    return m_pUnk34;
}

TUnk7F035288 *AGUIRenderObject::Unk7F035288(TUnk7F035288 *a_pUnk38)
{
    TUnk7F035288 *pOld = m_pUnk38;
    m_pUnk38 = a_pUnk38;
    if (m_pUnk34 != TNULL && a_pUnk38 != TNULL) {
        TUnk7F035CA8 *pUnkCC = m_pUnk38->m_pUnkCC;
        TFLOAT fValue = m_pUnk34->Unk7F2B251C() / (TFLOAT)m_pUnk38->m_iUnk6C;
        pUnkCC->m_fUnk21C = fValue;
        pUnkCC->m_fUnk220 = m_pUnk34->Unk7F2B2528() / (TFLOAT)m_pUnk38->m_iUnk6E;
    }
    return pOld;
}

TUnk7F035288 *AGUIRenderObject::Unk7F035344()
{
    return m_pUnk38;
}

void TUnk7F03534C::Unk7F03534C(AGUIRenderObject *a_pUnk4)
{
    m_pUnk4 = a_pUnk4;
}

AGUIRenderObject *TUnk7F03534C::Unk7F035354()
{
    return m_pUnk4;
}

TINT TUnk7F03534C::Unk7F03535C()
{
    TUnk7F035288 *pUnk38 = Unk7F035354()->Unk7F035344();
    if (pUnk38 != TNULL)
        pUnk38->m_pUnkCC->Unk13();
    return 1;
}

TINT TUnk7F03534C::Unk7F0353A8()
{
    AGUIRenderObject *pUnk4 = Unk7F035354();
    TUnk7F035288 *pUnk38 = pUnk4->Unk7F035344();
    if (pUnk38 != TNULL) {
        if (pUnk4->m_uiUnk3C == 0)
            pUnk38->Unk7F266CE8(0);
        else if (pUnk38->m_iUnk144 != 0)
            pUnk38->Unk7F266CE8(pUnk38->m_iUnk144);
    }
    return 1;
}

TINT TUnk7F03534C::Unk7F03540C()
{
    TUnk7F035288 *pUnk38 = Unk7F035354()->Unk7F035344();
    if (pUnk38 != TNULL)
        pUnk38->m_pUnkCC->Unk14();
    return 1;
}
