// Unit 0x7F29F0EC-0x7F2A178C. It holds several of Toshi's source files:
// - 0x7F29F0EC: TPString8Static, the global pooled strings
// - 0x7F29F344: TString16
// - 0x7F29FF84: TString8
// - 0x7F2A0F9C: TSemaphore, TMutex, TGenericFifo, TThread and TThreadManager
//   on the OS's semaphores, mutexes, threads and alarms

#include "toshi/TPString8Static.h"
#include "toshi/TFifo.h"
#include "toshi/TString16.h"
#include "toshi/TThread.h"
#include "toshi/TString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include <stdarg.h>
#include <string.h>

// The global allocator object, in toshi/TMemory.cpp.
extern T2GlobalAllocator g_oGlobalAllocator;


TPString8Static *TPString8Static::ms_pHead = TNULL;
TPString8Static *TPString8Static::ms_pTail = TNULL;
TBOOL TPString8Static::ms_bInitialised = TFALSE;

// The empty string every TString16 points at when it has no buffer, and
// TString16's default allocator callback, then the same two for TString8.
// AApplication::OnCreate replaces the callbacks.
TWCHAR lbl_801960A4[2] = { 0 };
T2Allocator *(*lbl_801960A8)() = TString16::GetDefaultAllocatorCB;
TCHAR lbl_801960AC[4] = { 0 };
T2Allocator *(*g_pfnStringAllocator)() = TString8::GetDefaultAllocatorCB;

TPString8Static::TPString8Static(const TCHAR *a_szString)
    : m_oString((TPooledString8 *)TNULL)
{
    m_szString = a_szString;
    m_pNext = TNULL;

    if (ms_pHead == TNULL) {
        ms_pHead = this;
        ms_pTail = this;
    } else {
        ms_pTail->m_pNext = this;
        ms_pTail = this;
    }
}

TPString8Static::~TPString8Static()
{
}

void TPString8Static::InitialiseStatic(TPString8Pool *a_pPool)
{
    ms_bInitialised = TTRUE;

    for (TPString8Static *pString = ms_pHead; pString; pString = pString->m_pNext) {
        pString->m_oString = TPString8::Create(a_pPool, pString->m_szString);
    }
}

void TPString8Static::DeinitialiseStatic()
{
    ms_bInitialised = TFALSE;
    TPString8 oNull((TPooledString8 *)TNULL);

    for (TPString8Static *pString = ms_pHead; pString; pString = pString->m_pNext)
        pString->m_oString = oNull;
}

void TPString8Static::SetString(const TCHAR *a_szString)
{
    m_szString = a_szString;
}

// The buffer TString16::ConvertToStaticBuffer converts into.
extern TCHAR lbl_801759E0[0x400];

// SN's C library (main.dol): wcschr, wcslen, wcsncpy.
extern "C" TWCHAR *fn_8000B0BC(const TWCHAR *a_wszString, TWCHAR a_wcFind);
extern "C" TINT fn_8000B194(const TWCHAR *a_wszString);
extern "C" TWCHAR *fn_8000B234(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iLength);

// Frees with the string's allocator, or TFree without one. Written out at each
// use: an inline function evaluates its argument once, before the test.
#define TSTRING16_FREE(PTR)            \
    if (m_pAllocator)                  \
        m_pAllocator->Free(PTR);       \
    else                               \
        TFree(PTR)

T2Allocator *TString16::GetDefaultAllocatorCB()
{
    return &g_oGlobalAllocator;
}

T2Allocator *TString16::GetAllocator()
{
    return lbl_801960A8();
}

TString16::TString16(T2Allocator *a_pAllocator)
{
    m_pBuffer = lbl_801960A4;
    m_iStrLen = 0;
    m_iExcessLen = 0;
    m_pAllocator = a_pAllocator;
    AllocBuffer(0, TTRUE);
}

TString16::TString16(TINT a_iLength, T2Allocator *a_pAllocator)
{
    m_pBuffer = lbl_801960A4;
    m_iStrLen = 0;
    m_iExcessLen = 0;
    m_pAllocator = a_pAllocator;
    AllocBuffer(a_iLength, TTRUE);
}

TString16::TString16(const TWCHAR *a_wszSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator;
    Reset();
    Copy(a_wszSrc, -1);
}

TString16::TString16(const TCHAR *a_szSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator;
    Reset();
    Copy(a_szSrc, -1);
}

TString16::TString16(const TString16 &a_rSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator;
    Reset();
    Copy(a_rSrc, -1);
}

