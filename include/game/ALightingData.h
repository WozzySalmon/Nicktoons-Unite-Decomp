#ifndef GAME_ALIGHTINGDATA_H
#define GAME_ALIGHTINGDATA_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The object whose pointer is at g_pLightingData (its unit is not decompiled
// yet). The viewfinder reads a normal and two packed RGB triples from it.
class ALightingData {
public:
    TVector4 m_vNormal;       // 0x0..0xF
    TFLOAT m_fFogScale;          // 0x10: scaled by the render manager's fog distance
    TFLOAT m_fFogEndScale;          // 0x14
    TUINT8 m_aucFogColour[4];     // 0x18..0x1B: the fog colour
    union {
        TUINT32 m_uiSource0; // 0x1C..0x1F: first packed colour
        TUINT8 m_aucSource0[4];
    };
    union {
        TUINT32 m_uiSource1; // 0x20..0x23
        TUINT8 m_aucSource1[4]; // 0x20..0x22: the background colour
    };
    union {
        TUINT32 m_uiDest0; // 0x24..0x27: second packed colour
        TUINT8 m_aucDest0[4]; // 0x24..0x26: the sun colour
    };
    TUINT32 m_uiDest1;        // 0x28..0x2B
    TUINT32 m_uiDest2;        // 0x2C..0x2F
    TUINT8 m_ucFogEnabled;         // 0x30
    TUINT8 m_ucShowsSky;         // 0x31
};

#endif
