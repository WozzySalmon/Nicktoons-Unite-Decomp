#ifndef GAME_AGUIMENUBUTTON_H
#define GAME_AGUIMENUBUTTON_H

#include "game/T2GUIElement.h"
#include "game/T2GUITextBox.h"
#include "toshi/TColor.h"

class T2GUIFont;

// What AGUIMenuButton::Create sets a text entry up from (0x28 bytes).
struct AGUIMenuButtonRecord {
    AGUIMenuButtonRecord()
    {
        m_pFont = TNULL;
        m_wszText = TNULL;
        m_fMargin = 0.0f;
        m_fScale = 1.0f;
        m_fSelectedScale = 1.25f;
        m_uiSelectedColour = MakeColourFromFloats(0.0f, 1.0f, 0.0f, 1.0f);
        m_uiColour = MakeColourFromFloats(0.0f, 0.0f, 1.0f, 1.0f);
        m_uiDisabledColour = MakeColourFromFloats(0.5f, 0.1f, 0.0f, 1.0f);
        m_uiChosenColour = MakeColourFromFloats(1.0f, 1.0f, 1.0f, 1.0f);
        m_fWidth = 0.0f;
    }

    T2GUIFont *m_pFont; // 0x00
    const TWCHAR *m_wszText; // 0x04
    TFLOAT m_fMargin;      // 0x08
    TFLOAT m_fScale;      // 0x0C: the text's scale
    TFLOAT m_fSelectedScale;      // 0x10: its scale when selected
    TUINT32 m_uiSelectedColour;   // 0x14: colours
    TUINT32 m_uiColour;   // 0x18
    TUINT32 m_uiDisabledColour;   // 0x1C
    TUINT32 m_uiChosenColour;   // 0x20
    TFLOAT m_fWidth;      // 0x24: the width
};

// A text entry's look (0x28 bytes, at its 0xC4): the record's fields, with
// its own copy of the text.
struct AGUIMenuButtonStyle {
    AGUIMenuButtonStyle()
        : m_pFont(TNULL), m_wszText(TNULL), m_fMargin(0.0f), m_fScale(1.0f), m_fSelectedScale(1.25f),
          m_uiSelectedColour(MakeColourFromFloats(0.0f, 1.0f, 0.0f, 1.0f)), m_uiColour(MakeColourFromFloats(0.0f, 0.0f, 1.0f, 1.0f)),
          m_uiDisabledColour(MakeColourFromFloats(0.5f, 0.1f, 0.0f, 1.0f)), m_uiChosenColour(MakeColourFromFloats(1.0f, 1.0f, 1.0f, 1.0f)),
          m_fWidth(0.0f)
    {
    }
    // Copies a record and its text; returns a copy (defined in
    // game/AGUIMenuButton.cpp, inline there).
    inline AGUIMenuButtonStyle operator=(const AGUIMenuButtonRecord &a_rRecord);

    T2GUIFont *m_pFont; // 0x00
    TWCHAR *m_wszText;    // 0x04: a copy
    TFLOAT m_fMargin;      // 0x08
    TFLOAT m_fScale;      // 0x0C: the text's scale
    TFLOAT m_fSelectedScale;      // 0x10: its scale when selected
    TUINT32 m_uiSelectedColour;    // 0x14: colours
    TUINT32 m_uiColour;    // 0x18
    TUINT32 m_uiDisabledColour;    // 0x1C
    TUINT32 m_uiChosenColour;    // 0x20
    TFLOAT m_fWidth;      // 0x24: the width
};

// A menu entry with a text (0xF0 bytes, code in
// game/AGUIMenuButton.cpp; vtable _vt.14AGUIMenuButton): the text is a T2GUITextBox at
// 0x58, its style (font, sizes, colours) is at 0xC4.
class AGUIMenuButton : public AGUIMenuEntry {
public:
    AGUIMenuButton();
    virtual ~AGUIMenuButton();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual void Highlight() __asm__("fn_7F2119B4");
    virtual void Unhighlight();
    virtual void UpdateEntry(TFLOAT a_fDeltaTime);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TINT HasText();
    virtual TFLOAT GetMarginTop();
    virtual TFLOAT GetMarginBottom();

    // Sets the entry up from a style.
    void Create(const AGUIMenuButtonRecord *a_pRecord);
    // Sets the text and keeps a copy of it.
    void SetText(const TWCHAR *a_wszText);
    void SetChosen(TINT a_iChosen);

    T2GUITextBox m_oText;    // 0x58
    TINT m_iHighlighted;           // 0xBC
    TINT m_iChosen;           // 0xC0
    AGUIMenuButtonStyle m_oStyle; // 0xC4: the text is a copy
    TINT m_iNoFrame;           // 0xEC
};

#endif
