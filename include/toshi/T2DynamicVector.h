#ifndef TOSHI_T2DYNAMICVECTOR_H
#define TOSHI_T2DYNAMICVECTOR_H

#include "toshi/T2Allocator.h"

// Toshi's growable array. The layout and the code are OpenBarnyard's: the
// element count at 0x8 and the element pointer at 0x10 match every copy of
// Clear() in the game (fn_7F0060E8 destroys TString8s, 12 bytes each).
class T2GenericDynamicVector {
protected:
    T2Allocator *m_pAllocator; // 0x0
    TINT m_iGrowSize;          // 0x4
    TINT m_iNumElements;       // 0x8
    TINT m_iAllocSize;         // 0xC
    void *m_poElements;        // 0x10
};

template <class T>
class T2DynamicVector : public T2GenericDynamicVector {
public:
    void Clear()
    {
        for (TINT i = 0; i < Size(); i++)
            ((T *)m_poElements + i)->~T();
        m_iNumElements = 0;
    }

    TINT Size() const { return m_iNumElements; }
};

#endif
