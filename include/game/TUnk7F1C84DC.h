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

#endif
