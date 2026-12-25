#ifndef GAME_AFADETRANSITIONSTATE_H
#define GAME_AFADETRANSITIONSTATE_H

#include "game/ANTGameState.h"

// A state that fades the screen to black and back (0x64 bytes): the state
// number at 0x58 runs 0 (idle), 1 (fading out), 2 (switch), 3 (fading in),
// and the time in the state is at 0x5C. The code is in
// src/game/AAIScheduleRecord.cpp.
class AFadeTransitionState : public ANTGameState {
    TDECLARE_CLASS();

public:
    AFadeTransitionState();
    virtual ~AFadeTransitionState();

    // Slot 7: ignores every command.
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent);
    // Slot 14.
    virtual TBOOL UpdatesWhilePaused();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    // Two new empty slots; OnUpdate calls them when the fade out is over
    // and when the fade in starts.
    virtual void OnFadeOutDone();
    virtual void OnFadeInStart();

    // Sets the colour of the screen rectangle (colour index 1) to black
    // with this alpha, from 0 to 1.
    void SetFadeAlpha(TFLOAT a_fAlpha);

    TINT m_iStep;   // 0x58: the state number
    TFLOAT m_fStepTime; // 0x5C: the time in this state
    TINT m_iFadeInStarted;   // 0x60
};

#endif
