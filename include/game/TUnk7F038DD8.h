#ifndef GAME_TUNK7F038DD8_H
#define GAME_TUNK7F038DD8_H

#include "game/T2GUIElement.h"
#include "game/T2GUITextBox.h"

// A menu text (0xC0 bytes, vtable lbl_800495A8, code in
// game/Unk7F037D6C.cpp): the menu element base with a font (0x58) and a
// text element (0x5C), drawn bigger (1.1) and tinted 0xFFFF8080 while
// highlighted.
class TUnk7F038DD8 : public TUnk7F038B90 {
public:
    TUnk7F038DD8();
    virtual ~TUnk7F038DD8();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void Highlight();
    virtual void Unhighlight();
    // The font's line margin, twice.
    virtual TFLOAT Unk17();
    virtual TFLOAT Unk18();

    // Sets the font, the text and the width the text is laid out in.
    void SetUpText(void *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fWidth);

    // Calls through it are virtual (the screens of game/Unk7F1C8B04.cpp).
    T2GUITextBox *GetText() TSTRIPPED;

    void *m_pFont;         // 0x58
    T2GUITextBox m_oText;  // 0x5C
};

inline T2GUITextBox *TUnk7F038DD8::GetText()
{
    return &m_oText;
}

#endif
