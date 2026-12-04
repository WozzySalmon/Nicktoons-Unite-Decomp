#ifndef GAME_TUNK7F0147DC_H
#define GAME_TUNK7F0147DC_H

#include "game/AGameState.h"
#include "toshi/TString16.h"

class TUnk7F20EFA4;
class TUnkGUIElement;

// A question dialog state (0x88 bytes, game/TUnk7F0147DC.cpp), like the
// main menu's TUnk7F00BD3C but a plain AGameState without the dark panel:
// shows text a_iText with a_iNumAnswers answers. With two, they are yes
// (text 0x156, answer 0) and no (0x157, answer 1); otherwise one entry
// (text 0, answer 0). When an answer is chosen, it is written to *a_pAnswer
// (when given) and the owner state removes the dialog. *a_pAnswer is 2
// until then. It has no TClass of its own.
class TUnk7F0147DC : public AGameState {
public:
    TUnk7F0147DC(TINT a_iText, TINT *a_pAnswer, TINT a_iNumAnswers, TINT a_iUnk84);
    virtual ~TUnk7F0147DC();

    void Unk7F014A7C();
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnDeactivate();
    virtual void OnActivate();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent);

    TUnk7F0147DC *m_pSelf;      // 0x58: the entries' callbacks get its address
    TINT m_iAnswer;             // 0x5C: 2 until an answer is chosen
    TUnk7F20EFA4 *m_pMenu;      // 0x60
    TUnkGUIElement *m_pElement; // 0x64: the menu's element
    TINT m_iStyle;              // 0x68: the menu's text style (3)
    TINT m_iNumAnswers;         // 0x6C
    TINT *m_pAnswer;            // 0x70
    TINT m_iText;               // 0x74
    TString16 m_strText;        // 0x78
    TINT m_iUnk84;              // 0x84: OnInsertion passes it + 1 to the menu's fn_7F20F970
};

#endif
