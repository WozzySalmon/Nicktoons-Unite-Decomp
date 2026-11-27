#ifndef TOSHI_TPSTRING8_H
#define TOSHI_TPSTRING8_H

#include "toshi/TString8.h"
#include "toshi/TFreeList.h"

class TPString8Pool;

// A string kept once in a pool and shared by reference count (Toshi, as in
// OpenBarnyard). The code is in toshi/TPString8.cpp.
class TRefCounted {
public:
    TRefCounted() { m_iRefCount = 0; }
    ~TRefCounted() { m_iRefCount = -1; }

    TINT m_iRefCount; // 0x0
};

class TPooledString8 : public TRefCounted {
    TDECLARE_FREELIST_ALLOCATOR(TPooledString8);

public:
    TPooledString8(const TCHAR *a_szString, TPString8Pool *a_pPool, T2Allocator *a_pAllocator);
    // Unlike OpenBarnyard's, the destructor takes the string out of its pool.
    ~TPooledString8();

    void Delete();

    // m_oString's buffer, as a value (TString8's own getters are out of line).
    const TCHAR *GetString() const { return m_oString.m_pBuffer; }

    TString8 m_oString;      // 0x4
    TPString8Pool *m_pPool;  // 0x10
};

// AApplication::InitApp matched only with an empty default constructor and a
// separate call to Create, each string a local in its own block.
// TODO: the empty constructor leaves m_pPtr unset (OpenBarnyard's sets it to
// TNULL), and the name Create is a guess (OpenBarnyard has TPString8Pool::Get).
class TPString8 {
public:
    // Defined first: GCC 2.95 emits an unused local copy of an inline
    // function that is used in the class before its definition.
    void Increment()
    {
        if (m_pPtr)
            m_pPtr->m_iRefCount++;
    }
    void Decrement()
    {
        if (m_pPtr) {
            if (--m_pPtr->m_iRefCount == 0)
                m_pPtr->Delete();
            m_pPtr = TNULL;
        }
    }

    TPString8() {}
    // Takes the pointer without counting a reference: Deinitialise assigns
    // TPString8(TNULL) and the temporary has no increment.
    explicit TPString8(TPooledString8 *a_pPooled) { m_pPtr = a_pPooled; }
    TPString8(TPString8Pool *a_pPool, const TCHAR *a_szString);
    // Create returns this, but the game's callers (AApplication::InitApp)
    // only match when they see it as returning void: with any return type
    // GCC sets up their arguments in another order. The return type isn't
    // part of the mangled name, so TPString8.cpp, which defines it, sees the
    // real one.
#ifdef TPSTRING8_CREATE_RETURNS_THIS
    TPString8 *Create(TPString8Pool *a_pPool, const TCHAR *a_szString, TBOOL *a_pWasInPool = TNULL);
#else
    void Create(TPString8Pool *a_pPool, const TCHAR *a_szString, TBOOL *a_pWasInPool = TNULL);
#endif
    TPString8 *Create(TPString8Pool *a_pPool, TINT a_iNumber);
    TPString8 *Create(TPString8Pool *a_pPool, const TString8 &a_rString, TBOOL *a_pWasInPool = TNULL);
    // The destructor passes TNULL through an inline argument: GCC then sets
    // up the zero at the start of the inlined body, and the loop optimiser
    // keeps it inside loops (TPString8Initialiser::Initialise). The name
    // Release is a guess.
    void Release(TPooledString8 *a_pNull)
    {
        if (m_pPtr) {
            if (--m_pPtr->m_iRefCount == 0)
                m_pPtr->Delete();
            m_pPtr = a_pNull;
        }
    }
    ~TPString8() { Release(TNULL); }

    // Compares the pooled string pointers (the name is OpenBarnyard's guess).
    TINT Compare(const TPString8 &a_rOther) const;
    // Compares the strings alphabetically (the name is OpenBarnyard's guess).
    TINT CompareStrings(const TPString8 &a_rOther) const;

    const TString8 &GetString8() const
    {
        if (!m_pPtr)
            return ms_sEmpty;
        return m_pPtr->m_oString;
    }

    TPString8 &operator=(const TPString8 &a_rOther)
    {
        // The other pointer is read first (TPString8Static::DeinitialiseStatic).
        TPooledString8 *pOther = a_rOther.m_pPtr;
        if (m_pPtr != pOther) {
            if (m_pPtr && --m_pPtr->m_iRefCount == 0)
                m_pPtr->Delete();
            m_pPtr = a_rOther.m_pPtr;
            Increment();
        }
        return *this;
    }

    static const TString8 ms_sEmpty;

    TPooledString8 *m_pPtr;
};

TString8 operator+(const TString8 &a_rString, const TPString8 &a_rPString);

// A static table of (pooled string, text) pairs. Its constructor links it into
// a list that the string pool fills in when it is created.
class TPString8Initialiser {
public:
    struct StringMap {
        TPString8 *m_pString8;   // 0x0
        const TCHAR *m_szCString; // 0x4
    };

    TPString8Initialiser(StringMap *a_pStrings, TUINT a_uiCount, TBOOL a_bCanReinitialise);

    void Initialise(TPString8Pool *a_pPool);
    void Deinitialise(TPString8Pool *a_pPool);
    static void InitialiseStatic(TPString8Pool *a_pPool);
    static void DeinitialiseStatic(TPString8Pool *a_pPool);

    static TPString8Initialiser *ms_pHeadInitialiser;

    StringMap *m_pStrings;                // 0x0
    TINT m_iCount;                        // 0x4
    TPString8Initialiser *m_pNextInitialiser; // 0x8
    TBOOL m_bCanReinitialise;             // 0xC
};

#endif
