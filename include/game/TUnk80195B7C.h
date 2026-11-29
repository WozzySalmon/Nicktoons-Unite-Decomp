#ifndef GAME_TUNK80195B7C_H
#define GAME_TUNK80195B7C_H

#include "toshi/Defines.h"

// What the Bomber unit shows of the object pointed to by lbl_80195B7C.
struct TUnk80195B7CA {
    TUINT8 m_aUnk0[8];
    TINT m_iUnk8;
};

struct TUnk80195B7CB {
    TUINT8 m_aUnk0[8];
    TFLOAT m_fUnk8;
};

struct TUnk80195B7C {
    TUnk80195B7CA *m_pUnk0;
    TUnk80195B7CB *m_pUnk4;
};

extern TUnk80195B7C *g_pUnk80195B7C __asm__("lbl_80195B7C");

#endif
