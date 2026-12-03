#ifndef GAME_TUNK80195F28_H
#define GAME_TUNK80195F28_H

#include "toshi/Defines.h"
#include "toshi/TTRB.h"

class TUnk80195F28;

// The empty first base of the locale name table: its constructor stores the
// object in lbl_80195F28 before anything else (TSingleton's shape, with an
// address-named pointer), its destructor clears it.
class TUnk80195F28Singleton {
public:
    TUnk80195F28Singleton();
    ~TUnk80195F28Singleton();
};

// The table of the locale's string names ("data/locale/enumMap.trb", its
// symbol "LocaleStrings"): the name of each string, in the order of the
// locale files' strings. Its list of names at 0x1C4 is searched by
// Unk7F245634, which returns the index of a matching name (-1 otherwise).
// Code in game/Unk7F245558.cpp.
class TUnk80195F28 : public TUnk80195F28Singleton {
public:
    struct Names {
        TINT m_iCount;           // 0x0
        const TCHAR **m_ppNames; // 0x4
    };

    TUnk80195F28(const TCHAR *a_szFile);
    ~TUnk80195F28();
    TINT Unk7F245634(const char *a_pName) __asm__("fn_7F245634");

    static TUnk80195F28 *ms_pSingleton __asm__("lbl_80195F28");

    TTRB m_oTRB;     // 0x4
    Names *m_pNames; // 0x1C4
};

inline TUnk80195F28Singleton::TUnk80195F28Singleton()
{
    TUnk80195F28::ms_pSingleton = static_cast<TUnk80195F28 *>(this);
}

inline TUnk80195F28Singleton::~TUnk80195F28Singleton()
{
    TUnk80195F28::ms_pSingleton = TNULL;
}

#endif
