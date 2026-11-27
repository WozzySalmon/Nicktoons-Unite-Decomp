#ifndef TOSHI_TREFCOUNTED_H
#define TOSHI_TREFCOUNTED_H

#include "toshi/Defines.h"

// A reference count (Toshi, as in OpenBarnyard). The destructor sets it to -1.
class TRefCounted {
public:
    TRefCounted() { m_iRefCount = 0; }
    ~TRefCounted() { m_iRefCount = -1; }

    TINT m_iRefCount; // 0x0
};

#endif
