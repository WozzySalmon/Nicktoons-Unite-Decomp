#ifndef GAME_TUNK7F1F8870_H
#define GAME_TUNK7F1F8870_H

#include "toshi/Defines.h"
// One of the 16 effect slots of the special-effect manager whose code starts
// at fn_7F1F9CB0. The slot is 0x120 bytes. Its destructor and the three
// operations the manager performs on it are named after their addresses
// (there is no name for them in a Toshi decompilation or in a string).
class TUnk7F1F8870 {
public:
    TUnk7F1F8870() __asm__("fn_7F1F8870");
    ~TUnk7F1F8870(); // fn_7F1F89A8, in the preceding unit

    // Returns the slot, after setting a_iType and a_pUnk on it, or 0 if
    // there is none free.
    TUnk7F1F8870 *Unk7F1F8A7C(TINT a_iType, void *a_pUnk) __asm__("fn_7F1F8A7C");
    void Unk7F1F8D28(TFLOAT a_fValue) __asm__("fn_7F1F8D28");
    void Unk7F1F9684() __asm__("fn_7F1F9684");

    TUINT8 m_aUnk00[0x10];  // 0x00
    TUINT32 m_uiUnk10;      // 0x10: zero when the slot is free
    TUINT8 m_aUnk14[0x10C]; // 0x14..0x11F
};

#endif
