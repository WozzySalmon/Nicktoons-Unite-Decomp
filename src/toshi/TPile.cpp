// Unit 0x7F29463C-0x7F2948EC: TPile (include/toshi/TPile.h), as in
// OpenJPOG.

#include <new>
#include "toshi/TPile.h"
#include "toshi/TMemory.h"

TPile::TPile(TINT a_iBlockSize, TINT a_iSize, TUINT a_iFlags)
{
    m_iBlockSize = a_iBlockSize;
    m_iMaxBlocks = a_iSize / a_iBlockSize;
    m_iFlags = a_iFlags;
    m_iNumBlocks = 0;
    m_iCurrentBlock = 0;
    m_pBlockStart = TNULL;
    m_pBlockEnd = TNULL;
    m_pBlocksHead = TNULL;
    m_pBlocksTail = TNULL;
    m_iNumAllocs = 0;
    m_iWastedSpace = 0;
}

TPile::~TPile()
{
    Free();
}

void TPile::Free()
{
    while (m_pBlocksHead) {
        Block *pNext = m_pBlocksHead->m_pNext;
        delete m_pBlocksHead;
        m_pBlocksHead = pNext;
    }
    m_iNumBlocks = 0;
    Reset();
}

void TPile::Reset()
{
    if (m_pBlocksHead) {
        m_pBlockStart = (TCHAR *)m_pBlocksHead + 4;
        m_iCurrentBlock = 1;
        m_pBlockEnd = m_pBlockStart + m_iBlockSize;
    } else {
        m_pBlockStart = TNULL;
        m_pBlockEnd = TNULL;
        m_iCurrentBlock = 0;
    }
    m_pBlocksTail = m_pBlocksHead;
    m_iNumAllocs = 0;
    m_iWastedSpace = 0;
}

TBOOL TPile::RawIsInside(void *a_pRaw)
{
    Block *pBlock = m_pBlocksHead;
    while (pBlock != TNULL) {
        if (a_pRaw > (void *)pBlock && a_pRaw < (TCHAR *)pBlock + m_iBlockSize)
            return TTRUE;
        pBlock = pBlock->m_pNext;
    }
    return TFALSE;
}

void *TPile::RawAlloc(TINT a_iSize, TINT a_iAlignment)
{
    m_iNumAllocs++;
    TCHAR *pAligned = (TCHAR *)((TUINT)(m_pBlockStart + a_iAlignment - 1) & -a_iAlignment);
    m_pBlockStart = pAligned + a_iSize;
    if (m_pBlockStart > m_pBlockEnd) {
        if (m_iCurrentBlock >= m_iNumBlocks) {
            if (m_iMaxBlocks != 0 && m_iNumBlocks >= m_iMaxBlocks)
                return TNULL;

            Block *pBlock;
            if (m_iFlags & PILEFLAG_USEBLOCKALIGNMENT)
                pBlock = (Block *)TMemalign(32, (m_iBlockSize + 4 + 31) & ~31);
            else
                pBlock = (Block *)TMalloc(m_iBlockSize + 4, TNULL, TNULL, -1);

            pBlock->m_pNext = TNULL;
            if (m_pBlocksTail)
                m_pBlocksTail->m_pNext = pBlock;
            else
                m_pBlocksHead = pBlock;
            m_pBlocksTail = pBlock;
            m_iNumBlocks++;
        } else {
            m_pBlocksTail = m_pBlocksTail->m_pNext;
        }
        m_pBlockEnd = (TCHAR *)m_pBlocksTail + (m_iBlockSize + 4);
        m_iCurrentBlock++;
        pAligned = (TCHAR *)((TUINT)((TCHAR *)m_pBlocksTail + a_iAlignment + 3) & -a_iAlignment);
        m_pBlockStart = pAligned + a_iSize;
    }
    return pAligned;
}
