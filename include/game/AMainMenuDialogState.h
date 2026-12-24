#ifndef GAME_AMAINMENUDIALOGSTATE_H
#define GAME_AMAINMENUDIALOGSTATE_H

#include "game/AFrontEndState.h"
#include "toshi/TString16.h"

class AGUIMenu;
class T2GUIElement;
class T2GUIRectangle;

// The main menu's question dialog (0x8C bytes, game/AMainMenuDialogState.cpp): shows
// text a_iText over a dark panel with a_iNumAnswers answers. With two, they
// are yes (text 0x156, answer 0) and no (0x157, answer 1), no first when
// a_bNoFirst; otherwise one entry (text 0, answer 0). When an answer is
// chosen, it is written to *a_pAnswer (when given) and the dialog removes
// itself. It has no TClass of its own.
class AMainMenuDialogState : public AFrontEndState {
public:
    AMainMenuDialogState(TINT a_iText, TINT *a_pAnswer, TINT a_iNumAnswers, TBOOL a_bNoFirst);
    virtual ~AMainMenuDialogState();

    void Unk7F00C014();
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnDeactivate();
    virtual void OnActivate();
    virtual void OnSuspend();
    virtual void OnResume(AGameState *a_pPreviousState);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent);
    virtual void OnInputEvent(const TInputInterface::InputEvent *a_pInputEvent);

    AMainMenuDialogState *m_pSelf;       // 0x58: the entries' callbacks get its address
    TINT m_iAnswer;              // 0x5C: 2 until an answer is chosen
    AGUIMenu *m_pMenu;       // 0x60
    T2GUIElement *m_pElement;  // 0x64: the menu's element
    TINT m_iStyle;               // 0x68: the menu's text style (3)
    TINT m_iNumAnswers;          // 0x6C
    TINT *m_pAnswer;             // 0x70
    TINT m_iText;                // 0x74
    T2GUIRectangle *m_pPanel;      // 0x78: the dark panel behind the menu
    TString16 m_strText;         // 0x7C
    TBOOL m_bNoFirst;            // 0x88
};

#endif
