#ifndef GAME_TUNK7F1C84DC_H
#define GAME_TUNK7F1C84DC_H

#include "game/TUnk7F1CAEC0.h"

// Five screens of the in-game (pause) menu, each in its own file before
// game/AInGameMainMenuState.cpp (0x7F1C84DC-0x7F1C9F80; every file has its
// own "bad_alloc"). They are TUnk7F1CAEC0s; the names are the addresses of
// their first functions. A screen passes the address of m_pSelf (0x120) as
// its entries' callback data, so a callback gets the screen back.

// A two-entry screen (0x7F1C84DC). No retained code builds one.
class TUnk7F1C84DC : public TUnk7F1CAEC0 {
public:
    TUnk7F1C84DC(AInGameMainMenuState *a_pState) TSTRIPPED;
    virtual ~TUnk7F1C84DC();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    // The second entry's callback: closes the screen.
    static void ResumeCallback(TUnk7F1C84DC **a_ppScreen);

    TUnk7F1C84DC *m_pSelf; // 0x120
};

// A screen with the player's name and two entries (0x7F1C86F0, 0x1A4 bytes):
// the first closes the menu (or drops the player when more than one plays),
// the second opens TUnk7F1CDE44. It reads only its own device's input.
class TUnk7F1C86F0 : public TUnk7F1CAEC0 {
public:
    TUnk7F1C86F0(AInGameMainMenuState *a_pState);
    virtual ~TUnk7F1C86F0();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    // The entries' callbacks: set m_iUnk08 to 0 and 1.
    static void QuitNoCallback(TUnk7F1C86F0 **a_ppScreen);
    static void QuitYesCallback(TUnk7F1C86F0 **a_ppScreen);

    TUnk7F1C86F0 *m_pSelf;  // 0x120
    TWCHAR m_wszUnk124[0x40]; // 0x124: the title with the player's name
};

class TUnk7F038DD8;
class TUnk7F038C88;
class TUnk7F21A4EC;

// A message screen (0x7F1C8B04, 0x39C bytes): a text box with the text at
// 0x134 in a box (0x394) with a glow (0x390), over a background (0x398).
// It keeps the command that opened the menu. Unk06 and Unk07 take the
// device an input came from: a controller that isn't in play (Unk06) or a
// pause from no device (Unk07) opens a new TUnk7F1C9628 for it.
class TUnk7F1C8B04 : public TUnk7F1CAEC0 {
public:
    TUnk7F1C8B04(AInGameMainMenuState *a_pState, TUnkCommand a_oCommand);
    virtual ~TUnk7F1C8B04();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL OnDeviceRemoved(void *a_pUnk);
    virtual TBOOL OnDeviceInserted(void *a_pUnk);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    // Closes the menu (the callback form: called with &m_pSelf).
    static void ClosePauseCallback(TUnk7F1C8B04 **a_ppScreen);
    TBOOL RejoinDevice(TUnkCommand a_oCommand);

    TUnk7F1C8B04 *m_pSelf;        // 0x120: set by TUnk7F1C9628
    TUnkCommand m_oCommand;       // 0x124
    TWCHAR m_wszText[300];        // 0x134
    TUnk7F038DD8 *m_pText;        // 0x38C
    TUnk7F21A4EC *m_pGlow;        // 0x390
    TUnk7F038C88 *m_pBox;         // 0x394
    TUnk7F038C88 *m_pBackground;  // 0x398
};

// The message screen for a command (0x7F1C9628): Unk01 sets the text from
// the command (4: player n's controller, 6: no controller).
class TUnk7F1C9628 : public TUnk7F1C8B04 {
public:
    TUnk7F1C9628(AInGameMainMenuState *a_pState, TUnkCommand a_oCommand);
    virtual ~TUnk7F1C9628();
    virtual void Open();
};

class TUnk7F218EAC;
class TUnk7F20E668;
class T2GUIRectangle;

// The quit screen (0x7F1C976C, 0x134 bytes; AInGameMainMenuState builds
// it): one entry, a highlight bar and a controller picture. Its only
// command (1, after a second) closes it; closing quits to the front end.
class TUnk7F1C976C : public TUnk7F1CAEC0 {
public:
    TUnk7F1C976C(AInGameMainMenuState *a_pState);
    virtual ~TUnk7F1C976C();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    // The entry's callback: sets m_iUnk08 to 0.
    static void MessageOkCallback(TUnk7F1C976C **a_ppScreen);

    TUnk7F1C976C *m_pSelf;    // 0x120
    TUnk7F218EAC *m_pUnk124;  // 0x124: the picture row
    T2GUIRectangle *m_pUnk128;  // 0x128: the highlight bar
    TFLOAT m_fUnk12C;         // 0x12C: the time shown
    TUnk7F20E668 *m_pUnk130;  // 0x130: the controller picture
};

#endif
