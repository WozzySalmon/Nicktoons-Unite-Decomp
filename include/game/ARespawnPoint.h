#ifndef GAME_ARESPAWNPOINT_H
#define GAME_ARESPAWNPOINT_H

#include "game/ANTWorldEntity.h"

// A world entity that adds no data of its own to ANTWorldEntity (0xD0 bytes):
// it overrides GetClass and the destructor. The code is in
// src/game/ARespawnPoint.cpp.
class ARespawnPoint : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ARespawnPoint();
    virtual ~ARespawnPoint();
};

#endif
