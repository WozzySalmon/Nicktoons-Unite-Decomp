#ifndef GAME_T2GUITEXTBOX_H
#define GAME_T2GUITEXTBOX_H

#include "game/T2GUIElement.h"
#include "game/T2GUIFont.h"

// A text element made by the GUI functions (0x64 bytes, code in
// game/T2GUITextBox.cpp). The width at 0x34 is the width the text is laid out
// in and the height at 0x38 is what that takes.
class T2GUITextBox : public T2GUIElement {
public:
    T2GUITextBox();
    // Renamed so derived classes can call it.
    virtual ~T2GUITextBox();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);

    // Sets the font and the layout width, and has the height worked out again.
    void SetFont(T2GUIFont *a_pFont, TFLOAT a_fWidth);
    // With a_iFixed set the width and height are the ones given; else only the
    // width is, and the height is worked out again.
    void SetFixedSize(TINT a_iFixed, TFLOAT a_fWidth, TFLOAT a_fHeight);
    // Draws the text (the font code calls a_fnCallback for each character).
    void RenderWithCallback(T2GUIFont::CharCallback a_fnCallback);
    // Inline setters (OpenBarnyard's AGUI2TextBox SetTextNoResize and the
    // like): each marks the height to be worked out again.
    void SetText(const TWCHAR *a_wszText) TSTRIPPED;
    void SetScale(TFLOAT a_fScale) TSTRIPPED;
    void SetLayoutWidth(TFLOAT a_fWidth) TSTRIPPED;
    void SetAlignment(TINT a_iAlignment) TSTRIPPED;

    const TWCHAR *m_wszText; // 0x4C: the text (the vtable pointer is at 0x48)
    T2GUIFont *m_pFont;   // 0x50: the font
    TFLOAT m_fTextScale; // 0x54: the scale
    TINT m_iAlignment;   // 0x58
    TINT m_iHeightDirty;   // 0x5C: 1 if the height has to be worked out again
    TINT m_iFixedSize;   // 0x60: 1 if the size is the given one
};

inline void T2GUITextBox::SetAlignment(TINT a_iAlignment)
{
    m_iAlignment = a_iAlignment;
}

inline void T2GUITextBox::SetText(const TWCHAR *a_wszText)
{
    m_wszText = a_wszText;
    m_iHeightDirty = 1;
}

inline void T2GUITextBox::SetScale(TFLOAT a_fScale)
{
    m_fTextScale = a_fScale;
    m_iHeightDirty = 1;
}

inline void T2GUITextBox::SetLayoutWidth(TFLOAT a_fWidth)
{
    m_fWidth = a_fWidth;
    m_iHeightDirty = 1;
}

#endif
