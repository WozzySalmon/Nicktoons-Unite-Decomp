#ifndef GAME_AJACKFENTONBEHAVIOUR_H
#define GAME_AJACKFENTONBEHAVIOUR_H

class TClass;

#include "game/AEnemyBehaviour.h"

// Jack Fenton's enemy behaviour (0x120 bytes, like its parent). Its
// constructor sets 4.0f at 0xCC and 0 at 0x18; its override of slot 14
// (SelectSchedule in main's AAIBehaviour.h, OpenToshi's SelectSchedule) starts
// an AEnemySchedule from the owner's component list, with a flag that is 0
// for schedule 1 and 1 for every other draw of TRandom::GetInt(10). The code
// is in src/game/AJackFentonBehaviour.cpp.
class AJackFentonBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AJackFentonBehaviour();
    virtual ~AJackFentonBehaviour();

    virtual void SelectSchedule();

    // Stand-in for a function the original linker removed: its -1.0f is
    // in this unit's .rodata, after the constructor's 0.0f.
    TFLOAT UnkStripped() TSTRIPPED;
};

#endif
