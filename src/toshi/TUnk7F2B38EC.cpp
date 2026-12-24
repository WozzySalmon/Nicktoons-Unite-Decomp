// Unit 0x7F2B38EC-0x7F2B3F60: the GX data buffers the vertex pools use
// (include/toshi/TUnk7F2B38EC.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TVertexFactoryResource.h"
#include "toshi/TVertexPoolResource.h"
#include "toshi/TUnk7F2B38EC.h"
#include "toshi/TViewport.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TUnk7F2B45F4.h"
#include "toshi/TUtil.h"
#include "toshi/TVector4.h"
#include "toshi/TVector3.h"
#include "dolphin/gx.h"

TUnk7F2B38EC::TUnk7F2B38EC()
{
    m_pNext = this;
    m_pPrev = this;
}

TUnk7F2B38EC::~TUnk7F2B38EC()
{
    m_pPrev->m_pNext = m_pNext;
    m_pNext->m_pPrev = m_pPrev;
    m_pNext = this;
    m_pPrev = this;
}

void TUnk7F2B38EC::Unk28() {}

void TUnk7F2B38EC::Destroy() { return; }

void TUnk7F2B38EC::Unk7F2B3964() {}

void TUnk7F2B38EC::ClearData()
{
    TUINT8 *p = (TUINT8 *)GetData();
    TUINT8 *pEnd = p + m_uiSize;
    while (p != pEnd) {
        *(long long *)p = 0;
        p += 8;
    }
}

TUnk7F2B39D4::TUnk7F2B39D4(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag)
{
    TUINT uiSize = (a_uiSize + 0x1F) & ~0x1F;
    m_pData = (TUINT8 *)TMemalign((a_uiAlignment + 0x1F) & ~0x1F, uiSize, TNULL);
    m_uiUnk0C = 0;
    m_uiSize = uiSize;
    m_uiFlags = a_bFlag;
}

TUnk7F2B39D4::~TUnk7F2B39D4() { TFree(m_pData); }

void *TUnk7F2B39D4::Lock()
{
    if (m_uiFlags & 1)
        ClearData();
    m_uiFlags = (m_uiFlags | 0x20000) & ~0x10000;
    return m_pData;
}

void TUnk7F2B39D4::Unlock()
{
    m_uiFlags = (m_uiFlags & ~0x20000) | 0x10000;
    Unk80015714(m_pData, m_uiSize);
}

void *TUnk7F2B39D4::GetData() { return m_pData; }

TUnk7F2B3B28::TUnk7F2B3B28(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag)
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

TUnk7F2B3B28::~TUnk7F2B3B28() { TFree(m_pData); }

void *TUnk7F2B3B28::Lock()
{
    m_uiCurrent++;
    if ((TINT)m_uiCurrent >= (TINT)m_uiNumBuffers)
        m_uiCurrent = 0;
    if (m_uiFlags & 1)
        ClearData();
    m_uiFlags = (m_uiFlags | 0x20000) & ~0x10000;
    return m_aBuffers[m_uiCurrent].m_pData;
}

void TUnk7F2B3B28::Unlock()
{
    m_uiFlags = (m_uiFlags & ~0x20000) | 0x10000;
    Unk80015714(m_pData, m_uiSize);
}

void *TUnk7F2B3B28::GetData() { return m_aBuffers[m_uiCurrent].m_pData; }

void TUnk7F2B3B28::Unk28()
{
    TUnk7F2B38EC::Unk28();
    m_aBuffers[m_uiCurrent].m_uiPad = m_uiUnk0C;
}

void TUnk7F2B3B28::Destroy()
{
    if (this)
        delete this;
}

TUnk7F2B3DA0::TUnk7F2B3DA0(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag)
{
    TUINT uiSize = (a_uiSize + 0x1F) & ~0x1F;
    m_uiFlags = a_bFlag;
    m_uiUnk1C = a_uiAlignment;
    m_pData = TNULL;
    m_uiUnk0C = 0;
    m_uiUnk20 = 0;
    m_uiSize = uiSize;
    m_pData = (TUINT8 *)TMemalign((a_uiAlignment + 0x1F) & ~0x1F, uiSize, TNULL);
}

TUnk7F2B3DA0::~TUnk7F2B3DA0() { TFree(m_pData); }

void *TUnk7F2B3DA0::Lock()
{
    if (m_uiFlags & 1)
        ClearData();
    m_uiFlags = (m_uiFlags | 0x20000) & ~0x10000;
    return m_pData;
}

void TUnk7F2B3DA0::Unlock()
{
    m_uiFlags = (m_uiFlags & ~0x20000) | 0x10000;
    Unk80015714(m_pData, m_uiSize);
}

void *TUnk7F2B3DA0::GetData() { return m_pData; }

void TUnk7F2B3DA0::Destroy()
{
    if (this)
        delete this;
}

void TUnk7F2B3DA0::Unk28() { TUnk7F2B38EC::Unk28(); }
