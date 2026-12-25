// Unit 0x7F035068-0x7F035548: AGUIRenderObject
// (include/game/AGUIRenderObject.h).

#include <new>
#include "game/AGUIRenderObject.h"
#include "toshi/TRenderName.h"

TDEFINE_CLASS(AGUIRenderObject, TResource, 0x10000, 4);

AGUIRenderObject::AGUIRenderObject()
{
    m_oUnk2C.SetRenderObject(this);
    m_pViewport = TNULL;
    m_pScreen = TNULL;
    m_uiIndex = 0;
}

AGUIRenderObject::~AGUIRenderObject()
{
    if (m_pViewport != TNULL)
        delete m_pViewport;
}

TBOOL AGUIRenderObject::CreateWithIndex(TUINT32 a_uiUnk3C)
{
    m_uiIndex = a_uiUnk3C;
    return TResource::Create();
}

void AGUIRenderObject::OnDestroy()
{
}

TViewport *AGUIRenderObject::GetViewport()
{
    return m_pViewport;
}

TViewport *AGUIRenderObject::SetViewport(TViewport *a_pUnk34)
{
    m_pViewport = a_pUnk34;
    if (a_pUnk34 != TNULL && m_pScreen != TNULL) {
        TGUIDisplayContextView *pUnkCC = m_pScreen->m_pDisplayContext;
        TFLOAT fValue = m_pViewport->GetWidth() / (TFLOAT)m_pScreen->m_iWidth;
        pUnkCC->m_fScaleX = fValue;
        pUnkCC->m_fScaleY = m_pViewport->GetHeight() / (TFLOAT)m_pScreen->m_iHeight;
    }
    return m_pViewport;
}

TGUIScreenView *AGUIRenderObject::SetGUISystem(TGUIScreenView *a_pUnk38)
{
    TGUIScreenView *pOld = m_pScreen;
    m_pScreen = a_pUnk38;
    if (m_pViewport != TNULL && a_pUnk38 != TNULL) {
        TGUIDisplayContextView *pUnkCC = m_pScreen->m_pDisplayContext;
        TFLOAT fValue = m_pViewport->GetWidth() / (TFLOAT)m_pScreen->m_iWidth;
        pUnkCC->m_fScaleX = fValue;
        pUnkCC->m_fScaleY = m_pViewport->GetHeight() / (TFLOAT)m_pScreen->m_iHeight;
    }
    return pOld;
}

TGUIScreenView *AGUIRenderObject::GetGUISystem()
{
    return m_pScreen;
}

void AGUIRenderHandler::SetRenderObject(AGUIRenderObject *a_pUnk4)
{
    m_pRenderObject = a_pUnk4;
}

AGUIRenderObject *AGUIRenderHandler::GetRenderObject()
{
    return m_pRenderObject;
}

TINT AGUIRenderHandler::BeginGUI()
{
    TGUIScreenView *pUnk38 = GetRenderObject()->GetGUISystem();
    if (pUnk38 != TNULL)
        pUnk38->m_pDisplayContext->Unk13();
    return 1;
}

TINT AGUIRenderHandler::PaintGUI()
{
    AGUIRenderObject *pUnk4 = GetRenderObject();
    TGUIScreenView *pUnk38 = pUnk4->GetGUISystem();
    if (pUnk38 != TNULL) {
        if (pUnk4->m_uiIndex == 0)
            pUnk38->Paint(TNULL);
        else if (pUnk38->m_pPaintContinuation != TNULL)
            pUnk38->Paint(pUnk38->m_pPaintContinuation);
    }
    return 1;
}

TINT AGUIRenderHandler::EndGUI()
{
    TGUIScreenView *pUnk38 = GetRenderObject()->GetGUISystem();
    if (pUnk38 != TNULL)
        pUnk38->m_pDisplayContext->Unk14();
    return 1;
}
