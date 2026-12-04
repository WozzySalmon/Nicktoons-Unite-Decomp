#ifndef TOSHI_T2ARRAY_H
#define TOSHI_T2ARRAY_H

#include "toshi/Defines.h"

// Toshi 2.0's fixed-size array (OpenToshi's T2Array): Capacity elements of
// T stored in place. GetCapacity is an inline function, so a count compared
// with it keeps the constant (cmpwi 5/bge, not cmpwi 4/bgt), and operator[]
// addresses an element from the array's start without folding the index's
// constant into the offset.
template <class T, TINT Capacity>
class T2Array {
public:
    void InitialiseAll(const T &a_rValue)
    {
        for (TINT i = 0; i < Capacity; i++)
            (*this)[i] = a_rValue;
    }

    TINT GetCapacity() const { return Capacity; }
    T *GetArray() { return m_aData; }

    T &operator[](TINT a_iIndex) { return m_aData[a_iIndex]; }
    const T &operator[](TINT a_iIndex) const { return m_aData[a_iIndex]; }

private:
    T m_aData[Capacity];
};

#endif
