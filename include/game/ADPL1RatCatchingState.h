#ifndef GAME_ADPL1RATCATCHINGSTATE_H
#define GAME_ADPL1RATCATCHINGSTATE_H

#include "game/AMiniGameState.h"

// Placeholder for the 0x170-byte mini-game state whose unit
// (game/Unk7F1FE320.cpp) is still a stub: only its constructor is used here.
class ADPL1RatCatchingState : public AMiniGameState {
public:
    ADPL1RatCatchingState() __asm__("fn_7F2004DC");
    virtual TBOOL Unk27(TFLOAT a_fDeltaTime) __asm__("fn_7F2006C4");

    TUINT8 m_aUnk5C[0x170 - 0x5C];
};

#endif
