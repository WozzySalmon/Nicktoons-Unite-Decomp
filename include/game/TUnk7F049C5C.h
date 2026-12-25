#ifndef GAME_TUNK7F049C5C_H
#define GAME_TUNK7F049C5C_H

#include "toshi/TMatrix44.h"
#include "toshi/TTexture.h"
#include "toshi/Defines.h"

// Objects read by ASkinShaderHAL::Render (fn_7F049C5C). Their code is in
// other units; these placeholders hold only the fields that function uses.

class TUnk7F049C5CEntry {
public:
    TUINT8 m_uiNumBones;   // 0x0
    TUINT8 m_auiBones[3];  // 0x1..0x3
    TFLOAT m_afWeights[3]; // 0x4..0xF
};

class TUnk7F049C5CTable {
public:
    TUINT16 m_uiUnk00;     // 0x0
    TINT16 m_iCount;       // 0x2
    TUnk7F049C5CEntry *m_pEntries; // 0x4
};

class TUnk7F049C5CTex {
public:
    const void *m_iPositions;  // 0x0: stream 0
    const void *m_iNormals;  // 0x4: stream 1
    const void *m_iUVs;  // 0x8: stream 2
    TUnk7F049A14Entry *m_pMatrices; // 0xC
    TINT m_iNumMatrices;         // 0x10
    TUINT8 m_aUnk14[0x4];  // 0x14..0x17
    TUnk7F049C5CTable *m_pTable; // 0x18
    TUINT8 m_bPositionFraction;       // 0x1C
    TUINT8 m_bPositionStride;       // 0x1D
    TUINT8 m_bNormalStride;       // 0x1E
    TUINT8 m_bUVStride;       // 0x1F
    TUnk7F049C5CTex *m_pUnk20; // 0x20
};

#endif
