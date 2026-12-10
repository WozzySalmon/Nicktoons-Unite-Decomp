#ifndef GAME_TUNK7F20D7D0_H
#define GAME_TUNK7F20D7D0_H

#include "game/TUnkGUIElement.h"
#include "game/TUnk7F21A4EC.h"
#include "game/TUnk7F2AE940.h"

// A two-choice prompt box (vtable lbl_800A3E18, code in
// game/TUnk7F20D7D0.cpp): a frame (0x54) round a
// text (0x58) and two optional elements. While it is waiting (0x4C 1, 0x50
// 0) the key in 0x64 gives choice 2 and the key in 0x68 choice 1. Nothing
// in the retail game references its vtable but the destructor, so its
// constructor and full size are unknown.
class TUnk7F20D7D0 : public TUnkGUIElement {
public:
    virtual ~TUnk7F20D7D0();
    virtual void Tick(TFLOAT a_fDeltaTime);
    // Takes a_iKey if it is one of the two choices.
    virtual TBOOL Unk12(TINT a_iKey);
    // Sizes the frame to the box and wraps the text inside its border.
    virtual void Unk13();
    // The choice made (0 none yet).
    virtual TINT Unk14();
    // A stand-in for the constructor the original linker removed: its
    // 1.0f, 0.0f, -5.0f and 5.0f are the first constants in the .rodata.
    static TFLOAT UnkStripped(TFLOAT a_fValue, TFLOAT a_fOther) TSTRIPPED;

    TINT m_iUnk4C;             // 0x4C: 1 while waiting
    TINT m_iUnk50;             // 0x50: the choice
    TUnk7F21A4EC *m_pUnk54;    // 0x54: the frame
    TUnk7F2AE940 *m_pUnk58;    // 0x58: the text
    TUnkGUIElement *m_pUnk5C;  // 0x5C
    TUnkGUIElement *m_pUnk60;  // 0x60
    TINT m_iUnk64;             // 0x64: the key for choice 2
    TINT m_iUnk68;             // 0x68: the key for choice 1
};

#endif
