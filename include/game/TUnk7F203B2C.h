#ifndef GAME_TUNK7F203B2C_H
#define GAME_TUNK7F203B2C_H

#include "game/TUnk7F2AE940.h"
#include "toshi/TString16.h"

// A line of a menu: a label and a key or a fixed text (0x74 bytes, code in
// game/Unk7F202744.cpp; vtable lbl_800A3278). The first constructor shows the
// first key of an input command, the second a fixed text.
class TUnk7F203B2C : public TUnkGUIElement {
public:
    TUnk7F203B2C(TINT a_iCommand, const TWCHAR *a_wszLabel, TFLOAT a_fScale) __asm__("fn_7F203B2C");
    TUnk7F203B2C(const TWCHAR *a_wszText, const TWCHAR *a_wszLabel, TFLOAT a_fScale) __asm__("fn_7F203BBC");
    virtual ~TUnk7F203B2C();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F203CF4");

    void Unk7F203D2C() __asm__("fn_7F203D2C");

    TFLOAT m_fScale;           // 0x4C
    TString16 m_strLabel;      // 0x50
    TString16 m_strText;       // 0x5C
    TINT m_iCommand;           // 0x68
    TUnk7F2AE940 *m_pText;     // 0x6C
    TINT m_iFixed;             // 0x70
};

#endif
