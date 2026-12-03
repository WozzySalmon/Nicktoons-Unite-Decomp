#ifndef GAME_ALOCALEMANAGER_H
#define GAME_ALOCALEMANAGER_H

#include "toshi/T2Locale.h"

// The game's locale (OpenBarnyard's ALocaleManager): it gives the file name
// of each of the seven languages and owns the string buffer (0x1D8 bytes
// after T2Locale's; its vtable is lbl_800A9760). Code in game/ALocaleManager.cpp.
class ALocaleManager : public T2Locale {
public:
    ALocaleManager();
    virtual ~ALocaleManager();
    virtual const TCHAR *GetLanguageFilename(TINT a_iLang);

    // The three-letter code of a language (OpenBarnyard's GetLanguageName);
    // the linker stripped it, its strings are left in .rodata.
    static TSTRIPPED const TCHAR *GetLanguageName(TINT a_iLang);

    // Creates this and the table of string names; the language is set by
    // the caller. Always returns 1.
    static TBOOL Create() __asm__("fn_7F245788");
    // Deletes both.
    static void Destroy() __asm__("fn_7F2457E0");

    void *m_pLocaleBuffer; // 0x1D8
};

#endif
