#ifndef GAME_AGUIQUESTIONBOX_H
#define GAME_AGUIQUESTIONBOX_H

#include "game/T2GUIElement.h"
#include "game/AGUIFrame.h"
#include "game/T2GUITextBox.h"

// A two-choice prompt box (vtable _vt.15AGUIQuestionBox, code in
// game/AGUIQuestionBox.cpp): a frame (0x54) round a
// text (0x58) and two optional elements. While it is waiting (0x4C 1, 0x50
// 0) the key in 0x64 gives choice 2 and the key in 0x68 choice 1. Nothing
// in the retail game references its vtable but the destructor, so its
// constructor and full size are unknown.
class AGUIQuestionBox : public T2GUIElement {
public:
    virtual ~AGUIQuestionBox();
    virtual void Tick(TFLOAT a_fDeltaTime);
    // Takes a_iKey if it is one of the two choices.
    virtual TBOOL OnKey(TINT a_iKey);
    // Sizes the frame to the box and wraps the text inside its border.
    virtual void Layout();
    // The choice made (0 none yet).
    virtual TINT GetChoice();
    // A stand-in for the constructor the original linker removed: its
    // 1.0f, 0.0f, -5.0f and 5.0f are the first constants in the .rodata.
    static TFLOAT UnkStripped(TFLOAT a_fValue, TFLOAT a_fOther) TSTRIPPED;

    TINT m_iWaiting;             // 0x4C: 1 while waiting
    TINT m_iChoice;             // 0x50: the choice
    AGUIFrame *m_pFrame;    // 0x54: the frame
    T2GUITextBox *m_pText;    // 0x58: the text
    T2GUIElement *m_pElement1;  // 0x5C
    T2GUIElement *m_pElement2;  // 0x60
    TINT m_iKeyForChoice2;             // 0x64: the key for choice 2
    TINT m_iKeyForChoice1;             // 0x68: the key for choice 1
};

#endif
