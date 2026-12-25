#ifndef TOSHI_TSTRING8_H
#define TOSHI_TSTRING8_H

#include "toshi/Defines.h"

class T2Allocator;

// Toshi's 8-bit string (0xC bytes). Names as in OpenBarnyard. The code is in
// src/toshi/TString.cpp, in the order of the declarations below.
class TString8 {
public:
    static T2Allocator *GetDefaultAllocatorCB();
    static T2Allocator *GetAllocator();

    TString8(T2Allocator *a_pAllocator = TNULL);
    TString8(TINT a_iLength, T2Allocator *a_pAllocator = TNULL);
    TString8(const TCHAR *a_szSrc, T2Allocator *a_pAllocator = TNULL);
    TString8(const TWCHAR *a_wszSrc, T2Allocator *a_pAllocator = TNULL);
    TString8(const TString8 &a_rSrc, T2Allocator *a_pAllocator = TNULL);
    ~TString8();

    // Makes room for a_iLength characters. Returns TTRUE if it allocated a new
    // buffer.
    TBOOL AllocBuffer(TINT a_iLength, TBOOL a_bFreeMemory = TTRUE);
    void FreeBuffer();
    void Reset();
    const TCHAR *GetString(TINT a_iIndex = 0) const;
    TBOOL IsIndexValid(TINT a_iIndex) const;
    TString8 Mid(TINT a_iFirst, TINT a_iCount) const;
    // The first a_iCount characters (inline: the call is to Mid).
    TString8 Left(TINT a_iCount) const { return Mid(0, a_iCount); }

    void Copy(const TCHAR *a_szSrc, TINT a_iSize = -1);
    void Copy(const TWCHAR *a_wszSrc, TINT a_iSize = -1);
    void Copy(const TString8 &a_rSrc, TINT a_iSize = -1);
    TString8 &Format(const TCHAR *a_szFormat, ...);

    TINT Compare(const TCHAR *a_szString, TINT a_iLength = -1) const;
    TINT CompareNoCase(const TCHAR *a_szString, TINT a_iLength = -1) const;

    TString8 &Concat(const TString8 &a_rString, TINT a_iSize = -1);
    TString8 &Concat(const TCHAR *a_szString, TINT a_iSize = -1);
    // Removes a_iCount characters from a_iFirst. Not in OpenBarnyard's TString8.
    TString8 &Remove(TINT a_iFirst, TINT a_iCount);

    // DebugPrintString, between Remove and Find, is an empty function. The game calls
    // it with a TString8 right after Format (a debug print compiled out?). Its
    // name and arguments are unknown: TString.cpp defines it as a free
    // function under its address name.
    TINT Find(const TCHAR *a_szFind, TINT a_iPos = 0) const;
    TINT Find(TCHAR a_cFind, TINT a_iPos = 0) const;
    TINT FindReverse(TCHAR a_cFind, TINT a_iPos = -1) const;
    TString8 &MakeUpper();
    TString8 &MakeLower();
    void Truncate(TINT a_iLength);

    TINT Length() const { return m_iStrLen; }
    TBOOL IsEmpty() const { return m_iStrLen == 0; }
    // The last a_iCount characters (inline: the call is to Mid). Toshi 2.0's
    // Right takes the first index instead. Defined after Length() so that
    // Length() is inlined into it.
    TString8 Right(TINT a_iCount) const { return Mid(Length() - a_iCount, a_iCount); }

    // These are at the end of the file, after Truncate. OpenBarnyard has them
    // inline in the class, but here other files call them out of line, and so do
    // the ones below (operator== calls the conversion operator), so they are
    // normal functions.
    operator const TCHAR *() const;                          // fn_7F2A0CE8
    const TCHAR &operator[](TINT a_iIndex) const;            // fn_7F2A0CF0
    TCHAR &operator[](TINT a_iIndex);                        // fn_7F2A0CFC
    TString8 &operator=(const TString8 &a_rSrc);             // fn_7F2A0D0C
    TString8 &operator=(const TCHAR *a_szSrc);               // fn_7F2A0D40
    TString8 *operator+=(const TString8 &a_rString);         // fn_7F2A0D74
    TString8 *operator+=(const TCHAR *a_szString);           // fn_7F2A0DA8
    TString8 operator+(const TString8 &a_rString) const;     // fn_7F2A0DDC
    TString8 operator+(const TCHAR *a_szString) const;       // fn_7F2A0E40
    friend TString8 operator+(const TCHAR *a_szString, const TString8 &a_rString); // fn_7F2A0EC4
    TBOOL operator==(const TString8 &a_rString) const;       // fn_7F2A0F28
    TBOOL operator==(const TCHAR *a_szString) const;         // fn_7F2A0F70

    TCHAR *m_pBuffer;          // 0x0
    TINT m_iStrLen : 24;       // 0x4
    TUINT m_iExcessLen : 8;    // 0x7
    T2Allocator *m_pAllocator; // 0x8
};

#endif
