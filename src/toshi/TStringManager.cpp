// Unit 0x7F295EE8-0x7F2965EC: TStringPools, which holds the string pools, and
// TStringManager's string helpers (include/toshi/TStringManager.h).

#include <new>
#include "toshi/TStringManager.h"
#include "toshi/TMemory.h"
#include <string.h>

// The C library functions used here (in main.dol's .text).
extern "C" {
TINT fn_800091F8(TCHAR *a_szString, const TCHAR *a_szFormat, va_list a_vArgs);      // vsprintf
TINT fn_80009254(TWCHAR *a_wszString, const TWCHAR *a_wszFormat, va_list a_vArgs); // vswprintf
double fn_80009350(const TCHAR *a_szString);                                       // atof
TINT fn_8000939C(const TCHAR *a_szString);                                         // atoi
TINT fn_8000B0E4(const TWCHAR *a_wszA, const TWCHAR *a_wszB);                      // wcscmp
TWCHAR *fn_8000B13C(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc);                     // wcscpy
TINT fn_8000B194(const TWCHAR *a_wszString);                                       // wcslen
TINT fn_8000B1CC(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TINT a_iLength);      // wcsncmp
TWCHAR *fn_8000B234(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iLength);     // wcsncpy
}

// newlib's ctype table (_ctype_ + 1).
extern const TCHAR g_acCharTypes[];

// In src/toshi/TWideString.cpp: the case-insensitive wcsncmp and wcscmp, and the
// integer to text conversion.
TINT CompareWideNoCaseN(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TINT a_iLength) __asm__("CompareWideNoCaseN__FPCUsT0Ui");
TINT CompareWideNoCase(const TWCHAR *a_wszA, const TWCHAR *a_wszB) __asm__("CompareWideNoCase__FPCUsT0");
TCHAR *IntToString(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix) __asm__("IntToString__FiPci");

// The file's .rodata has three strings after "bad_alloc" that none of its
// functions use (and nothing else in the game has them): "True", "False" and
// the 16-bit "%c". Inline functions that are never emitted still write their
// strings, so these two give them. What the original used them for is
// unknown.
static inline const TCHAR *BoolToString(TBOOL a_bValue)
{
    return a_bValue ? "True" : "False";
}
static inline TINT CharToString16(TWCHAR *a_wszString, TWCHAR a_wcChar)
{
    return TStringManager::String16Format(a_wszString, 2, (const TWCHAR *)"\000%\000c\000", a_wcChar);
}

TStringPools *TStringPools::ms_pInstance = TNULL;

TStringPools::TStringPools()
{
    ms_pInstance = this;
    m_pString8Pool = TNULL;
    m_pString16Pool = TNULL;
}

TStringPools::~TStringPools()
{
    ms_pInstance = TNULL;
}

TBOOL TStringPools::Create()
{
    new TStringPools;
    return TTRUE;
}

void TStringPools::Destroy()
{
    delete ms_pInstance;
}

TPString8Pool *TStringPools::SetTPString8Pool(TPString8Pool *a_pPool)
{
    m_pString8Pool = a_pPool;
    return a_pPool;
}

TPString16Pool *TStringPools::SetTPString16Pool(TPString16Pool *a_pPool)
{
    m_pString16Pool = a_pPool;
    return a_pPool;
}

TPString8Pool *TStringPools::GetTPString8Pool()
{
    return ms_pInstance->m_pString8Pool;
}

TPString16Pool *TStringPools::GetTPString16Pool()
{
    return ms_pInstance->m_pString16Pool;
}

TINT TStringManager::String8Compare(const TCHAR *a_szA, const TCHAR *a_szB, TINT a_iLength)
{
    return a_iLength != -1 ? strncmp(a_szA, a_szB, a_iLength) : strcmp(a_szA, a_szB);
}

TINT TStringManager::String8CompareNoCase(const TCHAR *a_szA, const TCHAR *a_szB, TINT a_iLength)
{
    return a_iLength != -1 ? strnicmp(a_szA, a_szB, a_iLength) : stricmp(a_szA, a_szB);
}

TCHAR *TStringManager::String8Copy(TCHAR *a_szDst, const TCHAR *a_szSrc, TINT a_iLength)
{
    return a_iLength == -1 ? strcpy(a_szDst, a_szSrc) : strncpy(a_szDst, a_szSrc, a_iLength);
}

TINT TStringManager::String8Length(const TCHAR *a_szString)
{
    return strlen(a_szString);
}

TINT TStringManager::String8Format(TCHAR *a_szString, TINT a_iSize, const TCHAR *a_szFormat, ...)
{
    va_list vArgs;
    va_start(vArgs, a_szFormat);
    TINT iResult = fn_800091F8(a_szString, a_szFormat, vArgs);
    a_szString[a_iSize - 1] = '\0';
    va_end(vArgs);
    return iResult;
}

TINT TStringManager::String8FormatV(TCHAR *a_szString, TINT a_iSize, const TCHAR *a_szFormat, va_list a_vArgs)
{
    TINT iResult = fn_800091F8(a_szString, a_szFormat, a_vArgs);
    a_szString[a_iSize - 1] = '\0';
    return iResult;
}

