#ifndef GAME_ASBL1REBELFINDINGSTATE_H
#define GAME_ASBL1REBELFINDINGSTATE_H

#include "game/AMiniGameState.h"

// Placeholder for the 0xFC-byte mini-game state whose unit
// (game/Unk7F2017A8.cpp) is still a stub: only its constructor is used here.
class ASBL1RebelFindingState : public AMiniGameState {
public:
    ASBL1RebelFindingState() __asm__("fn_7F201818");
    virtual TBOOL Unk27(TFLOAT a_fDeltaTime) __asm__("fn_7F201918");

    TUINT8 m_aUnk5C[0xFC - 0x5C];
};

#endif