TString16::TString16(const TString8 &a_rSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator;
    Reset();
    Copy(a_rSrc, -1);
}

TString16::~TString16()
{
    FreeBuffer();
}

TBOOL TString16::AllocBuffer(TINT a_iLength, TBOOL a_bFreeMemory)
{
    TBOOL bAllocated;
    TINT iLength = Length();

    if (a_iLength == iLength) {
        bAllocated = TFALSE;
    } else {
        if (a_iLength == 0) {
            if (a_bFreeMemory == TTRUE) {
                TSTRING16_FREE(m_pBuffer);
            }
            m_pBuffer = lbl_801960A4;
            m_iExcessLen = 0;
            bAllocated = TTRUE;
        } else {
            TINT iExcessLen = iLength + m_iExcessLen - a_iLength;

            if (iExcessLen < 0 || iExcessLen > 0xFF) {
                if (iLength > 0 && a_bFreeMemory == TTRUE) {
                    TSTRING16_FREE(m_pBuffer);
                }
                if (m_pAllocator)
                    m_pBuffer = (TWCHAR *)m_pAllocator->Malloc((a_iLength + 1) * sizeof(TWCHAR));
                else
                    m_pBuffer = (TWCHAR *)TMalloc((a_iLength + 1) * sizeof(TWCHAR), TNULL, TNULL, -1);
                m_iExcessLen = 0;
                bAllocated = TTRUE;
            } else {
                m_iExcessLen = iExcessLen;
                bAllocated = TFALSE;
            }
        }
        m_iStrLen = a_iLength;
    }

    if (a_bFreeMemory == TTRUE) {
        m_pBuffer[0] = 0;
    }
    return bAllocated;
}

void TString16::FreeBuffer()
{
    if (Length() > 0) {
        if (m_pAllocator)
            m_pAllocator->Free(m_pBuffer);
        else
            TFree(m_pBuffer);
        m_pBuffer = TNULL;
    }
    Reset();
}

void TString16::Reset()
{
    m_pBuffer = lbl_801960A4;
    m_iStrLen = 0;
    m_iExcessLen = 0;
}

const TWCHAR *TString16::GetString(TINT a_iIndex) const
{
    if (!IsIndexValid(a_iIndex)) {
        return TNULL;
    }
    return &m_pBuffer[a_iIndex];
}

TBOOL TString16::IsIndexValid(TINT a_iIndex) const
{
    return a_iIndex <= Length() && a_iIndex >= 0;
}

TString16 TString16::Mid(TINT a_iFirst, TINT a_iCount) const
{
    if (a_iFirst < 0) {
        a_iFirst = 0;
    } else if (a_iFirst >= Length()) {
        return TString16();
    }

    if (a_iCount < 0 || a_iFirst + a_iCount > Length()) {
        a_iCount = Length() - a_iFirst;
    }

    TString16 strResult(a_iCount);
    fn_8000B234(strResult.m_pBuffer, m_pBuffer + a_iFirst, a_iCount);
    strResult.m_pBuffer[a_iCount] = 0;
    return strResult;
}

void TString16::Copy(const TWCHAR *a_wszSrc, TINT a_iSize)
{
    TINT iSrcLen = a_wszSrc ? fn_8000B194(a_wszSrc) : 0;

    if (a_iSize > iSrcLen || a_iSize == -1) {
        a_iSize = iSrcLen;
    }

    AllocBuffer(a_iSize, TTRUE);
    if (a_iSize != 0) {
        fn_8000B234(m_pBuffer, a_wszSrc, a_iSize);
    }
    m_pBuffer[a_iSize] = 0;
}

void TString16::Copy(const TCHAR *a_szSrc, TINT a_iSize)
{
    TINT iSrcLen = a_szSrc ? strlen(a_szSrc) : 0;

    if (a_iSize > iSrcLen || a_iSize == -1) {
        a_iSize = iSrcLen;
    }

    AllocBuffer(a_iSize, TTRUE);
    if (a_iSize != 0) {
        TStringManager::StringCharToUnicode(m_pBuffer, a_szSrc, a_iSize);
    }
    m_pBuffer[a_iSize] = 0;
}

void TString16::Copy(const TString16 &a_rSrc, TINT a_iSize)
{
    if (a_iSize < 0 || a_iSize > a_rSrc.Length()) {
        a_iSize = a_rSrc.Length();
    }

    AllocBuffer(a_iSize, TTRUE);
    if (a_iSize != 0) {
        fn_8000B234(m_pBuffer, a_rSrc.m_pBuffer, a_iSize);
    }
    m_pBuffer[a_iSize] = 0;
}

