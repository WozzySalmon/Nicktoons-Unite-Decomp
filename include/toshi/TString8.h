#ifndef TOSHI_TSTRING8_H
#define TOSHI_TSTRING8_H

#include "toshi/Defines.h"

class T2Allocator;

// Toshi's 8-bit string (0xC bytes). Names as in OpenBarnyard.
class TString8 {
public:
    TString8(T2Allocator *a_pAllocator); // fn_7F29FFB4
    ~TString8();                         // fn_7F2A01B0

    void Copy(const TString8 &a_rSrc, TINT a_iSize = -1); // fn_7F2A0604
    void Copy(const TCHAR *a_szSrc, TINT a_iSize = -1);   // fn_7F2A04E4
    // Removes a_iCount characters from a_iFirst. Not in OpenBarnyard's TString8.
    TString8 &Remove(TINT a_iFirst, TINT a_iCount); // fn_7F2A097C
    TINT FindReverse(TCHAR a_cFind, TINT a_iPos = -1) const; // fn_7F2A0B30
    TINT Length() const { return m_iStrLen; }

    TString8 &operator=(const TCHAR *a_szSrc)
    {
        Copy(a_szSrc, -1);
        return *this;
    }
    TString8 &operator=(const TString8 &a_rSrc)
    {
        Copy(a_rSrc, -1);
        return *this;
    }

    TCHAR *m_pBuffer;         // 0x0
    TINT m_iStrLen : 24;      // 0x4
    TUINT m_iExcessLen : 8;   // 0x7
    T2Allocator *m_pAllocator; // 0x8
};

#endif
