#ifndef TOSHI_TPSTRING8_H
#define TOSHI_TPSTRING8_H

#include "toshi/Defines.h"

class TPString8Pool;

// A string kept once in a pool and shared by reference count (Toshi, as in
// OpenBarnyard). The count is the first word of the pooled string.
class TPooledString8 {
public:
    TINT m_iRefCount;
};
extern "C" void fn_7F29E368(TPooledString8 *a_pString); // frees a pooled string

// AApplication::InitApp matched only with an empty default constructor and a
// separate call to fn_7F29E7B0, each string a local in its own block. A
// constructor taking the pool, or a temporary, gives a different argument
// order, and GCC 2.95 gives every temporary with a destructor its own stack slot.
// TODO: the empty constructor leaves m_pPtr unset (OpenBarnyard's sets it to
// TNULL), and the name Create is a guess. fn_7F29E7B0 returns this, but declaring
// it as returning TPString8& changes InitApp's argument order. Revisit when the file
// with fn_7F29E7B0 is decompiled.
class TPString8 {
public:
    TPString8() {}
    void Create(TPString8Pool *a_pPool, const TCHAR *a_szString, TBOOL *a_pWasInPool = TNULL); // fn_7F29E7B0
    ~TPString8()
    {
        if (m_pPtr) {
            if (--m_pPtr->m_iRefCount == 0)
                fn_7F29E368(m_pPtr);
            m_pPtr = TNULL;
        }
    }

    TPooledString8 *m_pPtr;
};

#endif
