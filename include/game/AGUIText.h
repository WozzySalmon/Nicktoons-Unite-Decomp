#ifndef GAME_AGUITEXT_H
#define GAME_AGUITEXT_H

#include "game/T2GUIElement.h"
#include "game/T2GUITextBox.h"

class T2GUIFont;

// A menu text (0xC0 bytes, vtable _vt.8AGUIText, code in
// game/AGUIAnimatedPicture.cpp): the menu element base with a font (0x58) and a
// text element (0x5C), drawn bigger (1.1) and tinted 0xFFFF8080 while
// highlighted.
class AGUIText : public AGUIMenuEntry {
public:
    AGUIText();
    virtual ~AGUIText();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void Highlight();
    virtual void Unhighlight();
    // The font's line margin, twice.
    virtual TFLOAT GetMarginTop();
    virtual TFLOAT GetMarginBottom();

    // Sets the font, the text and the width the text is laid out in.
    void SetUpText(T2GUIFont *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fWidth);

    // Calls through it are virtual (the screens of game/AControllerMessageScreen.cpp).
    T2GUITextBox *GetText() TSTRIPPED;

    T2GUIFont *m_pFont;         // 0x58
    T2GUITextBox m_oText;  // 0x5C
};

inline T2GUITextBox *AGUIText::GetText()
{
    return &m_oText;
}

#endif
