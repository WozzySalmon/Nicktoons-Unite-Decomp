#ifndef GAME_AINGAMEMAINMENUSTATE_H
#define GAME_AINGAMEMAINMENUSTATE_H

#include "game/ANTGameState.h"
#include "game/TUnk801956A0.h"

// The in-game menu state (game/Unk7F1C84DC.cpp), 0xA4 bytes. The local
// copy in ANTGameState.cpp had the constructor, SetInputEvent and the
// member array; Unk25 is ANTGameState slot 26, overridden here by
// fn_7F1CAA40 (vtable _vt.20AInGameMainMenuState).
class AInGameMainMenuState : public ANTGameState {
public:
    static TClass ms_oClass;

    // Named after the constructor's address (review: don't use a bare
    // TUnkCommand name for this parameter type in this header).
    typedef TUnkCommand TUnk7F1CA0A4Command;
    AInGameMainMenuState(TINT a_iUnk, TUnk7F1CA0A4Command a_oCommand) __asm__("fn_7F1CA0A4");
    void SetInputEvent(void *a_pInputEvent) __asm__("fn_7F1CAAEC");
    // Starts a_pMenu (its slot 1) and keeps it at 0x5C (fn_7F1CAA60).
    void SetMenu(class TUnk7F1CAEC0 *a_pMenu) __asm__("fn_7F1CAA60");
    // Set the flags at 0x64 and 0x6C.
    void Unk7F1CAAAC() __asm__("fn_7F1CAAAC");
    void Unk7F1CAAB8() __asm__("fn_7F1CAAB8");
    // Called by the quit screen's destructor.
    void Unk7F1CACE8() __asm__("fn_7F1CACE8");

    // ANTGameState slot 26, overridden by fn_7F1CAA40.
    virtual TBOOL Unk25(TInputDevice *a_pDevice) __asm__("fn_7F1CAA40");

    class TUnkGUIElement *m_pUnk58; // 0x58
    class TUnk7F1CAEC0 *m_pMenu;    // 0x5C: the screen showing
    TUINT8 m_aUnk60[0xA4 - 0x60];
};

#endif
