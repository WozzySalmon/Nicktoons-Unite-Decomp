// Unit 0x7F2B17C0-0x7F2B1AA0: TScene (include/toshi/TScene.h), the renderer's
// scene resource, as in OpenJPOG.

#include <new>
#include "toshi/TRenderInterface.h"
#include "toshi/TRenderName.h"
#include "toshi/TScene.h"

TDEFINE_CLASS(TScene, TResource, 0x10000, 16);

TScene::TScene()
    : m_bInScene(TFALSE), m_uiSceneStamp(0), m_uiUnk34(0), m_uiUnk38(0), m_uiUnk3C(0), m_uiUnk40(0),
      m_fDeltaTime(0.0f), m_fAbsTime(0.0f)
{
    m_oRenderMatrix.Top().Identity();
    for (TINT i = 4; i >= 0; i--)
        m_aCamera[i] = TNULL;
}

TScene::~TScene()
{
    for (TINT i = 0; i < 5; i++)
        if (m_aCamera[i])
            delete m_aCamera[i];
}

TBOOL TScene::Create()
{
    TNullResource *pNull = (TNullResource *)GetRenderer()->CreateResource(&TNullResource::ms_oClass, "ViewportNULL", this);
    m_pViewportRoot = (TNullSceneResource *)GetRenderer()->CreateResource(&TNullSceneResource::ms_oClass, "Viewports", pNull);
    return TResource::Create();
}
