#ifndef GAME_AACTORCINDY_H
#define GAME_AACTORCINDY_H

#include "game/ANTWorldEntityAnimated.h"

// The actor for Cindy (0x150 bytes, no data of its own). The code is in
// src/game/AActorCindy.cpp.
class AActorCindy : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AActorCindy();
    virtual ~AActorCindy();

    // Not called. The original's .rodata keeps an empty string before
    // "SS_Cindy": an inline function of the class used it, and the linker
    // removed the function.
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *AActorCindy::UnkStripped() { return ""; }

#endif
