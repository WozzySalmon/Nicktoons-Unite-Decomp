// Unit 0x7F2B2624-0x7F2B2894: the GameCube TIndexFactoryResource
// (include/toshi/TIndexFactoryResource.h). TViewport's code is in
// src/toshi/TViewport.cpp and will be split into its own unit.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TRenderName.h"
#include "toshi/TIndexFactoryResource.h"
#include "toshi/TIndexPoolResource.h"
#include "toshi/TRenderInterface.h"

TDEFINE_CLASS(TIndexFactoryResource, TIndexFactoryResourceInterface, 0x10000, 4);

TIndexFactoryResource::TIndexFactoryResource() {}

TIndexFactoryResource::~TIndexFactoryResource() {}

TBOOL TIndexFactoryResource::Create(TIndexFactoryFormat *a_pIndexFormat, TUINT16 a_uiMaxStaticIndices,
                                    TUINT32 a_uiFlags)
{
    return TIndexFactoryResourceInterface::Create(a_pIndexFormat, a_uiMaxStaticIndices, a_uiFlags);
}

TIndexPoolResourceInterface *TIndexFactoryResource::CreatePoolResource(TUINT16 a_uiMaxStaticIndices, TUINT16 a_uiFlags)
{
    TIndexPoolResourceInterface *pPool = (TIndexPoolResourceInterface *)GetRenderer()->CreateResource(
        &TIndexPoolResource::ms_oClass, TNULL, this);
    pPool->Create(this, a_uiMaxStaticIndices, a_uiFlags);
    CreatePool(a_uiMaxStaticIndices, a_uiFlags);
    return pPool;
}
