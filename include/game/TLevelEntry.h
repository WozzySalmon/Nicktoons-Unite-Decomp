#ifndef GAME_TLEVELENTRY_H
#define GAME_TLEVELENTRY_H

#include "toshi/Defines.h"

// The table's 0x50-byte entry. The level paths and TRB names are the words
// used by the front-end level loader; the other words are read by the game's
// world loader, so they keep their offsets' names.
struct TLevelEntry {
    TINT m_iLevel;              // 0x00
    const TCHAR *m_pszDirectory; // 0x04
    const TCHAR *m_pszWorldFile; // 0x08
    const void *m_pPacks;        // 0x0C: the four asset packs (ALevelPackLoader)
    TINT m_iUnk10;              // 0x10
    TINT m_iUnk14;              // 0x14
    const void *m_pUnk18;       // 0x18
    const TCHAR *m_pszNetwork;  // 0x1C
    const TCHAR *m_pszCamera;   // 0x20
    const TCHAR *m_pszEntities; // 0x24
    const TCHAR *m_pszParticles;// 0x28
    const TCHAR *m_pszSky;      // 0x2C
    const void *m_pCommonSounds; // 0x30: the sound banks every level has
    TINT m_iNumCommonSounds;    // 0x34
    const void *m_pLevelSounds; // 0x38: the level's own
    TINT m_iNumLevelSounds;     // 0x3C
    const void *m_pSequences;   // 0x40: the ASSeqController file
    const TCHAR *m_pszRender;   // 0x44
    const void *m_pProjectileCounts; // 0x48: how many of each projectile
    TINT m_iUnk4C;              // 0x4C
};

// The level-table functions (game/ALevelTable.cpp, the file before
// ANickToonsWorldState's).

// The table entry of a level (the table is the 18 entries at 0x80051A48).
const TLevelEntry *GetLevelEntry(TINT a_iLevel);
// Maps a level id to its place in the level order (14, 0, 1, 2, 3, 15, 4,
// ... become 0, 1, 2, ...); other ids are returned unchanged.
TINT GetLevelOrder(TINT a_iLevel);
// The number of levels in the 0x1FFF mask of the first 18.
TINT GetNumLevels();
// The number of levels in the 0x1FFF mask among the first a_iCount.
TINT CountLevelsBefore(TINT a_iCount);
// The name of a level (an empty string for ids without one).
TWCHAR *GetLevelName(TINT a_iLevel);

#endif