void TString16::Copy(const TString8 &a_rSrc, TINT a_iSize)
{
    if (a_iSize > a_rSrc.Length() || a_iSize == -1) {
        a_iSize = a_rSrc.Length();
    }

    AllocBuffer(a_iSize, TTRUE);
    if (a_iSize != 0) {
        TStringManager::StringCharToUnicode(m_pBuffer, a_rSrc, a_iSize);
    }
    m_pBuffer[a_iSize] = 0;
}

TString16 &TString16::Format(const TWCHAR *a_wszFormat, ...)
{
    TWCHAR wszBuffer[0x400];
    va_list vArgs;
    va_start(vArgs, a_wszFormat);
    TStringManager::String16FormatV(wszBuffer, 0x400, a_wszFormat, vArgs);
    Copy(wszBuffer, -1);
    return *this;
}

TString16 &TString16::Concat(const TString16 &a_rString, TINT a_iSize)
{
    if (a_iSize > a_rString.Length() || a_iSize == -1) {
        a_iSize = a_rString.Length();
    }

    TINT iOldLength = Length();
    TWCHAR *pOldString = m_pBuffer;
    TINT iNewLength = iOldLength + a_iSize;
    TBOOL bAllocated = AllocBuffer(iNewLength, TFALSE);

    if (bAllocated == TTRUE) {
        TStringManager::String16Copy(m_pBuffer, pOldString, -1);
    }
    TStringManager::String16Copy(m_pBuffer + iOldLength, a_rString.m_pBuffer, a_iSize);
    m_pBuffer[iNewLength] = 0;

    if (bAllocated == TTRUE && iOldLength > 0) {
        TSTRING16_FREE(pOldString);
    }
    return *this;
}

TString16 &TString16::Concat(const TWCHAR *a_wszString, TINT a_iSize)
{
    TINT iLength = TStringManager::String16Length(a_wszString);

    if (a_iSize > iLength || a_iSize == -1) {
        a_iSize = iLength;
    }

    TINT iOldLength = Length();
    TWCHAR *pOldString = m_pBuffer;
    TINT iNewLength = iOldLength + a_iSize;
    TBOOL bAllocated = AllocBuffer(iNewLength, TFALSE);

    if (bAllocated == TTRUE) {
        TStringManager::String16Copy(m_pBuffer, pOldString, -1);
    }
    TStringManager::String16Copy(m_pBuffer + iOldLength, a_wszString, a_iSize);
    m_pBuffer[iNewLength] = 0;

    if (bAllocated == TTRUE && iOldLength > 0) {
        TSTRING16_FREE(pOldString);
    }
    return *this;
}

TString16 &TString16::ConvertToStaticBuffer()
{
    TCHAR *pBuffer = lbl_801759E0;
    TStringManager::StringUnicodeToChar(pBuffer, GetString(), 0x400);
    return *this;
}

TINT TString16::Find(TWCHAR a_wcFind, TINT a_iPos) const
{
    if (!IsIndexValid(a_iPos)) {
        return -1;
    }

    const TWCHAR *pFound = fn_8000B0BC(GetString() + a_iPos, a_wcFind);
    return pFound ? pFound - GetString() : -1;
}

TString16 &TString16::operator=(const TWCHAR *a_wszSrc)
{
    Copy(a_wszSrc, -1);
    return *this;
}

TString16 &TString16::operator=(const TCHAR *a_szSrc)
{
    Copy(a_szSrc, -1);
    return *this;
}

TString16 &TString16::operator+=(const TString16 &a_rString)
{
    Concat(a_rString, -1);
    return *this;
}

TString16 &TString16::operator+=(const TWCHAR *a_wszString)
{
    Concat(a_wszString, -1);
    return *this;
}

T2Allocator *TString8::GetDefaultAllocatorCB()
{
    return &g_oGlobalAllocator;
}

T2Allocator *TString8::GetAllocator()
{
    return g_pfnStringAllocator();
}

TString8::TString8(T2Allocator *a_pAllocator)
{
    m_pBuffer = lbl_801960AC;
    m_iStrLen = 0;
    m_iExcessLen = 0;
    m_pAllocator = a_pAllocator == TNULL ? GetAllocator() : a_pAllocator;
    AllocBuffer(0, TTRUE);
}

