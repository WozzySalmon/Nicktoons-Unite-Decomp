#ifndef TOSHI_TSTRING16_H
#define TOSHI_TSTRING16_H

#include "toshi/Defines.h"
#include "toshi/T2Allocator.h"
#include "toshi/TMemory.h"

class TString8;

// Toshi's 16-bit string (0xC bytes), the same layout as TString8. Names as in
// OpenBarnyard. The code is in src/toshi/TString.cpp, in the order of the
// declarations below. Unlike TString8, the constructors take the allocator
// as it is (the default argument is GetAllocator()), and a string without an
// allocator uses TMalloc and TFree (TSTRING16_FREE in TString.cpp).
class TString16 {
public:
    static T2Allocator *GetDefaultAllocatorCB();
    static T2Allocator *GetAllocator();

    TString16(T2Allocator *a_pAllocator = GetAllocator());
    TString16(TINT a_iLength, T2Allocator *a_pAllocator = GetAllocator());
    TString16(const TWCHAR *a_wszSrc, T2Allocator *a_pAllocator = GetAllocator());
    TString16(const TCHAR *a_szSrc, T2Allocator *a_pAllocator = GetAllocator());
    TString16(const TString16 &a_rSrc, T2Allocator *a_pAllocator = GetAllocator());
    TString16(const TString8 &a_rSrc, T2Allocator *a_pAllocator = GetAllocator());
    ~TString16();

    TBOOL AllocBuffer(TINT a_iLength, TBOOL a_bFreeMemory = TTRUE);
    void FreeBuffer();
    void Reset();
    const TWCHAR *GetString(TINT a_iIndex = 0) const;
    TBOOL IsIndexValid(TINT a_iIndex) const;
    TString16 Mid(TINT a_iFirst, TINT a_iCount) const;

    void Copy(const TWCHAR *a_wszSrc, TINT a_iSize = -1);
    void Copy(const TCHAR *a_szSrc, TINT a_iSize = -1);
    void Copy(const TString16 &a_rSrc, TINT a_iSize = -1);
    void Copy(const TString8 &a_rSrc, TINT a_iSize = -1);
    TString16 &Format(const TWCHAR *a_wszFormat, ...);

    TString16 &Concat(const TString16 &a_rString, TINT a_iSize = -1);
    TString16 &Concat(const TWCHAR *a_wszString, TINT a_iSize = -1);

    // Converts the string into a static 8-bit buffer (TDebug::ms_szScratchMem, 0x400
    // bytes) and returns this. The name is unknown.
    TString16 &ConvertToStaticBuffer();

    TINT Find(TWCHAR a_wcFind, TINT a_iPos = 0) const;

    TString16 &operator=(const TWCHAR *a_wszSrc);         // fn_7F29FEB4
    TString16 &operator=(const TCHAR *a_szSrc);           // fn_7F29FEE8
    TString16 &operator+=(const TString16 &a_rString);    // fn_7F29FF1C
    TString16 &operator+=(const TWCHAR *a_wszString);     // fn_7F29FF50

    TINT Length() const { return m_iStrLen; }
    const TWCHAR &operator[](TINT a_iIndex) const { return m_pBuffer[a_iIndex]; }

    TWCHAR *m_pBuffer;         // 0x0
    TINT m_iStrLen : 24;       // 0x4
    TUINT m_iExcessLen : 8;    // 0x7
    T2Allocator *m_pAllocator; // 0x8

};

#endif
