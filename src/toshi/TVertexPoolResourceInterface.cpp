// Unit 0x7F2A7C78-0x7F2A7E70 (was toshi/TVertexPoolResourceInterface.cpp):
// TVertexPoolResourceInterface
// (include/toshi/TVertexPoolResourceInterface.h), as in OpenBarnyard.

#include <new>
#include "toshi/TVertexPoolResourceInterface.h"
#include "toshi/TRenderName.h"

TDEFINE_CLASS_NORUNTIME(TVertexPoolResourceInterface, TResource, 0x10000, 1);

TVertexPoolResourceInterface::TVertexPoolResourceInterface()
{
    m_pFactory = TNULL;
    m_uiFlags = 0;
    m_uiMaxVertices = 0;
    m_uiNumVertices = 0;
    m_uiLockCount = 0;
}

TVertexPoolResourceInterface::~TVertexPoolResourceInterface()
{
}

TBOOL TVertexPoolResourceInterface::Create(TVertexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxVertices,
                                          TUINT16 a_uiFlags)
{
    m_pFactory = a_pFactory;
    m_uiMaxVertices = a_uiMaxVertices;
    m_uiFlags = a_uiFlags;
    return TResource::Create();
}

void TVertexPoolResourceInterface::OnDestroy()
{
    m_pFactory->m_uiNumPools -= 1;
    TResource::OnDestroy();
}
