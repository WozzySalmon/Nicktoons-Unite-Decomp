#ifndef GAME_AMINIGAMESTATE_H
#define GAME_AMINIGAMESTATE_H

#include "game/ANTGameState.h"

// The base of the mini-game states (0x5C bytes). While m_bUnk58 is set
// (from the start), OnUpdate stops when the pure Unk27 returns TFALSE
// (the derived classes' Unk27 use the frame time).
// OnUpdate is inline, emitted after the static initialiser. The code is
// in src/game/AMiniGameState.cpp.
class AMiniGameState : public ANTGameState {
    TDECLARE_CLASS();

public:
    AMiniGameState();
    virtual ~AMiniGameState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F200AB4");
    virtual TBOOL Unk27(TFLOAT a_fDeltaTime) = 0;

    TBOOL m_bUnk58; // 0x58
};

inline TBOOL AMiniGameState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_bUnk58 && !Unk27(a_fDeltaTime))
        return TFALSE;

    return ANTGameState::OnUpdate(a_fDeltaTime);
}

#endif
