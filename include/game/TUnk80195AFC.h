#ifndef GAME_TUNK80195AFC_H
#define GAME_TUNK80195AFC_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at lbl_80195AFC. Only the
// members the Doomsday trooper's code reads are described here.
struct TUnk80195AFCEntry {
    TFLOAT m_afUnk0[4]; // 0x00..0x0F: three axis values read by slot 19
};

struct TUnk80195AFCObject {
    TUINT8 m_aUnk0[0x38]; // 0x00..0x37
    TFLOAT m_fUnk38;      // 0x38: squared radius used by slot 17
};

struct TUnk80195AFC {
    TUINT8 m_aUnk0[0x8];        // 0x00..0x07
    TUnk80195AFCEntry *m_pUnk8; // 0x08
    TUnk80195AFCObject *m_pUnkC; // 0x0C
};

extern TUnk80195AFC *g_pUnk80195AFC __asm__("lbl_80195AFC");

#endif
