#ifndef GAME_TLEVELENTRY_H
#define GAME_TLEVELENTRY_H

#include "toshi/Defines.h"

// One level of the level table (0x50 bytes): its directory and asset files.
// The loading screen copies the entry and hands it to the world.
struct TLevelEntry {
    TINT m_iLevel;                    // 0x00: the level's number (the weather depends on it too)
    const TCHAR *m_szDirectory;       // 0x04: ("%slevelnfo.trb")
    const TCHAR *m_szTextures;        // 0x08: its texture library
    const TCHAR *const *m_apszPacks;  // 0x0C: the four asset packs (ALevelPackLoader)
    TINT m_iUnk10;                    // 0x10
    const TCHAR *const *m_apszTerrainNames; // 0x14
    TINT m_iNumTerrainNames;          // 0x18
    const TCHAR *m_szNetwork;         // 0x1C: the AI network
    const TCHAR *m_szLevelInfo;       // 0x20: the cameras and regions
    const TCHAR *m_szEntities;        // 0x24: the entity manager's file
    const TCHAR *m_szParticles;       // 0x28
    const TCHAR *m_szSky;             // 0x2C
    const TCHAR *const *m_apszCommonSounds; // 0x30: the sound banks every level has
    TINT m_iNumCommonSounds;          // 0x34
    const TCHAR *const *m_apszLevelSounds;  // 0x38: the level's own
    TINT m_iNumLevelSounds;           // 0x3C
    const TCHAR *m_szSequences;       // 0x40: the ASSeqController file
    const TCHAR *m_szLightingFile;    // 0x44
    const TINT *m_piProjectileCounts; // 0x48: how many of each projectile (AProjectileManager)
    TBOOL m_bToxicWater;              // 0x4C: water splashes use the toxic effect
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
