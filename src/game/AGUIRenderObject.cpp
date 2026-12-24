// Unit 0x7F035068-0x7F035548: AGUIRenderObject
// (include/game/AGUIRenderObject.h).

#include <new>
#include "game/AGUIRenderObject.h"
#include "toshi/TRenderName.h"

TDEFINE_CLASS(AGUIRenderObject, TResource, 0x10000, 4);

AGUIRenderObject::AGUIRenderObject()
{
    m_oUnk2C.SetRenderObject(this);
    m_pUnk34 = TNULL;
    m_pUnk38 = TNULL;
    m_uiUnk3C = 0;
}

AGUIRenderObject::~AGUIRenderObject()
{
    if (m_pUnk34 != TNULL)
        delete m_pUnk34;
}

TBOOL AGUIRenderObject::CreateWithIndex(TUINT32 a_uiUnk3C)
{
    m_uiUnk3C = a_uiUnk3C;
    return TResource::Create();
}

void AGUIRenderObject::OnDestroy()
{
}

TViewport *AGUIRenderObject::GetViewport()
{
    return m_pUnk34;
}

TViewport *AGUIRenderObject::SetViewport(TViewport *a_pUnk34)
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

TGUIScreenView *AGUIRenderObject::SetGUISystem(TGUIScreenView *a_pUnk38)
{
    TGUIScreenView *pOld = m_pUnk38;
    m_pUnk38 = a_pUnk38;
    if (m_pUnk34 != TNULL && a_pUnk38 != TNULL) {
        TUnk7F035CA8 *pUnkCC = m_pUnk38->m_pUnkCC;
        TFLOAT fValue = m_pUnk34->Unk7F2B251C() / (TFLOAT)m_pUnk38->m_iUnk6C;
        pUnkCC->m_fUnk21C = fValue;
        pUnkCC->m_fUnk220 = m_pUnk34->Unk7F2B2528() / (TFLOAT)m_pUnk38->m_iUnk6E;
    }
    return pOld;
}

TGUIScreenView *AGUIRenderObject::GetGUISystem()
{
    return m_pUnk38;
}

void AGUIRenderHandler::SetRenderObject(AGUIRenderObject *a_pUnk4)
{
    m_pUnk4 = a_pUnk4;
}

AGUIRenderObject *AGUIRenderHandler::GetRenderObject()
{
    return m_pUnk4;
}

TINT AGUIRenderHandler::BeginGUI()
{
    TGUIScreenView *pUnk38 = GetRenderObject()->GetGUISystem();
    if (pUnk38 != TNULL)
        pUnk38->m_pUnkCC->Unk13();
    return 1;
}

TINT AGUIRenderHandler::PaintGUI()
{
    AGUIRenderObject *pUnk4 = GetRenderObject();
    TGUIScreenView *pUnk38 = pUnk4->GetGUISystem();
    if (pUnk38 != TNULL) {
        if (pUnk4->m_uiUnk3C == 0)
            pUnk38->Paint(TNULL);
        else if (pUnk38->m_pUnk144 != TNULL)
            pUnk38->Paint(pUnk38->m_pUnk144);
    }
    return 1;
}

TINT AGUIRenderHandler::EndGUI()
{
    TGUIScreenView *pUnk38 = GetRenderObject()->GetGUISystem();
    if (pUnk38 != TNULL)
        pUnk38->m_pUnkCC->Unk14();
    return 1;
}
