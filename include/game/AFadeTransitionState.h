#ifndef GAME_AFADETRANSITIONSTATE_H
#define GAME_AFADETRANSITIONSTATE_H

#include "game/ANTGameState.h"

// A state that fades the screen to black and back (0x64 bytes): the state
// number at 0x58 runs 0 (idle), 1 (fading out), 2 (switch), 3 (fading in),
// and the time in the state is at 0x5C. The code is in
// src/game/Unk7F1C27E4.cpp.
class AFadeTransitionState : public ANTGameState {
    TDECLARE_CLASS();

public:
    AFadeTransitionState();
    virtual ~AFadeTransitionState();

    // Slot 7: ignores every command.
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent) __asm__("fn_7F1C7D08");
    // Slot 14.
    virtual TBOOL Unk13() __asm__("fn_7F1C7E18");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F1C7A24");
    virtual void OnInsertion() __asm__("fn_7F1C7C14");
    virtual void OnRemoval() __asm__("fn_7F1C7C78");
    virtual void OnActivate() __asm__("fn_7F1C7CC8");
    virtual void OnDeactivate() __asm__("fn_7F1C7CE8");
    // Two new empty slots; OnUpdate calls them when the fade out is over
    // and when the fade in starts.
    virtual void Unk28() __asm__("fn_7F1C7E10");
    virtual void Unk29() __asm__("fn_7F1C7E14");

    // Sets the colour of the screen rectangle (colour index 1) to black
    // with this alpha, from 0 to 1.
    void Unk7F1C7D10(TFLOAT a_fAlpha) __asm__("fn_7F1C7D10");

    TINT m_iUnk58;   // 0x58: the state number
    TFLOAT m_fUnk5C; // 0x5C: the time in this state
    TINT m_iUnk60;   // 0x60
};

#endif
