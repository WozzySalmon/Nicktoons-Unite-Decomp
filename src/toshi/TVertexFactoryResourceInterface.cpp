// Unit 0x7F2A7A04-0x7F2A7C78 (the end of the old toshi/TTransformObject.cpp):
// TVertexFactoryResourceInterface
// (include/toshi/TVertexFactoryResourceInterface.h), as in OpenBarnyard.

#include <new>
#include "toshi/TVertexFactoryResourceInterface.h"
#include "toshi/TRenderName.h"

TDEFINE_CLASS_NORUNTIME(TVertexFactoryResourceInterface, TResource, 0x10000, 1);

TVertexFactoryResourceInterface::TVertexFactoryResourceInterface()
    : m_uiNumPools(0), m_uiMaxStaticVertices(0), m_uiFlags(0)
{
}

TVertexFactoryResourceInterface::~TVertexFactoryResourceInterface()
{
}

TBOOL TVertexFactoryResourceInterface::Create(TVertexFactoryFormat *a_pVertexFormat, TUINT16 a_uiMaxStaticVertices,
                                             TUINT32 a_uiFlags)
{
    m_VertexFormat = *a_pVertexFormat;
    m_uiMaxStaticVertices = a_uiMaxStaticVertices;
    m_uiFlags = a_uiFlags;
    return TResource::Create();
}

TVertexPoolResourceInterface *TVertexFactoryResourceInterface::CreatePool(TUINT16 a_uiMaxStaticVertices,
                                                                          TUINT32 a_uiFlags)
{
    m_uiNumPools += 1;
    return TNULL;
}
