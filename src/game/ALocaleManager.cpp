// game/ALocaleManager.cpp (0x7F2456BC-0x7F24584C): ALocaleManager (include/game/ALocaleManager.h),
// the game's language files.

#include <new>
#include "game/ALocaleManager.h"
#include "game/ALocaleEnumMap.h"
#include "toshi/TMemory.h"

// The language files, indexed by language number (English, UK English,
// Japanese, German, Italian, Spanish, French).
const TCHAR *g_apszLanguageFiles[7] = {"Data/Locale/eng.trb", "Data/Locale/eng-uk.trb", "Data/Locale/jpn.trb",
                                       "Data/Locale/ger.trb", "Data/Locale/ita.trb",    "Data/Locale/spa.trb",
                                       "Data/Locale/fre.trb"};

// The game's memory blocks (the locale's buffer comes from the third).
extern TMemory::MemBlock *g_apPoolBlocks[];

// The size of the locale buffer: the TRB's header and symbol table (read
// first) and 0x40000 bytes of strings.
static inline TUINT LocaleBufferSize()
{
    TUINT uiHeader = TTRB::GetHeaderSize(1);
    return TTRB::GetSymbolTableSize(1) + uiHeader + 0x40000;
}

ALocaleManager::ALocaleManager()
    : T2Locale(7, 0x40000,
               m_pLocaleBuffer = TMalloc(LocaleBufferSize(), g_apPoolBlocks[2], TNULL, -1))
{
}

ALocaleManager::~ALocaleManager()
{
    TFree(m_pLocaleBuffer);
}

TBOOL ALocaleManager::Create()
{
    new ALocaleManager;
    new ALocaleEnumMap("data/locale/enumMap.trb");
    return TTRUE;
}

void ALocaleManager::Destroy()
{
    if (T2Locale::ms_pSingleton != TNULL)
        delete T2Locale::ms_pSingleton;
    if (ALocaleEnumMap::ms_pSingleton != TNULL)
        delete ALocaleEnumMap::ms_pSingleton;
}

const TCHAR *ALocaleManager::GetLanguageFilename(TINT a_iLang)
{
    return g_apszLanguageFiles[a_iLang];
}

const TCHAR *ALocaleManager::GetLanguageName(TINT a_iLang)
{
    switch (a_iLang) {
        case 6:
            return "FRE";
        case 3:
            return "DEU";
        case 4:
            return "ITA";
        case 5:
            return "ESL";
        case 2:
            return "JPN";
        default:
            return "ENG";
    }
}
