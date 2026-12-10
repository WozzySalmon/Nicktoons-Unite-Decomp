#ifndef GAME_TUNK7F038698_H
#define GAME_TUNK7F038698_H

#include "game/TUnkGUIElement.h"
#include "game/TUnk7F21A4EC.h"

// The menu's highlight-bar object (fn_7F038698, code in
// game/TUnk7F038698.cpp), a GUI element: the
// movies screen scales it through its transform at 0xC.
class TUnk7F038698 : public TUnk7F21A4EC {
public:
    TUnk7F038698(TUINT32 a_uiColour, TINT a_iUnk);
    virtual ~TUnk7F038698();

    // Ticks the entries and gives the selected one the buttons pressed
    // (a_piButtons: the bits, then the pointer's position as two floats);
    // returns what the entry did with them (0: nothing). Bit 0x40 selects
    // the entry under the pointer, bits 1 and 2 move to the next or the
    // previous enabled entry.
    TINT Unk7F0388EC(TFLOAT a_fDeltaTime, TINT *a_piButtons);
    // Adds an entry at the end of the ring.
    void Unk7F038730(TUnk7F038B90 *a_pEntry);
    // Stacks the entries downwards from a_fTop (each takes its height and
    // its Unk17/Unk18 margins), sizes the bar to them (its width a_fWidth
    // unless that is -1; its height the stack plus a_fUnk and a_fTop) and
    // selects the first.
    void Unk7F038784(TFLOAT a_fUnk, TFLOAT a_fTop, TFLOAT a_fWidth);
    // Selects an entry (TNULL: none).
    void Unk7F038AAC(TUnk7F038B90 *a_pEntry);
    // The selected entry's number (-1: none).
    TINT Unk7F038B4C();
    void Unk7F21A84C(TINT a_bOn) __asm__("SetShown__12TUnk7F21A4ECi");
    void Unk7F21B3A4(TFLOAT a_fUnk) __asm__("Unk7F21B3A4__12TUnk7F21A4ECf");
    void Unk7F21B3D0(TFLOAT a_fUnk) __asm__("Unk7F21B3D0__12TUnk7F21A4ECf");

    TUnk7F038B90 *m_pUnkB4; // 0xB4: the first entry
    TUnk7F038B90 *m_pUnkB8; // 0xB8: the selected entry
    TINT m_iUnkBC;          // 0xBC: 1: the selected entry is moved to the top
};

#endif
