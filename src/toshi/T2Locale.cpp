// Unit 0x7F2AF4A0-0x7F2AF70C (was the start of game/Unk7F2AF4A0.cpp):
// T2Locale (include/toshi/T2Locale.h), OpenToshi's (de Blob) without the
// game hooks in GetString.

#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"

T2Locale *T2Locale::ms_pSingleton = TNULL;

T2Locale::T2Locale(TINT a_iLangCount, TUINT a_uiBufferSize, void *a_pBuffer)
{
    m_pBuffer = a_pBuffer;
    m_pStringTable = TNULL;
    m_iLangId = -1;
    m_bOwnsBuffer = TFALSE;
    ms_pSingleton = this;

    if (m_pBuffer == TNULL) {
        m_pBuffer = TMalloc(a_uiBufferSize + (TTRB::GetHeaderSize(1) + TTRB::GetSymbolTableSize(1)));
        m_bOwnsBuffer = TTRUE;
    }

    m_Locale.SetMemoryFunctions(TRBAllocator, TRBDeallocator, this);
}

T2Locale::~T2Locale()
{
    m_Locale.Close();
    if (m_bOwnsBuffer)
        TFree(m_pBuffer);
    ms_pSingleton = TNULL;
}

void T2Locale::SetLanguage(TINT a_iLang)
{
    if (a_iLang != m_iLangId && (m_Locale.Close(), a_iLang >= 0)) {
        const TCHAR *szFileName = GetLanguageFilename(a_iLang);
        m_pBufferPos = m_pBuffer;
        m_Locale.Load(szFileName, 0);
        m_pStringTable = (LocaleStrings *)m_Locale.GetSymbolAddress("LocaleStrings");
        m_iLangId = a_iLang;
    }
}

TWCHAR *T2Locale::GetString(TINT a_iString)
{
    return m_pStringTable->m_ppStrings[a_iString];
}

TWCHAR *T2Locale::GetString(TWCHAR *a_wszDst, TINT a_iDstSize, TINT a_iString)
{
    TWCHAR *wszString = GetString(a_iString);
    if (wszString != TNULL) {
        TStringManager::String16CopySafe(a_wszDst, wszString, a_iDstSize);
        return a_wszDst;
    }
    *a_wszDst = 0;
    return TNULL;
}

void *T2Locale::TRBAlloc(TUINT32 a_uiSize)
{
    void *pMem = m_pBufferPos;
    m_pBufferPos = (TUINT8 *)pMem + a_uiSize;
    return pMem;
}

void *T2Locale::TRBAllocator(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk,
                             void *a_pUserData)
{
    return ((T2Locale *)a_pUserData)->TRBAlloc(a_uiSize);
}

void T2Locale::TRBDeallocator(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk,
                              void *a_pUserData)
{
}
