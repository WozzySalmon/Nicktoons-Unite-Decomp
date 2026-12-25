#ifndef GAME_AMATERIALTABLEENTRY_H
#define GAME_AMATERIALTABLEENTRY_H

#include "toshi/Defines.h"

// One 0x128-byte record of the table at g_aMaterialTable, which the TRB loading
// callbacks in Unk7F05EF50's unit fill. The seven 0x20-byte names start at
// 0x48; records 2 and 3 are the two texture names.
class AMaterialTableEntry {
public:
    // Empty: the static initialiser's bare 100-step loop is the table's
    // construction (AModelLoader's unit).
    AMaterialTableEntry() {}

    TCHAR m_szName[0x48];    // 0x0
    TCHAR m_aNames[7][0x20]; // 0x48
};

#endif
