#ifndef GAME_TUNK7F20E4B0_H
#define GAME_TUNK7F20E4B0_H

#include "game/TUnk7F219FDC.h"
#include "game/T2GUITextBox.h"

// A text element (0x11C bytes, constructor fn_7F20E4B0, code in
// game/TUnk7F20E4B0.cpp): a colour and alpha animation (TUnk7F20DA24) that
// passes everything to its text, a T2GUITextBox at 0xB8.
class TUnk7F20E4B0 : public TUnk7F20DA24 {
public:
    TUnk7F20E4B0();
    virtual ~TUnk7F20E4B0();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetBaseColour(TUINT32 a_uiColour);
    virtual TUINT32 GetBaseColour();
    virtual void SetAnimatedAlpha(TFLOAT a_fAlpha);
    virtual TFLOAT GetAnimatedAlpha();

    // Sets the font, the text and the scale.
    void SetUpText(TINT a_iFont, const TWCHAR *a_wszText, TFLOAT a_fScale);

    T2GUITextBox *GetText() TSTRIPPED;

    TINT m_iFont;          // 0xB4
    T2GUITextBox m_oText;  // 0xB8
};

inline T2GUITextBox *TUnk7F20E4B0::GetText()
{
    return &m_oText;
}

#endif
