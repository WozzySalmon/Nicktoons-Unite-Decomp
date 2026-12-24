#ifndef GAME_TUNK7F1CAEC0_H
#define GAME_TUNK7F1CAEC0_H

#include "game/AInGameMainMenuState.h"
class TUnk7F20EFA4;
#include "game/T2GUIElement.h"
#include "toshi/TInputInterface.h"

// The base of the in-game menu's screens (game/Unk7F1CAEC0.cpp): the front
// end's TUnk7F00B270 for the pause menu. Its data comes first, so the vtable
// pointer is at 0x11C. The name is the constructor's address.
class TUnk7F1CAEC0 {
public:
    // a_iNumItems: the menu's entries (no menu when 0 or less).
    TUnk7F1CAEC0(AInGameMainMenuState *a_pState, TINT a_iNumItems);

    // Gives the state to a_pNext and deletes this screen.
    void SwitchTo(TUnk7F1CAEC0 *a_pNext);
    // Starts (1) or stops the front end's music (fn_7F1CB490).
    void SetMenuMusic(TINT a_iOn);
    void SetMenuPaused(TINT a_iOn);
    void UpdateScrollText();
    // Builds the menu again with a_iNumItems entries.
    void RebuildMenu(TINT a_iNumItems);

    AInGameMainMenuState *m_pState; // 0x0
    TUnk7F20EFA4 *m_pMenu;          // 0x4
    TINT m_iUnk08;                  // 0x8
    T2GUIElement *m_pElement;     // 0xC
    TInputDevice *m_pDevice;        // 0x10
    const TWCHAR *m_wszName;        // 0x14
    TWCHAR m_wszUnk18[0x40];        // 0x18
    TWCHAR m_wszUnk98[0x40];        // 0x98
    TINT m_iUnk118;                 // 0x118: 2 at first (the menu's text set)

    virtual ~TUnk7F1CAEC0();
    // Colours the menu and loads its text.
    virtual void Open();
    virtual void Close() = 0;
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) = 0;
    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pEvent);
    virtual void OnInputEvent(const TInputInterface::InputEvent *a_pEvent);
    // AInGameMainMenuState::OnDeviceRemoved passes its argument on (kind 5 only).
    virtual TBOOL OnDeviceRemoved(void *a_pUnk);
    // AInGameMainMenuState::OnDeviceInserted passes its argument on.
    virtual TBOOL OnDeviceInserted(void *a_pUnk);
    // Called each frame with the frame time (AInGameMainMenuState passes f1).
    virtual void Update(TFLOAT a_fDeltaTime) = 0;
    virtual void OnActivate() = 0;
    virtual void OnDeactivate() = 0;
    // Takes the device a player uses and names it.
    virtual void SetDevice(TInputDevice *a_pDevice);
    virtual TBOOL Unk12();
};

#endif
