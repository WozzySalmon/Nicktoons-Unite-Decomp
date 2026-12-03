#ifndef GAME_TUNK7F219FDC_H
#define GAME_TUNK7F219FDC_H

#include "game/TUnkGUIElement.h"

// The front-end element class that the vtable lbl_800A4F00 belongs to (its
// code is at the start of game/Unk7F21863C.cpp). Its base (constructor
// fn_7F20DA24, destructor fn_7F20DAE8, Tick fn_7F20DB18) is still the
// original's code and adds slots 11 to 17.
class TUnk7F20DA24 : public TUnkGUIElement {
public:
    virtual ~TUnk7F20DA24();
    virtual void Unk11() __asm__("fn_7F20DDE4");
    virtual void Unk12() __asm__("fn_7F20E22C");
    virtual void Unk13() __asm__("fn_7F20DDEC");
    virtual void Unk14() __asm__("fn_7F20DE2C");
    virtual void Unk15() __asm__("fn_7F20DFE8");
    virtual void Unk16() __asm__("fn_7F20E008");
    virtual void Unk17() __asm__("fn_7F20DE94");

    TUINT8 m_aUnk4C[0x68]; // 0x4C..0xB3
};

class TUnk7F219FDC : public TUnk7F20DA24 {
public:
    virtual ~TUnk7F219FDC();
    // Slot 1 (fn_7F21A2A8).
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F21A2A8");
    // Slot 3 (fn_7F21A4CC): draws the children.
    virtual void Render() __asm__("fn_7F21A4CC");

    // Starts (1) or stops the front-end sound this element plays.
    void SetSound(TINT a_iOn) __asm__("fn_7F21A460");

    TUnkGUIElement *m_pUnkB4;  // 0xB4
    TUnkGUIElement *m_pUnkB8;  // 0xB8
    TUnkGUIElement *m_pUnkBC;  // 0xBC
    TUnkGUIElement *m_pUnkC0;  // 0xC0
    TUnkGUIElement *m_pUnkC4;  // 0xC4
    TUnkGUIElement *m_pUnkC8;  // 0xC8
    TUnkGUIElement *m_pUnkCC;  // 0xCC
    TUnkGUIElement *m_pUnkD0;  // 0xD0
    TUnkGUIElement *m_pUnkD4;  // 0xD4
    TINT m_iUnkD8;             // 0xD8
    TFLOAT m_fUnkDC;           // 0xDC
    TFLOAT m_fUnkE0;           // 0xE0
    TUINT8 m_aUnkE4[0x40];     // 0xE4..0x123
    void *m_pUnk124;           // 0x124
    TINT m_iSound;             // 0x128: the sound's handle, -1 when none
    TINT m_iUnk12C;            // 0x12C
};

#endif
