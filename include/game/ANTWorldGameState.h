#ifndef GAME_ANTWORLDGAMESTATE_H
#define GAME_ANTWORLDGAMESTATE_H

#include "game/ANTGameState.h"

// Placeholder for the object the world states hold at 0x58: its vtable
// pointer is at 0x560 and its first virtual slot is the destructor.
class TUnkANTWorldGameState58 {
public:
    virtual ~TUnkANTWorldGameState58() = 0;
    virtual void Unk2(TFLOAT a_fDeltaTime) = 0; // the per-frame update (ANickToonsWorldState::OnUpdate)
    virtual void Unk3(TFLOAT a_fValue) = 0;

    TUINT8 m_aUnk00[0x8];
    TUINT32 m_uiUnk08; // 0x8
    TUINT8 m_aUnk0C[0x560 - 0xC];
};

// The base of the world states (0x5C bytes). Its only own member is a
// pointer to the large world object, deleted by the destructor. The code
// is in src/game/ANTWorldGameState.cpp.
class ANTWorldGameState : public ANTGameState {
    TDECLARE_CLASS();

public:
    ANTWorldGameState();
    virtual ~ANTWorldGameState();

    TUnkANTWorldGameState58 *m_pLevelWorld; // 0x58
};

#endif
