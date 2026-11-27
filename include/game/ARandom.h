#ifndef GAME_ARANDOM_H
#define GAME_ARANDOM_H

#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TRandom.h"

// The game's random number generator (as in OpenBarnyard). 0x9C bytes:
// vtable pointer, the TSingleton base (4 bytes), then the TRandom.
class ARandom : public TObject, public TSingleton<ARandom> {
    TDECLARE_CLASS();

public:
    ARandom();
    virtual ~ARandom();

    TRandom m_oRandom; // 0x08
};

#endif
