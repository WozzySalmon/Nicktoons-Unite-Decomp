#ifndef GAME_AWEAPONUPGRADESTATE_H
#define GAME_AWEAPONUPGRADESTATE_H

#include "game/AApplication.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALoadingScreenState.h"
#include "game/ANTGameState.h"
#include "game/ASoundManager.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk80195710.h"
#include "game/TUnk80195958.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D14.h"
#include "toshi/T2Locale.h"
#include "game/T2GUIElement.h"
#include "game/T2GUIPolygon.h"
#include "game/TUnk7F1D0668.h"
#include "toshi/TMath.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"

#include "game/TUnk80195D1C.h"

class AWeaponUpgradeState;

// T2GUIPolygon is in game/T2GUIPolygon.h.

// The 0xEC-byte elements the state puts at 0x60 (code in
// game/Unk7F1CAEC0.cpp). Base T2GUIElement's virtuals are slots 1-11;
// TUnk7F1CEFE4 adds slots 12-14, this class implements Unk11 and Unk13 and
// adds a pure slot 15.
class TUnk7F1CF054 : public TUnk7F1CEFE4 {
public:
    TUnk7F1CF054(AWeaponUpgradeState *a_pState) __asm__("fn_7F1CF054");
    virtual ~TUnk7F1CF054();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F1CF6AC");
    virtual void Layout();
    // In the class: written out after the static initialiser, as the
    // original has it.
    virtual TINT GetAnswer() { return m_iUnk64; }
    virtual TINT GetEntryAnswer(TINT a_iIndex) = 0;

    TUnk7F21A4EC *m_pUnk50;     // 0x50: the frame
    T2GUITextBox **m_ppUnk54;   // 0x54: the entries' texts
    T2GUIElement **m_ppUnk58; // 0x58
    TINT m_iUnk5C;              // 0x5C: the entries' count
    TINT m_iUnk60;              // 0x60
    TINT m_iUnk64;              // 0x64: 13
    TUnk7F21A4EC *m_pUnk68;     // 0x68: the title box
    T2GUITextBox *m_pUnk6C;     // 0x6C: its first text
    T2GUITextBox *m_pUnk70;     // 0x70: its second text
    T2GUIRectangle *m_pUnk74;     // 0x74: the highlight bar
    TFLOAT m_fUnk78;            // 0x78: the frame's width
    TFLOAT m_fUnk7C;            // 0x7C: and height
    TFLOAT m_fUnk80;            // 0x80: 0x68's width
    TFLOAT m_fUnk84;            // 0x84: and height
    TINT m_iUnk88;              // 0x88
    T2GUIElement *m_pUnk8C;   // 0x8C
    TUnk7F1D0668 m_oStack;      // 0x90
    TFLOAT m_fUnkE4;            // 0xE4
    TFLOAT m_fUnkE8;            // 0xE8

    void CreateNameBar();
    void CreateFrames();
    void PlaceSelection();
    void SetStackAlpha(TFLOAT a_fAlpha);
};

// The two variants (vtables at 0x80099850 and 0x800997C8; code in
// game/Unk7F1CAEC0.cpp). Their constructors are inlined where they are
// used; TSTRIPPED keeps ProDG's out-of-line copies (written in the vtables'
// unit) out of the code, as in the original.
class TUnk7F1D06E4 : public TUnk7F1CF054 {
public:
    TUnk7F1D06E4(AWeaponUpgradeState *a_pState) TSTRIPPED;
    virtual void Layout() __asm__("fn_7F1D0050");
    virtual TINT GetEntryAnswer(TINT a_iIndex);
};

class TUnk7F1D0704 : public TUnk7F1CF054 {
public:
    TUnk7F1D0704(AWeaponUpgradeState *a_pState) TSTRIPPED;
    virtual void Layout() __asm__("fn_7F1D035C");
    virtual TINT GetEntryAnswer(TINT a_iIndex);
};

inline TUnk7F1D06E4::TUnk7F1D06E4(AWeaponUpgradeState *a_pState)
    : TUnk7F1CF054(a_pState)
{
}

inline TUnk7F1D0704::TUnk7F1D0704(AWeaponUpgradeState *a_pState)
    : TUnk7F1CF054(a_pState)
{
}

class TUnk7F1D08E0;
class TUnk7F203B2C;
class TUnk7F1D4F50;

// The weapon upgrade screen's character selection (0x80 bytes, code in
// game/Unk7F1D3A94.cpp; vtable lbl_80099FB0): a list of upgrades for each of
// the four characters, a row of key prompts, and a hint. Its base is
// TUnk7F1CEFE4 (not TUnk7F1CF054), as the constructor shows.
class TUnk7F1D41B4 : public TUnk7F1CEFE4 {
public:
    TUnk7F1D41B4(AWeaponUpgradeState *a_pState);
    virtual ~TUnk7F1D41B4();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TINT GetAnswer();

    TBOOL MoveSelection(TINT a_iDirection, TINT a_iList);

    TUnk7F1D08E0 *m_apUnk50[4];   // 0x50: the lists (Danny, Bob, Timmy, Jimmy)
    TUnk7F203B2C *m_apUnk60[4];   // 0x60: the prompts
    TUnk7F1D4F50 *m_pUnk70;       // 0x70: the hint
    T2GUIElement *m_pUnk74;     // 0x74: the row the prompts are in
    TINT m_iUnk78;                // 0x78: 13, or the result 0 or 1
    TINT m_iUnk7C;                // 0x7C: 1 once the screen is being left
};

// Free helpers in other units, named after their addresses.
void RemoveSelf() __asm__("RemoveSelf__10AGameState");
void Unk7F28FBE8(TFLOAT *a_pfValue) __asm__("NormaliseAngle__5TMathRf");
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

// The weapon-upgrade menu state (0x78 bytes), a Goddard game state. Its
// virtual functions are the overrides in slots 7, 15-17, 20-21 and 24;
// the rest keep their addresses' names. The code is in
// src/game/AWeaponUpgradeState.cpp.
class AWeaponUpgradeState : public ANTGameState {
    TDECLARE_CLASS();

public:
    AWeaponUpgradeState();
    virtual ~AWeaponUpgradeState();

    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval();

    void ShowUpgradePage();
    void ShowUndoQuestion();
    void ShowKeepQuestion();
    void ShowSavingPage();
    void ShowGoddardPage(TINT a_iUnk);
    void OnAnswer(TINT a_iUnk);

    // Stripped inline functions of this class left their strings in this
    // unit's .rodata (the four character names before TTextureFactoryHAL).
    const TCHAR *UnkStripped8009A45C() TSTRIPPED;
    const TCHAR *UnkStripped8009A464() TSTRIPPED;
    const TCHAR *UnkStripped8009A46C() TSTRIPPED;
    const TCHAR *UnkStripped8009A474() TSTRIPPED;

    T2GUIPolygon *m_pUnk58;   // 0x58
    T2GUIPolygon *m_pUnk5C;   // 0x5C
    TUnk7F1CEFE4 *m_pUnk60;   // 0x60
    TINT m_iUnk64;            // 0x64
    TINT m_iUnk68;            // 0x68: current page
    TFLOAT m_fUnk6C;          // 0x6C: upgrade meter
    TINT m_iUnk70;            // 0x70: last selected page
    TINT m_iUnk74;            // 0x74: saved HUD flags
};

inline TINT AWeaponUpgradeState::CheckForControllerRemoval() { return 1; }

#endif
