#ifndef GAME_TUNK7F202048_H
#define GAME_TUNK7F202048_H

#include "game/AMiniGameState.h"

// A placeholder for the 0x90-byte state constructed by fn_7F202048. It is
// ASBL1SandyEscortState, but that class's header has a TSTRIPPED inline
// function whose "Sandy" string this unit's original .rodata does not have.
class TUnk7F202048 : public AMiniGameState {
public:
    TUnk7F202048() __asm__("fn_7F202048");
    virtual TBOOL Unk27(TFLOAT a_fDeltaTime) __asm__("fn_7F202140");

    TUINT8 m_aUnk5C[0x90 - 0x5C];
};

#endif
