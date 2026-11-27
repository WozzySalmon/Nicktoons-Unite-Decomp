#ifndef TOSHI_TPILE_H
#define TOSHI_TPILE_H

#include "toshi/Defines.h"

// A pile allocator (0x2C bytes): it hands out memory from blocks of
// m_iBlockSize bytes and frees it only all at once. As in OpenJPOG's TPile,
// but the block pointers advance in bytes. The code is in
// src/toshi/TPile.cpp.
class TPile {
public:
    enum PileFlags {
        PILEFLAG_USEBLOCKALIGNMENT = 1 // blocks are 32-byte aligned
    };

    struct Block {
        Block *m_pNext;
    };

    TPile(TINT a_iBlockSize, TINT a_iSize, TUINT a_iFlags);
    ~TPile();

    void Free();
    void Reset();
    TBOOL RawIsInside(void *a_pRaw);
    void *RawAlloc(TINT a_iSize, TINT a_iAlignment);

    TINT m_iBlockSize;    // 0x0
    TINT m_iMaxBlocks;    // 0x4
    TUINT m_iFlags;       // 0x8
    TINT m_iNumBlocks;    // 0xC
    TINT m_iCurrentBlock; // 0x10
    TCHAR *m_pBlockStart; // 0x14
    TCHAR *m_pBlockEnd;   // 0x18
    Block *m_pBlocksHead; // 0x1C
    Block *m_pBlocksTail; // 0x20
    TINT m_iNumAllocs;    // 0x24
    TINT m_iWastedSpace;  // 0x28
};

#endif
