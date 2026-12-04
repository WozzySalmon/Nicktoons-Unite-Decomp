#ifndef GAME_TUNK7F038DD8_H
#define GAME_TUNK7F038DD8_H

#include "game/TUnkGUIElement.h"
#include "game/TUnk7F2AE940.h"

// A text box (0xC0 bytes, constructor fn_7F038DD8, vtable lbl_800495A8): the
// menu entry base of TUnk7F038B90 with a text element at 0x5C. Its code is in
// the unit at 0x7F037D6C, not decompiled yet; only what the prompt of
// game/Unk7F21863C.cpp uses is declared. The destructor is declared and has
// no body here.
class TUnk7F038DD8 : public TUnk7F038B90 {
public:
    TUnk7F038DD8() __asm__("fn_7F038DD8");
    virtual ~TUnk7F038DD8();

    // Sets the font, the text and the width the text is laid out in
    // (fn_7F038E74).
    void Unk7F038E74(void *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fWidth) __asm__("fn_7F038E74");

    // Calls through it are virtual (the screens of game/Unk7F1C8B04.cpp).
    TUnk7F2AE940 *GetText() { return &m_oText; }

    void *m_pFont;         // 0x58
    TUnk7F2AE940 m_oText;  // 0x5C
};

#endif
