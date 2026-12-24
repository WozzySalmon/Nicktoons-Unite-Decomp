#ifndef GAME_TUNK7F21171C_H
#define GAME_TUNK7F21171C_H

#include "game/TUnkGUIElement.h"
#include "game/TUnk7F2AE940.h"
#include "toshi/TColor.h"

class TUnk801956C0;

// What fn_7F211828 sets a text entry up from (0x28 bytes).
struct TUnk7F21171CRecord {
    TUnk7F21171CRecord()
    {
        m_pFont = TNULL;
        m_wszText = TNULL;
        m_fUnk08 = 0.0f;
        m_fUnk0C = 1.0f;
        m_fUnk10 = 1.25f;
        m_uiUnk14 = Unk7F211480Colour(0.0f, 1.0f, 0.0f, 1.0f);
        m_uiUnk18 = Unk7F211480Colour(0.0f, 0.0f, 1.0f, 1.0f);
        m_uiUnk1C = Unk7F211480Colour(0.5f, 0.1f, 0.0f, 1.0f);
        m_uiUnk20 = Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f);
        m_fUnk24 = 0.0f;
    }

    TUnk801956C0 *m_pFont; // 0x00
    const TWCHAR *m_wszText; // 0x04
    TFLOAT m_fUnk08;      // 0x08
    TFLOAT m_fUnk0C;      // 0x0C: the text's scale
    TFLOAT m_fUnk10;      // 0x10: its scale when selected
    TUINT32 m_uiUnk14;   // 0x14: colours
    TUINT32 m_uiUnk18;   // 0x18
    TUINT32 m_uiUnk1C;   // 0x1C
    TUINT32 m_uiUnk20;   // 0x20
    TFLOAT m_fUnk24;      // 0x24: the width
};

// A text entry's look (0x28 bytes, at its 0xC4): the record's fields, with
// its own copy of the text.
struct TUnk7F21171CStyle {
    TUnk7F21171CStyle()
        : m_pFont(TNULL), m_wszText(TNULL), m_fUnk08(0.0f), m_fUnk0C(1.0f), m_fUnk10(1.25f),
          m_uiUnk14(Unk7F211480Colour(0.0f, 1.0f, 0.0f, 1.0f)), m_uiUnk18(Unk7F211480Colour(0.0f, 0.0f, 1.0f, 1.0f)),
          m_uiUnk1C(Unk7F211480Colour(0.5f, 0.1f, 0.0f, 1.0f)), m_uiUnk20(Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f)),
          m_fUnk24(0.0f)
    {
    }
    // Copies a record and its text; returns a copy (defined in
    // game/TUnk7F21171C.cpp, inline there).
    inline TUnk7F21171CStyle operator=(const TUnk7F21171CRecord &a_rRecord);

    TUnk801956C0 *m_pFont; // 0x00
    TWCHAR *m_wszText;    // 0x04: a copy
    TFLOAT m_fUnk08;      // 0x08
    TFLOAT m_fUnk0C;      // 0x0C: the text's scale
    TFLOAT m_fUnk10;      // 0x10: its scale when selected
    TUINT32 m_uiUnk14;    // 0x14: colours
    TUINT32 m_uiUnk18;    // 0x18
    TUINT32 m_uiUnk1C;    // 0x1C
    TUINT32 m_uiUnk20;    // 0x20
    TFLOAT m_fUnk24;      // 0x24: the width
};

// A menu entry with a text (0xF0 bytes, code in
// game/TUnk7F21171C.cpp; vtable lbl_800A4588): the text is a TUnk7F2AE940 at
// 0x58, its style (font, sizes, colours) is at 0xC4.
class TUnk7F21171C : public TUnk7F038B90 {
public:
    TUnk7F21171C();
    virtual ~TUnk7F21171C();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual void Unk11() __asm__("fn_7F2119B4");
    virtual void Unk12();
    virtual void Unk13(TFLOAT a_fUnk);
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TINT Unk16();
    virtual TFLOAT Unk17();
    virtual TFLOAT Unk18();

    // Sets the entry up from a style.
    void Unk7F211828(const TUnk7F21171CRecord *a_pRecord);
    // Sets the text and keeps a copy of it.
    void SetText(const TWCHAR *a_wszText);
    void Unk7F211A80(TINT a_iUnk);

    TUnk7F2AE940 m_oText;    // 0x58
    TINT m_iUnkBC;           // 0xBC
    TINT m_iUnkC0;           // 0xC0
    TUnk7F21171CStyle m_oStyle; // 0xC4: the text is a copy
    TINT m_iUnkEC;           // 0xEC
};

#endif
