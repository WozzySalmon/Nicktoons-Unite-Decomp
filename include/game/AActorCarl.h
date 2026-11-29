#ifndef GAME_AACTORCARL_H
#define GAME_AACTORCARL_H

#include "game/ANTWorldEntityAnimated.h"

// The actor for Carl (0x150 bytes, no data of its own). The code is in
// src/game/AActorCarl.cpp.
class AActorCarl : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AActorCarl();
    virtual ~AActorCarl();

    // Not called. The original's .rodata keeps an empty string before
    // "SS_Carl": an inline function of the class used it, and the linker
    // removed the function.
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *AActorCarl::UnkStripped() { return ""; }

#endif
