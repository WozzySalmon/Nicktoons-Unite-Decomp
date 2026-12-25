#ifndef GAME_AWEAPONUPGRADEINFOSTATE_H
#define GAME_AWEAPONUPGRADEINFOSTATE_H

#include "game/AGoddardSaveState.h"
#include "game/ALoadingScreenState.h"
#include "game/ANTGameState.h"
#include "game/AFonts.h"
#include "toshi/T2Locale.h"
#include "game/TUpgradeText.h"
#include "game/T2GUIElement.h"
#include "game/AGUIFrame.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "game/AButtonHint.h"
#include "game/AUpgradePanel.h"

// T2GUITextBox, T2GUIRectangle and their GUI functions are declared in
// include/game/ALoadingScreenState.h.

// The save-or-load prompt over the weapon upgrade screen (0xA4 bytes; code in
// game/AUpgradeSavePanel.cpp). It holds a copy of the save slot's data.
class AUpgradeSavePanel : public AUpgradePanel {
public:
    AUpgradeSavePanel(AWeaponUpgradeState *a_pState, TINT a_iSucceeded);
    virtual ~AUpgradeSavePanel();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TINT GetAnswer();

    void SetAnswer(TINT a_iAnswer);
    void OpenSaveState();

    TINT m_iPanelAnswer;           // 0x50: 13
    TINT m_iUnk54;           // 0x54
    AGameProgress m_oUnk58;   // 0x58..0x8F
    TINT m_iSaveSlot;           // 0x90: g_oTheApp's word at 0x70
    TINT m_iUnk94;           // 0x94
    TINT m_iSucceeded;           // 0x98: the constructor's second argument
    AGoddardSaveState *m_pSaveState; // 0x9C
    TINT m_iAnswer;           // 0xA0: 1 or 2, set by SetAnswer
    TINT m_iUnkA4;           // 0xA4: unknown (AWeaponUpgradeState allocates 0xA8)
};

class AUpgradeQuestionPanel : public AUpgradePanel {
public:
    AUpgradeQuestionPanel(void *a_pState, const TWCHAR *a_wszText, TINT a_iYesCommand, TINT a_iNoCommand);
    virtual ~AUpgradeQuestionPanel();
    virtual void Layout();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TINT GetAnswer();

    void Create(TINT a_iUnk, const TWCHAR *a_wszText, TINT a_iUnk1, TINT a_iUnk2);

    TINT m_iWaitingForAnswer;             // 0x50
    TINT m_iAnswer;             // 0x54: 13
    AGUIFrame *m_pFrame;    // 0x58
    T2GUITextBox *m_pText;    // 0x5C
    AButtonHint *m_pHint2;    // 0x60
    AButtonHint *m_pHint1;    // 0x64
    TINT m_iYesCommand;             // 0x68
    TINT m_iNoCommand;             // 0x6C
};

// 0x2D4 bytes. m_iUpgrade indexes the upgrade shown; m_strPictureName holds its
// name from strpool.dat. The virtual functions after the static initialiser
// are inline, in the same order as the original's .s file.
class AWeaponUpgradeInfoState : public ANTGameState {
    TDECLARE_CLASS();

public:
    AWeaponUpgradeInfoState();

    virtual ~AWeaponUpgradeInfoState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    void SetWeapon(TINT a_iIndex, const TCHAR *a_szName);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);

    TINT m_iCloseRequested;               // 0x58
    T2GUITextBox *m_pText;      // 0x5C
    T2GUIRectangle *m_pTextHolder;      // 0x60
    T2GUIRectangle *m_pPicture;      // 0x64
    AGUIFrame *m_pFrame;      // 0x68
    TWCHAR m_wszText[0x12C];     // 0x6C: formatted name and description
    TINT m_iUpgrade;              // 0x2C4: the upgrade shown
    TString8 m_strPictureName;        // 0x2C8
};

#endif
