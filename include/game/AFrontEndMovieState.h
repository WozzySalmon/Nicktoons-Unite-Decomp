#ifndef GAME_AFRONTENDMOVIESTATE_H
#define GAME_AFRONTENDMOVIESTATE_H

#include "game/AFrontEndState.h"

class TUnk7F03800C;

// The front end's first state (0x68 bytes). It shows the legal screen for
// five seconds, plays the Nick and THQ movies, shows the Blue Tongue, Bink
// and FMOD logos for five seconds each, then replaces every state with the
// splash state. Command 7 skips a movie or logo (not the legal screen).
// The new functions keep their addresses' names. The code is in
// src/game/AFrontEndMovieState.cpp.
class AFrontEndMovieState : public AFrontEndState {
    TDECLARE_CLASS();

public:
    AFrontEndMovieState();
    virtual ~AFrontEndMovieState();

    virtual void OnInsertion() __asm__("fn_7F0078F8");
    virtual void OnRemoval() __asm__("fn_7F007918");
    // New in this class; does nothing.
    virtual void Unk26() __asm__("fn_7F007938");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F00793C");
    // Adds the full-screen picture that shows the legal screen and the logos.
    virtual void OnActivate() __asm__("fn_7F007D04");
    virtual void OnDeactivate() __asm__("fn_7F007DB8");
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent) __asm__("fn_7F007E54");

    TUnk7F03800C *m_pPicture; // 0x58
    TFLOAT m_fTimer;          // 0x5C
    TINT m_iStep;             // 0x60: 0 legal screen, 1-2 movies, 3-5 logos
    TBOOL m_bSkip;            // 0x64
};

#endif
