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

    // fn_7F06EFE8 stores a_iUnk at 0x90 and 1 at 0x88.
    void Unk7F06EFE8(TINT a_iUnk) __asm__("fn_7F06EFE8");

    static TUnk80195958 *ms_pSingleton __asm__("lbl_80195958");
};

#endif
