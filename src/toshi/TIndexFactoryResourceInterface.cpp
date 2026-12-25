// Unit 0x7F2A49DC-0x7F2A4BBC (was the end of toshi/TCameraObject.cpp):
// TIndexFactoryResourceInterface (include/toshi/TIndexFactoryResourceInterface.h),
// as in OpenBarnyard.

#include <new>
#include "toshi/TIndexFactoryResourceInterface.h"
#include "toshi/TRenderName.h"

TDEFINE_CLASS_NORUNTIME(TIndexFactoryResourceInterface, TResource, 0x10000, 1);

TIndexFactoryResourceInterface::TIndexFactoryResourceInterface()
{
    m_uiNumPools = 0;
    m_IndexFormat.m_uiIndexSize = 0;
    m_uiMaxStaticIndices = 0;
    m_uiFlags = 0;
}

TIndexFactoryResourceInterface::~TIndexFactoryResourceInterface()
{
}

TBOOL TIndexFactoryResourceInterface::Create(TIndexFactoryFormat *a_pIndexFormat, TUINT16 a_uiMaxStaticIndices,
                                            TUINT32 a_uiFlags)
{
    m_IndexFormat = *a_pIndexFormat;
    m_uiMaxStaticIndices = a_uiMaxStaticIndices;
    m_uiFlags = a_uiFlags;
    return TResource::Create();
}

TIndexPoolResourceInterface *TIndexFactoryResourceInterface::CreatePool(TUINT16 a_uiMaxStaticIndices,
                                                                        TUINT32 a_uiFlags)
{
    m_uiNumPools += 1;
    return TNULL;
}