TString8::TString8(TINT a_iLength, T2Allocator *a_pAllocator)
{
    m_pBuffer = lbl_801960AC;
    m_iStrLen = 0;
    m_iExcessLen = 0;
    m_pAllocator = a_pAllocator == TNULL ? GetAllocator() : a_pAllocator;
    AllocBuffer(a_iLength, TTRUE);
}

TString8::TString8(const TCHAR *a_szSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator == TNULL ? GetAllocator() : a_pAllocator;
    Reset();
    Copy(a_szSrc, -1);
}

TString8::TString8(const TWCHAR *a_wszSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator == TNULL ? GetAllocator() : a_pAllocator;
    Reset();
    Copy(a_wszSrc, -1);
}

TString8::TString8(const TString8 &a_rSrc, T2Allocator *a_pAllocator)
{
    m_pAllocator = a_pAllocator == TNULL ? GetAllocator() : a_pAllocator;
    Reset();
    Copy(a_rSrc, -1);
}

TString8::~TString8()
{
    FreeBuffer();
}

TBOOL TString8::AllocBuffer(TINT a_iLength, TBOOL a_bFreeMemory)
{
    TBOOL bAllocated;
    TINT iLength = Length();

    if (a_iLength == iLength) {
        bAllocated = TFALSE;
    } else {
        if (a_iLength == 0) {
            if (a_bFreeMemory == TTRUE) {
                m_pAllocator->Free(m_pBuffer);
            }
            m_pBuffer = lbl_801960AC;
            m_iExcessLen = 0;
            bAllocated = TTRUE;
        } else {
            TINT iExcessLen = iLength + m_iExcessLen - a_iLength;

            if (iExcessLen < 0 || iExcessLen > 0xFF) {
                if (iLength > 0 && a_bFreeMemory == TTRUE) {
                    m_pAllocator->Free(m_pBuffer);
                }
                m_pBuffer = (TCHAR *)m_pAllocator->Malloc(a_iLength + 1);
                m_iExcessLen = 0;
                bAllocated = TTRUE;
            } else {
                m_iExcessLen = iExcessLen;
                bAllocated = TFALSE;
            }
        }
        m_iStrLen = a_iLength;
    }

    if (a_bFreeMemory == TTRUE) {
        m_pBuffer[0] = '\0';
    }
    return bAllocated;
}

void TString8::FreeBuffer()
{
    if (Length() > 0) {
        m_pAllocator->Free(m_pBuffer);
        m_pBuffer = TNULL;
    }
    Reset();
}

void TString8::Reset()
{
    m_pBuffer = lbl_801960AC;
    m_iStrLen = 0;
    m_iExcessLen = 0;
}

const TCHAR *TString8::GetString(TINT a_iIndex) const
{
    if (!IsIndexValid(a_iIndex)) {
        return TNULL;
    }
    return &m_pBuffer[a_iIndex];
}

TBOOL TString8::IsIndexValid(TINT a_iIndex) const
{
    return a_iIndex <= Length() && a_iIndex >= 0;
}

TString8 TString8::Mid(TINT a_iFirst, TINT a_iCount) const
{
    if (a_iFirst < 0) {
        a_iFirst = 0;
    } else if (a_iFirst >= Length()) {
        return TString8();
    }

    if (a_iCount < 0 || a_iFirst + a_iCount > Length()) {
        a_iCount = Length() - a_iFirst;
    }

    TString8 strResult(a_iCount);
    TUtil::MemCopy(strResult.m_pBuffer, m_pBuffer + a_iFirst, a_iCount);
    strResult.m_pBuffer[a_iCount] = '\0';
    return strResult;
}

void TString8::Copy(const TCHAR *a_szSrc, TINT a_iSize)
{
    if (m_pBuffer != a_szSrc) {
        TINT iSrcLen = a_szSrc ? TStringManager::String8Length(a_szSrc) : 0;

        if (a_iSize > iSrcLen || a_iSize == -1) {
            a_iSize = iSrcLen;
        }

        AllocBuffer(a_iSize, TTRUE);
        TUtil::MemCopy(m_pBuffer, a_szSrc, a_iSize);
        m_pBuffer[a_iSize] = '\0';
    }
}

void TString8::Copy(const TWCHAR *a_wszSrc, TINT a_iSize)
{
    TINT iSrcLen = a_wszSrc ? TStringManager::String16Length(a_wszSrc) : 0;

    if (a_iSize > iSrcLen || a_iSize == -1) {
        a_iSize = iSrcLen;
    }

    AllocBuffer(a_iSize, TTRUE);
    if (a_wszSrc) {
        TStringManager::StringUnicodeToChar(m_pBuffer, a_wszSrc, a_iSize);
    }
    m_pBuffer[a_iSize] = '\0';
}

