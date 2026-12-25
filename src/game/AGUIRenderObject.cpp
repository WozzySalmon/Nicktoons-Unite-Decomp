// Unit 0x7F035068-0x7F035548: AGUIRenderObject
// (include/game/AGUIRenderObject.h).

#include <new>
#include "game/AGUIRenderObject.h"
#include "game/AGUIDisplayContext.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TRenderName.h"

TDEFINE_CLASS(AGUIRenderObject, TResource, 0x10000, 4);

AGUIRenderObject::AGUIRenderObject()
{
    m_oRenderHandler.SetRenderObject(this);
    m_pViewport = TNULL;
    m_pScreen = TNULL;
    m_uiIndex = 0;
}

AGUIRenderObject::~AGUIRenderObject()
{
    if (m_pViewport != TNULL)
        delete m_pViewport;
}

TBOOL AGUIRenderObject::CreateWithIndex(TUINT32 a_uiIndex)
{
    m_uiIndex = a_uiIndex;
    return TResource::Create();
}

void AGUIRenderObject::OnDestroy()
{
}

TViewport *AGUIRenderObject::GetViewport()
{
    return m_pViewport;
}

TViewport *AGUIRenderObject::SetViewport(TViewport *a_pViewport)
{
    m_pViewport = a_pViewport;
    if (a_pViewport != TNULL && m_pScreen != TNULL) {
        AGUIDisplayContext *pContext = (AGUIDisplayContext *)m_pScreen->m_pDisplayContext;
        TFLOAT fValue = m_pViewport->GetWidth() / (TFLOAT)m_pScreen->m_iWidth;
        pContext->m_fScaleX = fValue;
        pContext->m_fScaleY = m_pViewport->GetHeight() / (TFLOAT)m_pScreen->m_iHeight;
    }
    return m_pViewport;
}

TGUIScreen *AGUIRenderObject::SetGUISystem(TGUIScreen *a_pScreen)
{
    TGUIScreen *pOld = m_pScreen;
    m_pScreen = a_pScreen;
    if (m_pViewport != TNULL && a_pScreen != TNULL) {
        AGUIDisplayContext *pContext = (AGUIDisplayContext *)m_pScreen->m_pDisplayContext;
        TFLOAT fValue = m_pViewport->GetWidth() / (TFLOAT)m_pScreen->m_iWidth;
        pContext->m_fScaleX = fValue;
        pContext->m_fScaleY = m_pViewport->GetHeight() / (TFLOAT)m_pScreen->m_iHeight;
    }
    return pOld;
}

TGUIScreen *AGUIRenderObject::GetGUISystem()
{
    return m_pScreen;
}

void AGUIRenderHandler::SetRenderObject(AGUIRenderObject *a_pRenderObject)
{
    m_pRenderObject = a_pRenderObject;
}

AGUIRenderObject *AGUIRenderHandler::GetRenderObject()
{
    return m_pRenderObject;
}

TINT AGUIRenderHandler::BeginGUI(TViewport *a_pViewport)
{
    TGUIScreen *pScreen = GetRenderObject()->GetGUISystem();
    if (pScreen != TNULL)
        pScreen->m_pDisplayContext->BeginScene();
    return 1;
}

TINT AGUIRenderHandler::PaintGUI(TViewport *a_pViewport)
{
    AGUIRenderObject *pRenderObject = GetRenderObject();
    TGUIScreen *pScreen = pRenderObject->GetGUISystem();
    if (pScreen != TNULL) {
        if (pRenderObject->m_uiIndex == 0)
            pScreen->Paint(TNULL);
        else if (pScreen->m_pPaintContinuation != TNULL)
            pScreen->Paint(pScreen->m_pPaintContinuation);
    }
    return 1;
}

TINT AGUIRenderHandler::EndGUI(TViewport *a_pViewport)
{
    TGUIScreen *pScreen = GetRenderObject()->GetGUISystem();
    if (pScreen != TNULL)
        pScreen->m_pDisplayContext->EndScene();
    return 1;
}
