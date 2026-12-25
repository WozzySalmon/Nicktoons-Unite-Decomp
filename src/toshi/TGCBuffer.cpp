// Unit 0x7F2B38EC-0x7F2B3F60: the GX data buffers the vertex pools use
// (include/toshi/TGCBuffer.h).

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

TGCBuffer::TGCBuffer()
{
    m_pNext = this;
    m_pPrev = this;
}

TGCBuffer::~TGCBuffer()
{
    m_pPrev->m_pNext = m_pNext;
    m_pNext->m_pPrev = m_pPrev;
    m_pNext = this;
    m_pPrev = this;
}

void TGCBuffer::Unk28() {}

void TGCBuffer::Destroy() { return; }

void TGCBuffer::Unk7F2B3964() {}

void TGCBuffer::ClearData()
{
    TUINT8 *p = (TUINT8 *)GetData();
    TUINT8 *pEnd = p + m_uiSize;
    while (p != pEnd) {
        *(long long *)p = 0;
        p += 8;
    }
}

TGCSingleBuffer::TGCSingleBuffer(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag)
{
    TUINT uiSize = (a_uiSize + 0x1F) & ~0x1F;
    m_pData = (TUINT8 *)TMemalign((a_uiAlignment + 0x1F) & ~0x1F, uiSize, TNULL);
    m_uiUnk0C = 0;
    m_uiSize = uiSize;
    m_uiFlags = a_bFlag;
}

TGCSingleBuffer::~TGCSingleBuffer() { TFree(m_pData); }

void *TGCSingleBuffer::Lock()
{
    if (m_uiFlags & 1)
        ClearData();
    m_uiFlags = (m_uiFlags | 0x20000) & ~0x10000;
    return m_pData;
}

void TGCSingleBuffer::Unlock()
{
    m_uiFlags = (m_uiFlags & ~0x20000) | 0x10000;
    DCFlushRange(m_pData, m_uiSize);
}

void *TGCSingleBuffer::GetData() { return m_pData; }

TGCDoubleBuffer::TGCDoubleBuffer(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag)
{
    TUINT uiSize = (a_uiSize + 0x1F) & ~0x1F;
    TUINT uiAlignment = a_uiAlignment;
    TUINT uiStride = (uiSize + uiAlignment - 1) & -uiAlignment;

    m_uiNumBuffers = 2;
    m_uiCurrent = 0;
    TUINT8 *pData = (TUINT8 *)TMemalign((uiAlignment + 0x1F) & ~0x1F, (uiStride << 1) + 0x1F & ~0x1F, TNULL);
    m_uiUnk0C = 0;
    m_uiSize = uiSize;
    m_uiFlags = a_bFlag;
    m_pData = pData;
    TUINT8 *p = pData;
    for (TINT i = 0; i < m_uiNumBuffers; i++) {
        m_aBuffers[i].m_pData = p;
        m_aBuffers[i].m_uiPad = 0;
        p += uiStride;
    }
}

TGCDoubleBuffer::~TGCDoubleBuffer() { TFree(m_pData); }

void *TGCDoubleBuffer::Lock()
{
    m_uiCurrent++;
    if ((TINT)m_uiCurrent >= (TINT)m_uiNumBuffers)
        m_uiCurrent = 0;
    if (m_uiFlags & 1)
        ClearData();
    m_uiFlags = (m_uiFlags | 0x20000) & ~0x10000;
    return m_aBuffers[m_uiCurrent].m_pData;
}

void TGCDoubleBuffer::Unlock()
{
    m_uiFlags = (m_uiFlags & ~0x20000) | 0x10000;
    DCFlushRange(m_pData, m_uiSize);
}

void *TGCDoubleBuffer::GetData() { return m_aBuffers[m_uiCurrent].m_pData; }

void TGCDoubleBuffer::Unk28()
{
    TGCBuffer::Unk28();
    m_aBuffers[m_uiCurrent].m_uiPad = m_uiUnk0C;
}

void TGCDoubleBuffer::Destroy()
{
    if (this)
        delete this;
}

TGCImmediateBuffer::TGCImmediateBuffer(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag)
{
    TUINT uiSize = (a_uiSize + 0x1F) & ~0x1F;
    m_uiFlags = a_bFlag;
    m_uiAlignment = a_uiAlignment;
    m_pData = TNULL;
    m_uiUnk0C = 0;
    m_uiUnk20 = 0;
    m_uiSize = uiSize;
    m_pData = (TUINT8 *)TMemalign((a_uiAlignment + 0x1F) & ~0x1F, uiSize, TNULL);
}

TGCImmediateBuffer::~TGCImmediateBuffer() { TFree(m_pData); }

void *TGCImmediateBuffer::Lock()
{
    if (m_uiFlags & 1)
        ClearData();
    m_uiFlags = (m_uiFlags | 0x20000) & ~0x10000;
    return m_pData;
}

void TGCImmediateBuffer::Unlock()
{
    m_uiFlags = (m_uiFlags & ~0x20000) | 0x10000;
    DCFlushRange(m_pData, m_uiSize);
}

void *TGCImmediateBuffer::GetData() { return m_pData; }

void TGCImmediateBuffer::Destroy()
{
    if (this)
        delete this;
}

void TGCImmediateBuffer::Unk28() { TGCBuffer::Unk28(); }
