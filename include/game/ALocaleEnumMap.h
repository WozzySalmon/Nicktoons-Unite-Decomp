#ifndef GAME_ALOCALEENUMMAP_H
#define GAME_ALOCALEENUMMAP_H

#include "toshi/Defines.h"
#include "toshi/TTRB.h"

class ALocaleEnumMap;

// The empty first base of the locale name table: its constructor stores the
// object in ALocaleEnumMap::ms_pSingleton before anything else (TSingleton's shape, with an
// address-named pointer), its destructor clears it.
class ALocaleEnumMapSingleton {
public:
    ALocaleEnumMapSingleton();
    ~ALocaleEnumMapSingleton();
};

// The table of the locale's string names ("data/locale/enumMap.trb", its
// symbol "LocaleStrings"): the name of each string, in the order of the
// locale files' strings. Its list of names at 0x1C4 is searched by
// FindName, which returns the index of a matching name (-1 otherwise).
// Code in game/ALocaleEnumMap.cpp.
class ALocaleEnumMap : public ALocaleEnumMapSingleton {
public:
    struct Names {
        TINT m_iCount;           // 0x0
        const TCHAR **m_ppNames; // 0x4
    };

    ALocaleEnumMap(const TCHAR *a_szFile);
    ~ALocaleEnumMap();
    TINT FindName(const char *a_pName);

    static ALocaleEnumMap *ms_pSingleton __asm__("_14ALocaleEnumMap.ms_pSingleton");

    TTRB m_oTRB;     // 0x4
    Names *m_pNames; // 0x1C4
};

inline ALocaleEnumMapSingleton::ALocaleEnumMapSingleton()
{
    ALocaleEnumMap::ms_pSingleton = static_cast<ALocaleEnumMap *>(this);
}

inline ALocaleEnumMapSingleton::~ALocaleEnumMapSingleton()
{
    ALocaleEnumMap::ms_pSingleton = TNULL;
}

#endif
