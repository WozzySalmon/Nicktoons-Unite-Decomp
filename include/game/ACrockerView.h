#ifndef GAME_ACROCKERVIEW_H
#define GAME_ACROCKERVIEW_H

#include "toshi/Defines.h"

// The object stored at AProjectileCrockerSpawnGrunt+0x40: only the two fields
// the projectile's update reads are known. Its own unit is still the
// original's code, so it keeps the address of the function that reads it as
// its name.
class ACrockerView {
public:
    TUINT8 m_aUnk00[0x30];
    void *m_pUnk30;         // 0x30
    TUINT8 m_aUnk34[0x3DC]; // 0x34..0x40F
    TINT m_iStage;        // 0x410
};

#endif
