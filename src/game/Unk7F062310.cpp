// Unit 0x7F062284-0x7F062634.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRenderInterface.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F053798.h"
#include "game/TUnk80195870.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TTRB.h"
#include "toshi/TModel.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "game/AModelLoader.h"
#include "game/ASkinShader.h"
#include "game/ASkinMesh.h"
#include "game/ASkinMaterialHAL.h"
#include "game/AWorldShader.h"
#include "game/AWorldMesh.h"
#include "game/AWorldShaderHAL.h"
#include "game/AFXShader.h"
#include "game/AFXMesh.h"
#include "game/AFXShaderHAL.h"
#include "game/AGUITextureFactory.h"
#include "game/TUnk7F060BF0.h"
#include "game/TUnk7F062634.h"
#include "game/TUnk7F0613D4.h"
#include "toshi/TVertexFactoryResourceInterface.h"
#include "toshi/TIndexFactoryResourceInterface.h"
#include "toshi/TScene.h"
#include "dolphin/gx.h"
#include "toshi/TFile.h"
#include "game/ASkinMaterial.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TUnk7F2B45F4.h"

TBOOL TUnk7F062284::Unk7F062284()
{
    TRenderGCInterface *pRender = new TRenderGCInterface;
    pRender->m_bCreateSystemResources = TFALSE;
    pRender->Create();
    pRender->CreateDisplay(TNULL);
    Unk7F062310();
    return TTRUE;
}

TBOOL TUnk7F062284::Unk7F062310()
{
    TRenderInterface *pRender = TRenderInterface::ms_pSingleton;
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "VFactories", TNULL), 0);
    TVertexFactoryFormat oFormat;
    const TClass *pVertexClass = TClass::Find("TVertexFactoryResource", TNULL);
    TResource *pVertexFactory = pRender->CreateResource(pVertexClass, "VFSYSVNDUV1", pRender->GetSystemResource(0));
    pRender->SetResourceExplicit(pVertexFactory, 1);
    oFormat.m_uiNumStreams = 3;
    oFormat.m_aStreamFormats[0].m_uiVertexSize = 0xC;
    oFormat.m_aStreamFormats[0].m_Unk = 0;
    oFormat.m_aStreamFormats[1].m_uiVertexSize = 4;
    oFormat.m_aStreamFormats[1].m_Unk = 0;
    oFormat.m_aStreamFormats[2].m_uiVertexSize = 8;
    oFormat.m_aStreamFormats[2].m_Unk = 0;
    static_cast<TVertexFactoryResourceInterface *>(pVertexFactory)->Create(&oFormat, 10000, 0);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "Shaders", TNULL), 0xB);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "IFactories", TNULL), 9);
    const TClass *pIndexClass = TClass::Find("TIndexFactoryResource", TNULL);
    pRender->SetResourceExplicit(pRender->CreateResource(pIndexClass, "IFSYS", pRender->GetSystemResource(9)), 0xA);
    TIndexFactoryFormat oIndexFormat;
    oIndexFormat.m_uiIndexSize = 6;
    static_cast<TIndexFactoryResourceInterface *>(pRender->GetSystemResource(0xA))->Create(&oIndexFormat, 10000, 0);
    TResource *pStorage = pRender->CreateResource(&TNullResource::ms_oClass, "Storage", TNULL);
    pRender->SetResourceExplicit(pStorage, 0x15);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "Meshes", pStorage), 0x16);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "Textures", pStorage), 0x17);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "Sounds", pStorage), 0x18);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "GFXFiles", pStorage), 0x19);
    TResource *pScene = pRender->CreateResource(&TScene::ms_oClass, "Scene", TNULL);
    pRender->SetResourceExplicit(pScene, 0x1A);
    pScene->Create();
    return TTRUE;
}
