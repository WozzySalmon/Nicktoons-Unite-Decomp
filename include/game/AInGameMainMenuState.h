#ifndef GAME_AINGAMEMAINMENUSTATE_H
#define GAME_AINGAMEMAINMENUSTATE_H

#include "game/ANTGameState.h"
#include "game/AInputDeviceManager.h"

class AInGameMenuScreen;
class APlasmaBackground;
class T2GUIPolygon;

// The in-game (pause) menu state (game/AInGameMainMenuState.cpp, 0xA4
// bytes). It shows one screen at a time (a AInGameMenuScreen at 0x5C, chosen by
// the kind at 0x74 when the state is inserted) over a plasma background
// (0x58) that fades in, and passes the input and the frame time to it. The
// quit screen (kind 6) adds two pictures (0x98, 0x9C), the second one
// pulsing.
class AInGameMainMenuState : public ANTGameState {
    TDECLARE_CLASS();

public:
    // Named after the constructor's address (review: don't use a bare
    // ADeviceCommand name for this parameter type in this header).
    typedef ADeviceCommand TUnk7F1CA0A4Command;
    // a_iKind picks the first screen (see OnInsertion).
    AInGameMainMenuState(TINT a_iKind);
    AInGameMainMenuState(TINT a_iKind, TUnk7F1CA0A4Command a_oCommand);
    virtual ~AInGameMainMenuState();

    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent);
    virtual void OnInputEvent(const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL OnDeviceRemoved(void *a_pUnk);
    virtual TBOOL OnDeviceInserted(void *a_pInputEvent);
    virtual TBOOL UpdatesWhilePaused();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnSuspend();
    virtual void OnResume(AGameState *a_pPreviousState);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval();
    // ANTGameState slot 26: calls ANTGameState::OnDeviceRemoved.
    virtual TBOOL OnPlayerDeviceRemoved(TInputDevice *a_pDevice);

    // Does nothing (OnInsertion calls it first).
    void Unk7F1CA1DC();
    // Closes the state (OnUpdate, once the last screen is gone).
    TBOOL Close();
    // Starts a_pMenu (its Unk01) and keeps it at 0x5C.
    void SetMenu(AInGameMenuScreen *a_pMenu);
    // Set the flags at 0x64 and 0x6C.
    void RequestClose();
    void RequestQuit();
    // Quits to the front end (OnUpdate, when 0x6C alone is set).
    void QuitToFrontEnd();
    void SetInputEvent(void *a_pInputEvent);
    // Starts the background's fade: a_iFadeIn 1 waits for the time in the
    // menu colours (0x7C) and fades in, 0 shows it at once.
    void StartBackgroundFade(TINT a_iFadeIn);
    // Makes the plasma background as big as the screen.
    void CreateBackground();
    // Makes the quit screen's two pictures.
    void CreateQuitPictures();
    // Hides them (called by the quit screen's destructor).
    void HideQuitPictures();
    // Fades the background in by a_fDeltaTime.
    void UpdateBackgroundFade(TFLOAT a_fDeltaTime);

    APlasmaBackground *m_pPlasma;       // 0x58: the plasma background
    AInGameMenuScreen *m_pMenu;        // 0x5C: the screen showing
    TINT m_iUnk60;                // 0x60
    TINT m_iCloseRequested;                // 0x64
    TINT m_iReturnToGame;                // 0x68
    TINT m_iQuitRequested;                // 0x6C
    TInputDevice *m_pDevice;      // 0x70: the device that opened the menu
    TINT m_iKind;                 // 0x74
    ADeviceCommand m_oCommand;       // 0x78
    TINT m_iBackgroundMade;                // 0x88: 1 once the background is made
    TINT m_iFadingIn;                // 0x8C: 1 while it fades in
    TINT m_iBackgroundFadingIn;                // 0x90
    TFLOAT m_fFadeDelay;              // 0x94: the time before the fade
    T2GUIPolygon *m_pMetalBackground;       // 0x98
    T2GUIPolygon *m_pPulse;       // 0x9C: the pulsing picture
    TFLOAT m_fPulseAngle;              // 0xA0: its pulse angle
};

inline TBOOL AInGameMainMenuState::UpdatesWhilePaused() { return TTRUE; }
inline TINT AInGameMainMenuState::CheckForControllerRemoval() { return 1; }

#endif
