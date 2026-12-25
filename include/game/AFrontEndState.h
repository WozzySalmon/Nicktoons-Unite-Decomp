#ifndef GAME_AFRONTENDSTATE_H
#define GAME_AFRONTENDSTATE_H

#include "game/AGameState.h"

// The base of the front end's states (0x58 bytes, no members of its own).
// Unk13 is inline, emitted after the static initialiser; Unk25 is the same
// test as ANTGameState::IsNotGameState. The new function keeps its address's name.
// The code is in src/game/AFrontEndState.cpp.
class AFrontEndState : public AGameState {
    TDECLARE_CLASS();

public:
    AFrontEndState();
    virtual ~AFrontEndState();

    virtual TBOOL UpdatesWhilePaused();
    virtual void OnInsertion();
    virtual void OnRemoval();
    // TTRUE unless a_pObject is a game state.
    virtual TBOOL IsNotGameState(TObject *a_pObject);
};

inline TBOOL AFrontEndState::UpdatesWhilePaused() { return TTRUE; }

#endif
