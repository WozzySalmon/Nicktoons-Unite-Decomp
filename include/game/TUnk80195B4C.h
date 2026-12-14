#ifndef GAME_TUNK80195B4C_H
#define GAME_TUNK80195B4C_H

#include "toshi/Defines.h"

// The object the sdata pointer at 0x80195B4C points at: the schedule reads
// the pointer at +4, Goddard's behaviour the one at +8, and its slot 29
// the one at +0. The float block behind each pointer is 0x34 bytes.
// Index = offset / 4: the schedule reads [0..2], slot 29 [1], slot 39 [4]
// and [11], slot 33 [4]/[6]/[10], and slot 60 [0..2]/[5..7]/[10..12].
struct TUnk80195B4CFloats {
    TFLOAT m_afUnk0[0xF]; // 0x00..0x38 (AGoddardISD::Unk7F0E9A24 reads 0x38)
};

struct TUnk80195B4C00 {
    TINT m_iUnk00;          // 0x00
    TFLOAT m_afUnk04[0xC];  // 0x04..0x30
};

struct TUnk80195B4C {
    TUnk80195B4C00 *m_pUnk0;   // 0x00
    TUnk80195B4CFloats *m_pUnk4;   // 0x04
    TUnk80195B4CFloats *m_pUnk8;   // 0x08
};

extern TUnk80195B4C *g_pUnk80195B4C __asm__("lbl_80195B4C");

#endif
