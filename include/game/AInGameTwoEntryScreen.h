#ifndef GAME_AINGAMETWOENTRYSCREEN_H
#define GAME_AINGAMETWOENTRYSCREEN_H

#include "game/AInGameMenuScreen.h"

// Five screens of the in-game (pause) menu, each in its own file before
// game/AInGameMainMenuState.cpp (0x7F1C84DC-0x7F1C9F80; every file has its
// own "bad_alloc"). They are TUnk7F1CAEC0s; the names are the addresses of
// their first functions. A screen passes the address of m_pSelf (0x120) as
// its entries' callback data, so a callback gets the screen back.

// A two-entry screen (0x7F1C84DC). No retained code builds one.
class AInGameTwoEntryScreen : public AInGameMenuScreen {
public:
    AInGameTwoEntryScreen(AInGameMainMenuState *a_pState) TSTRIPPED;
    virtual ~AInGameTwoEntryScreen();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    // The second entry's callback: closes the screen.
    static void ResumeCallback(AInGameTwoEntryScreen **a_ppScreen);

    AInGameTwoEntryScreen *m_pSelf; // 0x120
};

// A screen with the player's name and two entries (0x7F1C86F0, 0x1A4 bytes):
// the first closes the menu (or drops the player when more than one plays),
// the second opens AInGamePauseScreen. It reads only its own device's input.
class ADropOutScreen : public AInGameMenuScreen {
public:
    ADropOutScreen(AInGameMainMenuState *a_pState);
    virtual ~ADropOutScreen();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    // The entries' callbacks: set m_iUnk08 to 0 and 1.
    static void QuitNoCallback(ADropOutScreen **a_ppScreen);
    static void QuitYesCallback(ADropOutScreen **a_ppScreen);

    ADropOutScreen *m_pSelf;  // 0x120
    TWCHAR m_wszTitle[0x40]; // 0x124: the title with the player's name
};

class AGUIText;
class AGUIPicture;
class AGUIFrame;

// A message screen (0x7F1C8B04, 0x39C bytes): a text box with the text at
// 0x134 in a box (0x394) with a glow (0x390), over a background (0x398).
// It keeps the command that opened the menu. Unk06 and Unk07 take the
// device an input came from: a controller that isn't in play (Unk06) or a
// pause from no device (Unk07) opens a new AControllerLostScreen for it.
class AControllerMessageScreen : public AInGameMenuScreen {
public:
    AControllerMessageScreen(AInGameMainMenuState *a_pState, ADeviceCommand a_oCommand);
    virtual ~AControllerMessageScreen();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL OnDeviceRemoved(void *a_pUnk);
    virtual TBOOL OnDeviceInserted(void *a_pUnk);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    // Closes the menu (the callback form: called with &m_pSelf).
    static void ClosePauseCallback(AControllerMessageScreen **a_ppScreen);
    TBOOL RejoinDevice(ADeviceCommand a_oCommand);

    AControllerMessageScreen *m_pSelf;        // 0x120: set by AControllerLostScreen
    ADeviceCommand m_oCommand;       // 0x124
    TWCHAR m_wszText[300];        // 0x134
    AGUIText *m_pText;        // 0x38C
    AGUIFrame *m_pGlow;        // 0x390
    AGUIPicture *m_pBox;         // 0x394
    AGUIPicture *m_pBackground;  // 0x398
};

// The message screen for a command (0x7F1C9628): Unk01 sets the text from
// the command (4: player n's controller, 6: no controller).
class AControllerLostScreen : public AControllerMessageScreen {
public:
    AControllerLostScreen(AInGameMainMenuState *a_pState, ADeviceCommand a_oCommand);
    virtual ~AControllerLostScreen();
    virtual void Open();
};

class AEndLevelScores;
class AHudCountIcon;
class T2GUIRectangle;

// The quit screen (0x7F1C976C, 0x134 bytes; AInGameMainMenuState builds
// it): one entry, a highlight bar and a controller picture. Its only
// command (1, after a second) closes it; closing quits to the front end.
class AInGameQuitScreen : public AInGameMenuScreen {
public:
    AInGameQuitScreen(AInGameMainMenuState *a_pState);
    virtual ~AInGameQuitScreen();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    // The entry's callback: sets m_iUnk08 to 0.
    static void MessageOkCallback(AInGameQuitScreen **a_ppScreen);

    AInGameQuitScreen *m_pSelf;    // 0x120
    AEndLevelScores *m_pPictures;  // 0x124: the picture row
    T2GUIRectangle *m_pBar;  // 0x128: the highlight bar
    TFLOAT m_fShownTime;         // 0x12C: the time shown
    AHudCountIcon *m_pControllerPicture;  // 0x130: the controller picture
};

#endif
