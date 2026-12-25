#ifndef TOSHI_TPSTRING16_H
#define TOSHI_TPSTRING16_H

#include "toshi/TPString8.h"
#include "toshi/TString16.h"
#include "toshi/T2Map.h"
#include "toshi/TStringManager.h"
#include "toshi/TPooledString16.h"

class TPString16Pool;

// The 16-bit TPString8: a pointer to a pooled string, counted.
class TPString16 {
public:
    void Increment()
    {
        if (m_pPtr)
            m_pPtr->m_iRefCount++;
    }

    // As TPString8's (PPropertyValue releases a TPString16 value with it).
    void Decrement()
    {
        if (m_pPtr) {
            if (--m_pPtr->m_iRefCount == 0)
                m_pPtr->Delete();
            m_pPtr = TNULL;
        }
    }

    TPString16() { m_pPtr = TNULL; }
    explicit TPString16(TPooledString16 *a_pPooled)
    {
        m_pPtr = a_pPooled;
        Increment();
    }
    TPString16(const TPString16 &a_rOther)
    {
        m_pPtr = a_rOther.m_pPtr;
        Increment();
    }

    // As TPString8::Create: static, the string is returned by value (the
    // result's address in r3, the pool in r4).
    static TPString16 Create(TPString16Pool *a_pPool, const TWCHAR *a_wszString);
    static TPString16 Create(TPString16Pool *a_pPool, const TString16 &a_rString);
    // Inline in TPString16.cpp (the 8-bit one is out of line).
    static TPString16 Create(TPString16Pool *a_pPool, TINT a_iNumber);

    TPString16 &operator=(TPooledString16 *a_pPooled)
    {
        if (m_pPtr != a_pPooled) {
            if (m_pPtr && --m_pPtr->m_iRefCount == 0)
                m_pPtr->Delete();
            m_pPtr = a_pPooled;
            Increment();
        }
        return *this;
    }

    // PPropertyValue's local static empty strings are destroyed at exit.
    ~TPString16() { *this = (TPooledString16 *)TNULL; }

    // As TPString8's (PPropertyValue::Assign).
    TPString16 &operator=(const TPString16 &a_rOther)
    {
        TPooledString16 *pOther = a_rOther.m_pPtr;
        if (m_pPtr != pOther) {
            if (m_pPtr && --m_pPtr->m_iRefCount == 0)
                m_pPtr->Delete();
            m_pPtr = a_rOther.m_pPtr;
            Increment();
        }
        return *this;
    }

    const TString16 &GetString16() const
    {
        if (!m_pPtr)
            return ms_sEmpty;
        return m_pPtr->m_oString;
    }

    static const TString16 ms_sEmpty;

    TPooledString16 *m_pPtr;
};

// Orders 16-bit C strings with wcscmp.
class T2String16Comparator {
public:
    static TINT Compare(const TWCHAR *a, const TWCHAR *b) { return TStringManager::String16Compare(a, b, -1); }
};

// The pool of TPooledString16s, a map from their text (0x1C bytes). The game
// makes one in AApplication::CreateStringPools.
class TPString16Pool {
public:
    typedef T2Map<const TWCHAR *, TPooledString16 *, T2String16Comparator> Map;

    TPString16Pool(T2Allocator *a_pAllocator);
    ~TPString16Pool();

    void Remove(TPooledString16 *a_pString);
    // Prints every string of the pool through TString16::ConvertToStaticBuffer (a debug
    // dump; Remove calls it when a string isn't in the pool). The name is
    // unknown.
    void Dump();

    T2Allocator *m_pAllocator; // 0x0
    Map m_oMap;                // 0x4
};

#endif