void TString8::Copy(const TString8 &a_rSrc, TINT a_iSize)
{
    if (this != &a_rSrc) {
        if (a_iSize > a_rSrc.Length() || a_iSize == -1) {
            a_iSize = a_rSrc.Length();
        }

        AllocBuffer(a_iSize, TTRUE);
        TUtil::MemCopy(m_pBuffer, a_rSrc.m_pBuffer, a_iSize);
        m_pBuffer[a_iSize] = '\0';
    }
}

TString8 &TString8::Format(const TCHAR *a_szFormat, ...)
{
    TCHAR szBuffer[0x400];
    va_list vArgs;
    va_start(vArgs, a_szFormat);
    TStringManager::String8FormatV(szBuffer, sizeof(szBuffer), a_szFormat, vArgs);
    Copy(szBuffer, -1);
    return *this;
}

TINT TString8::Compare(const TCHAR *a_szString, TINT a_iLength) const
{
    if (a_iLength == -1) {
        return strcmp(m_pBuffer, a_szString);
    }
    return strncmp(m_pBuffer, a_szString, a_iLength);
}

TINT TString8::CompareNoCase(const TCHAR *a_szString, TINT a_iLength) const
{
    if (a_iLength == -1) {
        return stricmp(m_pBuffer, a_szString);
    }
    return strnicmp(m_pBuffer, a_szString, a_iLength);
}

TString8 &TString8::Concat(const TString8 &a_rString, TINT a_iSize)
{
    if (a_iSize > a_rString.Length() || a_iSize == -1) {
        a_iSize = a_rString.Length();
    }

    TINT iOldLength = Length();
    TCHAR *pOldString = m_pBuffer;
    TINT iNewLength = iOldLength + a_iSize;
    TBOOL bAllocated = AllocBuffer(iNewLength, TFALSE);

    if (bAllocated == TTRUE) {
        TStringManager::String8Copy(m_pBuffer, pOldString, -1);
    }
    TStringManager::String8Copy(m_pBuffer + iOldLength, a_rString.m_pBuffer, a_iSize);
    m_pBuffer[iNewLength] = '\0';

    if (bAllocated == TTRUE && iOldLength > 0) {
        m_pAllocator->Free(pOldString);
    }
    return *this;
}

TString8 &TString8::Concat(const TCHAR *a_szString, TINT a_iSize)
{
    TINT iLength = TStringManager::String8Length(a_szString);

    if (a_iSize > iLength || a_iSize == -1) {
        a_iSize = iLength;
    }

    TINT iOldLength = Length();
    TCHAR *pOldString = m_pBuffer;
    TINT iNewLength = iOldLength + a_iSize;
    TBOOL bAllocated = AllocBuffer(iNewLength, TFALSE);

    if (bAllocated == TTRUE) {
        TStringManager::String8Copy(m_pBuffer, pOldString, -1);
    }
    TStringManager::String8Copy(m_pBuffer + iOldLength, a_szString, a_iSize);
    m_pBuffer[iNewLength] = '\0';

    if (bAllocated == TTRUE && iOldLength > 0) {
        m_pAllocator->Free(pOldString);
    }
    return *this;
}

TString8 &TString8::Remove(TINT a_iFirst, TINT a_iCount)
{
    TINT iOldLength = Length();
    TCHAR *pOldString = m_pBuffer;
    TINT iNewLength = iOldLength - a_iCount;
    TBOOL bAllocated = AllocBuffer(iNewLength, TFALSE);

    if (bAllocated == TTRUE) {
        TStringManager::String8Copy(m_pBuffer, pOldString, a_iFirst);
        TStringManager::String8Copy(m_pBuffer + a_iFirst, pOldString + a_iFirst + a_iCount, iNewLength - a_iFirst);
    } else {
        TStringManager::String8Copy(m_pBuffer + a_iFirst, m_pBuffer + a_iFirst + a_iCount, iNewLength - a_iFirst);
    }
    m_pBuffer[iNewLength] = '\0';

    if (bAllocated == TTRUE && iOldLength > 0) {
        m_pAllocator->Free(pOldString);
    }
    return *this;
}

// An empty function. The game calls it with a TString8 right after Format (a
// debug print compiled out?); its name and arguments are unknown.
void DebugPrintString(const TString8 &a_rString);
void DebugPrintString(const TString8 &a_rString)
{
}

