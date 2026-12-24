// Unit 0x7F245558-0x7F2456BC: the table of the locale's string names
// (include/game/ALocaleEnumMap.h).

#include <new>
#include "toshi/TMemory.h"
#include "game/ALocaleEnumMap.h"
#include "string.h"

// The memory functions the game gives its TRB files (game/AMemoryPools.cpp).
void *MallocPool2Too(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData) __asm__("MallocPool2Too__FUcUlsUlPv");
void FreePool2Too(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData) __asm__("FreePool2Too__FUcPvsUlT1");

ALocaleEnumMap *ALocaleEnumMap::ms_pSingleton = TNULL;

ALocaleEnumMap::ALocaleEnumMap(const TCHAR *a_szFile)
{
    m_oTRB.SetMemoryFunctions(MallocPool2Too, FreePool2Too, TNULL);
    m_oTRB.Load(a_szFile, 0);
    m_pNames = (Names *)m_oTRB.GetSymbolAddress("LocaleStrings");
}

ALocaleEnumMap::~ALocaleEnumMap()
{
    m_oTRB.Close();
}

TINT ALocaleEnumMap::FindName(const char *a_pName)
{
    if (a_pName == TNULL)
        return -1;
    for (TINT i = 0; i < m_pNames->m_iCount; i++) {
        if (strcmp(m_pNames->m_ppNames[i], a_pName) == 0)
            return i;
    }
    return -1;
}
