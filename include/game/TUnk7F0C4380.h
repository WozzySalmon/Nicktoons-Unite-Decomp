#ifndef GAME_TUNK7F0C4380_H
#define GAME_TUNK7F0C4380_H

#include "game/ANTCharEntity.h"
#include "toshi/TPString8.h"

// Stand-in for what AEnemyManager::SpawnEnemy returns. The function returns an AEnemy
// (src/game/Unk7F0C3DA8.cpp), whose ANTCharEntity part is at +0x10, but its
// callers here read the pointer as an ANTCharEntity at offset 0 (AVlad's
// 0xB0 is then m_oComponents.m_pUnk14, really AEnemy's behaviour pointer).
// APropShakable reads it as an AEnemy subclass (TUnk7F16A9E8).
class TUnk7F0C4380 : public ANTCharEntity {
public:
    TUnk7F0C4380(const TPString8 &a_rName) : ANTCharEntity(a_rName) {}
};

#endif
