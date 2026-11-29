#ifndef GAME_TUNK7F063110_H
#define GAME_TUNK7F063110_H

#include "toshi/TObject.h"

// A hit record returned by TUnk801958E8::Unk7F063110. Its 0x34 holds the
// TObject part of the entity that was hit; the entity itself starts 0x18
// bytes before it.
struct TUnk7F063110Hit {
    TUINT8 m_aUnk00[0x34]; // 0x0..0x33
    TObject *m_pUnk34;     // 0x34
    TUINT8 m_aUnk38[4];    // 0x38..0x3B
    TINT m_iUnk3C;         // 0x3C: 2 for the object this code uses
};

#endif
