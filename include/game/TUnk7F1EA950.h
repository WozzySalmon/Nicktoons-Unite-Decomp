#ifndef GAME_TUNK7F1EA950_H
#define GAME_TUNK7F1EA950_H

#include "toshi/Defines.h"

// The 0x110-byte block the walker builds at +0x780. Its state is at 0xF4;
// the constructor, destructor and the three methods called by the walker
// keep their addresses' names. Only what the walker reads is declared.
class TUnk7F1EA950 {
public:
    TUnk7F1EA950() __asm__("fn_7F1EA950");
    ~TUnk7F1EA950();
    void Unk7F1EA9E4() __asm__("fn_7F1EA9E4");
    void Unk7F1EAA00() __asm__("fn_7F1EAA00");
    void Unk7F1EAA50(TFLOAT a_fDeltaTime) __asm__("fn_7F1EAA50");

    TUINT8 m_aUnk00[0xF4]; // 0x00..0xF3
    TINT m_iUnkF4;         // 0xF4
    TUINT8 m_aUnkF8[0x18]; // 0xF8..0x10F
};

#endif
