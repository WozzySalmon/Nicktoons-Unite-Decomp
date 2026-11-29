#ifndef GAME_AACTORGARY_H
#define GAME_AACTORGARY_H

#include "game/ANTWorldEntityAnimated.h"

// The actor for Gary (0x150 bytes, no data of its own). The code is in
// src/game/AActorGary.cpp.
class AActorGary : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AActorGary();
    virtual ~AActorGary();

    // Stand-in for an empty string the original's .rodata keeps before
    // "SS_gary". The function that used it was removed by the linker and
    // is unknown; without this, "SS_gary" is six bytes too early.
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *AActorGary::UnkStripped() { return ""; }

#endif
