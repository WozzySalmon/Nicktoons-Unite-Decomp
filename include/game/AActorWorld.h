#ifndef GAME_AACTORWORLD_H
#define GAME_AACTORWORLD_H

#include "game/ANTWorldEntityAnimated.h"

// The world actor (0x150 bytes, no data of its own). Its constructor gives
// ANTWorldEntityAnimated the pooled name "SS_combo_world". The code is in
// src/game/AActorWorld.cpp.
class AActorWorld : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AActorWorld();
    virtual ~AActorWorld();

    // Not called. The original's .rodata keeps four zero bytes before
    // "SS_combo_world": an inline function of the class used an empty
    // string, and the linker removed the function.
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *AActorWorld::UnkStripped() { return ""; }

#endif
