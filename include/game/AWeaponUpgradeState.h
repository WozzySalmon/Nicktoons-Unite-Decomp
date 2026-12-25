#ifndef GAME_AWEAPONUPGRADESTATE_H
#define GAME_AWEAPONUPGRADESTATE_H

#include "game/AApplication.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALoadingScreenState.h"
#include "game/ANTGameState.h"
#include "game/ASoundManager.h"
#include "game/ATimmyWeapon.h"
#include "game/AMusicManager.h"
#include "game/AWorldStateView.h"
#include "game/AWeaponManager.h"
#include "game/APlayerManager.h"
#include "toshi/T2Locale.h"
#include "game/T2GUIElement.h"
#include "game/T2GUIPolygon.h"
#include "game/AGUIElementStack.h"
#include "toshi/TMath.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"

#include "game/ATokenManager.h"

class AWeaponUpgradeState;

// T2GUIPolygon is in game/T2GUIPolygon.h.

// The 0xEC-byte elements the state puts at 0x60 (code in
// game/Unk7F1CAEC0.cpp). Base T2GUIElement's virtuals are slots 1-11;
// AUpgradePanel adds slots 12-14, this class implements Unk11 and Unk13 and
// adds a pure slot 15.
class AUpgradeMenuPanel : public AUpgradePanel {
public:
    AUpgradeMenuPanel(AWeaponUpgradeState *a_pState);
    virtual ~AUpgradeMenuPanel();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Layout();
    // In the class: written out after the static initialiser, as the
    // original has it.
    virtual TINT GetAnswer() { return m_iAnswer; }
    virtual TINT GetEntryAnswer(TINT a_iIndex) = 0;

    AGUIFrame *m_pFrame;     // 0x50: the frame
    T2GUITextBox **m_ppEntryTexts;   // 0x54: the entries' texts
    T2GUIElement **m_ppEntries; // 0x58
    TINT m_iNumEntries;              // 0x5C: the entries' count
    TINT m_iSelected;              // 0x60
    TINT m_iAnswer;              // 0x64: 13
    AGUIFrame *m_pTitleBox;     // 0x68: the title box
    T2GUITextBox *m_pTitleText1;     // 0x6C: its first text
    T2GUITextBox *m_pTitleText2;     // 0x70: its second text
    T2GUIRectangle *m_pHighlight;     // 0x74: the highlight bar
    TFLOAT m_fFrameWidth;            // 0x78: the frame's width
    TFLOAT m_fFrameHeight;            // 0x7C: and height
    TFLOAT m_fTitleWidth;            // 0x80: 0x68's width
    TFLOAT m_fTitleHeight;            // 0x84: and height
    TINT m_iPanelState;              // 0x88
    T2GUIElement *m_pPrompt;   // 0x8C
    AGUIElementStack m_oStack;      // 0x90
    TFLOAT m_fGrowAngle;            // 0xE4
    TFLOAT m_fPulseAngle;            // 0xE8

    void CreateNameBar();
    void CreateFrames();
    void PlaceSelection();
    void SetStackAlpha(TFLOAT a_fAlpha);
};

// The two variants (vtables at 0x80099850 and 0x800997C8; code in
// game/Unk7F1CAEC0.cpp). Their constructors are inlined where they are
// used; TSTRIPPED keeps ProDG's out-of-line copies (written in the vtables'
// unit) out of the code, as in the original.
class AUpgradeMainPanel : public AUpgradeMenuPanel {
public:
    AUpgradeMainPanel(AWeaponUpgradeState *a_pState) TSTRIPPED;
    virtual void Layout();
    virtual TINT GetEntryAnswer(TINT a_iIndex);
};

class AUpgradeSavingPanel : public AUpgradeMenuPanel {
public:
    AUpgradeSavingPanel(AWeaponUpgradeState *a_pState) TSTRIPPED;
    virtual void Layout();
    virtual TINT GetEntryAnswer(TINT a_iIndex);
};

inline AUpgradeMainPanel::AUpgradeMainPanel(AWeaponUpgradeState *a_pState)
    : AUpgradeMenuPanel(a_pState)
{
}

inline AUpgradeSavingPanel::AUpgradeSavingPanel(AWeaponUpgradeState *a_pState)
    : AUpgradeMenuPanel(a_pState)
{
}

class AWeaponUpgradeList;
class AButtonHint;
class AShakingTextBox;

// The weapon upgrade screen's character selection (0x80 bytes, code in
// game/AUpgradeLists.cpp; vtable lbl_80099FB0): a list of upgrades for each of
// the four characters, a row of key prompts, and a hint. Its base is
// AUpgradePanel (not AUpgradeMenuPanel), as the constructor shows.
class AUpgradeListsPanel : public AUpgradePanel {
public:
    AUpgradeListsPanel(AWeaponUpgradeState *a_pState);
    virtual ~AUpgradeListsPanel();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TINT GetAnswer();

    TBOOL MoveSelection(TINT a_iDirection, TINT a_iList);

    AWeaponUpgradeList *m_apLists[4];   // 0x50: the lists (Danny, Bob, Timmy, Jimmy)
    AButtonHint *m_apPrompts[4];   // 0x60: the prompts
    AShakingTextBox *m_pHint;       // 0x70: the hint
    T2GUIElement *m_pPromptRow;     // 0x74: the row the prompts are in
    TINT m_iResult;                // 0x78: 13, or the result 0 or 1
    TINT m_iLeaving;                // 0x7C: 1 once the screen is being left
};

// Free helpers in other units, named after their addresses.
void RemoveSelf() __asm__("RemoveSelf__10AGameState");
void TMath_NormaliseAngle(TFLOAT *a_pfValue) __asm__("NormaliseAngle__5TMathRf");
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

    T2GUIPolygon *m_pMetalBackground;   // 0x58
    T2GUIPolygon *m_pBackground;   // 0x5C
    AUpgradePanel *m_pPanel;   // 0x60
    TINT m_iUnk64;            // 0x64
    TINT m_iPage;            // 0x68: current page
    TFLOAT m_fUpgradeMeter;          // 0x6C: upgrade meter
    TINT m_iLastPage;            // 0x70: last selected page
    TINT m_iSavedHudFlags;            // 0x74: saved HUD flags
};

inline TINT AWeaponUpgradeState::CheckForControllerRemoval() { return 1; }

#endif