TCHAR *TStringManager::String8IntToString(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix)
{
    return IntToString(a_iValue, a_szString, a_iRadix);
}

TINT TStringManager::String8Hash(const TCHAR *a_szString)
{
    TINT iHash = 0;
    while (*a_szString != '\0') {
        iHash = iHash * 5 + *a_szString;
        a_szString++;
    }
    return iHash;
}

TCHAR TStringManager::CharToLower(TINT a_iChar)
{
    if (*(g_acCharTypes + (TUINT)a_iChar) & 1)
        a_iChar += 0x20;
    return a_iChar;
}

TINT TStringManager::String8ToInt(const TCHAR *a_szString)
{
    return fn_8000939C(a_szString);
}

TFLOAT TStringManager::String8ToFloat(const TCHAR *a_szString)
{
    return fn_80009350(a_szString);
}

TINT TStringManager::String16Compare(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TINT a_iLength)
{
    return a_iLength != -1 ? fn_8000B1CC(a_wszA, a_wszB, a_iLength) : fn_8000B0E4(a_wszA, a_wszB);
}

TINT TStringManager::String16CompareNoCase(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TINT a_iLength)
{
    return a_iLength != -1 ? CompareWideNoCaseN(a_wszA, a_wszB, a_iLength) : CompareWideNoCase(a_wszA, a_wszB);
}

TWCHAR *TStringManager::String16Copy(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iLength)
{
    return a_iLength != -1 ? fn_8000B234(a_wszDst, a_wszSrc, a_iLength) : fn_8000B13C(a_wszDst, a_wszSrc);
}

static inline const TINT &MinRef(const TINT &a_rA, const TINT &a_rB)
{
    return a_rA > a_rB ? a_rB : a_rA;
}

TWCHAR *TStringManager::String16CopySafe(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iSize)
{
    TINT iLength = String16Length(a_wszSrc);
    TINT iMax = a_iSize - 1;
    TINT iCount = MinRef(iLength, iMax);
    fn_8000B234(a_wszDst, a_wszSrc, iCount);
    a_wszDst[iCount] = 0;
    return a_wszDst;
}

TINT TStringManager::String16Length(const TWCHAR *a_wszString)
{
    TINT iLength;
    if (a_wszString != TNULL)
        iLength = fn_8000B194(a_wszString);
    else
        iLength = 0;
    return iLength;
}

TINT TStringManager::String16Format(TWCHAR *a_wszString, TINT a_iSize, const TWCHAR *a_wszFormat, ...)
{
    va_list vArgs;
    va_start(vArgs, a_wszFormat);
    TINT iResult = String16FormatV(a_wszString, a_iSize, a_wszFormat, vArgs);
    va_end(vArgs);
    return iResult;
}

TINT TStringManager::String16FormatV(TWCHAR *a_wszString, TINT a_iSize, const TWCHAR *a_wszFormat, va_list a_vArgs)
{
    if (*a_wszFormat == '%') {
        TWCHAR wszFormat[0x401];
        TWCHAR wszBuffer[0x401];
        wszFormat[0] = ' ';
        fn_8000B13C(wszFormat + 1, a_wszFormat);
        TINT iResult = fn_80009254(wszBuffer, wszFormat, a_vArgs);
        fn_8000B13C(a_wszString, wszBuffer + 1);
        return iResult;
    }
    return fn_80009254(a_wszString, a_wszFormat, a_vArgs);
}

TWCHAR *TStringManager::String16Duplicate(const TWCHAR *a_wszString, TINT a_iLength)
{
    if (a_iLength == -1)
        a_iLength = String16Length(a_wszString);
    TWCHAR *wszResult = (TWCHAR *)TMalloc((a_iLength + 1) * sizeof(TWCHAR), TNULL, TNULL, -1);
    memcpy(wszResult, a_wszString, a_iLength * sizeof(TWCHAR));
    wszResult[a_iLength] = 0;
    return wszResult;
}

TWCHAR *TStringManager::StringCharToUnicode(TWCHAR *a_wszDst, const TCHAR *a_szSrc, TINT a_iLength)
{
    TINT iLength = String8Length(a_szSrc);
    if (a_iLength > iLength || a_iLength == -1)
        a_iLength = iLength;

    TINT i;
    for (i = 0; i < a_iLength; i++)
        a_wszDst[i] = (TUINT8)a_szSrc[i];

    a_wszDst[i] = 0;
    return a_wszDst;
}

TCHAR *TStringManager::StringUnicodeToChar(TCHAR *a_szDst, const TWCHAR *a_wszSrc, TINT a_iLength)
{
    TINT iLength = String16Length(a_wszSrc);
    if (a_iLength > iLength || a_iLength == -1)
        a_iLength = iLength;

    TINT i;
    for (i = 0; i < a_iLength; i++)
        a_szDst[i] = a_wszSrc[i];

    a_szDst[i] = 0;
    return a_szDst;
}
