// Unit 0x7F2B5844-0x7F2B5AB4: the GameCube TVertexFactoryResource
// (include/toshi/TVertexFactoryResource.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TVertexFactoryResource.h"
#include "toshi/TVertexPoolResource.h"
#include "toshi/TGCBuffer.h"
#include "toshi/TViewport.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TTextureResourceHAL.h"
#include "toshi/TUtil.h"
#include "toshi/TVector4.h"
#include "toshi/TVector3.h"
#include "dolphin/gx.h"

TDEFINE_CLASS(TVertexFactoryResource, TVertexFactoryResourceInterface, 0x10000, 4);

TVertexFactoryResource::TVertexFactoryResource() {}

TVertexFactoryResource::~TVertexFactoryResource() {}

TBOOL TVertexFactoryResource::Create(TVertexFactoryFormat *a_pVertexFormat, TUINT16 a_uiMaxStaticVertices,
                                     TUINT32 a_uiFlags)
{
    return TVertexFactoryResourceInterface::Create(a_pVertexFormat, a_uiMaxStaticVertices, a_uiFlags);
}

TVertexPoolResourceInterface *TVertexFactoryResource::CreatePoolResource(TUINT16 a_uiMaxStaticVertices,
                                                                         TUINT16 a_uiFlags)
{
    TVertexPoolResourceInterface *pPool = (TVertexPoolResourceInterface *)GetRenderer()->CreateResource(
        &TVertexPoolResource::ms_oClass, TNULL, this);
    pPool->Create(this, a_uiMaxStaticVertices, a_uiFlags);
    CreatePool(a_uiMaxStaticVertices, a_uiFlags);
    return pPool;
}
