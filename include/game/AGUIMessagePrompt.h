#ifndef GAME_AGUIMESSAGEPROMPT_H
#define GAME_AGUIMESSAGEPROMPT_H

#include "toshi/Defines.h"
#include "toshi/TString16.h"
#include "game/AGUIFrame.h"

class T2GUIFont;

// The 0xDC-byte prompt of the front end and ASSeqState (vtable _vt.17AGUIMessagePrompt,
// code in game/AGUIMessagePrompt.cpp): the glowing picture of AGUIFrame with a
// text next to it. The text is the first key the front-end input map has
// for a command.
class T2GUITextBox;
class AGUIText;
class AGUIMessagePrompt : public AGUIFrame {
public:
    AGUIMessagePrompt();
    virtual ~AGUIMessagePrompt();
    // Slot 1: makes the text blink.
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Sets the text and whether it blinks.
    void SetMessage(const TWCHAR *a_wszText, TINT a_iUnk2);
    // Switches the prompt on (1) or off.
    void SetPromptEnabled(TINT a_iEnabled);
    void UpdatePrompt();

    T2GUIFont *m_pFont;               // 0xB4
    AGUIText *m_pTextBox;      // 0xB8: the text box
    TINT m_iBlinks;               // 0xBC
    TINT m_iEnabled;             // 0xC0
    TFLOAT m_fTime;              // 0xC4
    TString16 m_strPrompt;        // 0xC8
    T2GUITextBox *m_pText;       // 0xD4
    TINT m_iBlinkOn;               // 0xD8
};

#endif
