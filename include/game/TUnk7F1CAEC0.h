#ifndef GAME_TUNK7F1CAEC0_H
#define GAME_TUNK7F1CAEC0_H

#include "game/AInGameMainMenuState.h"
#include "game/TUnk7F20EFA4.h"
#include "game/TUnkGUIElement.h"
#include "toshi/TInputInterface.h"

// The base of the in-game menu's screens (game/Unk7F1CAEC0.cpp): the front
// end's TUnk7F00B270 for the pause menu. Its data comes first, so the vtable
// pointer is at 0x11C. The name is the constructor's address.
class TUnk7F1CAEC0 {
public:
    // a_iNumItems: the menu's entries (no menu when 0 or less).
    TUnk7F1CAEC0(AInGameMainMenuState *a_pState, TINT a_iNumItems) __asm__("fn_7F1CAEC0");

    // Gives the state to a_pNext and deletes this screen.
    void SwitchTo(TUnk7F1CAEC0 *a_pNext) __asm__("fn_7F1CB21C");
    // Starts (1) or stops the front end's music (fn_7F1CB490).
    void Unk7F1CB490(TINT a_iOn) __asm__("fn_7F1CB490");
    void Unk7F1CB594(TINT a_iOn) __asm__("fn_7F1CB594");
    void Unk7F1CB7D0() __asm__("fn_7F1CB7D0");
    // Builds the menu again with a_iNumItems entries.
    void Unk7F1CB8A8(TINT a_iNumItems) __asm__("fn_7F1CB8A8");

    AInGameMainMenuState *m_pState; // 0x0
    TUnk7F20EFA4 *m_pMenu;          // 0x4
    TINT m_iUnk08;                  // 0x8
    TUnkGUIElement *m_pElement;     // 0xC
    TInputDevice *m_pDevice;        // 0x10
    const TWCHAR *m_wszName;        // 0x14
    TWCHAR m_wszUnk18[0x40];        // 0x18
    TWCHAR m_wszUnk98[0x40];        // 0x98
    TINT m_iUnk118;                 // 0x118: 2 at first (the menu's text set)

    virtual ~TUnk7F1CAEC0();
    // Colours the menu and loads its text.
    virtual void Unk01();
    virtual void Unk02() = 0;
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) = 0;
    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk05(const TInputInterface::InputEvent *a_pEvent);
    // AInGameMainMenuState::Unk7 passes its argument on (kind 5 only).
    virtual TBOOL Unk06(void *a_pUnk);
    // AInGameMainMenuState::Unk8 passes its argument on.
    virtual TBOOL Unk07(void *a_pUnk);
    // Called each frame with the frame time (AInGameMainMenuState passes f1).
    virtual void Unk08(TFLOAT a_fDeltaTime) = 0;
    virtual void Unk09() = 0;
    virtual void Unk10() = 0;
    // Takes the device a player uses and names it.
    virtual void SetDevice(TInputDevice *a_pDevice);
    virtual TBOOL Unk12();
};

#endif
