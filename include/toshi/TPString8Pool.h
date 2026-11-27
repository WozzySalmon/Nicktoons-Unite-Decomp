#ifndef TOSHI_TPSTRING8POOL_H
#define TOSHI_TPSTRING8POOL_H

#include "toshi/TPString8.h"
#include "toshi/T2Map.h"
#include "toshi/TStringManager.h"

// Orders C strings with strcmp (as OpenBarnyard's T2String8Comparator).
class T2String8Comparator {
public:
    static TINT Compare(const TCHAR *a, const TCHAR *b) { return TStringManager::String8Compare(a, b, -1); }
};

// The pool of TPooledString8s, a map from their text (0x30 bytes). The
// constructor's first three arguments aren't used here (AApplication passes
// "data\\strpool.dat", 0x400 and 0).
class TPString8Pool {
public:
    typedef T2Map<const TCHAR *, TPooledString8 *, T2String8Comparator> Map;

    TPString8Pool(const TCHAR *a_szFile, TINT a_iUnk, TINT a_iUnk2, T2Allocator *a_pAllocator, void *a_pUnk);
    ~TPString8Pool();

    void Remove(TPooledString8 *a_pString);
    // Called by TPString8Initialiser before its strings are set up and before
    // each one is released. Empty here; the names are unknown.
    void Unk7F29E624(TINT a_iCount) __asm__("fn_7F29E624");
    void Unk7F29E6BC(TPString8 *a_pString) __asm__("fn_7F29E6BC");

    T2Allocator *GetAllocator() const { return m_pAllocator; }

    T2Allocator *m_pAllocator; // 0x0
    void *m_pUnk4;             // 0x4
    Map m_oMap;                // 0x8
    TUINT m_uiUnk20;           // 0x20
    TUINT m_uiUnk24;           // 0x24
    TUINT m_uiUnk28;           // 0x28
    TUINT m_uiUnk2C;           // 0x2C
};

#endif
