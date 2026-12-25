#ifndef GAME_AFRONTENDMAINMENUSTATE_H
#define GAME_AFRONTENDMAINMENUSTATE_H

#include "game/AFrontEndState.h"
#include "game/AMainMenuScreen.h"
#include "game/APlasmaBackground.h"
#include "game/T2GUIElement.h"

// The Nicktoons main menu (0x78 bytes). The code is in
// src/game/AFrontEndMainMenuState.cpp. The functions keep their addresses'
// names where there is no name in OpenJPOG's AFrontEndMainMenuState or in a
// parent's header. The overrides are out of line: they come before the static
// initialiser in the original's .vmtext.
class AFrontEndMainMenuState : public AFrontEndState {
    TDECLARE_CLASS();

public:
    AFrontEndMainMenuState(TBOOL a_bUnk = TFALSE);
    virtual ~AFrontEndMainMenuState();

    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent);
    virtual void OnInputEvent(const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnSuspend();
    virtual void OnResume(AGameState *a_pPreviousState);
    virtual void OnActivate();
    virtual void OnDeactivate();

    void Unk7F006DFC();
    TBOOL LoadLevel(TINT a_iLevel);
    void SetPicture(const TCHAR *a_szName);
    void HideBackground();
    void SetMenu(AMainMenuScreen *a_pMenu);
    void StartLevel(TINT a_iUnk);

    AMainMenuScreen *m_pScreen;   // 0x58
    TINT m_iStartingLevel;            // 0x5C
    TINT m_iLevel;            // 0x60: level
    AGUIBackdrop *m_pPicture; // 0x64
    TFLOAT m_fIdleTime;          // 0x68: time
    APlasmaBackground *m_pPlasma;   // 0x6C: plasma background
    TBOOL m_bShowsCredits;           // 0x70
    TINT m_iStopsSounds;            // 0x74
};

#endif