TINT TString8::Find(const TCHAR *a_szFind, TINT a_iPos) const
{
    if (!IsIndexValid(a_iPos)) {
        return -1;
    }

    const TCHAR *pFound = strstr(m_pBuffer + a_iPos, a_szFind);
    return pFound ? pFound - m_pBuffer : -1;
}

TINT TString8::Find(TCHAR a_cFind, TINT a_iPos) const
{
    if (!IsIndexValid(a_iPos)) {
        return -1;
    }

    const TCHAR *pFound = strchr(m_pBuffer + a_iPos, a_cFind);
    return pFound ? pFound - m_pBuffer : -1;
}

TINT TString8::FindReverse(TCHAR a_cFind, TINT a_iPos) const
{
    if (a_iPos == -1) {
        a_iPos = Length();
    } else if (!IsIndexValid(a_iPos)) {
        return -1;
    }

    const TCHAR *pBuffer = m_pBuffer;
    for (; a_iPos >= 0; a_iPos--) {
        if (pBuffer[a_iPos] == a_cFind) {
            return a_iPos;
        }
    }
    return -1;
}

// The buffer, to change its characters. The name is a guess; Volcano Island's
// TString8 has the same helper.
static inline TCHAR *GetWritableBuffer(TString8 &a_rString)
{
    // DEADSTORE: writing the pointer back changes nothing. A guess: the three
    // functions that let the text be changed match only with it, here and (two of
    // them) in Volcano Island; the const operator[] matches without it.
    TCHAR *pBuffer = a_rString.m_pBuffer;
    a_rString.m_pBuffer = pBuffer;
    return pBuffer;
}

TString8 &TString8::MakeUpper()
{
    if (m_pBuffer) {
        strupr(GetWritableBuffer(*this));
    }
    return *this;
}

TString8 &TString8::MakeLower()
{
    if (m_pBuffer) {
        strlwr(GetWritableBuffer(*this));
    }
    return *this;
}

void TString8::Truncate(TINT a_iLength)
{
    TINT iOldLength = Length();
    if (a_iLength > iOldLength) {
        a_iLength = iOldLength;
    }

    TCHAR *pOldString = m_pBuffer;
    TBOOL bAllocated = AllocBuffer(a_iLength, TFALSE);

    if (bAllocated == TTRUE) {
        TStringManager::String8Copy(m_pBuffer, pOldString, a_iLength);
    }
    m_pBuffer[a_iLength] = '\0';

    if (bAllocated == TTRUE && iOldLength > 0) {
        m_pAllocator->Free(pOldString);
    }
}

TString8::operator const TCHAR *() const
{
    return m_pBuffer;
}

const TCHAR &TString8::operator[](TINT a_iIndex) const
{
    return m_pBuffer[a_iIndex];
}

TCHAR &TString8::operator[](TINT a_iIndex)
{
    return GetWritableBuffer(*this)[a_iIndex];
}

TString8 &TString8::operator=(const TString8 &a_rSrc)
{
    Copy(a_rSrc, -1);
    return *this;
}

TString8 &TString8::operator=(const TCHAR *a_szSrc)
{
    Copy(a_szSrc, -1);
    return *this;
}

TString8 *TString8::operator+=(const TString8 &a_rString)
{
    Concat(a_rString, -1);
    return this;
}

TString8 *TString8::operator+=(const TCHAR *a_szString)
{
    Concat(a_szString, -1);
    return this;
}

TString8 TString8::operator+(const TString8 &a_rString) const
{
    TString8 strResult(*this);
    strResult += a_rString;
    return strResult;
}

TString8 TString8::operator+(const TCHAR *a_szString) const
{
    TString8 strResult(*this);
    TString8 strString(a_szString);
    strResult += strString;
    return strResult;
}

TString8 operator+(const TCHAR *a_szString, const TString8 &a_rString)
{
    TString8 strResult(a_szString);
    strResult += a_rString;
    return strResult;
}

TBOOL TString8::operator==(const TString8 &a_rString) const
{
    return Compare(a_rString, -1) == 0;
}

TBOOL TString8::operator==(const TCHAR *a_szString) const
{
    return Compare(a_szString, -1) == 0;
}

