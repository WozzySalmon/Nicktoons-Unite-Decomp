#ifndef TOSHI_TPSTRING16_H
#define TOSHI_TPSTRING16_H

#include "toshi/TPString8.h"
#include "toshi/TString16.h"
#include "toshi/T2Map.h"
#include "toshi/TStringManager.h"

class TPString16Pool;

// A 16-bit string literal. ProDG's wchar_t has 4 bytes (and no -fshort-wchar),
// the game's 16-bit strings 2: they are written as narrow literals with a 0
// byte before each character (big-endian), which also keeps them in the
// order of the code, as literals.
#define TS16_LITERAL(STR) ((const TWCHAR *)STR)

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

// The 16-bit TPString8: a pointer to a pooled string, counted.
class TPString16 {
public:
    void Increment()
    {
        if (m_pPtr)
            m_pPtr->m_iRefCount++;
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
    // Not emitted in the game; its L"%d" is the first string of
    // TPString16.cpp's .rodata (the 8-bit one is out of line).
    static TPString16 Create(TPString16Pool *a_pPool, TINT a_iNumber)
    {
        TString16 strNumber;
        return Create(a_pPool, strNumber.Format(TS16_LITERAL("\000%\000d\000"), a_iNumber));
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
// makes one in AApplication::CreateUnk59C4.
class TPString16Pool {
public:
    typedef T2Map<const TWCHAR *, TPooledString16 *, T2String16Comparator> Map;

    TPString16Pool(T2Allocator *a_pAllocator);
    ~TPString16Pool();

    void Remove(TPooledString16 *a_pString);
    // Prints every string of the pool through TString16::Unk7F29FDE4 (a debug
    // dump; Remove calls it when a string isn't in the pool). The name is
    // unknown.
    void Unk7F29DE40() __asm__("fn_7F29DE40");

    T2Allocator *m_pAllocator; // 0x0
    Map m_oMap;                // 0x4
};

#endif
