#ifndef TOSHI_T2DYNAMICVECTOR_H
#define TOSHI_T2DYNAMICVECTOR_H

#include "toshi/T2Allocator.h"

// Toshi's growable array. The field layout is OpenBarnyard's: the element count
// at 0x8 and the element pointer at 0x10 match every copy of Clear() in the game
// (fn_7F0060E8 destroys TString8s, 12 bytes each). Unlike OpenBarnyard, the
// template has a virtual destructor: its vtable pointer is at 0x14, after the
// base class's data, so the object is 0x18 bytes (fn_7F01476C, the TString8
// version's destructor, stores the vtable lbl_80045DC0 there).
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
    virtual ~T2DynamicVector();

    void Clear();

    TINT Size() const { return m_iNumElements; }
};

// Defined outside the class, so -frepo emits the chosen instances before the
// unit's static initialiser and inline virtual functions, as in the original.
// Defined inside the class, they came after them.
template <class T>
void T2DynamicVector<T>::Clear()
{
    for (TINT i = 0; i < Size(); i++)
        ((T *)m_poElements + i)->~T();
    m_iNumElements = 0;
}

#endif
