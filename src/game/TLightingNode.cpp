// game/TLightingNode.cpp (0x7F2B0324-0x7F2B086C): TLightingNode, a scene node
// that installs its own lighting while its children render. It is the last
// of the twelve source files that were one unit (game/Unk7F2AE338.cpp).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TLightingNode.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TRenderContext.h"

TDEFINE_CLASS(TLightingNode, TSceneObject, 0x10000, 16);

TLightingNode::TLightingNode()
{
    m_vAmbientColour.Set(0.0f, 0.0f, 0.0f, 1.0f);
    m_vUnkC0.Set(0.5f, 0.5f, 0.5f, 1.0f);
    m_vUnkD0.Set(1.0f, 1.0f, 1.0f);
    m_vUnkDC.Set(0.6f, 0.4f);
}

TLightingNode::~TLightingNode()
{
}

TBOOL TLightingNode::Render(TScene &a_rScene)
{
    if (m_uiFlags & 2) {
        TRenderInterface *pRenderer = GetRenderer();
        TRenderContext *pContext = GetRenderer()->GetCurrentContext();
        TMatrix44 oOldDirection;
        TMatrix44 oOldColour;
        TVector4 vOldAmbient;
        TVector4 vOld180;
        TVector3 vOld190;
        TVector2 vOld19C;
        oOldDirection = pRenderer->m_LightDirection;
        oOldColour = pRenderer->m_LightColour;
        vOldAmbient = pContext->m_AmbientColor;
        vOld180 = pContext->m_vUnk180;
        vOld190 = pContext->m_vUnk190;
        vOld19C = pContext->m_vUnk19C;

        pRenderer->SetLightDirectionMatrix(m_oLightDirection);
        pRenderer->SetLightColourMatrix(m_oLightColour);
        pContext->m_AmbientColor = m_vAmbientColour;
        pContext->m_vUnk180 = m_vUnkC0;
        pContext->m_vUnk190 = m_vUnkD0;
        pContext->m_vUnk19C = m_vUnkDC;

        TBOOL bResult = TSceneObject::Render(a_rScene);

        pRenderer->SetLightDirectionMatrix(oOldDirection);
        pRenderer->SetLightColourMatrix(oOldColour);
        pContext->m_AmbientColor = vOldAmbient;
        pContext->m_vUnk180 = vOld180;
        pContext->m_vUnk190 = vOld190;
        pContext->m_vUnk19C = vOld19C;
        return bResult;
    }
    return TTRUE;
}
