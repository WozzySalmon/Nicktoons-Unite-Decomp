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
// separate Create call, each string a local in its own block. A constructor
// taking the pool, or a temporary, gives a different argument order, and
// GCC 2.95 gives every temporary with a destructor its own stack slot.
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
