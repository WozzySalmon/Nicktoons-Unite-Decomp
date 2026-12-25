#ifndef GAME_ANTWORLDGAMESTATE_H
#define GAME_ANTWORLDGAMESTATE_H

#include "game/ANTGameState.h"

class ALevelWorld;

// The base of the world states (0x5C bytes). Its only own member is a
// pointer to the large world object, deleted by the destructor. The code
// is in src/game/ANTWorldGameState.cpp.
class ANTWorldGameState : public ANTGameState {
    TDECLARE_CLASS();

public:
    ANTWorldGameState();
    virtual ~ANTWorldGameState();

    ALevelWorld *m_pLevelWorld; // 0x58
};

#endif