// The OS wrappers. The Nintendo SDK functions (main.dol) keep their address
// names.
struct OSAlarm;
// The bus clock, which the SDK keeps at 0x800000F8.
// Declared without a size so that it isn't reached through r13.
extern "C" TUINT __OSBusClock[];
extern "C" void fn_8001A3F0(TSemaphore *a_pSemaphore, TINT a_iCount);  // OSInitSemaphore
extern "C" TINT fn_8001A50C(TSemaphore *a_pSemaphore);                 // OSSignalSemaphore
extern "C" TINT fn_8001A448(TSemaphore *a_pSemaphore);                 // OSWaitSemaphore
extern "C" TINT fn_8001A4B8(TSemaphore *a_pSemaphore);                 // OSTryWaitSemaphore
extern "C" void fn_80018A9C(TMutex *a_pMutex);                         // OSInitMutex
extern "C" void fn_80018AD4(TMutex *a_pMutex);                         // OSLockMutex
extern "C" TBOOL fn_80018CE8(TMutex *a_pMutex);                        // OSTryLockMutex
extern "C" void fn_80018BB0(TMutex *a_pMutex);                         // OSUnlockMutex
extern "C" TBOOL fn_8001AD30(OSThread *a_pThread, void *(*a_pFunc)(void *), void *a_pParam, void *a_pStack,
                             TUINT a_uiStackSize, TINT a_iPriority, TUINT16 a_uiAttr); // OSCreateThread
extern "C" TINT fn_8001B1B8(OSThread *a_pThread);                      // OSResumeThread
extern "C" TINT fn_8001B440(OSThread *a_pThread);                      // OSSuspendThread
extern "C" void fn_8001AFFC(OSThread *a_pThread);                      // OSCancelThread
extern "C" OSThread *fn_8001A75C();                                    // OSGetCurrentThread
extern "C" void fn_80014604(OSAlarm *a_pAlarm);                        // OSCreateAlarm
extern "C" void fn_80014864(OSAlarm *a_pAlarm, long long a_iTicks,
                            void (*a_pHandler)(OSAlarm *, void *));    // OSSetAlarm

TBOOL TSemaphore::Create(TINT a_iInitCount, TINT a_iMaxCount)
{
    fn_8001A3F0(this, a_iInitCount);
    return TTRUE;
}

TBOOL TSemaphore::Destroy()
{
    return TTRUE;
}

TBOOL TSemaphore::Signal()
{
    fn_8001A50C(this);
    return TTRUE;
}

TBOOL TSemaphore::Wait()
{
    fn_8001A448(this);
    return TTRUE;
}

TBOOL TSemaphore::Poll()
{
    return fn_8001A4B8(this) >= 0;
}

TBOOL TMutex::Create()
{
    fn_80018A9C(this);
    return TTRUE;
}

TBOOL TMutex::Destroy()
{
    return TTRUE;
}

TBOOL TMutex::Lock(TUINT a_uiFlags)
{
    TBOOL bLocked;

    if (a_uiFlags & FLAG_NO_WAIT) {
        bLocked = fn_80018CE8(this);
    } else {
        fn_80018AD4(this);
        bLocked = TTRUE;
    }
    return bLocked != TFALSE;
}

TBOOL TMutex::Unlock()
{
    fn_80018BB0(this);
    return TTRUE;
}

TBOOL TGenericFifo::Create(TCHAR *a_pBuffer, TINT a_iMaxItems, TINT a_iItemSize)
{
    m_iItemSize = a_iItemSize;
    m_iMaxItems = a_iMaxItems;
    m_pDataBegin = a_pBuffer;
    m_pDataEnd = a_pBuffer + a_iItemSize * a_iMaxItems;
    m_pDataPopCursor = a_pBuffer;
    m_pDataPushCursor = a_pBuffer;
    m_semNumFreeItems.Create(a_iMaxItems, a_iMaxItems);
    m_semNumUsedItems.Create(0, m_iMaxItems);
    m_oMutex.Create();
    return TTRUE;
}

TBOOL TGenericFifo::Destroy()
{
    m_oMutex.Destroy();
    m_semNumUsedItems.Destroy();
    m_semNumFreeItems.Destroy();
    return TTRUE;
}

TBOOL TGenericFifo::Push(void *a_pItem, Flags a_iFlags)
{
    TBOOL bResult = (a_iFlags & Flags_PollSemaphore) ? m_semNumFreeItems.Poll() : m_semNumFreeItems.Wait();
    if (!bResult)
        return TFALSE;

    m_oMutex.Lock();
    memcpy(m_pDataPushCursor, a_pItem, m_iItemSize);
    m_pDataPushCursor += m_iItemSize;
    if (m_pDataPushCursor == m_pDataEnd)
        m_pDataPushCursor = m_pDataBegin;
    m_oMutex.Unlock();
    m_semNumUsedItems.Signal();
    return TTRUE;
}

