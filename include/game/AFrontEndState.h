#ifndef GAME_AFRONTENDSTATE_H
#define GAME_AFRONTENDSTATE_H

#include "game/AGameState.h"

// The base of the front end's states (0x58 bytes, no members of its own).
// Unk13 is inline, emitted after the static initialiser; Unk25 is the same
// test as ANTGameState::Unk26. The new function keeps its address's name.
// The code is in src/game/AFrontEndState.cpp.
class AFrontEndState : public AGameState {
    TDECLARE_CLASS();

public:
    AFrontEndState();
    virtual ~AFrontEndState();

    virtual TBOOL Unk13() __asm__("fn_7F009140");
    virtual void OnInsertion() __asm__("fn_7F009018");
    virtual void OnRemoval() __asm__("fn_7F009038");
    // TTRUE unless a_pObject is a game state.
    virtual TBOOL Unk25(TObject *a_pObject) __asm__("fn_7F009058");
};

inline TBOOL AFrontEndState::Unk13() { return TTRUE; }

#endif
