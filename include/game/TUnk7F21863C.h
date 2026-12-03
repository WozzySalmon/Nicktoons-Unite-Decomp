#ifndef GAME_TUNK7F21863C_H
#define GAME_TUNK7F21863C_H

#include "toshi/Defines.h"
#include "toshi/TString16.h"
#include "game/TUnk7F21A4EC.h"

// The 0xDC-byte prompt of the front end and ASSeqState (vtable lbl_800A4CF0,
// code in game/Unk7F21863C.cpp): the glowing picture of TUnk7F21A4EC with a
// text next to it. The text is the first key the front-end input map has
// for a command.
class TUnk7F2AE940;
class TUnk7F038DD8;
class TUnk7F21863C : public TUnk7F21A4EC {
public:
    TUnk7F21863C() __asm__("fn_7F21863C");
    virtual ~TUnk7F21863C();
    // Slot 1 (fn_7F218BEC): makes the text blink.
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F218BEC");

    // Sets the text and whether it blinks (fn_7F218894).
    void Unk7F218894(const TWCHAR *a_wszText, TINT a_iUnk2) __asm__("fn_7F218894");
    // Switches the prompt on (1) or off.
    void Unk7F218BB4(TINT a_iEnabled) __asm__("fn_7F218BB4");
    void Unk7F218A1C() __asm__("fn_7F218A1C");

    void *m_pFont;               // 0xB4
    TUnk7F038DD8 *m_pUnkB8;      // 0xB8: the text box
    TINT m_iUnkBC;               // 0xBC
    TINT m_iEnabled;             // 0xC0
    TFLOAT m_fTime;              // 0xC4
    TString16 m_strUnkC8;        // 0xC8
    TUnk7F2AE940 *m_pText;       // 0xD4
    TINT m_iUnkD8;               // 0xD8
};

#endif
