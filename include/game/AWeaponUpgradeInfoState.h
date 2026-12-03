#ifndef GAME_AWEAPONUPGRADEINFOSTATE_H
#define GAME_AWEAPONUPGRADEINFOSTATE_H

#include "game/AGoddardSaveState.h"
#include "game/ALoadingScreenState.h"
#include "game/ANTGameState.h"
#include "game/TUnk801956C0.h"
#include "toshi/T2Locale.h"
#include "game/TUnk8009A1E8.h"
#include "game/TUnkGUIElement.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"

// TUnk7F2AE940, TUnk7F2AE5C0 and their GUI functions are declared in
// include/game/ALoadingScreenState.h.

// A picture GUI element (0xB4 bytes: new fn_7F21A4EC). A glow made of two
// pictures (0x90 and 0x94) and eight icons (0x50), with a child element
// (0x9C) that holds the position. The code is in game/Unk7F21863C.cpp.
class TUnk7F2AE338;
class TUnk7F2AECAC;
class TUnk7F21A4EC : public TUnkGUIElement {
public:
    TUnk7F21A4EC(TINT a_iIconColour, TINT a_iGlowColour, TINT a_iUnk98, TINT a_iUnkA0,
                 const TCHAR **a_ppNames) __asm__("fn_7F21A4EC");
    virtual ~TUnk7F21A4EC();
    virtual void Render() __asm__("fn_7F21AFE0");

    void Create(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4, void *a_pUnk, TFLOAT a_fScale) __asm__("fn_7F21A4EC");
    // Set the picture's two colours (0xRRGGBBAA).
    void SetColourA(TUINT32 a_uiColour) __asm__("fn_7F21B368");
    void SetColourB(TUINT32 a_uiColour) __asm__("fn_7F21B390");
    void Unk7F21AF44(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight) __asm__("fn_7F21AF44");
    void Unk7F21B3FC() __asm__("fn_7F21B3FC");
    void Unk7F21B3A4() __asm__("fn_7F21B3A4");
    void Unk7F21B3D0() __asm__("fn_7F21B3D0");
    // Shows or hides every part of the picture.
    void SetShown(TINT a_iShown) __asm__("fn_7F21A84C");

    TUINT8 m_aUnk4C[0x4];
    TUnk7F2AE338 *m_apIcon[8];   // 0x50
    TUnk7F2AECAC *m_apEntry[8];  // 0x70
    TUnk7F2AE338 *m_pUnk90;      // 0x90: the glow
    TUnk7F2AE338 *m_pUnk94;      // 0x94
    TINT m_iUnk98;               // 0x98
    TUnkGUIElement *m_pUnk9C; // 0x9C: this picture's children
    TINT m_iUnkA0;
    const TCHAR **m_ppUnkA4;     // 0xA4
    TFLOAT m_fUnkA8;           // 0xA8
    TINT m_iUnkAC;
    TINT m_iUnkB0;
};

// A GUI element with a label (0x74 bytes: new fn_7F203B2C).
class TUnk7F203B2C : public TUnkGUIElement {
public:
    void Create(TINT a_iUnk, const TWCHAR *a_wszText, TFLOAT a_fScale) __asm__("fn_7F203B2C");
    void Unk7F203D2C() __asm__("fn_7F203D2C");

    TUINT8 m_aUnk4C[0x28];
};

// The info box shown over the weapon upgrade screen (0x70 bytes). Its
// vtable is lbl_8009A108, emitted by the unit before this one. The three
// new virtual functions keep their slots' addresses' names.
class AWeaponUpgradeState;

class TUnk7F1CEFE4 : public TUnkGUIElement {
public:
    TUnk7F1CEFE4(void *a_pUnk) __asm__("fn_7F1CEFE4");

    virtual TBOOL Unk11(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk12() {}
    virtual TINT Unk13();

    AWeaponUpgradeState *m_pUnk4C; // 0x4C
};

// The save-or-load prompt over the weapon upgrade screen (0xA4 bytes; code in
// game/Unk7F1D0750.cpp). It holds a copy of the save slot's data.
class TUnk7F1D0750 : public TUnk7F1CEFE4 {
public:
    TUnk7F1D0750(AWeaponUpgradeState *a_pState, TINT a_iUnk) __asm__("fn_7F1D0750");
    virtual ~TUnk7F1D0750();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual TBOOL Unk11(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Unk12() __asm__("fn_7F1CF050");
    virtual TINT Unk13();

    void Unk7F1D07F8(TINT a_iUnk) __asm__("fn_7F1D07F8");
    void Unk7F1D0874() __asm__("fn_7F1D0874");

    TINT m_iUnk50;           // 0x50: 13
    TINT m_iUnk54;           // 0x54
    TUnk7F2402AC m_oUnk58;   // 0x58..0x8F
    TINT m_iUnk90;           // 0x90: g_oTheApp's word at 0x70
    TINT m_iUnk94;           // 0x94
    TINT m_iUnk98;           // 0x98: the constructor's second argument
    AGoddardSaveState *m_pUnk9C; // 0x9C
    TINT m_iUnkA0;           // 0xA0: 1 or 2, set by Unk7F1D07F8
};

class TUnk7F1D517C : public TUnk7F1CEFE4 {
public:
    TUnk7F1D517C(void *a_pUnk, const TWCHAR *a_wszText, TINT a_iUnk1, TINT a_iUnk2);
    virtual ~TUnk7F1D517C(); // fn_7F1D5448
    virtual void Unk12();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual TBOOL Unk11(TINT a_iCommand, void *a_pEvent);
    virtual TINT Unk13();

    void Create(TINT a_iUnk, const TWCHAR *a_wszText, TINT a_iUnk1, TINT a_iUnk2);

    TINT m_iUnk50;             // 0x50
    TINT m_iUnk54;             // 0x54: 13
    TUnk7F21A4EC *m_pUnk58;    // 0x58
    TUnk7F2AE940 *m_pUnk5C;    // 0x5C
    TUnk7F203B2C *m_pUnk60;    // 0x60
    TUnk7F203B2C *m_pUnk64;    // 0x64
    TINT m_iUnk68;             // 0x68
    TINT m_iUnk6C;             // 0x6C
};

// 0x2D4 bytes. m_iUnk2C4 indexes the upgrade shown; m_strUnk2C8 holds its
// name from strpool.dat. The virtual functions after the static initialiser
// are inline, in the same order as the original's .s file.
class AWeaponUpgradeInfoState : public ANTGameState {
    TDECLARE_CLASS();

public:
    AWeaponUpgradeInfoState();

    inline virtual ~AWeaponUpgradeInfoState();
    inline virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    inline void Unk7F1D5854(TINT a_iIndex, const TCHAR *a_szName);
    inline virtual void OnInsertion();
    inline virtual void OnRemoval();
    inline virtual void OnActivate();
    inline virtual void OnDeactivate();
    inline virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);

    TINT m_iUnk58;               // 0x58
    TUnk7F2AE940 *m_pUnk5C;      // 0x5C
    TUnk7F2AE5C0 *m_pUnk60;      // 0x60
    TUnk7F2AE5C0 *m_pUnk64;      // 0x64
    TUnk7F21A4EC *m_pUnk68;      // 0x68
    TWCHAR m_wszText[0x12C];     // 0x6C: formatted name and description
    TINT m_iUnk2C4;              // 0x2C4: the upgrade shown
    TString8 m_strUnk2C8;        // 0x2C8
};

#endif
