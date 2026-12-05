#ifndef GAME_TUNK7F1CEA3C_H
#define GAME_TUNK7F1CEA3C_H

#include "game/TUnk7F1CAEC0.h"
#include "game/TUnk7F21863C.h"
#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeInfoState.h"

class TUnk7F1CEA3C;
struct TUnk7F1CEA3CEntry {
    TUnk7F1CEA3C *m_pScreen;
};

// A GUI element of 0xEC bytes (fn_7F214FF0), only constructed here.
class TUnk7F214FF0 : public TUnkGUIElement {
public:
    TUnk7F214FF0() __asm__("__12TUnk7F214FF0");
    TUINT8 m_aUnk4C[0xEC - 0x4C];
};

// The base of the in-game menu's start-up screens (vtable lbl_800995A8;
// named after its constructor): a full-screen backdrop and a text overlay.
class TUnk7F1CEA3C : public TUnk7F1CAEC0 {
public:
    TUnk7F1CEA3C(AInGameMainMenuState *a_pState) __asm__("fn_7F1CEA3C");
    virtual ~TUnk7F1CEA3C();
    virtual void Unk01();
    virtual void Unk02();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk08(TFLOAT a_fDeltaTime);
    virtual void Unk09();
    virtual void Unk10();

    void Unk7F1CEB78() __asm__("fn_7F1CEB78");
    void Unk7F1CEC30() __asm__("fn_7F1CEC30");
    void Unk7F1CEF7C(TINT a_bShow) __asm__("fn_7F1CEF7C");

    TINT m_iUnk120;                // 0x120
    TUnk7F2AE5C0 *m_pUnk124;       // 0x124: the backdrop picture
    TINT m_iUnk128;                // 0x128
    TUnk7F21863C *m_pUnk12C;       // 0x12C
    TFLOAT m_fUnk130;              // 0x130
    TINT m_iUnk134;                // 0x134
};

// The start-up screen with a picture (vtable lbl_80099430).
class TUnk7F1CE4A4 : public TUnk7F1CEA3C {
public:
    TUnk7F1CE4A4(AInGameMainMenuState *a_pState) __asm__("fn_7F1CE4A4");
    virtual ~TUnk7F1CE4A4();

    TUnk7F214FF0 *m_pUnk138;       // 0x138
    TUnk7F21A4EC *m_pUnk13C;       // 0x13C
    TUnk7F2AE5C0 *m_pUnk140;       // 0x140
};

// The other start-up screen (vtable lbl_800994C0, 0x13C bytes; its code in
// game/Unk7F1CAEC0.cpp isn't written yet).
class TUnk7F1CE810 : public TUnk7F1CEA3C {
public:
    TUnk7F1CE810(AInGameMainMenuState *a_pState) __asm__("fn_7F1CE810");

    TUnk7F2AE5C0 *m_pUnk138; // 0x138
};

#endif
