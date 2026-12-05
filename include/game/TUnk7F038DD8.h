#ifndef GAME_TUNK7F038DD8_H
#define GAME_TUNK7F038DD8_H

#include "game/TUnkGUIElement.h"
#include "game/TUnk7F2AE940.h"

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
    virtual void Unk11();
    virtual void Unk12();
    // The font's line margin, twice.
    virtual TFLOAT Unk17();
    virtual TFLOAT Unk18();

    // Sets the font, the text and the width the text is laid out in.
    void Unk7F038E74(void *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fWidth);

    // Calls through it are virtual (the screens of game/Unk7F1C8B04.cpp).
    TUnk7F2AE940 *GetText() TSTRIPPED;

    void *m_pFont;         // 0x58
    TUnk7F2AE940 m_oText;  // 0x5C
};

inline TUnk7F2AE940 *TUnk7F038DD8::GetText()
{
    return &m_oText;
}

#endif
