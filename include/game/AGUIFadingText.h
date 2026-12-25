#ifndef GAME_AGUIFADINGTEXT_H
#define GAME_AGUIFADINGTEXT_H

#include "game/AGUIFader.h"
#include "game/T2GUITextBox.h"

class T2GUIFont;

// A text element (0x11C bytes, constructor AGUIFadingText::AGUIFadingText, code in
// game/AGUIFadingText.cpp): a colour and alpha animation (AGUIFader) that
// passes everything to its text, a T2GUITextBox at 0xB8.
class AGUIFadingText : public AGUIFader {
public:
    AGUIFadingText();
    virtual ~AGUIFadingText();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetBaseColour(TUINT32 a_uiColour);
    virtual TUINT32 GetBaseColour();
    virtual void SetAnimatedAlpha(TFLOAT a_fAlpha);
    virtual TFLOAT GetAnimatedAlpha();

    // Sets the font, the text and the scale.
    void SetUpText(T2GUIFont *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fScale);

    T2GUITextBox *GetText() TSTRIPPED;

    T2GUIFont *m_pFont;          // 0xB4
    T2GUITextBox m_oText;  // 0xB8
};

inline T2GUITextBox *AGUIFadingText::GetText()
{
    return &m_oText;
}

#endif
