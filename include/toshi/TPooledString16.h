#ifndef TOSHI_TPOOLEDSTRING16_H
#define TOSHI_TPOOLEDSTRING16_H

#include "toshi/TFreeList.h"
#include "toshi/TRefCounted.h"
#include "toshi/TString16.h"

class T2Allocator;
class TPString16Pool;

// Apart from toshi/TPString16.h: that header's inline Create(TPString16Pool *,
// TINT) puts its L"%d" literal in the .rodata of every unit that reads it,
// and the GUI units that hold pooled strings don't have it.
// The 16-bit version of TPooledString8 (0x18 bytes). Unlike that one, it keeps
// its allocator. The code is in src/toshi/TPString16.cpp.
class TPooledString16 : public TRefCounted {
    TDECLARE_FREELIST_ALLOCATOR(TPooledString16);

public:
    TPooledString16(const TWCHAR *a_wszString, TPString16Pool *a_pPool, T2Allocator *a_pAllocator);
    ~TPooledString16();

    void Delete();

    T2Allocator *m_pAllocator; // 0x4
    TString16 m_oString;       // 0x8
    TPString16Pool *m_pPool;   // 0x14
};

#endif
