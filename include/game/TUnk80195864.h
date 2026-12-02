#ifndef GAME_TUNK80195864_H
#define GAME_TUNK80195864_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The object whose pointer is at lbl_80195864 (its unit is not decompiled
// yet). The viewfinder reads a normal and two packed RGB triples from it.
class TUnk80195864 {
public:
    TVector4 m_vNormal;       // 0x0..0xF
    TUINT8 m_aUnk10[0xC];     // 0x10..0x1B
    union {
        TUINT32 m_uiSource0; // 0x1C..0x1F: first packed colour
        TUINT8 m_aucSource0[4];
    };
    TUINT32 m_uiSource1;      // 0x20..0x23
    TUINT32 m_uiDest0;        // 0x24..0x27: second packed colour
    TUINT32 m_uiDest1;        // 0x28..0x2B
    TUINT32 m_uiDest2;        // 0x2C..0x2F
};

#endif
