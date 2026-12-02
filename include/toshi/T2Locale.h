#ifndef TOSHI_T2LOCALE_H
#define TOSHI_T2LOCALE_H

#include "toshi/TTRB.h"

// Toshi's localised string table (OpenToshi's T2Locale, de Blob), 0x1D8
// bytes. The game's locale class derives from it and gives the file name of
// each language. The code is in src/toshi/T2Locale.cpp.
class T2Locale {
public:
    // The "LocaleStrings" symbol of a language's TRB file.
    struct LocaleStrings {
        TINT m_iNumStrings;  // 0x0
        TWCHAR **m_ppStrings; // 0x4
    };

    // Allocates the TRB buffer itself when a_pBuffer is TNULL.
    T2Locale(TINT a_iLangCount, TUINT a_uiBufferSize, void *a_pBuffer);
    virtual ~T2Locale();
    virtual const TCHAR *GetLanguageFilename(TINT a_iLang) = 0;

    // Loads language a_iLang (a negative one only closes the current file).
    void SetLanguage(TINT a_iLang);
    TWCHAR *GetString(TINT a_iString);
    // Copies string a_iString into a_wszDst and returns it (TNULL, with an
    // empty string, if there is no such string).
    TWCHAR *GetString(TWCHAR *a_wszDst, TINT a_iDstSize, TINT a_iString);
    // Hands out the next a_uiSize bytes of the buffer (the TRB's allocator).
    void *TRBAlloc(TUINT32 a_uiSize);

    static void *TRBAllocator(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk,
                              void *a_pUserData);
    static void TRBDeallocator(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk,
                               void *a_pUserData);

    static T2Locale *ms_pSingleton;

    TTRB m_Locale;                  // 0x0
    void *m_pBuffer;                // 0x1C0
    void *m_pBufferPos;             // 0x1C4
    LocaleStrings *m_pStringTable;  // 0x1C8
    TINT m_iLangId;                 // 0x1CC
    TBOOL m_bOwnsBuffer;            // 0x1D0
    // vtable at 0x1D4
};

#endif
