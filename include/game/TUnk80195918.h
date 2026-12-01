#ifndef GAME_TUNK80195918_H
#define GAME_TUNK80195918_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at lbl_80195918. Only its
// first word, used by ANickToonsWorldState's trigger cleanup, is known.
class TUnk80195918 {
public:
    TUINT8 m_aUnk00[8];
    TINT m_iUnk08; // 0x8

    static TUnk80195918 *ms_pSingleton __asm__("lbl_80195918");
};

#endif
