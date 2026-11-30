#ifndef GAME_TUNK7F049C5C_H
#define GAME_TUNK7F049C5C_H

#include "toshi/TMatrix44.h"
#include "toshi/TTexture.h"
#include "toshi/Defines.h"

// Objects read by ASkinShaderHAL::Render (fn_7F049C5C). Their code is in
// other units; these placeholders hold only the fields that function uses.

class TUnk7F049C5CEntry {
public:
    TUINT8 m_auiBones[4];  // 0x0..0x3
    TFLOAT m_afWeights[3]; // 0x4..0xF
};

class TUnk7F049C5CBone {
public:
    TUINT8 m_aUnk00[0x20]; // 0x0..0x1F
    TMatrix44 m_oTransform; // 0x20
};

class TUnk7F049C5CTable {
public:
    TUINT16 m_uiUnk00;     // 0x0
    TINT16 m_iCount;       // 0x2
    TUnk7F049C5CEntry *m_pEntries; // 0x4
};

class TUnk7F049C5CTex {
public:
    const void *m_iUnk00;  // 0x0: stream 0
    const void *m_iUnk04;  // 0x4: stream 1
    const void *m_iUnk08;  // 0x8: stream 2
    TUnk7F049A14Entry *m_pUnk0C; // 0xC
    TINT m_iUnk10;         // 0x10
    TUINT8 m_aUnk14[0x4];  // 0x14..0x17
    TUnk7F049C5CTable *m_pTable; // 0x18
    TUINT8 m_bUnk1C;       // 0x1C
    TUINT8 m_bUnk1D;       // 0x1D
    TUINT8 m_bUnk1E;       // 0x1E
    TUINT8 m_bUnk1F;       // 0x1F
    TUnk7F049C5CTex *m_pUnk20; // 0x20
};

#endif
