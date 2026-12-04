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
    virtual void Unk01();
    virtual void Unk02();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk08(TFLOAT a_fDeltaTime);
    virtual void Unk09();
    virtual void Unk10();

    // The second entry's callback: closes the screen.
    static void Unk7F1C86E0(TUnk7F1C84DC **a_ppScreen);

    TUnk7F1C84DC *m_pSelf; // 0x120
};

// A screen with the player's name and two entries (0x7F1C86F0, 0x1A4 bytes):
// the first closes the menu (or drops the player when more than one plays),
// the second opens TUnk7F1CDE44. It reads only its own device's input.
class TUnk7F1C86F0 : public TUnk7F1CAEC0 {
public:
    TUnk7F1C86F0(AInGameMainMenuState *a_pState);
    virtual ~TUnk7F1C86F0();
    virtual void Unk01();
    virtual void Unk02();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk08(TFLOAT a_fDeltaTime);
    virtual void Unk09();
    virtual void Unk10();

    // The entries' callbacks: set m_iUnk08 to 0 and 1.
    static void Unk7F1C8AE4(TUnk7F1C86F0 **a_ppScreen);
    static void Unk7F1C8AF4(TUnk7F1C86F0 **a_ppScreen);

    TUnk7F1C86F0 *m_pSelf;  // 0x120
    TWCHAR m_wszUnk124[0x40]; // 0x124: the title with the player's name
};

// The third and fourth files' screens (0x7F1C8B04, 0x7F1C9628), not
// written yet: only what AInGameMainMenuState needs to build the fourth
// (0x39C bytes; its constructor takes the command that opened the menu).
class TUnk7F1C8B04 : public TUnk7F1CAEC0 {
public:
    TUnk7F1C8B04(AInGameMainMenuState *a_pState) TSTRIPPED;
    virtual ~TUnk7F1C8B04();
    virtual void Unk01();
    virtual void Unk02();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk08(TFLOAT a_fDeltaTime);
    virtual void Unk09();
    virtual void Unk10();
};

class TUnk7F1C9628 : public TUnk7F1C8B04 {
public:
    TUnk7F1C9628(AInGameMainMenuState *a_pState, TUnkCommand a_oCommand) __asm__("fn_7F1C9628");

    TUINT8 m_aUnk120[0x39C - 0x120];
};

class TUnk7F218EAC;
class TUnk7F20E668;
class TUnk7F2AE5C0;

// The quit screen (0x7F1C976C, 0x134 bytes; AInGameMainMenuState builds
// it): one entry, a highlight bar and a controller picture. Its only
// command (1, after a second) closes it; closing quits to the front end.
class TUnk7F1C976C : public TUnk7F1CAEC0 {
public:
    TUnk7F1C976C(AInGameMainMenuState *a_pState);
    virtual ~TUnk7F1C976C();
    virtual void Unk01();
    virtual void Unk02();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk08(TFLOAT a_fDeltaTime);
    virtual void Unk09();
    virtual void Unk10();

    // The entry's callback: sets m_iUnk08 to 0.
    static void Unk7F1C9F70(TUnk7F1C976C **a_ppScreen);

    TUnk7F1C976C *m_pSelf;    // 0x120
    TUnk7F218EAC *m_pUnk124;  // 0x124: the picture row
    TUnk7F2AE5C0 *m_pUnk128;  // 0x128: the highlight bar
    TFLOAT m_fUnk12C;         // 0x12C: the time shown
    TUnk7F20E668 *m_pUnk130;  // 0x130: the controller picture
};

#endif
