#ifndef TOSHI_TREFCOUNTED_H
#define TOSHI_TREFCOUNTED_H

#include "toshi/Defines.h"

// A reference count (Toshi, as in OpenBarnyard). The destructor sets it to -1.
class TRefCounted {
public:
    TRefCounted() { m_iRefCount = 0; }
    ~TRefCounted() { m_iRefCount = -1; }

    // TRef (include/toshi/TRef.h) uses these on the classes it counts.
    TINT IncRefCount() { return ++m_iRefCount; }
    TINT DecRefCount() { return --m_iRefCount; }

    TINT m_iRefCount; // 0x0
};

#endif