TBOOL TGenericFifo::Pop(void *a_pOut, Flags a_iFlags)
{
    TBOOL bResult = (a_iFlags & Flags_PollSemaphore) ? m_semNumUsedItems.Poll() : m_semNumUsedItems.Wait();
    if (!bResult)
        return TFALSE;

    m_oMutex.Lock();
    memcpy(a_pOut, m_pDataPopCursor, m_iItemSize);
    m_pDataPopCursor += m_iItemSize;
    if (m_pDataPopCursor == m_pDataEnd)
        m_pDataPopCursor = m_pDataBegin;
    m_oMutex.Unlock();
    m_semNumFreeItems.Signal();
    return TTRUE;
}

TBOOL TThread::Create(TUINT a_uiStackSize, TINT a_iPriority, FLAGS a_eFlags)
{
    m_hThreadHnd = (OSThread *)m_oThread;
    void *(*pEntry)(void *) = ThreadEntry;
    m_pStack = TMemory::GetSingleton()->Alloc(a_uiStackSize, 8, TNULL, TNULL, -1);

    if (!fn_8001AD30((OSThread *)m_oThread, pEntry, this, (TCHAR *)m_pStack + a_uiStackSize, a_uiStackSize,
                     a_iPriority, 0))
        return TFALSE;

    TThreadManager::ms_pSingleton->InsertThread(this);
    if ((a_eFlags & FLAGS_SUSPENDED) == 0)
        fn_8001B1B8((OSThread *)m_oThread);
    return TTRUE;
}

TBOOL TThread::Destroy()
{
    TThreadManager::ms_pSingleton->RemoveThread(this);
    m_hThreadHnd = TNULL;
    fn_8001AFFC((OSThread *)m_oThread);
    return TTRUE;
}

void *TThread::ThreadEntry(void *a_pThread)
{
    TThread *pThread = (TThread *)a_pThread;
    pThread->Main();
    Exit(pThread);
    return TNULL;
}

void TThread::ExitCurrent()
{
    Exit(TThreadManager::ms_pSingleton->FindThread(fn_8001A75C()));
}

void TThread::Exit(TThread *a_pThread)
{
    TThreadManager::ms_pSingleton->RemoveThread(a_pThread);
    a_pThread->m_hThreadHnd = TNULL;
    fn_8001AFFC((OSThread *)a_pThread->m_oThread);
}

// An OSAlarm (0x28 bytes) and the thread it wakes up.
struct TThreadSleepAlarm {
    TUINT m_oAlarm[0x28 / 4];
    OSThread *m_pThread;
};

void TThreadSleepAlarmHandler(OSAlarm *a_pAlarm, void *a_pContext);

void TThread::Sleep(TUINT a_uiMilliseconds)
{
    TThreadSleepAlarm oAlarm;
    fn_80014604((OSAlarm *)&oAlarm);
    oAlarm.m_pThread = fn_8001A75C();
    fn_80014864((OSAlarm *)&oAlarm, a_uiMilliseconds * ((__OSBusClock[0] / 4) / 1000), TThreadSleepAlarmHandler);
    fn_8001B440(oAlarm.m_pThread);
}

void TThreadSleepAlarmHandler(OSAlarm *a_pAlarm, void *a_pContext)
{
    fn_8001B1B8(((TThreadSleepAlarm *)a_pAlarm)->m_pThread);
}

void TThreadManager::Create()
{
    ms_pSingleton = this;
    m_oMutex.Create();
}

void TThreadManager::Delete()
{
    m_oMutex.Destroy();
    ms_pSingleton = TNULL;
}

void TThreadManager::InsertThread(TThread *a_pThread)
{
    m_oMutex.Lock();
    m_Threads.InsertHead(a_pThread);
    m_oMutex.Unlock();
}

void TThreadManager::RemoveThread(TThread *a_pThread)
{
    m_oMutex.Lock();
    a_pThread->Remove();
    m_oMutex.Unlock();
}

TThread *TThreadManager::FindThread(OSThread *a_hThreadHnd)
{
    m_oMutex.Lock();
    TThread *pResult = TNULL;

    for (TThread *pThread = m_Threads.Begin(); pThread != m_Threads.End(); pThread = (TThread *)pThread->Next()) {
        if (pThread->m_hThreadHnd == a_hThreadHnd) {
            pResult = pThread;
            break;
        }
    }

    m_oMutex.Unlock();
    return pResult;
}

TThreadManager *TThreadManager::ms_pSingleton;
TThreadManager g_oThreadManager __asm__("g_oThreadManager");
