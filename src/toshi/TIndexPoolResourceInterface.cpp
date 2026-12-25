// Unit 0x7F2A4BBC-0x7F2A4DB4 (was toshi/TIndexPoolResourceInterface.cpp):
// TIndexPoolResourceInterface (include/toshi/TIndexPoolResourceInterface.h),
// as in OpenBarnyard.

#include <new>
#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TIndexFactoryResourceInterface.h"
#include "toshi/TRenderName.h"

TDEFINE_CLASS_NORUNTIME(TIndexPoolResourceInterface, TResource, 0x10000, 1);

TIndexPoolResourceInterface::TIndexPoolResourceInterface()
{
    m_pFactory = TNULL;
    m_uiFlags = 0;
    m_uiMaxIndices = 0;
    m_uiNumIndices = 0;
    m_uiLockCount = 0;
}

TIndexPoolResourceInterface::~TIndexPoolResourceInterface()
{
}

TBOOL TIndexPoolResourceInterface::Create(TIndexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxIndices,
                                         TUINT16 a_uiFlags)
{
    m_pFactory = a_pFactory;
    m_uiMaxIndices = a_uiMaxIndices;
    m_uiFlags = a_uiFlags;
    return TResource::Create();
}

// Unlike OpenBarnyard's, it calls TResource's.
void TIndexPoolResourceInterface::OnDestroy()
{
    m_pFactory->m_uiNumPools -= 1;
    TResource::OnDestroy();
}
