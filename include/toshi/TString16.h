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
    static T2Allocator *GetDefaultAllocatorCB(); // fn_7F29F344
    static T2Allocator *GetAllocator();          // fn_7F29F34C

    TString16(T2Allocator *a_pAllocator = GetAllocator());                             // fn_7F29F374
    TString16(TINT a_iLength, T2Allocator *a_pAllocator = GetAllocator());             // fn_7F29F3C8
    TString16(const TWCHAR *a_wszSrc, T2Allocator *a_pAllocator = GetAllocator());     // fn_7F29F418
    TString16(const TCHAR *a_szSrc, T2Allocator *a_pAllocator = GetAllocator());       // fn_7F29F460
    TString16(const TString16 &a_rSrc, T2Allocator *a_pAllocator = GetAllocator());    // fn_7F29F4A8
    TString16(const TString8 &a_rSrc, T2Allocator *a_pAllocator = GetAllocator());     // fn_7F29F4F0
    ~TString16();                                                                      // fn_7F29F538

    TBOOL AllocBuffer(TINT a_iLength, TBOOL a_bFreeMemory = TTRUE); // fn_7F29F578
    void FreeBuffer();                                             // fn_7F29F708
    void Reset();                                                  // fn_7F29F780
    const TWCHAR *GetString(TINT a_iIndex = 0) const;              // fn_7F29F79C
    TBOOL IsIndexValid(TINT a_iIndex) const;                       // fn_7F29F7E8
    TString16 Mid(TINT a_iFirst, TINT a_iCount) const;             // fn_7F29F808

    void Copy(const TWCHAR *a_wszSrc, TINT a_iSize = -1);  // fn_7F29F8F0
    void Copy(const TCHAR *a_szSrc, TINT a_iSize = -1);    // fn_7F29F980
    void Copy(const TString16 &a_rSrc, TINT a_iSize = -1); // fn_7F29FA10
    void Copy(const TString8 &a_rSrc, TINT a_iSize = -1);  // fn_7F29FA94
    TString16 &Format(const TWCHAR *a_wszFormat, ...);     // fn_7F29FB24

    TString16 &Concat(const TString16 &a_rString, TINT a_iSize = -1); // fn_7F29FBE4
    TString16 &Concat(const TWCHAR *a_wszString, TINT a_iSize = -1);  // fn_7F29FCE4

    // Converts the string into a static 8-bit buffer (g_szDebugScratch, 0x400
    // bytes) and returns this. The name is unknown.
    TString16 &ConvertToStaticBuffer();

    TINT Find(TWCHAR a_wcFind, TINT a_iPos = 0) const; // fn_7F29FE30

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
