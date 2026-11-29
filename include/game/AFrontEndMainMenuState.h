#ifndef GAME_AFRONTENDMAINMENUSTATE_H
#define GAME_AFRONTENDMAINMENUSTATE_H

#include "game/AFrontEndState.h"
#include "game/TUnk7F00B270.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnkGUIElement.h"

// The Nicktoons main menu (0x78 bytes). The code is in
// src/game/AFrontEndMainMenuState.cpp. The functions keep their addresses'
// names where there is no name in OpenJPOG's AFrontEndMainMenuState or in a
// parent's header. The overrides are out of line: they come before the static
// initialiser in the original's .vmtext.
class AFrontEndMainMenuState : public AFrontEndState {
    TDECLARE_CLASS();

public:
    AFrontEndMainMenuState(TBOOL a_bUnk = TFALSE) __asm__("fn_7F006CDC");
    virtual ~AFrontEndMainMenuState();

    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent) __asm__("fn_7F0075C0");
    virtual void Unk4(const TInputInterface::InputEvent *a_pInputEvent) __asm__("fn_7F007614");
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent) __asm__("fn_7F007560");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F00700C");
    virtual void OnInsertion() __asm__("fn_7F006E00");
    virtual void OnRemoval() __asm__("fn_7F006EC0");
    virtual void OnSuspend() __asm__("fn_7F007558");
    virtual void OnResume(AGameState *a_pPreviousState) __asm__("fn_7F00755C");
    virtual void OnActivate() __asm__("fn_7F007188");
    virtual void OnDeactivate() __asm__("fn_7F0072C4");

    void Unk7F006DFC() __asm__("fn_7F006DFC");
    TBOOL Unk7F006FE0(TINT a_iLevel) __asm__("fn_7F006FE0");
    void SetPicture(const TCHAR *a_szName) __asm__("fn_7F0073F8");
    void Unk7F007518() __asm__("fn_7F007518");
    void SetMenu(TUnk7F00B270 *a_pMenu) __asm__("fn_7F007654");
    void Unk7F0076A0(TINT a_iUnk) __asm__("fn_7F0076A0");

    TUnk7F00B270 *m_pUnk58;   // 0x58
    TINT m_iUnk5C;            // 0x5C
    TINT m_iUnk60;            // 0x60: level
    TUnk7F03800C *m_pPicture; // 0x64
    TFLOAT m_fUnk68;          // 0x68: time
    TUnk7F2029D8 *m_pUnk6C;   // 0x6C: plasma background
    TBOOL m_bUnk70;           // 0x70
    TINT m_iUnk74;            // 0x74
};

#endif
