#ifndef GAME_AFRONTENDSPLASHSTATE_H
#define GAME_AFRONTENDSPLASHSTATE_H

#include "game/AFrontEndState.h"
#include "game/T2GUIElement.h"

class TUnk7F214FF0;

// The start screen (0x14C bytes): plays the intro movie, then shows the
// start screen picture and a text for 30 seconds; command 7 there opens
// the main menu. The new functions keep their addresses' names. The code
// is in src/game/AFrontEndSplashState.cpp.
class AFrontEndSplashState : public AFrontEndState {
    TDECLARE_CLASS();

public:
    AFrontEndSplashState();
    virtual ~AFrontEndSplashState();

    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL ProcessInactiveDeviceInput(const TInputInterface::InputEvent *a_pInputEvent);
    // Stops the movie when a button goes down.
    virtual void OnInputEvent(const TInputInterface::InputEvent *a_pInputEvent);
    // Makes the text box.
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    // Replaces every state with the main menu.
    void GoToMainMenu() __asm__("fn_7F008D84");
    virtual void OnActivate();
    virtual void OnDeactivate();

    TUnk7F214FF0 *m_pText;     // 0x58
    TWCHAR m_wszText[0x40];    // 0x5C: string 0x40B
    TINT m_iStep;              // 0xDC: 0 start the movie, 1 movie, 2 start screen
    TFLOAT m_fTimer;           // 0xE0
    TUnk7F03800C m_oPicture;   // 0xE4
};

#endif
