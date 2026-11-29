#ifndef GAME_TUNK80195958_H
#define GAME_TUNK80195958_H

#include "toshi/Defines.h"

// The end-of-level callback holder at TUnk80195958's 0x58.
class TUnk80195958Inner {
public:
    TUINT8 m_aUnk00[0x8];
    void *m_pUnk08;
};

// The object in lbl_80195958. Only the members the decompiled units read.
class TUnk80195958 {
public:
    TUINT8 m_aUnk00[0x58];
    TUnk80195958Inner *m_pUnk58; // 0x58

    static TUnk80195958 *ms_pSingleton __asm__("lbl_80195958");
};

#endif
