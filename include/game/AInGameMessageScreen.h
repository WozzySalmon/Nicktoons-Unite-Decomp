#ifndef GAME_AINGAMEMESSAGESCREEN_H
#define GAME_AINGAMEMESSAGESCREEN_H

#include "game/AInGameMenuScreen.h"
#include "game/AGUIMessagePrompt.h"
#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AGUISpinEntry.h"

class AInGameMessageScreen;
struct TUnk7F1CEA3CEntry {
    AInGameMessageScreen *m_pScreen;
};

// The base of the in-game menu's start-up screens (vtable lbl_800995A8;
// named after its constructor): a full-screen backdrop and a text overlay.
class AInGameMessageScreen : public AInGameMenuScreen {
public:
    AInGameMessageScreen(AInGameMainMenuState *a_pState);
    virtual ~AInGameMessageScreen();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    void CreateBackground();
    void CreateTextBox();
    // Shows a message (with the front end's input map pushed).
    void ShowMessage(const TWCHAR *a_wszText);
    void ShowBox(TINT a_bShow);

    TINT m_iUnk120;                // 0x120
    T2GUIRectangle *m_pBackdrop;       // 0x124: the backdrop picture
    TINT m_iWaitingForInput;                // 0x128
    AGUIMessagePrompt *m_pPrompt;       // 0x12C
    TFLOAT m_fShownTime;              // 0x130
    TINT m_iPromptShown;                // 0x134
};

// The start-up screen with a picture (vtable lbl_80099430).
class AInGameHintScreen : public AInGameMessageScreen {
public:
    AInGameHintScreen(AInGameMainMenuState *a_pState);
    virtual ~AInGameHintScreen();

    // Shows a message and a hint in the text box.
    void ShowMessageWithHint(const TWCHAR *a_wszText, const TWCHAR *a_wszHint);

    AGUIFramedText *m_pHintText;       // 0x138
    AGUIFrame *m_pFrame;       // 0x13C
    T2GUIRectangle *m_pHolder;       // 0x140
};

// The other start-up screen (vtable lbl_800994C0, 0x13C bytes): a
// character's picture under the message.
class AInGameCharacterScreen : public AInGameMessageScreen {
public:
    AInGameCharacterScreen(AInGameMainMenuState *a_pState);
    virtual ~AInGameCharacterScreen();

    // Shows a message and a character's picture (none for 0).
    void ShowCharacterMessage(const TWCHAR *a_wszText, TINT a_iCharacter);

    T2GUIRectangle *m_pHolder; // 0x138
};

#endif
