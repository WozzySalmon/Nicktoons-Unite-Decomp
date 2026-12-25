// Unit 0x7F2B5AB4-0x7F2B6120 (was toshi/TVertexPoolResource.cpp): the GameCube
// TVertexPoolResource (include/toshi/TVertexPoolResource.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TRenderName.h"
#include "toshi/TVertexFactoryResourceInterface.h"
#include "toshi/TVertexPoolResource.h"
#include "toshi/TUtil.h"

TDEFINE_CLASS(TVertexPoolResource, TVertexPoolResourceInterface, 0x10000, 4);

TVertexPoolResource::TVertexPoolResource() : m_pBuffer(TNULL)
{
    for (TUINT i = 0; i < 8; i++)
        m_auiOffsets[i] = 0;
}

TVertexPoolResource::~TVertexPoolResource() {}

TBOOL TVertexPoolResource::Create(TVertexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxVertices,
                                  TUINT16 a_uiFlags)
{
    if (!TVertexPoolResourceInterface::Create(a_pFactory, a_uiMaxVertices, a_uiFlags))
        return TFALSE;

    TBOOL bFlag = TFALSE;
    TVertexFactoryResourceInterface *pFactory = GetFactory();
    TUINT uiNumStreams = pFactory->m_VertexFormat.m_uiNumStreams;
    TUINT32 uiSize = 0;
    for (TUINT i = 0; i < uiNumStreams; i++) {
        m_auiOffsets[i] = uiSize;
        uiSize += (pFactory->m_VertexFormat.m_aStreamFormats[i].m_uiVertexSize * a_uiMaxVertices + 0x1F) & ~0x1F;
    }

    if (a_uiFlags & 0x8)
        bFlag |= TTRUE;
    TUINT uiType = m_uiFlags & 7;

    switch (uiType) {
        case 1:
            m_pBuffer = new TGCSingleBuffer(uiSize, 0x20, bFlag);
            break;
        case 2:
            m_pBuffer = new TGCDoubleBuffer(uiSize, 0x20, bFlag);
            break;
        case 4:
            m_pBuffer = new TGCImmediateBuffer(uiSize, 0x20, bFlag);
            break;
    }

    return TTRUE;
}

void TVertexPoolResource::OnDestroy()
{
    if (m_pBuffer) {
        m_pBuffer->Destroy();
        m_pBuffer = TNULL;
    }
    TVertexPoolResourceInterface::OnDestroy();
}

TBOOL TVertexPoolResource::Validate()
{
    TUINT8 eState = m_eState;
    TUINT32 bValid;
    if ((eState & 2) == 0)
        bValid = 0;
    else
        bValid = eState & 1;
    TBOOL bResult = TTRUE;
    if (bValid != 1)
        bResult = TResource::Validate();
    return bResult;
}

void TVertexPoolResource::Invalidate()
{
    TUINT8 eState = m_eState;
    TUINT32 bValid;
    if ((eState & 2) == 0)
        bValid = 0;
    else
        bValid = eState & 1;
    if (bValid == 1)
        m_eState &= ~STATE_VALID;
}

TBOOL TVertexPoolResource::Lock(LockBuffer *a_pLockBuffer)
{
    TINT iLockCount = m_uiLockCount + 1;
    m_uiLockCount = (TUINT16)iLockCount;
    if ((TUINT16)iLockCount == 1) {
        TUINT uiType = m_uiFlags & 7;
        switch (uiType) {
            case 1:
                break;
            case 2:
                Validate();
                break;
            case 4:
                Validate();
                break;
        }

        TUINT8 *pBase = (TUINT8 *)m_pBuffer->Lock();
        TUINT uiNumStreams = GetFactory()->m_VertexFormat.m_uiNumStreams;
        a_pLockBuffer->uiNumStreams = uiNumStreams;
        for (TUINT i = 0; i < uiNumStreams; i++)
            a_pLockBuffer->apStreams[i] = pBase + m_auiOffsets[i];
        return TTRUE;
    }
    return TFALSE;
}

void TVertexPoolResource::Unlock(TUINT16 a_uiNewNumVertices)
{
    if (m_uiLockCount == 0)
        return;
    if (--m_uiLockCount != 0)
        return;

    m_uiNumVertices = a_uiNewNumVertices;

    TUINT8 *pBase = (TUINT8 *)m_pBuffer->GetData();
    TVertexFactoryFormat *pFormat = &GetFactory()->m_VertexFormat;
    TUINT uiNumStreams = pFormat->m_uiNumStreams;
    for (TUINT i = 0; i < uiNumStreams; i++) {
        TUINT32 uiSize = m_uiNumVertices * pFormat->m_aStreamFormats[i].m_uiVertexSize;
        TUINT32 uiPad = ((uiSize + 0x1F) & ~0x1F) - uiSize;

        if (uiPad)
            TUtil::MemSet(pBase + m_auiOffsets[i] + uiSize, 0, uiPad);
    }

    m_pBuffer->Unlock();
}

TUINT8 *TVertexPoolResource::GetStreamData(TUINT a_uiStream)
{
    return (TUINT8 *)m_pBuffer->GetData() + m_auiOffsets[a_uiStream];
}

TVertexFactoryResourceInterface *TVertexPoolResource::GetFactory() const
{
    return m_pFactory;
}
