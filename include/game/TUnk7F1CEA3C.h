#ifndef GAME_TUNK7F1CEA3C_H
#define GAME_TUNK7F1CEA3C_H

#include "game/TUnk7F1CAEC0.h"
#include "game/TUnk7F21863C.h"
#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/TUnk7F2132F0.h"

class TUnk7F1CEA3C;
struct TUnk7F1CEA3CEntry {
    TUnk7F1CEA3C *m_pScreen;
};

// The base of the in-game menu's start-up screens (vtable lbl_800995A8;
// named after its constructor): a full-screen backdrop and a text overlay.
class TUnk7F1CEA3C : public TUnk7F1CAEC0 {
public:
    TUnk7F1CEA3C(AInGameMainMenuState *a_pState);
    virtual ~TUnk7F1CEA3C();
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
    T2GUIRectangle *m_pUnk124;       // 0x124: the backdrop picture
    TINT m_iUnk128;                // 0x128
    TUnk7F21863C *m_pUnk12C;       // 0x12C
    TFLOAT m_fUnk130;              // 0x130
    TINT m_iUnk134;                // 0x134
};

// The start-up screen with a picture (vtable lbl_80099430).
class TUnk7F1CE4A4 : public TUnk7F1CEA3C {
public:
    TUnk7F1CE4A4(AInGameMainMenuState *a_pState);
    virtual ~TUnk7F1CE4A4();

    // Shows a message and a hint in the text box.
    void ShowMessageWithHint(const TWCHAR *a_wszText, const TWCHAR *a_wszHint);

    TUnk7F214FF0 *m_pUnk138;       // 0x138
    TUnk7F21A4EC *m_pUnk13C;       // 0x13C
    T2GUIRectangle *m_pUnk140;       // 0x140
};

// The other start-up screen (vtable lbl_800994C0, 0x13C bytes): a
// character's picture under the message.
class TUnk7F1CE810 : public TUnk7F1CEA3C {
public:
    TUnk7F1CE810(AInGameMainMenuState *a_pState);
    virtual ~TUnk7F1CE810();

    // Shows a message and a character's picture (none for 0).
    void ShowCharacterMessage(const TWCHAR *a_wszText, TINT a_iCharacter) __asm__("fn_7F1CE928");

    T2GUIRectangle *m_pUnk138; // 0x138
};

#endif
